#!/usr/bin/env python3
"""Broken Isles port: the client table rows (and item files) the zone imports name and we lack, except spells and looks of
creatures and objects. Staged output only.

    .venv/Scripts/python.exe -B -X utf8 legion_dbc.py [zone ...] </dev/null      (run_zone.py calls it)

Pandaria's p2_dbc_closure.py does the work (its header lists the rules): Item, ItemDisplayInfo with icons, models and
textures, Lock, SpellFocusObject, Vehicle + seats, FactionTemplate, Faction. This file gives it the 7.3.5.26972 tables
under the column names it reads, our own stage K:/tmp/legion_step1/dbc_closure, and the local retail client for files.
--apply is refused. The new ids go to staged_ids.json, so the importer writes the real ids instead of stand-ins.

Reputations: a 3.3.5 client holds 128 of them and Pandaria took the last free slots. So no Broken Isles faction gets a
standing (ReputationIndex -1) until slots are freed: see 00_SOURCES_AND_ASSETS.md.
"""
import csv
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import legion_setup as LS  # noqa: E402  (first: it patches pandaria_common)

ZONES = [a for a in sys.argv[1:] if a.isdigit()] or ["7334"]
if "--apply" in sys.argv:
    raise SystemExit("no --apply here: nothing of the Broken Isles goes into the shared tables before the owner's word")
sys.argv = sys.argv[:1] + ZONES
import p2_dbc_closure as C  # noqa: E402

ROOT = LS.STAGE + "/dbc_closure"
T735 = ROOT + "/t735"
KEYS = {"Item": "items", "Lock": "locks", "SpellFocusObject": "spell_focus", "Vehicle": "vehicles",
        "FactionTemplate": "faction_templates", "Faction": "factions"}
# tables the tool reads; the header comes from its own MoP files
TABLES = ("Item", "ItemModifiedAppearance", "ItemAppearance", "ItemDisplayInfo", "ItemDisplayInfoMaterialRes", "ModelFileData",
          "TextureFileData", "Vehicle", "VehicleSeat", "FactionTemplate", "Faction", "Lock")
EMPTY = ("UiMap", "UiMapAssignment")         # only for quest maps, which legion_setup.py answers
ALIAS = {"Index": "_Index", "CameraFacing": "CameraFacingChaseRate", "VehicleRideAnimLoopBone": "VehicleRideAnimLoopBone"}


def mop_file(name):
    return C.MOP_LOCK if name == "Lock" else os.path.join(C.MOP_ENUS if name in ("Faction", "UiMap") else C.MOP_DB2, name + ".csv")


def convert():
    os.makedirs(T735, exist_ok=True)
    for t in TABLES + EMPTY:
        dst = "%s/%s.csv" % (T735, t)
        src = "%s/%s.csv" % (LS.WAGO, t)
        if os.path.exists(dst) and (t in EMPTY or os.path.getmtime(dst) > max(os.path.getmtime(src), os.path.getmtime(__file__))):
            continue
        with open(mop_file(t), encoding="utf-8-sig", newline="") as fh:
            want = next(csv.reader(fh))
        with open(dst + ".tmp", "w", encoding="utf-8", newline="") as out:
            w = csv.writer(out)
            w.writerow(want)
            if t not in EMPTY:
                with open(src, encoding="utf-8-sig", newline="") as fh:
                    r = csv.reader(fh)
                    col = {c: n for n, c in enumerate(next(r))}
                    pick, gone = [], []
                    for c in want:
                        m = re.fullmatch(r"(\w+?)\[(\d+)\]", c)
                        name, k = (m.group(1), m.group(2)) if m else (c, None)
                        rm = re.fullmatch(r"ReputationRaceMasks(\d)", name)
                        if rm:                                   # 7.3.5: one number per slot
                            pick.append(col["ReputationRaceMask_" + rm.group(1)] if k == "0" else None)
                            continue
                        name = ALIAS.get(name, name)
                        n = col.get("%s_%s" % (name, k) if k is not None else name)
                        if n is None:
                            gone.append(c)
                        pick.append(n)
                    for row in r:
                        w.writerow(["0" if n is None else row[n] for n in pick])
                    if gone:
                        print("%s: not in 7.3.5, 0 written: %s" % (t, ", ".join(gone)))
        os.replace(dst + ".tmp", dst)


def query(db, sql, args=None):
    """Its three queries on the 5.4.8 dump: focus names from the client table here, the rest from our SQLite file."""
    m = re.search(r"WHERE type = 8 AND data0 IN \(([\d,]+)\)", sql)
    if m:
        ids = set(m.group(1).split(","))
        return [{"entry": 0, "data0": r["ID"], "name": r["Name_lang"]} for r in LS.LC.wago("SpellFocusObject") if r["ID"] in ids]
    return LS.q(db, sql, args)


class Sub:
    """subprocess for the tool's module: files come out of the local retail client, not out of the Classic one."""
    DEVNULL = subprocess.DEVNULL

    @staticmethod
    def run(cmd, **kw):
        return subprocess.run(["wow" if x == "wow_classic" else x for x in cmd], **kw)


def new_ids(name):
    ids = []
    for path in (os.path.join(C.STAGE_CSV, name + ".csv"), os.path.join(LS.LC.CSV_DIR, name + ".csv")):
        if not os.path.exists(path):
            return []
        with open(path, encoding="utf-8-sig", errors="replace", newline="") as fh:
            r = csv.reader(fh)
            next(r)
            ids.append({int(x[0]) for x in r if x and x[0].isdigit()})
    return sorted(ids[0] - ids[1])


def needs_open(path, *a, **kw):
    """dbc_needs_<zone>.json: the list of all needs run_zone.py kept, not what the last import (with staged ids) still lacks."""
    m = re.search(r"dbc_needs_(\d+)\.json$", str(path))
    kept = m and "%s/table_needs/%s.json" % (LS.OUT, m.group(1))
    return open(kept if m and os.path.exists(kept) else path, *a, **kw)


def table_rows(path, tables, read=C.sql_rows):
    """A table without a row counts as empty: an instance need not have a quest."""
    got = read(path, tables)
    return {t: got.get(t, []) for t in tables}


def main():
    convert()
    C.MOP_DB2 = C.MOP_ENUS = T735
    C.MOP_LOCK = T735 + "/Lock.csv"
    C.SRC, C.STAGE = ROOT + "/src", ROOT + "/stage"
    C.RAW, C.BAKED, C.WORK = C.SRC + "/casc", C.SRC + "/baked", C.SRC + "/work"
    C.STAGE_CLIENT, C.STAGE_CSV = C.STAGE + "/client", C.STAGE + "/csv"
    C.PANDARIA, C.ZONE_DIR, C.REP_SLOTS = LS.SQL_DIR, LS.ZONE_DIR, {}
    C.pc.query, C.subprocess = query, Sub
    C.APPLY = False
    C.open = needs_open
    C.sql_rows = table_rows
    for d in (C.SRC, C.WORK, C.RAW):
        os.makedirs(d, exist_ok=True)
    C.main()
    for t, key in KEYS.items():
        ids = new_ids(t)
        LS.stage_ids(key, ids)
        print("staged for the importer: %s %d" % (key, len(ids)))
    for f in ("dbc_closure.md",):
        p = os.path.join(LS.OUT, f)
        with open(p, encoding="utf-8") as fh:
            text = fh.read().replace("MoP Classic", "7.3.5").replace("MoP", "7.3.5").replace("the 5.4.8 row", "the SQL's row")
        with open(p, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text)


if __name__ == "__main__":
    main()
