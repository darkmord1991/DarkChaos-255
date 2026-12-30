# Crowd test: thousands of bots on one map

Runs on the **new** server in step 7 of the move ("Test run"), on the copy of the database that is replaced on the day
of the move anyway. Prepared on 2026-12-29, not run yet. Start only on the owner's word. The scripts refuse to run on
the old box and on a box that has the live address.

Question: at how many players on map 750 does the server get slow, and is that the map, one spot, or the enemies
running out? The result decides whether layers (several copies of a map) are built, and with which limits.

| Step | Setting | Bots on map 750 | Time |
|---|---|---|---|
| C0 | `set even` | about 830, as on the live realm before 12-28 | a few hours |
| C1 | `set c1` | about 2,000 | 1 hour to settle, 1 hour measured |
| C2 | `set c2` | about 3,000 | same |
| C3 | `set c3` | about 5,000 | same |
| C4 | `spot 250`, `spot 500`, `spot 1000` | that many within 100 yards | 15 minutes each |

C5 (bots that count as real players) needs a small build and is not part of these scripts.

## Before

1. Steps 1 to 6 of the move are done.
2. After `04-old-send-mysql.sh`, before `05-new-load-mysql.sh` (which deletes the archive), keep a copy so the test can
   start again without stopping the old server: `cp ~/migrate/mysql-data.tar.zst ~/migrate/mysql-data.keep.tar.zst`

## One step

```bash
cd ~/server-migration/crowd
bash crowd.sh set c1                    # worldserver stopped
bash ~/start-ws-20261202.sh
tmux new -d -s crowd "bash ~/server-migration/crowd/crowd.sh watch c1"
```

- If too few bots change after half an hour: `rndbot teleport` in the console moves the rest to the map of their level.
- **Count the bots, do not trust the shares:** on 12-28 the live map went over its planned number for an hour.
- `watch` writes `~/perf-data/crowd/c1.tsv`: time, bots on 750, tick, p95, world tick, free memory. It stops the server
  above 500 ms per world tick for two minutes, or below 5 GB of free memory for two minutes. The number of bots at
  that moment is a result, not a failure.
- Where the time goes, per map: `python3 ~/perf-data/tools/mapsummary.py ~/azeroth-server/logs/dcsystem.log FROM TO`

C4, with C1 or C2 running: `bash crowd.sh spot 500 Nordrassil 15`. Any `.tele` place on map 750 works.

## After

1. Stop the worldserver, `bash crowd.sh back`.
2. Copy `~/perf-data/crowd/` to the PC. The result goes into sections 1.1 and 8.8 of the layers plan.
3. Remove `~/migrate/mysql-data.keep.tar.zst`. The database copy itself is replaced by step 8 of the move.
4. `grep MapBotCaps ~/azeroth-server/etc/modules/playerbots.conf` shows the limit of map 750 of the live realm again.
