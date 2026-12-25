-- Play statistics (Supabase, free plan), beside the crash reports. Run schema.sql first, then this whole file; it can be
-- run again. The public key reaches submit_play, which only adds to the row of the random id it is given, and read_play,
-- which needs the reader token of schema.sql. One row per player and day, about 0.5 to 1 KB. After 90 days rows are
-- summed into stats.months and removed. src/play_stats.h says what the keys mean.
create schema if not exists stats;
revoke all on schema stats from public, anon, authenticated;

create table if not exists stats.days (
  day date not null, id text not null, part int not null, version text not null, os text not null, gpu text not null,
  screen text not null, lang text not null, pad text not null, n jsonb not null, state jsonb not null, primary key (day, id)
);
create index if not exists days_player on stats.days (id, day desc);
create table if not exists stats.months (month date not null, version text not null, key text not null, player_days int not null, n bigint not null, primary key (month, version, key));
alter table stats.days enable row level security;
alter table stats.months enable row level security;
revoke all on all tables in schema stats from public, anon, authenticated;

-- A flat object of whole numbers under plain short keys, nothing else.
create or replace function stats.good(o jsonb, most int) returns boolean
language plpgsql immutable set search_path = '' as $$
begin
  if o is null or jsonb_typeof(o) <> 'object' or length(o::text) > 6000 or (select count(*) from jsonb_object_keys(o)) > 140 then return false; end if;
  return not exists (select 1 from jsonb_each(o) e where e.key !~ '^[a-z]{1,8}(:[A-Za-z0-9 .,''&+/()#!-]{1,32})?$' or e.value::text !~ '^[0-9]{1,6}$' or e.value::text::int > most);
end $$;

create or replace function stats.roll(before date) returns void
language plpgsql security definer set search_path = '' as $$
begin
  if not exists (select 1 from stats.days d where d.day < before) then return; end if;
  insert into stats.months as m select date_trunc('month', x.day)::date, x.version, x.key, count(*), sum(x.v)
    from (select d.day, d.version, e.key, e.value::text::bigint as v from stats.days d, jsonb_each(d.n) e where d.day < before
          union all select d.day, d.version, 'players', 1 from stats.days d where d.day < before) x
    where (select count(*) from stats.months) < 50000 group by 1, 2, 3
    on conflict on constraint months_pkey do update set player_days = m.player_days + excluded.player_days, n = m.n + excluded.n;
  delete from stats.days d where d.day < before;
end $$;

create or replace function public.submit_play(play jsonb) returns text
language plpgsql security definer set search_path = '' as $$
declare
  today date := (now() at time zone 'utc')::date;
  on_day date; which int; who text; size bigint;
begin
  if play is null or jsonb_typeof(play) <> 'object' or length(play::text) > 9000
     or exists (select 1 from jsonb_object_keys(play) k where k not in ('v','id','day','part','version','os','gpu','screen','lang','pad','n','state'))
     or coalesce(play->>'v','') <> '1' or coalesce(play->>'id','') !~ '^[0-9a-f]{32}$'
     or coalesce(play->>'day','') !~ '^20[0-9]{2}-[01][0-9]-[0-3][0-9]$' or coalesce(play->>'part','') !~ '^[1-7]$'
     or coalesce(play->>'version','') !~ '^[0-9A-Za-z.+-]{1,32}$' or coalesce(play->>'os','') !~ '^(windows|macos|linux)$'
     or coalesce(play->>'gpu','?') !~ '^[A-Za-z0-9 .,''&+/()#!-]{0,48}$' or coalesce(play->>'screen','') !~ '^(unknown|(720p|900p|1080p|1440p|4K|5K)( wide)?)$'
     or coalesce(play->>'lang','?') !~ '^[a-z]{0,3}$' or coalesce(play->>'pad','') !~ '^(keyboard|xbox|playstation|nintendo|other)$'
     or not stats.good(play->'n', 90000) or not stats.good(play->'state', 1000) then
    raise sqlstate 'PT400' using message = 'bad row';
  end if;
  begin on_day := (play->>'day')::date; exception when others then raise sqlstate 'PT400' using message = 'bad day'; end;
  if on_day > today + 1 or on_day < today - 15 then raise sqlstate 'PT400' using message = 'bad day'; end if;
  which := (play->>'part')::int;
  who := play->>'id';

  perform crash.admit('play', 60, 6000);  -- its own numbers: crash reports are counted under another word
  perform stats.roll(today - 90);
  -- The database is shared with the crash reports (500 MB): this table gives way first.
  size := pg_total_relation_size('stats.days');
  if size > 60000000 then perform stats.roll(today - 30); end if;
  if size > 90000000 then raise sqlstate 'PT429' using message = 'full'; end if;
  insert into stats.days as d values (on_day, who, which, play->>'version', play->>'os', play->>'gpu', play->>'screen', play->>'lang', play->>'pad', play->'n', play->'state')
  on conflict on constraint days_pkey do update set part = excluded.part, version = excluded.version, os = excluded.os, gpu = excluded.gpu, screen = excluded.screen,
    lang = excluded.lang, pad = excluded.pad, state = case when excluded.state = '{}'::jsonb then d.state else excluded.state end,
    n = (select jsonb_object_agg(x.key, x.v) from (select e.key, least(sum(e.value::text::bigint), 90000) as v
         from (select * from jsonb_each(d.n) union all select * from jsonb_each(excluded.n)) e group by e.key order by 1 limit 200) x)
    where d.part < excluded.part;  -- the same part twice counts once
  return 'ok';
end $$;

-- want: what = counts | state | players | months, days, version, by = version|os|gpu|screen|lang|pad, keys = the words before ':'.
-- A line about fewer than 3 players is never given, only how many such lines there were.
create or replace function public.read_play(token text, want jsonb) returns jsonb
language plpgsql security definer set search_path = '' as $$
#variable_conflict use_column
declare
  today date := (now() at time zone 'utc')::date;
  since date := (now() at time zone 'utc')::date - least(greatest(coalesce((want->>'days')::int, 30), 1), 90);
  ver text := want->>'version'; by_what text := coalesce(want->>'by', ''); words text[]; most int := least(greatest(coalesce((want->>'limit')::int, 200), 1), 500);
begin
  perform crash.check_reader(token);
  select array_agg(x) into words from jsonb_array_elements_text(coalesce(want->'keys', '[]')) x;
  if want->>'what' = 'players' then
    return jsonb_build_object(
      'days', (select coalesce(jsonb_agg(x order by x.day), '[]') from (
        select d.day, case when count(*) >= 3 then count(*)::text else 'under 3' end as players,
          case when count(*) >= 3 and count(*) filter (where d.day = f.first) >= 3 then count(*) filter (where d.day = f.first) end as new,
          case when count(*) >= 3 then round(sum((select sum(e.value::text::bigint) from jsonb_each(d.n) e where e.key like 's:%' and e.key <> 's:online')) / 60.0 / count(*)) end as minutes_each
        from stats.days d join (select id, min(day) as first from stats.days group by id) f on f.id = d.id where d.day > since and (ver is null or d.version = ver) group by d.day) x),
      'back', (select coalesce(jsonb_agg(x order by x.within_days), '[]') from (
        select w as within_days, count(*) as new_players, count(*) filter (where exists (select 1 from stats.days d where d.id = f.id and d.day > f.first and d.day <= f.first + w)) as came_back
        from (select id, min(day) as first from stats.days group by id) f, unnest(array[1, 7, 30]) w where f.first > since - 30 and f.first + w < today group by w having count(*) >= 3) x));
  elsif want->>'what' = 'months' then
    return (select coalesce(jsonb_agg(x), '[]') from (select m.month, m.version, m.key, m.player_days, m.n from stats.months m
      where m.player_days >= 3 and (words is null or split_part(m.key, ':', 1) = any(words)) and (ver is null or m.version = ver) order by m.month desc, m.n desc limit most) x);
  end if;
  return (with rows as (
      select case by_what when 'version' then d.version when 'os' then d.os when 'gpu' then d.gpu when 'screen' then d.screen when 'lang' then d.lang when 'pad' then d.pad else '' end as grp,
        d.id, case when want->>'what' = 'state' then d.state else d.n end as o
      from stats.days d where d.day > since and (ver is null or d.version = ver)
        and (want->>'what' is distinct from 'state' or d.day = (select max(l.day) from stats.days l where l.id = d.id and l.state <> '{}'::jsonb))),
    lines as (
      select r.grp, e.key, count(distinct r.id) as players, sum(e.value::text::bigint) as n, percentile_cont(0.5) within group (order by e.value::text::bigint) as middle
      from rows r, lateral (select * from jsonb_each(r.o) union all select 'players', '1'::jsonb) e
      where words is null or split_part(e.key, ':', 1) = any(words) group by 1, 2)
    select jsonb_build_object('hidden_under_3_players', (select count(*) from lines where players < 3),
      'lines', (select coalesce(jsonb_agg(jsonb_build_array(l.grp, l.key, l.players, l.n, l.middle)), '[]') from (select * from lines where players >= 3 order by players desc, n desc limit most) l)));
end $$;

revoke all on function stats.good(jsonb, int), stats.roll(date) from public, anon, authenticated;
revoke all on function public.submit_play(jsonb), public.read_play(text, jsonb) from public, authenticated;
grant execute on function public.submit_play(jsonb), public.read_play(text, jsonb) to anon;
notify pgrst, 'reload schema';
