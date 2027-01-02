#!/usr/bin/env bash
# Automated AC-71 & Online Save Auth verification against a local throwaway Postgres instance.
# Applies tools/crash_server/schema.sql -> play_stats.sql -> ops.sql twice (idempotency)
# and verifies all positive and negative security, lifecycle, semver, and RLS gates.
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PG_BIN="$(dirname "$(ls /usr/lib/postgresql/*/bin/initdb 2>/dev/null | sort -V | tail -n 1)")"
if [[ -z "${PG_BIN}" || ! -x "${PG_BIN}/initdb" ]]; then
  echo "ERROR: PostgreSQL initdb not found under /usr/lib/postgresql/*/bin" >&2
  exit 1
fi

TMP_DIR="$(mktemp -d /tmp/eod_ops_pg.XXXXXX)"
PGDATA="${TMP_DIR}/data"
PGSOCK="${TMP_DIR}/sock"
mkdir -p "${PGSOCK}"

cleanup() {
  if [[ -d "${PGDATA}" ]]; then
    "${PG_BIN}/pg_ctl" -D "${PGDATA}" -m immediate stop >/dev/null 2>&1 || true
  fi
  rm -rf "${TMP_DIR}"
}
trap cleanup EXIT

echo "=== [1/4] Starting throwaway local Postgres cluster ==="
"${PG_BIN}/initdb" -D "${PGDATA}" -A trust --no-locale --encoding=UTF8 >/dev/null
"${PG_BIN}/pg_ctl" -D "${PGDATA}" -l "${TMP_DIR}/pg.log" \
  -o "-k ${PGSOCK} -h '' -c listen_addresses='' -c log_min_messages=warning" start >/dev/null

PSQL=("${PG_BIN}/psql" -h "${PGSOCK}" -d postgres -v ON_ERROR_STOP=1 -X -q)

"${PSQL[@]}" -c "CREATE ROLE anon NOLOGIN; CREATE ROLE authenticated NOLOGIN;"

echo "=== [2/4] Applying schema.sql -> play_stats.sql -> ops.sql (Pass 1) ==="
"${PSQL[@]}" -f "${REPO_ROOT}/tools/crash_server/schema.sql"
"${PSQL[@]}" -f "${REPO_ROOT}/tools/crash_server/play_stats.sql"
"${PSQL[@]}" -f "${REPO_ROOT}/tools/crash_server/ops.sql"

echo "=== [3/4] Re-applying schema.sql -> play_stats.sql -> ops.sql (Pass 2: idempotency) ==="
"${PSQL[@]}" -f "${REPO_ROOT}/tools/crash_server/schema.sql"
"${PSQL[@]}" -f "${REPO_ROOT}/tools/crash_server/play_stats.sql"
"${PSQL[@]}" -f "${REPO_ROOT}/tools/crash_server/ops.sql"
echo "PASS: Idempotent schema application (2 passes, 0 errors)"

echo "=== [4/4] Running AC-71 + Online Save Auth verification suite ==="
"${PG_BIN}/psql" -h "${PGSOCK}" -d postgres -v ON_ERROR_STOP=1 -X <<'SQL'
DO $$
DECLARE
  agent_tok   constant text := 'agent-secret-token-for-ac71-testing-0001';
  owner_tok   constant text := 'owner-secret-token-for-ac71-testing-0002';
  save_secret constant text := 'player-device-secret-token-ac71-9999';
  wrong_sec   constant text := 'wrong-device-secret-token-ac71-0000';
  good_sha    constant text := repeat('a', 64);
  bad_sha     constant text := 'not-a-valid-sha256';
  fp          constant text := '1122334455667788';
  fp2         constant text := 'aabbccddeeff0011';
  small_jpg   text;
  huge_jpg    text;
  issue_id    int;
  issue_id2   int;
  glitch_id   int;
  cnt         int;
  res         jsonb;
  row_status  text;
  row_reopen  int;
  row_lastv   text;
  row_secret  text;
  got_code    text;
  got_msg     text;
  got_msg2    text;
  del_ok      boolean;
  fn_def      text;
  i           int;
BEGIN
  -- Seed hashed agent & owner tokens into crash.readers (superuser setup)
  INSERT INTO crash.readers (token_sha256, role)
  VALUES
    (encode(sha256(convert_to(agent_tok, 'utf8')), 'hex'), 'agent'),
    (encode(sha256(convert_to(owner_tok, 'utf8')), 'hex'), 'owner');

  small_jpg := encode('\xffd8ffe000104a464946'::bytea, 'base64');
  huge_jpg  := encode('\xffd8ffe0'::bytea || decode(repeat('00', 210000), 'hex'), 'base64');

  -- Simulate PostgREST request headers for crash.admit
  PERFORM set_config('request.headers', '{"x-forwarded-for":"203.0.113.10"}', true);

  -- -------------------------------------------------------------------------
  -- CHECK 1: >= 2 distinct installs auto-creates unresolved ops.issues row
  --          (1 install alone must NOT create an issue)
  -- -------------------------------------------------------------------------
  PERFORM set_config('role', 'anon', true);

  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('1', 32), 'install', repeat('a', 32), 'fingerprint', fp,
      'kind', 'crash', 'version', '1.4.0', 'build_id', 'deadbeef',
      'title', 'Menu strlen AV in home_hub'
    ), '{}'::jsonb, '', ''
  );

  RESET ROLE;
  SELECT count(*) INTO cnt FROM ops.issues WHERE fingerprint = fp;
  IF cnt <> 0 THEN
    RAISE EXCEPTION 'CHECK 1 FAILED: expected 0 issues after 1 install, got %', cnt;
  END IF;

  PERFORM set_config('role', 'anon', true);
  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('2', 32), 'install', repeat('b', 32), 'fingerprint', fp,
      'kind', 'crash', 'version', '1.4.0', 'build_id', 'deadbeef',
      'title', 'Menu strlen AV in home_hub'
    ), '{}'::jsonb, '', ''
  );

  RESET ROLE;
  SELECT id, status INTO issue_id, row_status FROM ops.issues WHERE fingerprint = fp;
  IF issue_id IS NULL OR row_status <> 'unresolved' THEN
    RAISE EXCEPTION 'CHECK 1 FAILED: expected unresolved issue after 2 installs, got id=% status=%', issue_id, row_status;
  END IF;
  RAISE NOTICE 'PASS [Check 1]: Auto-created unresolved ops.issues #% at 2 distinct installs (0 at 1 install)', issue_id;

  -- -------------------------------------------------------------------------
  -- CHECK 2: submit_glitch (<200KB JPEG ok, >200KB -> PT413, 6th -> PT429)
  -- -------------------------------------------------------------------------
  PERFORM set_config('role', 'anon', true);

  -- > 200 KB JPEG must fail with PT413 (before rate-limit debit)
  got_code := '';
  BEGIN
    PERFORM public.submit_glitch(jsonb_build_object('title', 'Oversized pic', 'version', '1.4.0'), huge_jpg);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT413' THEN
    RAISE EXCEPTION 'CHECK 2 FAILED: >200KB JPEG expected PT413, got %', got_code;
  END IF;

  -- Non-JPEG image must fail with PT400 (before rate-limit debit)
  got_code := '';
  BEGIN
    PERFORM public.submit_glitch(
      jsonb_build_object('title', 'PNG pic rejected', 'version', '1.4.0'),
      encode('\x89504e470d0a1a0a'::bytea, 'base64')
    );
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT400' THEN
    RAISE EXCEPTION 'CHECK 2 FAILED: non-JPEG expected PT400, got %', got_code;
  END IF;

  -- 5 valid glitches succeed
  FOR i IN 1..5 LOOP
    glitch_id := public.submit_glitch(
      jsonb_build_object('title', 'Glitch #' || i, 'version', '1.4.0', 'flight_recorder', 'evt1;evt2'),
      CASE WHEN i = 1 THEN small_jpg ELSE '' END
    );
    IF glitch_id IS NULL OR glitch_id <= 0 THEN
      RAISE EXCEPTION 'CHECK 2 FAILED: glitch % did not return valid id', i;
    END IF;
  END LOOP;

  -- 6th call from same sender must fail with PT429
  got_code := '';
  BEGIN
    PERFORM public.submit_glitch(jsonb_build_object('title', 'Glitch #6 rate-limited', 'version', '1.4.0'), '');
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT429' THEN
    RAISE EXCEPTION 'CHECK 2 FAILED: 6th submit_glitch expected PT429, got %', got_code;
  END IF;
  RAISE NOTICE 'PASS [Check 2]: submit_glitch accepted 5/5 valid (<200KB JPEG), rejected >200KB (PT413), non-JPEG (PT400), and 6th call (PT429)';

  -- -------------------------------------------------------------------------
  -- CHECK 3: agent role (claim/pending/stage ok; completed/publish_release/publish_motd -> PT403)
  -- -------------------------------------------------------------------------
  res := public.list_issues(agent_tok, jsonb_build_object('status', 'unresolved'));
  IF jsonb_array_length(res) < 2 THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: list_issues returned fewer than 2 unresolved issues';
  END IF;

  res := public.update_issue(agent_tok, jsonb_build_object('id', issue_id, 'status', 'in_progress', 'claimed_by', 'worker-1'));
  IF res->>'status' <> 'in_progress' OR res->>'claimed_by' <> 'worker-1' THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: agent claim failed: %', res;
  END IF;

  res := public.update_issue(agent_tok, jsonb_build_object(
    'id', issue_id, 'status', 'pending', 'fix_commit', 'abc12345deadbeef', 'fixed_in_version', '1.9'
  ));
  IF res->>'status' <> 'pending' THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: agent move to pending failed: %', res;
  END IF;

  res := public.stage_release(
    agent_tok, '1.9',
    jsonb_build_object('schema_version', 1, 'version', '1.9'),
    ARRAY[issue_id]
  );
  IF res->>'status' <> 'staged' THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: agent stage_release failed: %', res;
  END IF;

  -- agent MUST get PT403 on completed status
  got_code := '';
  BEGIN
    PERFORM public.update_issue(agent_tok, jsonb_build_object('id', issue_id, 'status', 'completed'));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: agent setting completed expected PT403, got %', got_code;
  END IF;

  -- agent MUST get PT403 on publish_release
  got_code := '';
  BEGIN
    PERFORM public.publish_release(agent_tok, '1.9', jsonb_build_object('version', '1.9', 'ed25519_sig', 'sig123'));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: agent publish_release expected PT403, got %', got_code;
  END IF;

  -- agent MUST get PT403 on publish_motd
  got_code := '';
  BEGIN
    PERFORM public.publish_motd(agent_tok, 'motd-1', jsonb_build_object('title', 'Hi', 'ed25519_sig', 'sig123'), now() - interval '1 hour', now() + interval '1 day', true);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 3 FAILED: agent publish_motd expected PT403, got %', got_code;
  END IF;
  RAISE NOTICE 'PASS [Check 3]: agent token allowed triage/pending/stage_release; denied completed/publish_release/publish_motd (PT403)';

  -- -------------------------------------------------------------------------
  -- CHECK 4: owner publish_release & publish_motd + public read/ping RPCs
  -- -------------------------------------------------------------------------
  res := public.publish_release(
    owner_tok, '1.9',
    jsonb_build_object('schema_version', 1, 'version', '1.9', 'ed25519_sig', 'valid-ed25519-sig-base64')
  );
  IF res->>'status' <> 'published' OR position('Menu strlen AV in home_hub' in res->>'changelog_md') = 0 THEN
    RAISE EXCEPTION 'CHECK 4 FAILED: publish_release output invalid: %', res;
  END IF;

  IF (public.get_latest_manifest()->>'version') <> '1.9' THEN
    RAISE EXCEPTION 'CHECK 4 FAILED: get_latest_manifest did not return 1.9';
  END IF;

  PERFORM public.publish_motd(
    owner_tok, 'motd-launch',
    jsonb_build_object('title', 'Welcome to 1.9', 'ed25519_sig', 'valid-motd-sig'),
    now() - interval '1 hour', now() + interval '1 day', true
  );
  IF jsonb_array_length(public.get_active_motd()) <> 1 THEN
    RAISE EXCEPTION 'CHECK 4 FAILED: get_active_motd expected 1 active notice';
  END IF;
  PERFORM public.ping_motd_event('motd-launch', 'impressions');
  PERFORM public.ping_motd_event('motd-launch', 'clicks');
  PERFORM public.ping_motd_event('motd-launch', 'dismissals');

  RESET ROLE;
  SELECT status INTO row_status FROM ops.issues WHERE id = issue_id;
  IF row_status <> 'completed' THEN
    RAISE EXCEPTION 'CHECK 4 FAILED: linked issue #% expected completed, got %', issue_id, row_status;
  END IF;

  -- agent MUST get PT403 trying to transition a completed issue back to pending
  PERFORM set_config('role', 'anon', true);
  got_code := '';
  BEGIN
    PERFORM public.update_issue(agent_tok, jsonb_build_object(
      'id', issue_id, 'status', 'pending', 'fix_commit', 'deadbeef1234', 'fixed_in_version', '1.9.1'
    ));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 4 FAILED: agent completed->pending expected PT403, got %', got_code;
  END IF;
  RESET ROLE;
  RAISE NOTICE 'PASS [Check 4]: owner publish_release flipped issue #% -> completed + generated changelog_md; MOTD active & pinged; agent blocked from completed->pending (PT403)', issue_id;

  -- -------------------------------------------------------------------------
  -- CHECK 5: Semver regression reopen (1.8 ignored; 1 report at 1.10 ignored; 2 distinct installs at 1.10 reopen)
  -- -------------------------------------------------------------------------
  PERFORM set_config('role', 'anon', true);

  -- Older version 1.8 (< 1.9) must NOT reopen
  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('3', 32), 'install', repeat('c', 32), 'fingerprint', fp,
      'kind', 'crash', 'version', '1.8', 'build_id', '00001800',
      'title', 'Menu strlen AV in home_hub'
    ), '{}'::jsonb, '', ''
  );

  RESET ROLE;
  SELECT status, reopened_count INTO row_status, row_reopen FROM ops.issues WHERE id = issue_id;
  IF row_status <> 'completed' OR row_reopen <> 0 THEN
    RAISE EXCEPTION 'CHECK 5 FAILED: older version 1.8 reopened issue! status=% reopened=%', row_status, row_reopen;
  END IF;

  -- Single crash report at newer semver 1.10 (> 1.9) must NOT reopen completed issue
  PERFORM set_config('role', 'anon', true);
  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('4', 32), 'install', repeat('d', 32), 'fingerprint', fp,
      'kind', 'crash', 'version', '1.10', 'build_id', '00001100',
      'title', 'Menu strlen AV in home_hub'
    ), '{}'::jsonb, '', ''
  );

  RESET ROLE;
  SELECT status, reopened_count INTO row_status, row_reopen FROM ops.issues WHERE id = issue_id;
  IF row_status <> 'completed' OR row_reopen <> 0 THEN
    RAISE EXCEPTION 'CHECK 5 FAILED: single crash report at 1.10 should NOT reopen! status=% reopened=%', row_status, row_reopen;
  END IF;

  -- 2nd distinct install at 1.10 (> 1.9) MUST reopen completed -> unresolved and increment reopened_count
  PERFORM set_config('role', 'anon', true);
  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('5', 32), 'install', repeat('e', 32), 'fingerprint', fp,
      'kind', 'crash', 'version', '1.10', 'build_id', '00001100',
      'title', 'Menu strlen AV in home_hub'
    ), '{}'::jsonb, '', ''
  );

  RESET ROLE;
  SELECT status, reopened_count, last_version INTO row_status, row_reopen, row_lastv FROM ops.issues WHERE id = issue_id;
  IF row_status <> 'unresolved' OR row_reopen <> 1 OR row_lastv <> '1.10' THEN
    RAISE EXCEPTION 'CHECK 5 FAILED: 2 distinct installs at 1.10 did not reopen! status=% reopened=% last_version=%', row_status, row_reopen, row_lastv;
  END IF;
  RAISE NOTICE 'PASS [Check 5]: semver regression verified (1.8 ignored; single 1.10 report ignored; 2 distinct installs at 1.10 > 1.9 reopened completed -> unresolved, reopened_count=1)';

  -- -------------------------------------------------------------------------
  -- CHECK 6: upsert_online_save & fetch_online_save (SHA-256 secret, monotonic seq)
  -- -------------------------------------------------------------------------
  PERFORM set_config('role', 'anon', true);

  -- First write binds SHA-256(save_secret)
  res := public.upsert_online_save('camp-01', 'player-01', save_secret, 1, 1, good_sha, '{"cash":5000,"rank":12}'::jsonb);
  IF (res->>'save_seq')::bigint <> 1 THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: initial upsert failed: %', res;
  END IF;

  -- Verify no plaintext secret stored in DB
  RESET ROLE;
  SELECT secret_sha256 INTO row_secret FROM ops.online_saves WHERE campaign_id = 'camp-01' AND player_id = 'player-01';
  IF row_secret <> encode(sha256(convert_to(save_secret, 'utf8')), 'hex') OR row_secret = save_secret THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: secret_sha256 mismatch or plaintext stored';
  END IF;

  PERFORM set_config('role', 'anon', true);

  -- Wrong secret on upsert -> PT403
  got_code := '';
  BEGIN
    PERFORM public.upsert_online_save('camp-01', 'player-01', wrong_sec, 1, 2, good_sha, '{"cash":9999}'::jsonb);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: wrong secret on upsert expected PT403, got %', got_code;
  END IF;

  -- Wrong secret on fetch -> PT403
  got_code := '';
  BEGIN
    PERFORM public.fetch_online_save('camp-01', 'player-01', wrong_sec);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: wrong secret on fetch expected PT403, got %', got_code;
  END IF;

  -- Equal or lower save_seq -> PT409
  got_code := '';
  BEGIN
    PERFORM public.upsert_online_save('camp-01', 'player-01', save_secret, 1, 1, good_sha, '{"cash":5001}'::jsonb);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT409' THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: equal save_seq expected PT409, got %', got_code;
  END IF;

  got_code := '';
  BEGIN
    PERFORM public.upsert_online_save('camp-01', 'player-01', save_secret, 1, 0, good_sha, '{"cash":5001}'::jsonb);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT409' THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: lower save_seq expected PT409, got %', got_code;
  END IF;

  -- Bad payload_sha256 -> PT400
  got_code := '';
  BEGIN
    PERFORM public.upsert_online_save('camp-01', 'player-01', save_secret, 1, 2, bad_sha, '{"cash":6000}'::jsonb);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT400' THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: bad payload_sha256 expected PT400, got %', got_code;
  END IF;

  -- Valid monotonic update (save_seq = 2) + fetch_online_save
  PERFORM public.upsert_online_save('camp-01', 'player-01', save_secret, 1, 2, repeat('b', 64), '{"cash":7500,"rank":10}'::jsonb);
  res := public.fetch_online_save('camp-01', 'player-01', save_secret);
  IF (res->>'save_seq')::bigint <> 2 OR (res->'payload_json'->>'cash')::int <> 7500 OR (res ? 'secret_sha256') THEN
    RAISE EXCEPTION 'CHECK 6 FAILED: fetch_online_save returned unexpected blob: %', res;
  END IF;
  RAISE NOTICE 'PASS [Check 6]: online_saves bound SHA-256 secret (zero plaintext), rejected wrong secret (PT403), stale seq (PT409), bad sha256 (PT400), and fetched seq=2';

  -- -------------------------------------------------------------------------
  -- CHECK 7: Direct anon table access denied by schema/RLS permissions
  -- -------------------------------------------------------------------------
  got_code := '';
  BEGIN
    PERFORM 1 FROM ops.issues LIMIT 1;
  EXCEPTION WHEN insufficient_privilege THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> '42501' THEN
    RAISE EXCEPTION 'CHECK 7 FAILED: anon SELECT ops.issues expected 42501, got %', got_code;
  END IF;

  got_code := '';
  BEGIN
    PERFORM 1 FROM ops.online_saves LIMIT 1;
  EXCEPTION WHEN insufficient_privilege THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> '42501' THEN
    RAISE EXCEPTION 'CHECK 7 FAILED: anon SELECT ops.online_saves expected 42501, got %', got_code;
  END IF;

  got_code := '';
  BEGIN
    INSERT INTO ops.issues (kind, title) VALUES ('ux', 'bypass attempt');
  EXCEPTION WHEN insufficient_privilege THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> '42501' THEN
    RAISE EXCEPTION 'CHECK 7 FAILED: anon INSERT ops.issues expected 42501, got %', got_code;
  END IF;

  got_code := '';
  BEGIN
    PERFORM 1 FROM crash.readers LIMIT 1;
  EXCEPTION WHEN insufficient_privilege THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> '42501' THEN
    RAISE EXCEPTION 'CHECK 7 FAILED: anon SELECT crash.readers expected 42501, got %', got_code;
  END IF;

  RESET ROLE;
  RAISE NOTICE 'PASS [Check 7]: Direct anon SELECT/INSERT on ops.* and crash.readers denied (SQLSTATE 42501)';

  -- -------------------------------------------------------------------------
  -- CHECK 8: delete_crashes requires owner role (agent -> PT403, owner -> ok)
  -- -------------------------------------------------------------------------
  PERFORM set_config('role', 'anon', true);

  got_code := '';
  BEGIN
    PERFORM public.delete_crashes(agent_tok, ARRAY[repeat('3', 32)]);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 8 FAILED: agent delete_crashes expected PT403, got %', got_code;
  END IF;

  cnt := public.delete_crashes(owner_tok, ARRAY[repeat('3', 32)]);
  IF cnt <> 1 THEN
    RAISE EXCEPTION 'CHECK 8 FAILED: owner delete_crashes expected 1 deleted row, got %', cnt;
  END IF;
  RAISE NOTICE 'PASS [Check 8]: delete_crashes denied for agent (PT403) and succeeded for owner (deleted % row)', cnt;

  -- -------------------------------------------------------------------------
  -- CHECK 9: fetch_online_save anti-oracle (PT403) & owner delete_online_save recovery
  -- -------------------------------------------------------------------------
  -- Non-existent row MUST return PT403 with identical message to wrong secret (no oracle)
  got_code := '';
  got_msg := '';
  BEGIN
    PERFORM public.fetch_online_save('camp-does-not-exist', 'player-ghost', save_secret);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
    got_msg := SQLERRM;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 9 FAILED: fetch_online_save on missing row expected PT403, got %', got_code;
  END IF;

  got_code := '';
  got_msg2 := '';
  BEGIN
    PERFORM public.fetch_online_save('camp-01', 'player-01', wrong_sec);
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
    got_msg2 := SQLERRM;
  END;
  IF got_code <> 'PT403' OR got_msg <> got_msg2 THEN
    RAISE EXCEPTION 'CHECK 9 FAILED: fetch_online_save oracle mismatch (missing=% vs wrong_secret=%)', got_msg, got_msg2;
  END IF;

  -- Squatter binds a save; agent cannot delete it (PT403); owner deletes it -> player binds new secret
  PERFORM public.upsert_online_save('camp-squat', 'player-victim', wrong_sec, 1, 1, good_sha, '{"squatted":true}'::jsonb);

  got_code := '';
  BEGIN
    PERFORM public.delete_online_save(agent_tok, 'camp-squat', 'player-victim');
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 9 FAILED: agent delete_online_save expected PT403, got %', got_code;
  END IF;

  del_ok := public.delete_online_save(owner_tok, 'camp-squat', 'player-victim');
  IF NOT del_ok THEN
    RAISE EXCEPTION 'CHECK 9 FAILED: owner delete_online_save expected true, got %', del_ok;
  END IF;

  -- Legitimate player can now bind their own secret
  res := public.upsert_online_save('camp-squat', 'player-victim', save_secret, 1, 1, good_sha, '{"recovered":true}'::jsonb);
  IF (res->>'status') <> 'ok' THEN
    RAISE EXCEPTION 'CHECK 9 FAILED: re-bind after owner delete_online_save failed: %', res;
  END IF;
  res := public.fetch_online_save('camp-squat', 'player-victim', save_secret);
  IF (res->'payload_json'->>'recovered')::boolean IS NOT TRUE THEN
    RAISE EXCEPTION 'CHECK 9 FAILED: fetch after recovery returned unexpected payload: %', res;
  END IF;
  RAISE NOTICE 'PASS [Check 9]: fetch_online_save returns uniform PT403 (anti-oracle); delete_online_save blocks agent (PT403) and lets owner clear squatted saves';

  -- -------------------------------------------------------------------------
  -- CHECK 10: update_issue null guards, stage_release yanked guard, list_issues auth-first & bad limit
  -- -------------------------------------------------------------------------
  -- Move issue_id (currently unresolved after Check 5) to pending with valid commit/version
  res := public.update_issue(agent_tok, jsonb_build_object(
    'id', issue_id, 'status', 'pending', 'fix_commit', 'cafebabe1234', 'fixed_in_version', '1.10.1'
  ));
  IF res->>'status' <> 'pending' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: setup pending failed: %', res;
  END IF;

  -- Passing {"fix_commit": null} on a pending issue MUST raise PT400 and NOT wipe fix_commit
  got_code := '';
  BEGIN
    PERFORM public.update_issue(agent_tok, jsonb_build_object(
      'id', issue_id, 'status', 'pending', 'fix_commit', NULL
    ));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT400' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: pending with fix_commit=null expected PT400, got %', got_code;
  END IF;

  -- Passing {"title": null} or {"notes": null} MUST raise PT400 (not unhandled 23502)
  got_code := '';
  BEGIN
    PERFORM public.update_issue(agent_tok, jsonb_build_object('id', issue_id, 'title', NULL));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT400' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: title=null expected PT400, got %', got_code;
  END IF;

  got_code := '';
  BEGIN
    PERFORM public.update_issue(agent_tok, jsonb_build_object('id', issue_id, 'notes', NULL));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT400' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: notes=null expected PT400, got %', got_code;
  END IF;

  -- stage_release on a yanked release MUST fail with PT409
  RESET ROLE;
  INSERT INTO ops.releases (version, status, manifest_json)
  VALUES ('1.9.9-yanked', 'yanked', '{"version":"1.9.9-yanked"}'::jsonb);
  PERFORM set_config('role', 'anon', true);

  got_code := '';
  BEGIN
    PERFORM public.stage_release(agent_tok, '1.9.9-yanked', '{"version":"1.9.9-yanked","tampered":true}'::jsonb, '{}');
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT409' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: stage_release on yanked release expected PT409, got %', got_code;
  END IF;

  -- list_issues with invalid token + bad limit:"abc" MUST return PT403 (auth checked BEFORE limit parse)
  got_code := '';
  BEGIN
    PERFORM public.list_issues('invalid-token-0000', jsonb_build_object('limit', 'abc'));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT403' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: list_issues invalid token + bad limit expected PT403, got %', got_code;
  END IF;

  -- list_issues with valid agent token + bad limit:"abc" MUST return PT400
  got_code := '';
  BEGIN
    PERFORM public.list_issues(agent_tok, jsonb_build_object('limit', 'abc'));
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT400' THEN
    RAISE EXCEPTION 'CHECK 10 FAILED: list_issues valid token + bad limit expected PT400, got %', got_code;
  END IF;
  RAISE NOTICE 'PASS [Check 10]: update_issue rejects null fix_commit/title/notes (PT400); stage_release blocks yanked overwrite (PT409); list_issues checks auth before limit (PT403 vs PT400)';

  -- -------------------------------------------------------------------------
  -- CHECK 11: Pre-release SemVer 2.0 (1.10.0-alpha < 1.10.0) & storage guards (>128KB PT413 + pg_total_relation_size)
  -- -------------------------------------------------------------------------
  RESET ROLE;
  IF ops.semver_gte('1.10.0-alpha', '1.10.0') THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: ops.semver_gte(1.10.0-alpha, 1.10.0) must be false';
  END IF;
  IF NOT ops.semver_gte('1.10.0', '1.10.0-alpha') THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: ops.semver_gte(1.10.0, 1.10.0-alpha) must be true';
  END IF;
  IF NOT ops.semver_gte('1.10.0-rc.2', '1.10.0-rc.1') OR ops.semver_gte('1.10.0-rc.1', '1.10.0-rc.2') THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: pre-release numeric ordering failed';
  END IF;

  -- Completed issue fixed_in_version = '1.10.0' must NOT be reopened by 2 distinct installs on '1.10.0-alpha'
  INSERT INTO ops.issues (fingerprint, kind, status, severity, title, first_version, last_version, fixed_in_version, fix_commit)
  VALUES (fp2, 'crash', 'completed', 'p1', 'Pre-release test crash', '1.9.0', '1.9.0', '1.10.0', 'feedface1234')
  RETURNING id INTO issue_id2;

  PERFORM set_config('role', 'anon', true);
  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('6', 32), 'install', repeat('f', 32), 'fingerprint', fp2,
      'kind', 'crash', 'version', '1.10.0-alpha', 'build_id', '0001100a',
      'title', 'Pre-release test crash'
    ), '{}'::jsonb, '', ''
  );
  PERFORM public.submit_crash(
    jsonb_build_object(
      'id', repeat('7', 32), 'install', '0123456789abcdef0123456789abcdef', 'fingerprint', fp2,
      'kind', 'crash', 'version', '1.10.0-alpha', 'build_id', '0001100a',
      'title', 'Pre-release test crash'
    ), '{}'::jsonb, '', ''
  );

  RESET ROLE;
  SELECT status, reopened_count INTO row_status, row_reopen FROM ops.issues WHERE id = issue_id2;
  IF row_status <> 'completed' OR row_reopen <> 0 THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: 1.10.0-alpha reopened fixed_in_version=1.10.0! status=% reopened=%', row_status, row_reopen;
  END IF;

  -- upsert_online_save must reject > 128 KB (131072 bytes) payload with PT413
  PERFORM set_config('role', 'anon', true);
  got_code := '';
  BEGIN
    PERFORM public.upsert_online_save(
      'camp-big', 'player-big', save_secret, 1, 1, good_sha,
      jsonb_build_object('pad', repeat('x', 132000))
    );
  EXCEPTION WHEN OTHERS THEN
    got_code := SQLSTATE;
  END;
  IF got_code <> 'PT413' THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: >128KB online save expected PT413, got %', got_code;
  END IF;

  -- Verify pg_total_relation_size storage ceiling guards exist in both upsert_online_save and submit_glitch
  RESET ROLE;
  SELECT pg_get_functiondef('public.upsert_online_save(text,text,text,integer,bigint,text,jsonb)'::regprocedure) INTO fn_def;
  IF position('pg_total_relation_size' in fn_def) = 0 OR position('80000000' in fn_def) = 0 THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: upsert_online_save missing pg_total_relation_size 80MB guard';
  END IF;
  SELECT pg_get_functiondef('public.submit_glitch(jsonb,text)'::regprocedure) INTO fn_def;
  IF position('pg_total_relation_size' in fn_def) = 0 OR position('40000000' in fn_def) = 0 OR position('20000000' in fn_def) = 0 THEN
    RAISE EXCEPTION 'CHECK 11 FAILED: submit_glitch missing pg_total_relation_size 20MB/40MB guards';
  END IF;

  RAISE NOTICE 'PASS [Check 11]: SemVer 2.0 pre-release (1.10.0-alpha < 1.10.0) verified; >128KB online save rejected (PT413); pg_total_relation_size guards verified';
END $$;
SQL

echo "=== ALL 11 AC-71 + ADVERSARIAL HARDENING CHECKS PASSED ==="
