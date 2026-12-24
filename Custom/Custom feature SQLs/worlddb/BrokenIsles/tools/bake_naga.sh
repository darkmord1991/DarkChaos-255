#!/bin/bash
# Broken Isles looks: retail's new naga character models under names of their own (naga_male_hd, naga_female_hd), so our
# own naga (Character\Naga_, old skin layout) stay as they are. Writes only below K:/tmp/legion_step1/looks. No network.
set -eu
export NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
WE="K:/Dark-Chaos/wow.export-main"; W="K:/tmp/legion_step1/looks/naga"; OUT="K:/tmp/legion_step1/looks/models/baked"
BAKER="K:/Dark-Chaos/dc-wotlkextensions/build/downport/Release/wxl-baker.exe"; LF="$WE/tools/.casc-cache/community-listfile.csv"
extract() { ( cd "$WE" && node tools/casc-extract.js extract --install "K:/UntouchedClients/World of Warcraft 12.07" --product wow \
  --names-file "$1" --out "$W/src" 2>&1 | tail -1 ); }
rm -rf "$W/src" "$W/baked"; mkdir -p "$W/src" "$W/baked"
printf 'character/naga_/female/naga_female.m2\ncharacter/naga_/male/naga_male.m2\n' > "$W/list.txt"
extract "$W/list.txt"
for r in 1 2 3; do
  "$BAKER" --in "$W/src" --out "$W/baked" --deps --no-update --listfile "$LF" --list "$W/list.txt" 2> "$W/bake_$r.log" || true
  grep '  MISS' "$W/bake_$r.log" | sed 's/^ *MISS *//' | tr -d '\r' | sort -u > "$W/miss_$r.txt" || true
  echo "round $r: $(grep -c '  DOWN' "$W/bake_$r.log") down, $(grep -c . "$W/miss_$r.txt") miss"
  [ -s "$W/miss_$r.txt" ] || break
  extract "$W/miss_$r.txt"
done
( cd "$W/src" && find . -name '*.skin' -o -name '*.anim' -o -name '*.blp' ) | while IFS= read -r p; do
  mkdir -p "$W/baked/$(dirname "$p")"; cp -n "$W/src/$p" "$W/baked/$p" 2>/dev/null || true; done
for s in male female; do
  mkdir -p "$OUT/character/naga_/$s"
  for f in "$W/baked/character/naga_/$s"/naga_$s*; do b=$(basename "$f"); cp "$f" "$OUT/character/naga_/$s/naga_${s}_hd${b#naga_$s}"; done
  for f in "$W/baked/character/naga_/$s"/*.blp; do   # textures the model names (armorreflect4): not in the client there
    case "$(basename "$f")" in naga_*|"*.blp") ;; *) cp "$f" "$OUT/character/naga_/$s/";; esac; done
done
find "$W/baked" -type f ! -path '*/character/naga_/*' | head
ls "$OUT/character/naga_/male" | head -5; du -sh "$OUT/character/naga_"
