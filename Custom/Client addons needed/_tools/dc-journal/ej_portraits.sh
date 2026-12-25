#!/bin/sh
# Photographs the pages of ej_portraits.py in a look session of the test client. Waits until the lab account is free
# and never uses or closes a session that somebody else has open.
CLIENT=/k/Dark-Chaos/darkclient335
WORK=/k/tmp/dc-journal/portraits
RECORD=/k/WoWDecompDark-smoke/look-session.json
RUN="python Tools/DarkChaosChecks/run_checks.py"
cd "$CLIENT" || exit 1
mkdir -p $WORK/shots
rm -f $WORK/shots/*.png
tries=0
while :; do
    if ! tasklist | grep -qi WowClient64Vk && [ ! -e /k/tmp/dc_shared_write.lock ]; then
        if $RUN --look-start --smoke-spots Stormwind </dev/null > $WORK/start.txt 2>&1 && ! grep -q "already open" $WORK/start.txt; then
            mine=$(grep -o "client pid [0-9]* in" $WORK/start.txt | head -1 | tr -dc 0-9)
            [ -n "$mine" ] && grep -q "\"pid\": $mine" $RECORD 2>/dev/null && break
            [ -n "$mine" ] && taskkill //PID "$mine" //F
        fi
    fi
    tries=$((tries + 1))
    [ $tries -gt 1400 ] && { echo "the lab account was never free"; exit 1; }
    sleep 5
done
echo "started $(date +%H:%M:%S), client $mine"
for page in $WORK/pages/*.lua; do
    name=$(basename "$page" .lua)
    grep -q "\"pid\": $mine" $RECORD 2>/dev/null || { echo "session gone before page $name"; break; }
    shot=$($RUN --look "K:/tmp/dc-journal/portraits/pages/$name.lua" --look-wait 4.5 </dev/null 2>&1 | grep -o "look-[0-9]*\.png" | tail -1)
    [ -n "$shot" ] || { echo "no picture of page $name: somebody else used this session? Run it again"; break; }
    cp "out/checks/look-session/$shot" "$WORK/shots/$name.png"
done
grep -q "\"pid\": $mine" $RECORD 2>/dev/null && $RUN --look-stop </dev/null 2>&1 | tail -1
sleep 1
tasklist //FI "PID eq $mine" | grep -qi WowClient64Vk && taskkill //PID "$mine" //F
echo "stopped $(date +%H:%M:%S), $(ls $WORK/shots | wc -l) of $(ls $WORK/pages | wc -l) pages"
