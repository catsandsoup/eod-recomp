-- Crash report server (Supabase, free plan). Run the whole file in the project's SQL editor; it can be run again.
-- Then add the reader: the crash_reports tool of the game's MCP server, action "setup", prints that one line.
-- The public key reaches four functions. submit_crash adds; the other three need the reader token, of which only
-- the SHA-256 is stored here. Also switch off in the dashboard: new user sign-up and the realtime service.
-- The tables sit in a schema the web API does not expose, with row security and no policy.
create schema if not exists crash;
revoke all on schema crash from public, anon, authenticated;

create table if not exists crash.reports (
  id text primary key check (id ~ '^[0-9a-f]{32}$'),
  received timestamptz not null default now(),
  install text not null, fingerprint text not null, kind text not null, version text not null, build_id text not null,
  info jsonb not null, files jsonb, dump bytea, picture bytea, bytes int not null
);
create index if not exists reports_group on crash.reports (fingerprint, received desc);
create index if not exists reports_received on crash.reports (received);
create table if not exists crash.rate (day date not null, what text not null, sender text not null, n int not null, primary key (day, what, sender));
create table if not exists crash.readers (token_sha256 text primary key check (token_sha256 ~ '^[0-9a-f]{64}$'));
create table if not exists crash.salt (day date primary key, value text not null);
alter table crash.reports enable row level security;
alter table crash.rate enable row level security;
alter table crash.readers enable row level security;
alter table crash.salt enable row level security;
revoke all on all tables in schema crash from public, anon, authenticated;

-- Lets a sender add one more of something today, or raises. Every function the public key reaches starts with this and
-- its own two numbers. No address is kept: only a hash with a random salt that is deleted the next day.
create or replace function crash.admit(what text, each_sender int, all_senders int) returns void
language plpgsql security definer set search_path = '' as $$
declare
  today date := (now() at time zone 'utc')::date;
  head json := nullif(current_setting('request.headers', true), '')::json;
  day_salt text; who text; used int;
begin
  perform pg_advisory_xact_lock(7243391);
  delete from crash.salt where day < today;
  delete from crash.rate where day < today;
  insert into crash.salt values (today, replace(gen_random_uuid()::text, '-', '') || gen_random_uuid()::text) on conflict do nothing;
  select s.value into day_salt from crash.salt s where s.day = today;
  who := encode(sha256(convert_to(day_salt || coalesce(head->>'cf-connecting-ip', split_part(head->>'x-forwarded-for', ',', 1), ''), 'utf8')), 'hex');
  if (select coalesce(sum(r.n), 0) from crash.rate r where r.day = today and r.what = admit.what) >= all_senders then raise sqlstate 'PT429' using message = 'full for today'; end if;
  insert into crash.rate as r values (today, admit.what, who, 1) on conflict on constraint rate_pkey do update set n = r.n + 1 returning n into used;
  if used > each_sender then raise sqlstate 'PT429' using message = 'too many today'; end if;
end $$;

create or replace function public.submit_crash(info jsonb, files jsonb, dump text, picture text) returns text
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_variable
declare
  raw bytea; pic bytea; total bigint; same int; keep boolean;
begin
  if info is null or jsonb_typeof(info) <> 'object' or length(info::text) > 32000
     or coalesce(info->>'id','') !~ '^[0-9a-f]{32}$' or coalesce(info->>'install','') !~ '^[0-9a-f]{32}$'
     or coalesce(info->>'fingerprint','') !~ '^[0-9a-f]{16}$' or coalesce(info->>'build_id','') !~ '^[0-9a-f]{0,64}$'
     or coalesce(info->>'kind','') !~ '^[a-z_]{3,24}$'
     or coalesce(info->>'version','') !~ '^[0-9A-Za-z.+-]{1,32}$' then
    raise sqlstate 'PT400' using message = 'bad report';
  end if;
  files := coalesce(files, '{}'::jsonb);
  dump := coalesce(dump, '');
  picture := coalesce(picture, '');
  if jsonb_typeof(files) <> 'object' or length(files::text) > 1200000 or length(dump) > 2800000 or length(picture) > 400000
     or exists (select 1 from jsonb_each(files) f where f.key not in ('crash.txt','log.txt','system.txt','settings.txt') or jsonb_typeof(f.value) <> 'string') then
    raise sqlstate 'PT413' using message = 'bad files';
  end if;
  if dump <> '' then
    begin raw := decode(dump, 'base64'); exception when others then raise sqlstate 'PT400' using message = 'bad dump'; end;
    if substring(raw from 1 for 4) <> '\x4d444d50'::bytea then raise sqlstate 'PT400' using message = 'bad dump'; end if;  -- MDMP
  end if;

  if picture <> '' then
    begin pic := decode(picture, 'base64'); exception when others then raise sqlstate 'PT400' using message = 'bad picture'; end;
    if substring(pic from 1 for 3) <> '\xffd8ff'::bytea then raise sqlstate 'PT400' using message = 'bad picture'; end if;
  end if;

  perform crash.admit('report', 20, 600);
  if exists (select 1 from crash.reports r where r.id = info->>'id') then return 'ok'; end if;  -- never overwritten
  delete from crash.reports where received < now() - interval '180 days';
  -- The free database is 500 MB. Files are kept for the first 25 of a group and while there is room; the count goes on.
  select coalesce(sum(bytes), 0) into total from crash.reports;
  select count(*) into same from crash.reports r where r.fingerprint = info->>'fingerprint' and r.files is not null;
  keep := same < 25 and total < 330000000
          and (select coalesce(sum(bytes), 0) from crash.reports where received > now() - interval '1 day') < 60000000;
  insert into crash.reports (id, install, fingerprint, kind, version, build_id, info, files, dump, picture, bytes)
  values (info->>'id', info->>'install', info->>'fingerprint', info->>'kind', info->>'version', info->>'build_id', info,
          case when keep then files end, case when keep then raw end, case when keep then pic end,
          length(info::text) + case when keep then length(files::text) + coalesce(length(raw), 0) + coalesce(length(pic), 0) else 0 end);
  return 'ok';
end $$;

create or replace function crash.check_reader(token text) returns void
language plpgsql security definer set search_path = '' as $$
begin
  if not exists (select 1 from crash.readers where token_sha256 = encode(sha256(convert_to(coalesce(token, ''), 'utf8')), 'hex')) then
    raise sqlstate 'PT403' using message = 'not a reader';
  end if;
end $$;

create or replace function public.read_crashes(token text, want jsonb) returns jsonb
language plpgsql security definer set search_path = '' as $$
declare n int := least(greatest(coalesce((want->>'limit')::int, 30), 1), 200);
begin
  perform crash.check_reader(token);
  if want ? 'fingerprint' or want ? 'recent' then
    return (select coalesce(jsonb_agg(x), '[]') from (select r.received, r.info, r.files is not null as has_files, coalesce(length(r.dump), 0) as dump_bytes, r.picture is not null as has_picture
      from crash.reports r where not want ? 'fingerprint' or r.fingerprint = want->>'fingerprint' order by r.received desc limit n) x);
  end if;
  return (select coalesce(jsonb_agg(x), '[]') from (select r.fingerprint, count(*) as reports, count(distinct r.install) as players, min(r.received) as first, max(r.received) as last,
    array_agg(distinct r.version) as versions, array_agg(distinct r.info->>'os_family') as systems, min(r.kind) as kind, array_agg(distinct r.info->>'gpu') filter (where r.info->>'gpu' <> '') as graphics,
    (array_agg(r.info->>'title' order by r.received desc))[1] as title, (array_agg(r.id order by (r.files is not null) desc, r.received desc))[1] as newest
    from crash.reports r where (not want ? 'version' or r.version = want->>'version') and (not want ? 'kind' or r.kind = want->>'kind')
    group by r.fingerprint order by count(distinct r.install) desc, max(r.received) desc limit n) x);
end $$;

create or replace function public.fetch_crash(token text, id text) returns jsonb
language plpgsql security definer set search_path = '' as $$
begin
  perform crash.check_reader(token);
  return (select jsonb_build_object('received', r.received, 'info', r.info, 'files', r.files, 'dump', encode(r.dump, 'base64'), 'picture', encode(r.picture, 'base64')) from crash.reports r where r.id = fetch_crash.id);
end $$;

create or replace function public.delete_crashes(token text, ids text[]) returns int
language plpgsql security definer set search_path = '' as $$
declare n int;
begin
  perform crash.check_reader(token);
  delete from crash.reports r where r.id = any(ids);
  get diagnostics n = row_count;
  return n;
end $$;

revoke all on function crash.check_reader(text), crash.admit(text, int, int) from public, anon, authenticated;
revoke all on function public.submit_crash(jsonb, jsonb, text, text), public.read_crashes(text, jsonb), public.fetch_crash(text, text), public.delete_crashes(text, text[]) from public, authenticated;
grant execute on function public.submit_crash(jsonb, jsonb, text, text), public.read_crashes(text, jsonb), public.fetch_crash(text, text), public.delete_crashes(text, text[]) to anon;
notify pgrst, 'reload schema';
