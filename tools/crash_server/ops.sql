-- Ops, bug/glitch lifecycle, releases, MOTD, and Online Career save auth (Supabase, free plan).
-- Run schema.sql first, then play_stats.sql, then this whole file; safe to run repeatedly.
-- Private ops schema (< 5 MB of 500 MB Free Tier): RLS enabled with zero open policies, Auth & Realtime stay OFF.
-- Public key (anon) reaches only the security-definer RPCs below; admin RPCs gate via hashed crash.readers roles.

create schema if not exists ops;
revoke all on schema ops from public, anon, authenticated;

-- ---------------------------------------------------------------------------
-- 1. Extend crash.readers with two-tier hashed token roles ('agent' | 'owner')
-- ---------------------------------------------------------------------------
alter table crash.readers add column if not exists role text not null default 'owner';
do $$
begin
  if not exists (
    select 1 from pg_constraint
    where conrelid = 'crash.readers'::regclass and conname = 'readers_role_check'
  ) then
    alter table crash.readers add constraint readers_role_check check (role in ('agent', 'owner'));
  end if;
end $$;

-- ---------------------------------------------------------------------------
-- 2. Private ops tables (RLS enabled, zero open policies)
-- ---------------------------------------------------------------------------
create table if not exists ops.issues (
  id serial primary key,
  fingerprint text unique check (fingerprint is null or fingerprint ~ '^[0-9a-f]{16}$'),
  kind text not null check (kind in ('crash', 'glitch', 'desync', 'perf', 'ux')),
  status text not null default 'unresolved' check (status in ('unresolved', 'in_progress', 'pending', 'completed', 'wontfix')),
  severity text not null default 'p2' check (severity in ('p0', 'p1', 'p2', 'p3')),
  title text not null default '',
  notes text not null default '',
  first_version text not null default '',
  last_version text not null default '',
  fixed_in_version text,
  fix_commit text,
  claimed_by text,
  claimed_at timestamptz,
  reopened_count int not null default 0,
  picture bytea,
  created_at timestamptz not null default now(),
  updated_at timestamptz not null default now()
);
create index if not exists issues_status_updated on ops.issues (status, updated_at desc);
create index if not exists issues_fixed_in on ops.issues (fixed_in_version) where fixed_in_version is not null;

create table if not exists ops.releases (
  version text primary key check (version ~ '^[0-9A-Za-z.+-]{1,32}$'),
  status text not null default 'staged' check (status in ('staged', 'published', 'yanked')),
  manifest_json jsonb not null,
  changelog_md text not null default '',
  issue_ids int[] not null default '{}',
  created_at timestamptz not null default now(),
  published_at timestamptz
);

create table if not exists ops.motd (
  id text primary key check (id ~ '^[A-Za-z0-9._-]{1,64}$'),
  payload_json jsonb not null,
  active boolean not null default false,
  starts_at timestamptz,
  ends_at timestamptz,
  impressions bigint not null default 0,
  clicks bigint not null default 0,
  dismissals bigint not null default 0,
  updated_at timestamptz not null default now()
);

create table if not exists ops.online_saves (
  campaign_id text not null check (campaign_id ~ '^[A-Za-z0-9._-]{1,64}$'),
  player_id text not null check (player_id ~ '^[A-Za-z0-9._-]{1,64}$'),
  secret_sha256 text not null check (secret_sha256 ~ '^[0-9a-f]{64}$'),
  save_version int not null check (save_version >= 1),
  save_seq bigint not null check (save_seq >= 0),
  payload_sha256 text not null check (payload_sha256 ~ '^[0-9a-f]{64}$'),
  payload_json jsonb not null,
  updated_at timestamptz not null default now(),
  primary key (campaign_id, player_id)
);
create index if not exists online_saves_updated on ops.online_saves (updated_at);

alter table ops.issues enable row level security;
alter table ops.releases enable row level security;
alter table ops.motd enable row level security;
alter table ops.online_saves enable row level security;
revoke all on all tables in schema ops from public, anon, authenticated;
revoke all on all sequences in schema ops from public, anon, authenticated;

-- ---------------------------------------------------------------------------
-- 3. Internal helpers: role verification & numeric semver comparison
-- ---------------------------------------------------------------------------
create or replace function ops.check_role(token text, required_role text) returns text
language plpgsql security definer set search_path = '' as $$
declare
  found_role text;
begin
  if required_role not in ('agent', 'owner') then
    raise sqlstate 'PT400' using message = 'invalid required role';
  end if;
  select r.role into found_role
  from crash.readers r
  where r.token_sha256 = encode(sha256(convert_to(coalesce(token, ''), 'utf8')), 'hex');
  if found_role is null then
    raise sqlstate 'PT403' using message = 'not a reader';
  end if;
  if required_role = 'owner' and found_role <> 'owner' then
    raise sqlstate 'PT403' using message = 'owner role required';
  end if;
  return found_role;
end $$;

create or replace function ops.semver_parts(ver text) returns int[]
language plpgsql immutable set search_path = '' as $$
declare
  cleaned text;
  segs text[];
  out_parts int[] := '{}';
  i int;
begin
  cleaned := regexp_replace(coalesce(ver, ''), '^[vV]', '');
  cleaned := split_part(split_part(cleaned, '-', 1), '+', 1);
  if cleaned = '' then return array[0, 0, 0]; end if;
  segs := string_to_array(cleaned, '.');
  for i in 1..greatest(coalesce(array_length(segs, 1), 0), 3) loop
    if i <= coalesce(array_length(segs, 1), 0) and segs[i] ~ '^[0-9]{1,9}$' then
      out_parts := array_append(out_parts, segs[i]::int);
    else
      out_parts := array_append(out_parts, 0);
    end if;
  end loop;
  return out_parts;
end $$;

create or replace function ops.semver_gte(a text, b text) returns boolean
language plpgsql immutable set search_path = '' as $$
declare
  pa int[] := ops.semver_parts(a);
  pb int[] := ops.semver_parts(b);
  n int := greatest(array_length(pa, 1), array_length(pb, 1));
  i int;
  va int;
  vb int;
  a_clean text;
  b_clean text;
  a_dash int;
  b_dash int;
  a_pre text := '';
  b_pre text := '';
  ap text[];
  bp text[];
  na int;
  nb int;
  a_num boolean;
  b_num boolean;
begin
  for i in 1..n loop
    va := coalesce(pa[i], 0);
    vb := coalesce(pb[i], 0);
    if va > vb then return true; end if;
    if va < vb then return false; end if;
  end loop;

  -- SemVer 2.0 pre-release precedence (strip leading v/V and build metadata +...)
  a_clean := split_part(regexp_replace(coalesce(a, ''), '^[vV]', ''), '+', 1);
  b_clean := split_part(regexp_replace(coalesce(b, ''), '^[vV]', ''), '+', 1);
  a_dash := strpos(a_clean, '-');
  b_dash := strpos(b_clean, '-');
  if a_dash > 0 then a_pre := substr(a_clean, a_dash + 1); end if;
  if b_dash > 0 then b_pre := substr(b_clean, b_dash + 1); end if;

  if a_pre = '' and b_pre = '' then return true; end if;
  if a_pre = '' and b_pre <> '' then return true; end if;
  if a_pre <> '' and b_pre = '' then return false; end if;

  ap := string_to_array(a_pre, '.');
  bp := string_to_array(b_pre, '.');
  na := coalesce(array_length(ap, 1), 0);
  nb := coalesce(array_length(bp, 1), 0);

  for i in 1..least(na, nb) loop
    if ap[i] = bp[i] then
      continue;
    end if;
    a_num := ap[i] ~ '^[0-9]+$';
    b_num := bp[i] ~ '^[0-9]+$';
    if a_num and b_num then
      return ap[i]::numeric > bp[i]::numeric;
    elsif a_num and not b_num then
      return false;
    elsif not a_num and b_num then
      return true;
    else
      return (ap[i] collate "C") > (bp[i] collate "C");
    end if;
  end loop;

  return na >= nb;
end $$;

-- ---------------------------------------------------------------------------
-- 4. Automatic crash-to-issue & regression reopen trigger on crash.reports
-- ---------------------------------------------------------------------------
create or replace function ops.on_crash_report_insert() returns trigger
language plpgsql security definer set search_path = '' as $$
declare
  existing ops.issues%rowtype;
  distinct_installs int;
  total_reports int;
  issue_title text;
begin
  if new.fingerprint is null or new.fingerprint !~ '^[0-9a-f]{16}$' then
    return new;
  end if;

  select * into existing from ops.issues i where i.fingerprint = new.fingerprint for update;
  if found then
    if existing.status = 'completed'
       and existing.fixed_in_version is not null
       and ops.semver_gte(new.version, existing.fixed_in_version) then
      select count(distinct r.install), count(*)
      into distinct_installs, total_reports
      from crash.reports r
      where r.fingerprint = new.fingerprint
        and ops.semver_gte(r.version, existing.fixed_in_version);

      if distinct_installs >= 2 or total_reports >= 3 then
        update ops.issues
        set status = 'unresolved',
            reopened_count = reopened_count + 1,
            last_version = case when ops.semver_gte(new.version, last_version) then new.version else last_version end,
            updated_at = now()
        where id = existing.id;
      end if;
    elsif existing.last_version = '' or ops.semver_gte(new.version, existing.last_version) then
      update ops.issues
      set last_version = new.version,
          updated_at = now()
      where id = existing.id;
    end if;
    return new;
  end if;

  select count(distinct r.install), count(*)
  into distinct_installs, total_reports
  from crash.reports r
  where r.fingerprint = new.fingerprint;

  if distinct_installs >= 2 or total_reports >= 5 then
    issue_title := left(coalesce(nullif(btrim(new.info->>'title'), ''), 'Crash ' || new.fingerprint), 200);
    insert into ops.issues (fingerprint, kind, status, severity, title, first_version, last_version)
    values (new.fingerprint, 'crash', 'unresolved', 'p1', issue_title, new.version, new.version)
    on conflict (fingerprint) do nothing;
  end if;

  return new;
end $$;

drop trigger if exists crash_report_to_ops_issue on crash.reports;
create trigger crash_report_to_ops_issue
  after insert on crash.reports
  for each row execute function ops.on_crash_report_insert();

-- ---------------------------------------------------------------------------
-- 5. Public RPCs (rate-limited via crash.admit, anon execute only)
-- ---------------------------------------------------------------------------
create or replace function public.submit_glitch(info jsonb, picture text default '') returns int
language plpgsql security definer set search_path = '' as $$
declare
  pic bytea := null;
  title_txt text;
  notes_txt text;
  ver_txt text;
  sev_txt text;
  issues_bytes bigint;
  new_id int;
begin
  if info is null or jsonb_typeof(info) <> 'object' or length(info::text) > 32000 then
    raise sqlstate 'PT400' using message = 'bad glitch info';
  end if;
  title_txt := btrim(coalesce(info->>'title', ''));
  if title_txt = '' or length(title_txt) > 200 then
    raise sqlstate 'PT400' using message = 'bad glitch title';
  end if;
  ver_txt := coalesce(info->>'version', '');
  if ver_txt <> '' and ver_txt !~ '^[0-9A-Za-z.+-]{1,32}$' then
    raise sqlstate 'PT400' using message = 'bad version';
  end if;
  sev_txt := coalesce(nullif(info->>'severity', ''), 'p2');
  if sev_txt not in ('p0', 'p1', 'p2', 'p3') then
    raise sqlstate 'PT400' using message = 'bad severity';
  end if;
  notes_txt := left(
    coalesce(info->>'notes', '') ||
    case when coalesce(info->>'flight_recorder', '') <> ''
         then E'\n--- flight_recorder ---\n' || (info->>'flight_recorder')
         else '' end,
    16000
  );

  picture := coalesce(picture, '');
  if picture <> '' then
    if length(picture) > 280000 then
      raise sqlstate 'PT413' using message = 'picture exceeds 200 KB limit';
    end if;
    begin
      pic := decode(picture, 'base64');
    exception when others then
      raise sqlstate 'PT400' using message = 'bad picture encoding';
    end;
    if octet_length(pic) >= 204800 then
      raise sqlstate 'PT413' using message = 'picture exceeds 200 KB limit';
    end if;
    if substring(pic from 1 for 3) <> '\xffd8ff'::bytea then
      raise sqlstate 'PT400' using message = 'picture must be JPEG';
    end if;
  end if;

  perform crash.admit('glitch', 5, 200);

  -- Prune old glitch pictures to stay within free-tier storage budget
  update ops.issues i
  set picture = null
  where i.picture is not null
    and (
      (i.status in ('completed', 'wontfix') and i.updated_at < now() - interval '7 days')
      or i.created_at < now() - interval '30 days'
    );

  issues_bytes := pg_total_relation_size('ops.issues');
  if issues_bytes > 40000000 then
    raise sqlstate 'PT429' using message = 'issues storage full';
  end if;
  if issues_bytes > 20000000 then
    pic := null;
  end if;

  insert into ops.issues (kind, status, severity, title, notes, first_version, last_version, picture)
  values ('glitch', 'unresolved', sev_txt, title_txt, notes_txt, ver_txt, ver_txt, pic)
  returning id into new_id;
  return new_id;
end $$;

create or replace function public.get_active_motd() returns jsonb
language plpgsql security definer set search_path = '' as $$
begin
  return (
    select coalesce(jsonb_agg(jsonb_build_object(
      'id', m.id,
      'payload_json', m.payload_json,
      'starts_at', m.starts_at,
      'ends_at', m.ends_at,
      'updated_at', m.updated_at
    ) order by m.updated_at desc), '[]'::jsonb)
    from ops.motd m
    where m.active = true
      and (m.starts_at is null or m.starts_at <= now())
      and (m.ends_at is null or m.ends_at >= now())
  );
end $$;

create or replace function public.ping_motd_event(motd_id text, event text) returns text
language plpgsql security definer set search_path = '' as $$
begin
  if motd_id is null or motd_id !~ '^[A-Za-z0-9._-]{1,64}$'
     or event not in ('impressions', 'clicks', 'dismissals') then
    raise sqlstate 'PT400' using message = 'bad motd event';
  end if;
  perform crash.admit('motd_ping', 60, 6000);
  update ops.motd
  set impressions = impressions + case when event = 'impressions' then 1 else 0 end,
      clicks      = clicks      + case when event = 'clicks'      then 1 else 0 end,
      dismissals  = dismissals  + case when event = 'dismissals'  then 1 else 0 end,
      updated_at  = now()
  where id = motd_id;
  return 'ok';
end $$;

create or replace function public.get_latest_manifest() returns jsonb
language plpgsql security definer set search_path = '' as $$
begin
  return (
    select r.manifest_json
    from ops.releases r
    where r.status = 'published'
    order by r.published_at desc nulls last, r.created_at desc
    limit 1
  );
end $$;

create or replace function public.upsert_online_save(
  campaign_id text,
  player_id text,
  player_secret text,
  save_version int,
  save_seq bigint,
  payload_sha256 text,
  payload_json jsonb
) returns jsonb
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  sec_hash text;
  existing ops.online_saves%rowtype;
begin
  if campaign_id is null or length(campaign_id) > 64 or campaign_id !~ '^[A-Za-z0-9._-]{1,64}$'
     or player_id is null or length(player_id) > 64 or player_id !~ '^[A-Za-z0-9._-]{1,64}$'
     or player_secret is null or length(player_secret) < 16 or length(player_secret) > 256
     or save_version is null or save_version < 1
     or save_seq is null or save_seq < 0
     or payload_sha256 is null or payload_sha256 !~ '^[0-9a-f]{64}$'
     or payload_json is null or jsonb_typeof(payload_json) <> 'object' then
    raise sqlstate 'PT400' using message = 'bad online save';
  end if;
  if length(payload_json::text) > 131072 then
    raise sqlstate 'PT413' using message = 'online save too large';
  end if;

  perform crash.admit('online_save', 120, 10000);

  -- Prune untouched saves older than 180 days and enforce 80 MB hard table ceiling
  delete from ops.online_saves where updated_at < now() - interval '180 days';
  if pg_total_relation_size('ops.online_saves') > 80000000 then
    raise sqlstate 'PT429' using message = 'online saves storage full';
  end if;

  sec_hash := encode(sha256(convert_to(player_secret, 'utf8')), 'hex');

  select * into existing
  from ops.online_saves s
  where s.campaign_id = campaign_id and s.player_id = player_id
  for update;

  if found then
    if existing.secret_sha256 <> sec_hash then
      raise sqlstate 'PT403' using message = 'invalid player secret';
    end if;
    if save_seq <= existing.save_seq then
      raise sqlstate 'PT409' using message = 'stale save_seq';
    end if;
    update ops.online_saves s
    set save_version   = save_version,
        save_seq       = save_seq,
        payload_sha256 = payload_sha256,
        payload_json   = payload_json,
        updated_at     = now()
    where s.campaign_id = campaign_id and s.player_id = player_id;
  else
    insert into ops.online_saves (campaign_id, player_id, secret_sha256, save_version, save_seq, payload_sha256, payload_json)
    values (campaign_id, player_id, sec_hash, save_version, save_seq, payload_sha256, payload_json);
  end if;

  return jsonb_build_object(
    'status', 'ok',
    'campaign_id', campaign_id,
    'player_id', player_id,
    'save_version', save_version,
    'save_seq', save_seq,
    'payload_sha256', payload_sha256
  );
end $$;

create or replace function public.fetch_online_save(
  campaign_id text,
  player_id text,
  player_secret text
) returns jsonb
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  sec_hash text;
  row_data ops.online_saves%rowtype;
begin
  if campaign_id is null or length(campaign_id) > 64 or campaign_id !~ '^[A-Za-z0-9._-]{1,64}$'
     or player_id is null or length(player_id) > 64 or player_id !~ '^[A-Za-z0-9._-]{1,64}$'
     or player_secret is null or length(player_secret) < 16 or length(player_secret) > 256 then
    raise sqlstate 'PT400' using message = 'bad online save lookup';
  end if;

  perform crash.admit('online_save_read', 120, 10000);
  sec_hash := encode(sha256(convert_to(player_secret, 'utf8')), 'hex');

  select * into row_data
  from ops.online_saves s
  where s.campaign_id = campaign_id and s.player_id = player_id;

  if not found or row_data.secret_sha256 <> sec_hash then
    raise sqlstate 'PT403' using message = 'invalid credentials or save not found';
  end if;

  return jsonb_build_object(
    'campaign_id', row_data.campaign_id,
    'player_id', row_data.player_id,
    'save_version', row_data.save_version,
    'save_seq', row_data.save_seq,
    'payload_sha256', row_data.payload_sha256,
    'payload_json', row_data.payload_json,
    'updated_at', row_data.updated_at
  );
end $$;

-- ---------------------------------------------------------------------------
-- 6. Agent / Owner RPCs (gated by ops.check_role)
-- ---------------------------------------------------------------------------
create or replace function public.list_issues(token text, filter jsonb default '{}'::jsonb) returns jsonb
language plpgsql security definer set search_path = '' as $$
declare
  lim int := 50;
begin
  perform ops.check_role(token, 'agent');
  filter := coalesce(filter, '{}'::jsonb);
  if filter ? 'limit' and filter->>'limit' is not null then
    begin
      lim := least(greatest((filter->>'limit')::int, 1), 200);
    exception when others then
      raise sqlstate 'PT400' using message = 'bad limit';
    end;
  end if;
  return (
    select coalesce(jsonb_agg(x), '[]'::jsonb)
    from (
      select i.id, i.fingerprint, i.kind, i.status, i.severity, i.title, i.notes,
             i.first_version, i.last_version, i.fixed_in_version, i.fix_commit,
             i.claimed_by, i.claimed_at, i.reopened_count,
             (i.picture is not null) as has_picture,
             i.created_at, i.updated_at
      from ops.issues i
      where (not (filter ? 'status')           or i.status = filter->>'status')
        and (not (filter ? 'kind')             or i.kind = filter->>'kind')
        and (not (filter ? 'severity')         or i.severity = filter->>'severity')
        and (not (filter ? 'fingerprint')      or i.fingerprint = filter->>'fingerprint')
        and (not (filter ? 'fixed_in_version') or i.fixed_in_version = filter->>'fixed_in_version')
      order by i.updated_at desc, i.id desc
      limit lim
    ) x
  );
end $$;

create or replace function public.update_issue(token text, patch jsonb) returns jsonb
language plpgsql security definer set search_path = '' as $$
declare
  caller_role text;
  target_id int;
  cur ops.issues%rowtype;
  new_status text;
  new_severity text;
  new_title text;
  new_notes text;
  new_fixed text;
  new_commit text;
  new_claimed_by text;
  new_claimed_at timestamptz;
begin
  caller_role := ops.check_role(token, 'agent');
  if patch is null or jsonb_typeof(patch) <> 'object' or not (patch ? 'id') then
    raise sqlstate 'PT400' using message = 'bad issue patch';
  end if;
  begin
    target_id := (patch->>'id')::int;
  exception when others then
    raise sqlstate 'PT400' using message = 'bad issue id';
  end;

  select * into cur from ops.issues i where i.id = target_id for update;
  if not found then
    raise sqlstate 'PT404' using message = 'issue not found';
  end if;

  new_status := coalesce(patch->>'status', cur.status);
  if new_status not in ('unresolved', 'in_progress', 'pending', 'completed', 'wontfix') then
    raise sqlstate 'PT400' using message = 'bad status';
  end if;

  if patch ? 'title' and jsonb_typeof(patch->'title') <> 'string' then
    raise sqlstate 'PT400' using message = 'bad title';
  end if;
  if patch ? 'notes' and jsonb_typeof(patch->'notes') <> 'string' then
    raise sqlstate 'PT400' using message = 'bad notes';
  end if;

  new_fixed := case when patch ? 'fixed_in_version' then nullif(patch->>'fixed_in_version', '') else cur.fixed_in_version end;
  new_commit := case when patch ? 'fix_commit' then nullif(patch->>'fix_commit', '') else cur.fix_commit end;

  if caller_role = 'agent' then
    if new_status not in ('in_progress', 'pending') then
      raise sqlstate 'PT403' using message = 'owner role required for this status';
    end if;
    if new_status = 'in_progress' and cur.status not in ('unresolved', 'in_progress') then
      raise sqlstate 'PT403' using message = 'agent can only claim unresolved or active issues';
    end if;
    if new_status = 'pending' and cur.status not in ('unresolved', 'in_progress', 'pending') then
      raise sqlstate 'PT403' using message = 'agent cannot reopen closed issues';
    end if;
  end if;

  if new_status = 'pending' and (coalesce(new_commit, '') = '' or coalesce(new_fixed, '') = '') then
    raise sqlstate 'PT400' using message = 'pending requires fix_commit and fixed_in_version';
  end if;

  new_severity := coalesce(patch->>'severity', cur.severity);
  if new_severity not in ('p0', 'p1', 'p2', 'p3') then
    raise sqlstate 'PT400' using message = 'bad severity';
  end if;
  new_title := case when patch ? 'title' then left(btrim(patch->>'title'), 200) else cur.title end;
  new_notes := case when patch ? 'notes' then left(patch->>'notes', 16000) else cur.notes end;
  new_claimed_by := case when patch ? 'claimed_by' then nullif(patch->>'claimed_by', '') else cur.claimed_by end;
  new_claimed_at := case
    when new_status = 'in_progress' and (patch ? 'claimed_by' or cur.claimed_at is null) then now()
    when patch ? 'claimed_by' and nullif(patch->>'claimed_by', '') is null then null
    else cur.claimed_at
  end;

  update ops.issues
  set status           = new_status,
      severity         = new_severity,
      title            = new_title,
      notes            = new_notes,
      fixed_in_version = new_fixed,
      fix_commit       = new_commit,
      claimed_by       = new_claimed_by,
      claimed_at       = new_claimed_at,
      updated_at       = now()
  where id = target_id
  returning * into cur;

  return jsonb_build_object(
    'id', cur.id, 'fingerprint', cur.fingerprint, 'kind', cur.kind, 'status', cur.status,
    'severity', cur.severity, 'title', cur.title, 'fixed_in_version', cur.fixed_in_version,
    'fix_commit', cur.fix_commit, 'claimed_by', cur.claimed_by, 'claimed_at', cur.claimed_at,
    'reopened_count', cur.reopened_count, 'updated_at', cur.updated_at
  );
end $$;

create or replace function public.stage_release(
  token text,
  version text,
  manifest_json jsonb,
  issue_ids int[] default '{}'
) returns jsonb
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  cur ops.releases%rowtype;
begin
  perform ops.check_role(token, 'agent');
  if version is null or version !~ '^[0-9A-Za-z.+-]{1,32}$'
     or manifest_json is null or jsonb_typeof(manifest_json) <> 'object' then
    raise sqlstate 'PT400' using message = 'bad release payload';
  end if;

  select * into cur from ops.releases r where r.version = version for update;
  if found and cur.status in ('published', 'yanked') then
    raise sqlstate 'PT409' using message = 'release already ' || cur.status;
  end if;

  issue_ids := coalesce(issue_ids, '{}');

  insert into ops.releases (version, status, manifest_json, issue_ids)
  values (version, 'staged', manifest_json, issue_ids)
  on conflict on constraint releases_pkey do update
  set status = 'staged',
      manifest_json = excluded.manifest_json,
      issue_ids = excluded.issue_ids
  returning * into cur;

  if array_length(issue_ids, 1) is not null then
    update ops.issues i
    set fixed_in_version = version,
        updated_at = now()
    where i.id = any(issue_ids)
      and i.status in ('unresolved', 'in_progress', 'pending');
  end if;

  return jsonb_build_object(
    'version', cur.version, 'status', cur.status, 'issue_ids', cur.issue_ids, 'created_at', cur.created_at
  );
end $$;

create or replace function public.publish_release(
  token text,
  version text,
  signed_manifest_json jsonb
) returns jsonb
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  cur ops.releases%rowtype;
  linked_ids int[] := '{}';
  gen_changelog text;
begin
  perform ops.check_role(token, 'owner');
  if version is null or version !~ '^[0-9A-Za-z.+-]{1,32}$'
     or signed_manifest_json is null or jsonb_typeof(signed_manifest_json) <> 'object'
     or coalesce(btrim(signed_manifest_json->>'ed25519_sig'), '') = '' then
    raise sqlstate 'PT400' using message = 'signed manifest with ed25519_sig required';
  end if;

  select * into cur from ops.releases r where r.version = version for update;
  if found then
    linked_ids := coalesce(cur.issue_ids, '{}');
  end if;

  update ops.issues i
  set status = 'completed',
      fixed_in_version = version,
      updated_at = now()
  where (i.fixed_in_version = version or i.id = any(linked_ids))
    and i.status in ('unresolved', 'in_progress', 'pending');

  select coalesce(
    '# Release ' || version || E'\n\n' ||
    string_agg('- [#' || i.id || '] (' || i.kind || '/' || i.severity || ') ' || i.title ||
               case when coalesce(i.fix_commit, '') <> '' then ' (' || left(i.fix_commit, 8) || ')' else '' end,
               E'\n' order by i.id),
    '# Release ' || version || E'\n\n- Maintenance release'
  )
  into gen_changelog
  from ops.issues i
  where i.fixed_in_version = version and i.status = 'completed';

  insert into ops.releases (version, status, manifest_json, changelog_md, issue_ids, published_at)
  values (version, 'published', signed_manifest_json, gen_changelog, linked_ids, now())
  on conflict on constraint releases_pkey do update
  set status = 'published',
      manifest_json = excluded.manifest_json,
      changelog_md = excluded.changelog_md,
      published_at = now()
  returning * into cur;

  return jsonb_build_object(
    'version', cur.version,
    'status', cur.status,
    'changelog_md', cur.changelog_md,
    'published_at', cur.published_at
  );
end $$;

create or replace function public.publish_motd(
  token text,
  id text,
  signed_payload_json jsonb,
  starts_at timestamptz default null,
  ends_at timestamptz default null,
  active boolean default true
) returns jsonb
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  cur ops.motd%rowtype;
begin
  perform ops.check_role(token, 'owner');
  if id is null or id !~ '^[A-Za-z0-9._-]{1,64}$'
     or signed_payload_json is null or jsonb_typeof(signed_payload_json) <> 'object'
     or coalesce(btrim(signed_payload_json->>'ed25519_sig'), '') = '' then
    raise sqlstate 'PT400' using message = 'signed motd payload with ed25519_sig required';
  end if;

  insert into ops.motd (id, payload_json, active, starts_at, ends_at, updated_at)
  values (id, signed_payload_json, coalesce(active, true), starts_at, ends_at, now())
  on conflict on constraint motd_pkey do update
  set payload_json = excluded.payload_json,
      active = excluded.active,
      starts_at = excluded.starts_at,
      ends_at = excluded.ends_at,
      updated_at = now()
  returning * into cur;

  return jsonb_build_object(
    'id', cur.id, 'active', cur.active, 'starts_at', cur.starts_at,
    'ends_at', cur.ends_at, 'updated_at', cur.updated_at
  );
end $$;

-- Override schema.sql's delete_crashes to require 'owner' role (preventing agent tokens from deleting crash reports)
create or replace function public.delete_crashes(token text, ids text[]) returns int
language plpgsql security definer set search_path = '' as $$
declare n int;
begin
  perform ops.check_role(token, 'owner');
  delete from crash.reports r where r.id = any(ids);
  get diagnostics n = row_count;
  return n;
end $$;

-- Owner-only recovery RPC to clear squatted (campaign_id, player_id) online save rows
create or replace function public.delete_online_save(
  token text,
  campaign_id text,
  player_id text
) returns boolean
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  n int;
begin
  perform ops.check_role(token, 'owner');
  if campaign_id is null or length(campaign_id) > 64 or campaign_id !~ '^[A-Za-z0-9._-]{1,64}$'
     or player_id is null or length(player_id) > 64 or player_id !~ '^[A-Za-z0-9._-]{1,64}$' then
    raise sqlstate 'PT400' using message = 'bad online save key';
  end if;

  delete from ops.online_saves s
  where s.campaign_id = campaign_id and s.player_id = player_id;
  get diagnostics n = row_count;
  return n > 0;
end $$;

-- ---------------------------------------------------------------------------
-- 7. Strict least-privilege grants (anon execute on public RPCs only)
-- ---------------------------------------------------------------------------
revoke all on function
  ops.check_role(text, text),
  ops.semver_parts(text),
  ops.semver_gte(text, text),
  ops.on_crash_report_insert()
from public, anon, authenticated;

revoke all on function
  public.submit_glitch(jsonb, text),
  public.get_active_motd(),
  public.ping_motd_event(text, text),
  public.get_latest_manifest(),
  public.upsert_online_save(text, text, text, int, bigint, text, jsonb),
  public.fetch_online_save(text, text, text),
  public.list_issues(text, jsonb),
  public.update_issue(text, jsonb),
  public.stage_release(text, text, jsonb, int[]),
  public.publish_release(text, text, jsonb),
  public.publish_motd(text, text, jsonb, timestamptz, timestamptz, boolean),
  public.delete_crashes(text, text[]),
  public.delete_online_save(text, text, text)
from public, authenticated;

grant execute on function
  public.submit_glitch(jsonb, text),
  public.get_active_motd(),
  public.ping_motd_event(text, text),
  public.get_latest_manifest(),
  public.upsert_online_save(text, text, text, int, bigint, text, jsonb),
  public.fetch_online_save(text, text, text),
  public.list_issues(text, jsonb),
  public.update_issue(text, jsonb),
  public.stage_release(text, text, jsonb, int[]),
  public.publish_release(text, text, jsonb),
  public.publish_motd(text, text, jsonb, timestamptz, timestamptz, boolean),
  public.delete_crashes(text, text[]),
  public.delete_online_save(text, text, text)
to anon;

notify pgrst, 'reload schema';
