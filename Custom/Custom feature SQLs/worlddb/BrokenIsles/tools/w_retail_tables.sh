#!/bin/bash
# The tables and pictures the world layer takes from the LOCAL retail client (no network: nocdn.js blocks it).
# Writes K:/tmp/legion_step3/world/retail/*.csv and art_src/<file id>.blp. A minute; run once.
set -e
W=K:/tmp/legion_step3/world
T=K:/Dark-Chaos/wow.export-main/tools
export NODE_OPTIONS="--require K:/tmp/legion_step1/terrain/tools/nocdn.js"
mkdir -p $W/retail $W/art_src
for t in AreaTable UiMap UiMapAssignment UiMapArt UiMapArtTile UiMapXMapArt WorldMapOverlay WorldMapOverlayTile; do
    node $T/db2-decode.js --install "K:/UntouchedClients/World of Warcraft 12.07" --table $t --out $W/retail/$t.csv </dev/null | tail -1
done
grep -iE ";interface/worldmap/(brokenisles|azsuna|valsharah|highmountain|stormheim|suramar|brokenshore|dalaran70|aszunadungeonexterior)/[^/]*\.blp$" \
    $T/.casc-cache/community-listfile.csv | tr -d '\r' > $W/art_src/names.txt
node $T/casc-extract.js extract --install "K:/UntouchedClients/World of Warcraft 12.07" --product wow --flatten \
    --ids "$(cut -d';' -f1 $W/art_src/names.txt | paste -sd,)" --out $W/art_src </dev/null | tail -1
# which zone lies where on the continent map: brokenisles.zmp, and northrend.zmp to compare with stock
node $T/casc-extract.js extract --install "K:/UntouchedClients/World of Warcraft 12.07" --product wow --flatten --ids 1092881,804939 --out $W/art_src </dev/null | tail -1
