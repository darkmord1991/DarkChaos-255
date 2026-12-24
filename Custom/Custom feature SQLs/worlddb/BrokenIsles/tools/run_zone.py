#!/usr/bin/env python3
"""Broken Isles: one zone from the source tables to its staged SQL, until the spell list is closed. Nothing is applied.

    .venv/Scripts/python.exe -B -X utf8 run_zone.py 7334 [--fresh] </dev/null

import -> spells -> import ...: a script row only stays when its spell exists, and a row that stays can name the next spell.
When the importer misses no spell that the 7.3.5 tables have, the other client tables follow the same way: import with
stand-ins (lists every need) -> legion_dbc.py -> last import with the staged ids. --fresh collects the needs from nothing.

Spells and client tables are staged for all zones of the stage together: the needs of the zones that ran before are kept in
out/spell_needs and out/table_needs, so a run of one zone never takes another one's rows away.
"""
import csv
import hashlib
import os
import shutil
import subprocess
import sys
import time

import legion_zones as LZ
from legion_common import STAGE

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = STAGE + "/out"
NEEDS = OUT + "/table_needs"
T735 = "K:/tmp/legion_step0/wago_735/SpellMisc.csv"
TABLE_KEYS = "items,locks,spell_focus,vehicles,faction_templates,factions"


def run(script, *args, env=None):
    t = time.time()
    r = subprocess.run([sys.executable, "-B", "-X", "utf8", os.path.join(HERE, script)] + list(args), stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, encoding="utf-8", errors="replace", env=dict(os.environ, LEGION_OWN_OUT="1", **(env or {})))
    keep = [x for x in r.stdout.splitlines() if x.startswith(("CHECK FAILED", "icons:", "spells written", "spell ids", "summons", "rows {",
                                                                 "files staged", "smartai rows", "quests ", "dangling", "conditions "))]
    print("%s %s: exit %d, %.0f s" % (script, " ".join(args), r.returncode, time.time() - t), flush=True)
    for x in keep:
        print("   ", x[:300])
    if r.returncode and not any(x.startswith("CHECK FAILED") for x in keep):
        raise SystemExit((r.stdout + r.stderr)[-3000:])


def sql_dir(zone):
    return "%s/sql/%s" % (STAGE, LZ.FOLDER[int(zone)])


def ran(zone):
    """The zones of this stage whose needs are known, this one included, in release order."""
    return [str(z) for z in LZ.ORDER if str(z) == zone or os.path.exists("%s/%d.json" % (NEEDS, z))]


def needs_key(zones):
    """What legion_dbc.py depends on: the needs, the item rows, the tool and the two tables it writes most to."""
    repo = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "CSV DBC"))
    h = hashlib.md5()
    for p in ["%s/%s.json" % (NEEDS, z) for z in zones] + [sql_dir(z) + "/03_items.sql" for z in zones] + [
            os.path.join(HERE, "legion_dbc.py"), repo + "/Item.csv", repo + "/ItemDisplayInfo.csv"]:
        with open(p, "rb") as fh:
            h.update(hashlib.md5(fh.read()).digest())
    return h.hexdigest()


def main():
    zone, fresh = next(a for a in sys.argv[1:] if a.isdigit()), "--fresh" in sys.argv
    with open(T735, encoding="utf-8-sig", newline="") as fh:
        known = {int(r["SpellID"]) for r in csv.DictReader(fh)}
    before = None
    for n in range(6):
        first = n == 0 and fresh
        run("gen_legion_import.py", zone, env={"LEGION_WITHOUT_STAGED": "spells,summons", "LEGION_FRESH": "1"} if first else None)
        with open("%s/missing_spells_%s.csv" % (OUT, zone), encoding="utf-8", newline="") as fh:
            miss = {int(r["spell"]) for r in csv.DictReader(fh)}
        left = miss & known
        print("round %d: spells missing %d, of them in 7.3.5: %d" % (n + 1, len(miss), len(left)))
        if not left or left == before:
            print("closed" if not left else "the same spells stay missing: %s" % sorted(left)[:40])
            break
        before = left
        run("legion_spells.py", *(["--fresh"] if first else []), zone)
    else:
        raise SystemExit("no end after 6 rounds")
    run("gen_legion_import.py", zone, env={"LEGION_WITHOUT_STAGED": TABLE_KEYS})
    os.makedirs(NEEDS, exist_ok=True)
    shutil.copyfile("%s/dbc_needs_%s.json" % (OUT, zone), "%s/%s.json" % (NEEDS, zone))
    zones = ran(zone)
    key, mark = needs_key(zones), OUT + "/dbc_done.txt"
    done = open(mark, encoding="utf-8").read() if os.path.exists(mark) else ""
    if key == done:
        print("legion_dbc.py: the same needs as last time, its stage stays")
    else:
        run("legion_dbc.py", *zones)
        with open(mark, "w", encoding="utf-8") as fh:
            fh.write(key)
    run("gen_legion_import.py", zone)


if __name__ == "__main__":
    main()
