#!/bin/bash
# World bosses of the Broken Isles: data -> SQL, spells, visuals -> all checks. Nothing is applied. About three minutes.
#   bash o_all.sh            everything
#   bash o_all.sh make       without the checks that need the game host (dry run, load check, undo)
# Logs: K:/tmp/legion_step3/worldbosses/stage/sim/*.log
cd "$(dirname "$0")" || exit 1
S=K:/tmp/legion_step3/worldbosses/stage; L=$S/sim; BAD=0
PY="$(cd ../../../../.. && pwd)/.venv/Scripts/python.exe -B -X utf8"
export LEGION_OWN_OUT=1                                                            # our bosses' spells stand in the shared table since 12-24: they count as ours
export NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"      # files only from the local client
mkdir -p "$L"
step() { local n=$1; shift; $PY "$@" < /dev/null > "$L/$n.log" 2>&1; local r=$?; echo "$n: exit $r"; [[ $r == 0 ]] || BAD=1; return $r; }
step sql o_sql.py || { tail -5 "$L/sql.log"; exit 1; }
step spells1 o_run.py legion_spells.py --fresh 122000 || { tail -5 "$L/spells1.log"; exit 1; }
step visuals o_run.py legion_visuals.py || { tail -5 "$L/visuals.log"; exit 1; }
step spells o_run.py legion_spells.py --fresh 122000 || exit 1      # again, now with the numbers of the visuals
step rows o_spells.py
tail -8 "$L/sql.log" | cut -c1-200; grep "^spells written" "$L/spells.log"; grep "^FAULT\|^spells" "$L/rows.log"
if [[ $1 != make ]]; then
  for _ in 1 2 3 4 5; do             # other stages use the same lock
    step dryrun o_run.py sim_stage.py run WorldBosses
    grep -q "lock is held" "$L/dryrun.log" || break
  done
  step load o_run.py load_check.py WorldBosses
  step undo o_run.py sim_stage.py test
  grep "^files \|^second\|^GONE\|^CHANGED\|^RESULT" "$L/dryrun.log"; grep "^FAULT\|^PENDING\|^RESULT\|faults" "$L/load.log"; tail -2 "$L/undo.log"
fi
exit $BAD
