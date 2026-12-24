#!/bin/bash
# Broken Isles five-mans: one instance from the converted sources to checked, staged files. Nothing is applied. Three to five minutes.
#   bash d_all.sh 1456                all steps; the map comes from d_map.py + d_map_rows.py, which run by themselves
#   STEPS="zone loot" bash d_all.sh 1456
# Steps: build (sources -> sqlite, 60 s) zone (import, 2 min) loot instance looks check code. A step that breaks ends the run;
# failed checks end it with 1. Logs: <stage>/sim and <stage>/looks/logs.
cd "$(dirname "$0")" || exit 1
M=$1; PY="$(cd ../../../../.. && pwd)/.venv/Scripts/python.exe"; BAD=0
[[ -f dungeons/$M.py ]] || { echo "usage: bash d_all.sh <map>, with a data file dungeons/<map>.py"; exit 2; }
S=$("$PY" -B -c "import sys, d_setup as D; print(D.stage_of(int(sys.argv[1])))" "$M" </dev/null | tr -d '\r'); mkdir -p "$S/sim"
step() { local n=$1 t=$SECONDS; shift; "$PY" -B -X utf8 "$@" </dev/null >"$S/sim/$n.log" 2>&1; local r=$?; echo "== $n: exit $r, $((SECONDS - t)) s"; return $r; }
for n in ${STEPS:-build zone loot instance looks check code}; do
  case $n in
    build) step build d_build.py "$M" ;;
    zone) step zone d_zone.py "$M" --fresh; r=$?; tail -2 "$S/sim/zone.log"; ! tac "$S/sim/zone.log" | sed '/^gen_legion_import.py /q' | tac | grep "CHECK FAILED" || BAD=1; [[ $r == 0 ]] ;;
    loot) step loot d_loot.py "$M" ;;
    instance) step instance d_instance.py "$M"; r=$?; tail -1 "$S/sim/instance.log"; [[ $r == 0 ]] ;;
    looks) step looks d_looks.py "$M"; r=$?; grep -h "Problems:\|FAILURES\|Errors:\|CHECK FAILED\|not local" "$S/sim/looks.log"
           [[ $r == 0 ]] || { grep -q "^CHECK FAILED" "$S/sim/looks.log" && BAD=1; } ;;
    check) step check d_check.py "$M" || BAD=1; grep -h "^ *files \|^ *second\|RESULT\|undo test\|FAULT\|CHECK FAILED" "$S/sim/check.log"; true ;;
    code) [[ -d $S/cpp/BrokenIsles ]] || continue; step code d_code.py "$M" || BAD=1; grep -h "^ *syntax:\|^ *numbers:\|^ *traps:\|^ *fights:\|NEVER CHANGES\|^RESULT" "$S/sim/code.log"; true ;;
    *) echo "no step $n"; exit 2 ;;
  esac || { tail -15 "$S/sim/$n.log"; exit 1; }
done
exit $BAD
