#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
pid=''
cleanup() {
    if [[ -n $pid ]]; then kill "$pid" 2>/dev/null || true; wait "$pid" 2>/dev/null || true; fi
    rm -rf "$tmp"
}
trap cleanup EXIT
bash-task/task1.sh --users --log "$tmp/users"
LC_ALL=C sort -c -k1,1 "$tmp/users"
bash-task/task1.sh -p -l "$tmp/processes"
tail -n +2 "$tmp/processes" | sort -c -n -k1,1
bash-task/task1.sh --help > "$tmp/help"
grep -q -- --users "$tmp/help"
if bash-task/task1.sh -u -e "$tmp/errors" -l "$tmp/missing/file"; then exit 1; fi
grep -q 'Error:' "$tmp/errors"
build/mysyslog-client -m 'hello text' -l ERROR -d text -p "$tmp/text"
grep -q ' ERROR .* hello text' "$tmp/text"
build/mysyslog-client --message 'hello "json"' --level WARN --driver json --format spaced --path "$tmp/json"
python3 - "$tmp/json" <<'PY'
import json, sys
with open(sys.argv[1]) as f:
    record = json.load(f)
assert record['message'] == 'hello "json"' and record['log_level'] == 'WARN'
assert set(record) == {'timestamp', 'log_level', 'process', 'message'}
PY
printf 'path=%s\ndriver=text\nformat=compact\n' "$tmp/daemon" > "$tmp/config"
build/mysyslog-daemon "$tmp/config" &
pid=$!
for i in {1..30}; do [[ -s $tmp/daemon ]] && break; sleep .1; done
grep -q DEBUG "$tmp/daemon"
printf 'path=%s\ndriver=json\nformat=compact\n' "$tmp/reloaded" > "$tmp/config"
kill -HUP "$pid"
for i in {1..30}; do [[ -s $tmp/reloaded ]] && break; sleep .1; done
python3 -c 'import json,sys; assert json.loads(open(sys.argv[1]).readline())["log_level"]' "$tmp/reloaded"
kill -TERM "$pid"
wait "$pid"
pid=''
echo 'PASS: Bash, text, JSON, daemon reload and stop'
