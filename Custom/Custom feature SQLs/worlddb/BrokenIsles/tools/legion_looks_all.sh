#!/bin/bash
# Broken Isles: all looks, sounds and spell visuals of the joint stage anew, in the right order. Nothing is applied, no client is written.
#   bash legion_looks_all.sh [zone ...]      zones whose list of looks is taken anew (default 7558 7503 7541 7637; a released zone stays as it is)
#   FROM=<step>                              starts at this step (names below), with what the steps before it left
# Run it when the zones' SQL or the staged spells changed. Models, skins and sounds that are there already are not fetched again: the first run took
# an hour, a later one about 15 minutes. After it: legion_client_release.py <zone> stage | set | dry. Logs: K:/tmp/legion_step1/looks/logs/*.log
cd "$(dirname "$0")" || exit 1
Z=${*:-7558 7503 7541 7637}; S=K:/tmp/legion_step1; L=$S/looks/logs; LOCK=K:/tmp/pandaria_step2/.bake_lock; ON=${FROM:+no}; BAD=0
export NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"       # no network
PY="$(cd ../../../../.. && pwd)/.venv/Scripts/python.exe -B -X utf8"
mkdir -p "$L"
step() {      # name, + = a fault stops the run, command
  local n=$1 hard=$2 t=$SECONDS; shift 2
  [[ $n == "${FROM:-}" ]] && ON=""; [[ -n $ON ]] && return 0
  nice -n 15 "$@" < /dev/null > "$L/$n.log" 2>&1; local r=$?
  echo "$(date +%H:%M:%S) $n: exit $r, $((SECONDS - t)) s"
  [[ $r != 0 ]] && { BAD=1; [[ $hard == + ]] && { tail -5 "$L/$n.log"; exit 1; }; }; return 0
}
bake() {      # one bake at a time on this PC
  [[ $1 == "${FROM:-}" ]] && ON=""; [[ -n $ON ]] && return 0
  until mkdir "$LOCK" 2>/dev/null; do sleep 20; done; trap 'rmdir "$LOCK"' EXIT
  step "$@"; rmdir "$LOCK"; trap - EXIT
}
step files + $PY legion_hub_looks.py files                  # the client's own list of files, as it is now
for z in $Z; do step "inv_$z" + $PY run_looks.py inv "$z"; done
step assets + $PY run_looks.py assets
bake models + bash bake_looks.sh                            # creatures and objects
step chars + $PY legion_char_models.py make                 # vrykul, nightborne, tauren with antlers (sources: bake_chars.sh, bake_naga.sh, legion_heads.py maps)
step skins + $PY legion_heads.py bakes                      # NPC skins
step custom + $PY legion_npc_custom.py make
step customcheck - $PY legion_npc_custom.py check
step gear + $PY run_looks.py gear
step rows0 - $PY run_looks.py gen --write                   # the sounds need the rows, the rows the sounds
step visuals0 + $PY legion_visuals.py
lack=$(while IFS= read -r p; do [[ -f $S/visuals/bake/baked/$p ]] || echo "$p"; done < $S/visuals/work/want_models.txt | grep -cvxF -f $S/visuals/work/not_local.txt)
if [[ $lack != 0 || ${FROM:-} == spellmodels ]]; then bake spellmodels - bash legion_visuals_bake.sh; fi      # only when one is not there yet
step spellfiles - $PY legion_visuals_models.py
step soundplan + $PY legion_sounds.py plan
step soundfiles + $PY legion_sounds.py files
step sounds - $PY legion_sounds.py rows
step visuals + $PY legion_visuals.py
step rows - $PY run_looks.py gen --write
step layers - $PY legion_particles.py
step visualscheck - $PY legion_visuals_check.py
step client - $PY legion_client_rows.py --compile
step models2 - $PY legion_model_check.py
grep -h "^Problems" "$L/rows.log" "$L/sounds.log"; grep -h "^FAILURES" "$L/visualscheck.log"; grep -h "^Errors" "$L/client.log"; grep -h "own checks" "$L/models2.log"
exit $BAD
