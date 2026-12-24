#!/bin/bash
# Broken Isles: zones from the converted sources to checked, staged files. Nothing is applied.
#   bash run_all.sh [zone ...]        default 7334; several zones in release order (7334 7558 7503 7541 7637). About 90 s a zone.
#   LEGION_STAGE=<folder>             another stage (zone_stage.py makes one); default K:/tmp/legion_step1
#   PARTS="looks visuals"             further parts on top of the server side: looks, client rows, spell visuals (default both)
#   READY="7334 7558"                 zones whose import stands already in this stage: they are only checked again
# A CHECK FAILED line ends in exit 1 but does not stop the run; a tool that breaks does.
# Logs: <stage>/sim/*.log. Steps that do not need each other run side by side.
cd "$(dirname "$0")" || exit 1
Z=${*:-7334}; S=${LEGION_STAGE:-K:/tmp/legion_step1}; L=$S/sim; PARTS=${PARTS-looks visuals}; BAD=0; D=""
PY="$(cd ../../../../.. && pwd)/.venv/Scripts/python.exe -B -X utf8"
mkdir -p "$L"
step() { local n=$1; shift; $PY "$@" < /dev/null > "$L/$n.log" 2>&1; local r=$?; echo "$n: exit $r"; return $r; }
if [[ -z ${READY:-} ]]; then                       # all zones of the stage from the start: no list of an older run may say "here already"
  OLD=$(ls "$S/out/spell_needs" 2>/dev/null | grep -o '[0-9]\{4\}' | sort -u)
  for o in $OLD; do [[ " $Z " == *" $o "* ]] || OLD=keep; done
  [[ $OLD == keep ]] || rm -rf "$S/out/spell_needs" "$S/out/table_needs" "$S/out/dbc_done.txt" "$S/sql/05_spell_dbc.sql" "$S/sql/05_spell_dbc_revert.sql"
fi
for z in $Z; do
  if [[ " ${READY:-} " != *" $z "* ]]; then
    step "zone_$z" run_zone.py "$z" --fresh || exit 1
    step "rewards_$z" legion_rewards.py "$z" || { grep -q "^CHECK FAILED" "$L/rewards_$z.log" || exit 1; BAD=1; }
  fi
  D="$D $($PY -c "import legion_zones as Z; print(Z.FOLDER[$z])")"
  H=Dalaran; [[ $z == 7334 ]] || H=Dalaran_${D##* }; [[ -d $S/sql/$H ]] && D="$D $H"      # the hub's rows of this release (h_dalaran.py)
done
for z in $Z; do step "credit_$z" legion_credit.py "$z" || BAD=1; done & A=$!
if [[ $PARTS == *looks* ]]; then
  { for z in $Z; do step "looks_$z" run_looks.py inv "$z" || exit 1; done; step rows run_looks.py gen --write && step client legion_client_rows.py; } & B=$!
  wait $B || BAD=1
fi
wait $A || BAD=1
B=""; [[ $PARTS == *visuals* ]] && { step visuals legion_visuals_check.py --spells "$S/spells/stage/csv/Spell.csv" & B=$!; }
step dryrun sim_stage.py run $D || BAD=1          # also writes the column list load_check.py reads
step load load_check.py $D & A=$!
step undo sim_stage.py test || BAD=1
wait $A || BAD=1; [[ -n $B ]] && { wait $B || BAD=1; }
grep -h "CHECK FAILED" $(for z in $Z; do echo "$L/zone_$z.log" "$L/rewards_$z.log"; done) | sort | uniq -c | cut -c1-200
for z in $Z; do tail -3 "$L/zone_$z.log"; grep -h "ok'" "$L/credit_$z.log"; done
grep -hs "^Problems" "$L/rows.log"; grep -hs "^Errors" "$L/client.log"
grep -h "^FAULT\|^PENDING" "$L/load.log"; grep -hs "^FAILURES" "$L/visuals.log"
grep -h "^files \|^second" "$L/dryrun.log"; grep -h RESULT "$L/undo.log"
exit $BAD
