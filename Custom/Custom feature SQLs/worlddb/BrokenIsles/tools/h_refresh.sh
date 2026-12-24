#!/bin/bash
# Take the newest rows of the five zones into the hub's own stage (read only on their side), so that the hub is checked
# against what the zones hold now.   LEGION_STAGE=K:/tmp/legion_step3/dalaran/stage bash h_refresh.sh
set -e
H=/k/tmp/legion_step3; S=$H/dalaran/stage
take() {
    if [ ! -f "$1/sql/$2/04_spawns.sql" ]; then echo "$2: no rows in $1"; return; fi
    rm -rf "$S/sql/$2"; mkdir -p "$S/sql/$2"; cp -p "$1/sql/$2/"*.sql "$S/sql/$2/"
    echo "$2: $(ls "$S/sql/$2" | grep -vc _revert) files of $(date -r "$S/sql/$2/04_spawns.sql" +%H:%M)"
}
take /k/tmp/legion_step1 Azsuna
take /k/tmp/legion_step1 Valsharah
take /k/tmp/legion_step1 Highmountain
take /k/tmp/legion_step1 Stormheim
take /k/tmp/legion_step1 Suramar
[ -f $H/world/map_rows/AreaTable.csv ] && cp -p $H/world/map_rows/AreaTable.csv $S/client_rows/ && echo "AreaTable.csv of the world part"
