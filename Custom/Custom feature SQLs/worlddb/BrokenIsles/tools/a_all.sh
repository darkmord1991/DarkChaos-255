#!/usr/bin/env bash
# Legion Assaults: build everything again and check it. Stops at the first fault.
#   a_all.sh            snapshot of the zones, build, all checks (about 3 minutes)
#   a_all.sh nodry      the same without the dry run on the game host
# Logs: K:/tmp/legion_step3/assaults/work/log/<step>.txt. Nothing is written to a server, the repository's sources or a client.
cd "$(dirname "$0")" || exit 2
PY=../../../../../.venv/Scripts/python.exe
LOG=/k/tmp/legion_step3/assaults/work/log
mkdir -p "$LOG"

step() {                                    # step <name> <tool> [words]
    local name=$1 from=$SECONDS code
    shift
    nice -n 15 "$PY" -B -X utf8 "$@" </dev/null >"$LOG/$name.txt" 2>&1
    code=$?
    printf '%-9s %s  %3d s  %s\n' "$name" "$([ $code = 0 ] && echo ok || echo FAULT)" $((SECONDS - from)) "$(grep -v '^ *$' "$LOG/$name.txt" | tail -1 | cut -c1-200)"
    if [ $code != 0 ]; then tail -25 "$LOG/$name.txt"; fi
    return $code
}

date '+%F %H:%M:%S'
step snapshot a_common.py snapshot || exit 1
step build a_build.py || exit 1
for c in rules load table free walk lint; do step $c a_check.py $c || exit 1; done
step spells a_spells.py || exit 1
step code a_code.py || exit 1
step unit a_unit.py || exit 1
step window a_window.py || exit 1
if [ "$1" != nodry ]; then step dry a_sim.py || exit 1; fi          # takes and frees the shared lock itself; if somebody else has it: again later
date '+%F %H:%M:%S'
echo "all checks passed"
