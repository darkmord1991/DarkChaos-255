# Nightly content sweep

One short report every morning: which bosses, dungeons and raids broke since yesterday, what is still broken, what is
repaired. Everything runs on the live server by cron. No Claude session, editor or Windows PC has to be on.

| File | Job |
|---|---|
| `sweep_report.py` | reads the harness reports and the server logs, writes `latest.txt`, `full.txt` and `reports/<date>.txt` |
| `known.json` | findings that a person has checked, each with its reason |
| `boss_tour.py` | lets the harness (`apps/gameplay-test`) fight every boss of the `dc-boss-tour-*` scenarios once |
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

## Switches

| File in `~/content-sweep` | Effect |
|---|---|
| `NO_TOUR` | no boss tour |
| `NO_RESTART` | no automatic start after a crash |
| `left_out.json` | bosses at which the server went down; take the entry out after somebody has looked |

A `HOLD` file or a held `lock` in `~/stage-*` or `~/merge*` stops both the tour and the automatic start.

## Installing the automatic start

    mkdir -p ~/content-sweep/bin          # then copy night_restart.py there
    crontab -e                            # and add this line:
    * 22,23,0-7 * * * /usr/bin/python3 -B $HOME/content-sweep/bin/night_restart.py >> $HOME/content-sweep/restart.log 2>&1

systemd keeps 4 GiB of crash data at most. The data of the worldserver is larger (6.6 GB), so the next crash of any
program deletes it. This keeps the newest two (needs sudo):

    sudo mkdir -p /etc/systemd/coredump.conf.d
    printf '[Coredump]\nMaxUse=15G\n' | sudo tee /etc/systemd/coredump.conf.d/darkchaos.conf
