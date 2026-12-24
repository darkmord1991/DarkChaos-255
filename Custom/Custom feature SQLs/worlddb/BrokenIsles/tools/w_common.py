#!/usr/bin/env python3
"""Broken Isles, world layer: what the w_*.py tools share. Nothing here writes outside K:/tmp/legion_step3/world.

  zones()         the zones' staged templates and spawns (newest 02_ / 04_ files of the joint stage), kept in scratch/zones.pkl
  Ground          floor, water and area id of points, from the staged server maps and collision files (p1_floor_check.py)
  live(sql)       a small SELECT on the live world database, answers kept in scratch/live.json
  Sql             a staged SQL file and its undo: every INSERT behind its DELETE, one statement per table and key
"""
import csv
import glob
import json
import os
import pickle
import subprocess
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
for d in (HERE, os.path.abspath(os.path.join(HERE, "..", "..", "Uldum", "tools"))):
    if d not in sys.path:
        sys.path.insert(0, d)
import p1_floor_check as FC  # noqa: E402
import p1_map_rows as MR  # noqa: E402
from sqlrows_lite import table_rows  # noqa: E402

MR.LEAVE_OUT = True                                   # rows of ours that are in the shared CSVs already count as new

MAP, WORLD, STAGE = 1220, "K:/tmp/legion_step3/world", "K:/tmp/legion_step1"
SQL_OUT, KEEP = WORLD + "/sql", WORLD + "/scratch"
ZONE = {"Azsuna": 7334, "Valsharah": 7558, "Highmountain": 7503, "Stormheim": 7541, "Suramar": 7637}
FLIGHTMASTER, INNKEEPER, VENDOR = 0x2000, 0x10000, 0x80


def wago(name):
    return MR.LC.wago(name)


def staged(name):
    """the staged rows of one table (p1_map_rows.py) as dicts"""
    with open("%s/map_rows/%s.csv" % (WORLD, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def zones():
    """{"creature_template": {entry: row}, "gameobject_template": .., "creature_template_model": [..], "creature": [..], "gameobject": [..]}"""
    files = [p for z in ZONE for p in sorted(glob.glob("%s/sql/%s/0[24]_*.sql" % (STAGE, z))) if "revert" not in p]
    key = [(p, os.path.getmtime(p), os.path.getsize(p)) for p in files]
    f = KEEP + "/zones.pkl"
    if os.path.exists(f):
        k, data = pickle.load(open(f, "rb"))
        if k == key:
            return data
    data = {"creature_template": {}, "gameobject_template": {}, "creature_template_model": [], "creature": [], "gameobject": []}
    for p in files:
        zone, text = os.path.basename(os.path.dirname(p)), open(p, encoding="utf-8").read()
        for t in ("creature_template", "gameobject_template", "creature_template_model") if "/02_" in p.replace("\\", "/") else ("creature", "gameobject"):
            for r in table_rows(text, t):
                if t in ("creature_template", "gameobject_template"):
                    data[t][r["entry"]] = r
                else:
                    data[t].append(dict(r, _zone=zone))
    pickle.dump((key, data), open(f, "wb"))
    return data


def model_file(path, read=FC.model):
    """h_floor and p1_floor_check do not agree on who writes the .vmo behind a name"""
    return next((read(q) for q in (path, path[:-4]) if os.path.exists(q)), np.zeros((0, 3, 3)))


FC.model = model_file


class Ground:
    def __init__(self):
        self.tiles = {}

    def tile(self, x, y):
        k = int(32 - x / FC.GRID), int(32 - y / FC.GRID)
        if k not in self.tiles:
            p = "%s/maps/%d%02d%02d.map" % (FC.SRV, MAP, *k)
            self.tiles[k] = FC.Tile(p) if os.path.exists(p) else None
        return self.tiles[k]

    def look(self, points):
        """per point {"terrain", "water", "area", "floors": [(z, name)], "floor": nearest floor, "off": z - floor}; None outside the tiles"""
        P = np.array(points, float).reshape(-1, 3)
        out = []
        for (x, y, z), h in zip(P, FC.model_floors(P)):
            t = self.tile(x, y)
            if t is None:
                out.append(None)
                continue
            g, w, a = t.at(x, y)
            f = sorted(h + ([(g, "terrain")] if g is not None else []))
            n = min(f, key=lambda q: abs(q[0] - z)) if f else (None, None)
            out.append({"terrain": g, "water": w, "area": a, "floors": f, "floor": n[0], "on": n[1],
                        "off": None if n[0] is None else z - n[0]})
        return out


def live(sql, db="acore_world"):
    """rows (lists of text) of a SELECT; asked once, kept in scratch/live.json (delete the file to ask again)"""
    assert sql.lstrip().upper().startswith("SELECT") and ";" not in sql
    f = KEEP + "/live.json"
    keep = json.load(open(f, encoding="utf-8")) if os.path.exists(f) else {}
    if db + "|" + sql not in keep:
        r = subprocess.run(["ssh", "-o", "BatchMode=yes", "wowcore@192.168.178.175", "nice mysql -N -B " + db], input=sql.encode() + b";\n",
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=True)
        keep[db + "|" + sql] = [x.split("\t") for x in r.stdout.decode("utf-8").splitlines()]
        with open(f, "w", encoding="utf-8") as fh:
            json.dump(keep, fh)
    return keep[db + "|" + sql]


def lit(v):
    if v is None:
        return "NULL"
    if isinstance(v, (int, np.integer)):
        return str(v)
    if isinstance(v, (float, np.floating)):
        return ("%.4f" % v).rstrip("0").rstrip(".") or "0"
    return "'" + str(v).replace("\\", "\\\\").replace("'", "''") + "'"


class Sql:
    """head = lines of comment. put(table, key columns, rows): DELETE by key, then INSERT; the undo deletes the same keys."""
    def __init__(self, name, head):
        self.name, self.do = name, ["-- " + h for h in head] + [""]
        self.undo, self.counts = [], {}

    def note(self, text):
        self.do.append("-- " + text)

    def put(self, table, keys, rows, undo_only_if=""):
        keys = [keys] if isinstance(keys, str) else keys
        assert rows and len({tuple(r[k] for k in keys) for r in rows}) == len(rows), (table, "a key twice")
        cols = list(rows[0])
        assert all(list(r) == cols for r in rows), table
        if len(keys) == 1:
            where = "`%s` IN (%s)" % (keys[0], ", ".join(lit(r[keys[0]]) for r in rows))
        else:
            where = "(%s) IN (%s)" % (", ".join("`%s`" % k for k in keys), ", ".join("(%s)" % ", ".join(lit(r[k]) for k in keys) for r in rows))
        gone = "DELETE FROM `%s` WHERE %s%s;" % (table, where, undo_only_if)
        self.do += [gone, "INSERT INTO `%s` (%s) VALUES" % (table, ", ".join("`%s`" % c for c in cols)),
                    ",\n".join("(%s)" % ", ".join(lit(r[c]) for c in cols) for r in rows) + ";", ""]
        self.undo.insert(0, gone)
        self.counts[table] = self.counts.get(table, 0) + len(rows)

    def raw(self, do, undo):
        self.do += [do, ""]
        self.undo.insert(0, undo)

    def write(self):
        os.makedirs(SQL_OUT, exist_ok=True)
        with open("%s/%s.sql" % (SQL_OUT, self.name), "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(self.do).rstrip("\n") + "\n")
        with open("%s/%s_revert.sql" % (SQL_OUT, self.name), "w", encoding="utf-8", newline="\n") as fh:
            fh.write("-- Takes back %s.sql.\n" % self.name + "\n".join(self.undo) + "\n")
        print("%s.sql: %s" % (self.name, ", ".join("%s %d" % kv for kv in self.counts.items())))
