#!/usr/bin/env python3
"""Legion Assaults of the Broken Isles, shared part: paths, the zones' staged SQL as a local database, live SELECTs, Legion's own spawns.

    python a_common.py snapshot        copy the newest staged SQL of the four zones, the world quests and Dalaran into <root>/check/sql

Method and much of the code of q_common.py (world quests), copied because that file still changes. Nothing of others is written: their files
are copied, and the copies run into <root>/work/zones.sqlite.
"""
import csv
import hashlib
import json
import os
import re
import shutil
import sqlite3
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.environ.get("A_ROOT", "K:/tmp/legion_step3/assaults").replace("\\", "/")
STAGE, CHECK, WORK = ROOT + "/stage", ROOT + "/check", ROOT + "/work"
os.environ.setdefault("LEGION_STAGE", CHECK)
sys.path.insert(0, HERE)
import legion_applied as LA  # noqa: E402

FOLDER = "LegionAssaults"
MAP, PHASE = 1220, 1 << 18                                # bit 18: "has a world quest", shared with q_build.py
ENTRY, GUID = 8650000, 6095000                            # creatures and objects ..8699999, spawns ..6099999
ENTRY_END, GUID_END = 8699999, 6099999
FIRST_EVENT = 247                                         # 247-250, one per zone in ORDER
ORDER = ("Azsuna", "Valsharah", "Highmountain", "Stormheim")
NICE = {"Azsuna": "Azsuna", "Valsharah": "Val'sharah", "Highmountain": "Highmountain", "Stormheim": "Stormheim"}
AREA = {"Azsuna": 7334, "Valsharah": 7558, "Highmountain": 7503, "Stormheim": 7541}
EVENT = {z: FIRST_EVENT + k for k, z in enumerate(ORDER)}
SCOUT = {"Azsuna": 8450001, "Valsharah": 8450002, "Highmountain": 8450003, "Stormheim": 8450004}      # the world quests' scouts
DALARAN = 8450006
STEP3 = "K:/tmp/legion_step3"
SOURCE = dict.fromkeys(("Azsuna", "Valsharah", "Highmountain", "Stormheim", "Suramar"), "K:/tmp/legion_step1/sql")      # joint stage, since 12-24
SOURCE["WorldQuests"] = STEP3 + "/worldquests/stage/sql"
SOURCES_735 = {n: "K:/tmp/legion_step0/db/%s.sqlite" % n for n in ("reforged", "bfa", "argus")}
WAGO = "K:/tmp/legion_step0/wago_735/"
HOST = ["ssh", "-C", "-o", "BatchMode=yes", "wowcore@192.168.178.175", "nice mysql -N -B acore_world"]


def live(sql):
    """Rows of a SELECT on the live world database, as lists of text."""
    assert re.match(r"\s*(SELECT|SHOW)\b", sql, re.I) and not re.search(r"\b(INSERT|UPDATE|DELETE|DROP|ALTER|CREATE|REPLACE INTO)\b", sql), sql
    r = subprocess.run(HOST, input=sql.encode("utf-8"), stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if r.returncode:
        raise SystemExit("live database: " + r.stderr.decode("utf-8", "replace"))
    return [line.split("\t") for line in r.stdout.decode("utf-8").splitlines()]


def columns():
    """{table: [columns]} of the live tables; asked once and kept."""
    path = WORK + "/columns.json"
    if not os.path.exists(path):
        out = {}
        for t, c in live("SELECT table_name, column_name FROM information_schema.columns WHERE table_schema = 'acore_world' "
                         "ORDER BY table_name, ordinal_position"):
            out.setdefault(t, []).append(c)
        json.dump(out, open(path, "w", encoding="utf-8"))
    return json.load(open(path, encoding="utf-8"))


def snapshot():
    """Whole copies only: a file that is being written while it is copied is an error."""
    for z in SOURCE:
        src, dst = "%s/%s" % (SOURCE[z], z), "%s/sql/%s" % (CHECK, z)
        names = sorted(f for f in os.listdir(src) if re.match(r"\d\d_.*\.sql$", f))
        before = {f: (os.stat("%s/%s" % (src, f)).st_size, os.stat("%s/%s" % (src, f)).st_mtime_ns) for f in names}
        shutil.rmtree(dst, ignore_errors=True)
        os.makedirs(dst)
        for f in names:
            shutil.copy2("%s/%s" % (src, f), "%s/%s" % (dst, f))
        if before != {f: (os.stat("%s/%s" % (src, f)).st_size, os.stat("%s/%s" % (src, f)).st_mtime_ns) for f in names}:
            raise SystemExit("%s: its files are being written, try again" % z)
        for f in names:                                   # a column name with a line break inside (q_build.py, 12-24 01:22): mended in our copy
            text = open("%s/%s" % (dst, f), encoding="utf-8", newline="").read()
            if "`\n    `VerifiedBuild" in text:
                with open("%s/%s" % (dst, f), "w", encoding="utf-8", newline="") as fh:
                    fh.write(text.replace("`\n    `VerifiedBuild", "`VerifiedBuild"))
    for f in ("03_creature_model_info.sql", "04_band_ladder.sql", "05_spell_dbc.sql"):
        shutil.copy2("%s/%s" % (SOURCE["Suramar" if f[:2] == "05" else "Azsuna"], f), "%s/sql/%s" % (CHECK, f))


def staged_paths():
    out = [CHECK + "/sql/04_band_ladder.sql", CHECK + "/sql/03_creature_model_info.sql"]
    for z in SOURCE:
        d = "%s/sql/%s" % (CHECK, z)
        if os.path.isdir(d):
            out += [d + "/" + f for f in sorted(os.listdir(d)) if re.match(r"\d\d_.*(?<!_revert)\.sql$", f) and "world_quest_fields" not in f]
    return out


def graveyards():
    """(x, y, z) of the staged graveyards of map 1220 (their file lies beside the zones, not in them)"""
    text = open(STEP3 + "/world/sql/W04_graveyards.sql", encoding="utf-8").read()
    return [tuple(map(float, m)) for m in re.findall(r"^\(\d+, %d, (-?[\d.]+), (-?[\d.]+), (-?[\d.]+), '" % MAP, text, re.M)]


def rowdict(cur, row):
    return {d[0]: v for d, v in zip(cur.description, row)}


class Zones:
    """The staged rows of the five zones and the world quests: .q(sql) -> list of dicts."""

    def __init__(self):
        cols, paths, h = columns(), staged_paths(), hashlib.md5(b"a1")
        for p in paths:
            h.update(p.encode() + open(p, "rb").read())
        db = WORK + "/zones.sqlite"
        if os.path.exists(db):
            con = sqlite3.connect(db)
            try:
                same = con.execute("SELECT v FROM _key").fetchone()[0] == h.hexdigest()
            except sqlite3.OperationalError:
                same = False
            con.close()
            if not same:
                os.remove(db)
        fresh = not os.path.exists(db)
        self.con = sqlite3.connect(db)
        if fresh:
            a = LA.Applied.__new__(LA.Applied)
            a.columns, a.key = (lambda t: cols[t]), h.hexdigest()
            a.build(self.con, paths)
        self.con.row_factory = rowdict
        self.tables = {r["name"] for r in self.con.execute("SELECT name FROM sqlite_master WHERE type = 'table'")}

    def q(self, sql, *args):
        return self.con.execute(sql, args).fetchall()

    def one(self, table, key, value):
        r = self.q("SELECT * FROM `%s` WHERE `%s` = ?" % (table, key), value)
        return r[0] if r else None


class Legion:
    """Legion's own data, read only: .q(source, sql) -> list of dicts; spawns of a creature or object"""

    def __init__(self):
        self.con = {}

    def q(self, source, sql, *args):
        if source not in self.con:
            c = self.con[source] = sqlite3.connect("file:%s?mode=ro" % SOURCES_735[source], uri=True)
            c.row_factory = rowdict
        return self.con[source].execute(sql, args).fetchall()

    def spawns(self, entry, map_id=MAP, table="creature"):
        return [dict(x=r["position_x"], y=r["position_y"], z=r["position_z"], o=r["orientation"]) for r in self.q(
            "reforged", "SELECT position_x, position_y, position_z, orientation FROM %s WHERE map = ? AND id = ? ORDER BY guid" % table, map_id, entry)]


def wago(name):
    with open(WAGO + name + ".csv", encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


if __name__ == "__main__":
    for d in (WORK, STAGE + "/sql/" + FOLDER, STAGE + "/out", STAGE + "/sim", CHECK + "/sql", CHECK + "/sim", CHECK + "/out"):
        os.makedirs(d, exist_ok=True)
    if sys.argv[1:2] == ["snapshot"]:
        snapshot()
        z = Zones()
        print({t: z.q("SELECT COUNT(*) n FROM `%s`" % t)[0]["n"] for t in ("creature_template", "gameobject_template", "creature", "gameobject",
                                                                           "quest_template", "smart_scripts")})
    else:
        print(__doc__)
