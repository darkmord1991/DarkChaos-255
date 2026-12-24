#!/bin/bash
# Broken Isles spell visuals: the models of visuals/work/want_models.txt (legion_visuals.py) from the local retail client 12.0.7 to
# 3.3.5 with wxl-baker, the route of Pandaria's p2_bake_models.sh. Writes only under K:/tmp/legion_step1/visuals. The network is
# blocked for every node process. A second run fetches and bakes only what is not there yet.
set -u
export NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"
WE="K:/Dark-Chaos/wow.export-main"
LF="$WE/tools/.casc-cache/community-listfile.csv"
INSTALL="K:/UntouchedClients/World of Warcraft 12.07"
BAKER="K:/Dark-Chaos/dc-wotlkextensions/build/downport/Release/wxl-baker.exe"
V="K:/tmp/legion_step1/visuals"
W="$V/bake"; SRC="$W/modern"; OUT="$W/baked"
mkdir -p "$SRC" "$OUT"
[ -f K:/tmp/pandaria_step2/shadopan/tools/nocdn.js ] || { echo "the file that blocks the network is missing"; exit 1; }

missing() { while IFS= read -r p; do [ -f "$1/$p" ] || echo "$p"; done; }
extract() {   # $1 = file with names
  [ -s "$1" ] || return 0
  ( cd "$WE" && node tools/casc-extract.js extract --install "$INSTALL" --product wow --names-file "$1" --out "$SRC" < /dev/null 2>&1 | tail -1 )
}

missing "$SRC" < "$V/work/want_models.txt" > "$W/fetch.txt"
echo "models named $(grep -c . "$V/work/want_models.txt"), to fetch $(grep -c . "$W/fetch.txt")"
extract "$W/fetch.txt"
missing "$SRC" < "$V/work/want_models.txt" > "$V/work/not_local.txt"
[ -s "$V/work/not_local.txt" ] && { echo "not in the local client:"; cat "$V/work/not_local.txt"; }
missing "$OUT" < "$V/work/want_models.txt" | grep -vxF -f "$V/work/not_local.txt" > "$W/m2list.txt"
[ -s "$V/work/not_local.txt" ] || missing "$OUT" < "$V/work/want_models.txt" > "$W/m2list.txt"
if [ -s "$W/m2list.txt" ]; then
  for r in 1 2 3 4; do
    "$BAKER" --in "$SRC" --out "$OUT" --deps --no-update --listfile "$LF" --list "$W/m2list.txt" \
      2> "$W/bake_$r.log" > "$W/bake_$r.out" < /dev/null
    echo "round $r rc=$? $(grep -c '  DOWN' "$W/bake_$r.log") down, $(grep -c '  MISS' "$W/bake_$r.log") miss"
    grep '  MISS' "$W/bake_$r.log" | sed 's/^ *MISS *//' | tr -d '\r' | sort -u > "$W/miss_$r.txt"
    n=$(grep -c . "$W/miss_$r.txt")
    [ "$n" -eq 0 ] && break
    [ "$r" -eq 4 ] && { echo "still $n missing"; break; }
    extract "$W/miss_$r.txt"
  done
  ( cd "$SRC" && find . \( -name '*.skin' -o -name '*.anim' -o -name '*.blp' \) | sed 's|^\./||' ) | while IFS= read -r p; do
    mkdir -p "$OUT/$(dirname "$p")"
    cp -n "$SRC/$p" "$OUT/$p" 2>/dev/null
  done
fi
echo "baked: m2 $(find "$OUT" -name '*.m2' | wc -l), skin $(find "$OUT" -name '*.skin' | wc -l), anim $(find "$OUT" -name '*.anim' | wc -l)," \
     "blp $(find "$OUT" -name '*.blp' | wc -l), $(du -sh "$OUT" | cut -f1)"
