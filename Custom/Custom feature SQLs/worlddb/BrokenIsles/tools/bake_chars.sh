#!/bin/bash
# Broken Isles looks: character models of retail that our client lacks or has only as the old one: the new vrykul and the
# nightborne. Extract and downport into looks/chars; legion_char_models.py then makes our own models (names of their own) from
# them. bake_naga.sh does the naga. Writes only below K:/tmp/legion_step1/looks/chars. Local retail client, no network.
set -eu
export NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
WE="K:/Dark-Chaos/wow.export-main"; W="K:/tmp/legion_step1/looks/chars"
BAKER="K:/Dark-Chaos/dc-wotlkextensions/build/downport/Release/wxl-baker.exe"; LF="$WE/tools/.casc-cache/community-listfile.csv"
PY="$(cd "$(dirname "$0")/../../../../.." && pwd -W)/.venv/Scripts/python.exe"; HERE="$(cd "$(dirname "$0")" && pwd -W)"
extract() { ( cd "$WE" && node tools/casc-extract.js extract --install "K:/UntouchedClients/World of Warcraft 12.07" --product wow \
  --names-file "$1" --out "$W/src" 2>&1 | tail -1 ); }
rm -rf "$W/src" "$W/baked"; mkdir -p "$W/src" "$W/baked"
printf 'character/vrykul/male/vrykulmale.m2\ncharacter/nightborne/male/nightbornemale.m2\ncharacter/nightborne/female/nightbornefemale.m2\n' > "$W/list.txt"
extract "$W/list.txt"
"$PY" -B "$HERE/legion_skeletons.py" "$W/src" < /dev/null
# the pictures the model does not name itself: hair, eyes, jewelry, the plain skins
cut -d';' -f2 "$LF" | tr -d '\r' | tr 'A-Z' 'a-z' | grep -E '^character/(nightborne|vrykul)/.*\.blp$' > "$W/pictures.txt"
extract "$W/pictures.txt"
for r in 1 2 3; do
  "$BAKER" --in "$W/src" --out "$W/baked" --deps --no-update --listfile "$LF" --list "$W/list.txt" 2> "$W/bake_$r.log" || true
  grep '  MISS' "$W/bake_$r.log" | sed 's/^ *MISS *//' | tr -d '\r' | sort -u > "$W/miss_$r.txt" || true
  echo "round $r: $(grep -c '  DOWN' "$W/bake_$r.log") down, $(grep -c . "$W/miss_$r.txt") miss"
  [ -s "$W/miss_$r.txt" ] || break
  extract "$W/miss_$r.txt"
done
( cd "$W/src" && find . \( -name '*.skin' -o -name '*.anim' -o -name '*.blp' \) -print0 | tar --null -T - -cf - ) | ( cd "$W/baked" && tar --skip-old-files -xf - )
du -sh "$W/baked/character"/*
