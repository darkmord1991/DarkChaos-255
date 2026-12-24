#!/bin/bash
# Broken Isles looks: Pandaria's p2_bake_models.sh with Legion's folders and the local retail client 12.0.7.
# Writes only under looks/models of the stage (LEGION_STAGE, else K:/tmp/legion_step1). The network is blocked for every node process.
set -eu
L="${LEGION_STAGE:-K:/tmp/legion_step1}/looks"
cd "$(dirname "$0")"
export NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
# what differs: the skeleton files are fetched before the baker runs (legion_skeletons.py: it does not ask for them), and the
# files the baker did not write are copied in one go instead of one process per file
sed -e "s#K:/tmp/pandaria_step2/models#$L/models#g" -e 's#--product wow_classic#--product wow#' \
  -e "/^extract \"\$W\/texlist.txt\"/a ../../../../../.venv/Scripts/python.exe -B legion_skeletons.py \"\$SRC\" < /dev/null || exit 1" \
  -e "/^( cd \"\$SRC\" && find/,/^  done\$/c ( cd \"\$SRC\" && find . \\\\( -name '*.skin' -o -name '*.anim' -o -name '*.blp' \\\\) -print0 | tar --null -T - -cf - ) | ( cd \"\$OUT\" && tar --skip-old-files -xf - )" \
  ../../Pandaria/tools/p2_bake_models.sh > "$L/bake_models_legion.sh"
! grep -n 'pandaria_step' "$L/bake_models_legion.sh"
grep -q legion_skeletons "$L/bake_models_legion.sh"
grep -q skip-old-files "$L/bake_models_legion.sh"
bash "$L/bake_models_legion.sh"
# models whose sequences came without a size cannot be clicked: give them the model's own box
../../../../../.venv/Scripts/python.exe -B K:/Dark-Chaos/retroport_tools/dc_m2_sequence_bounds_repair.py \
  --tree "$L/models/baked" --apply < /dev/null
../../../../../.venv/Scripts/python.exe -B run_looks.py copies < /dev/null
