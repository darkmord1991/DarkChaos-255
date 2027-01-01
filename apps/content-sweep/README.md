# Nightly content sweep

One short report every morning: which bosses, dungeons and raids broke since yesterday, what is still broken, what is
repaired. Everything runs on the live server by cron. No Claude session, editor or Windows PC has to be on.

| File | Job |
|---|---|
| `sweep_report.py` | reads the harness reports and the server logs, writes `latest.txt`, `full.txt` and `reports/<date>.txt` |
| `known.json` | findings that a person has checked, each with its reason |
| `boss_tour.py` | lets the harness (`apps/gameplay-test`) fight the bosses of the `dc-boss-tour-*` scenarios once, as many as the night has time for; where a raid wants its bosses in order, it marks the earlier ones as done before each fight |
| `dungeon_rotation.py` | starts dungeons and raids as normal bot runs, the ones first that need a test |
| `night_job.py` | what the tour and the rotation share: when they may start something, what happens after a crash |
| `night_restart.py` | starts the worldserver again after a crash between 22:00 and 08:00, once per night |

All data lies in `~/content-sweep` on the server. Tests: run `test_*.py`. The second half of `test_night_restart.py`
crashes a stand-in process and therefore needs Linux with tmux and `coredumpctl`. It refuses to run while crash data of
the server is stored, because systemd would delete that data (see below).

## Reading the report

- `python3 sweep_report.py` prints the last 24 hours and saves nothing. `--daily` saves, and the next report starts there.
- `--show Oculus` prints every test of that place, `--full` every hidden line.
- A five-man run counts as broken after two bad runs, a boss or a raid after one.
- Bots that finish a dungeon or a boss fight show that it works. They never prove that a player can finish a quest.

`known.json` takes `ok` (hidden, no fault), `fault` (confirmed) or `repaired` (live, waits for its first test). Check a
finding before you enter it: a boss that needs an event first is not broken.

## The boss tour

`apps/gameplay-test/gen_boss_scenarios.py` holds the list of the bosses and writes the scenario files. It covers our
added dungeons and raids, not those of Classic, Burning Crusade and Wrath. Run it again after every import of a dungeon
or raid: it names each boss spawn and each instance that is not in its list. `boss_tour.py --check` prints the order of
the night and starts nothing, `--skip "Ra-den,Megaera"` leaves these bosses out this time.

## The dungeon rotation

The server starts bot runs by itself all day, at random. `dungeon_rotation.py` adds what chance leaves out: two dungeons
and one raid at a time (`--at-once`, `--raids`), in this order:

1. changed in the database since the last test, repaired but not tested yet, or named in `first.txt`
2. the last run failed, or a finding needs one more clean run
3. never tested
4. the longest untested

- `--check` prints the order of the night and starts nothing.
- A change in C++ code does not show in the database. Write the map number or a part of the name into `first.txt`, one
  per line. A line counts until the dungeon was tested after the file was saved.
- `AutoExcludeDungeons` in `playerbots.conf` also keeps a dungeon out of the rotation. `AutoRaids` does not.
- A dungeon that fails is started once more in the same night. Nothing starts while a player is online.
- The results are ordinary lines of the server log, `sweep_report.py` reads them with all other bot runs.

## Switches

| File in `~/content-sweep` | Effect |
|---|---|
| `NO_TOUR` | no boss tour and no dungeon rotation |
| `NO_RESTART` | no automatic start after a crash |
| `first.txt` | dungeons that the rotation takes first |
| `left_out.json`, `left_out_dungeons.json` | bosses and dungeons at which the server went down; take the entry out after somebody has looked |

A `HOLD` file or a held `lock` in `~/stage-*` or `~/merge*` stops the tour, the rotation and the automatic start. Do not
run the tour and the rotation at the same time: after a crash each would leave out what it had under way.

## Installing the automatic start

    mkdir -p ~/content-sweep/bin          # then copy night_restart.py there
    crontab -e                            # and add this line:
    * 22,23,0-7 * * * /usr/bin/python3 -B $HOME/content-sweep/bin/night_restart.py >> $HOME/content-sweep/restart.log 2>&1

systemd keeps 4 GiB of crash data at most. The data of the worldserver is larger (6.6 GB), so the next crash of any
program deletes it. This keeps the newest two (needs sudo):

    sudo mkdir -p /etc/systemd/coredump.conf.d
    printf '[Coredump]\nMaxUse=15G\n' | sudo tee /etc/systemd/coredump.conf.d/darkchaos.conf
