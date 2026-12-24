#!/usr/bin/env python3
"""How many creatures and objects a player's client gets at once: the busiest places of the hub, map 1413 for comparison.

    LEGION_STAGE=<hub stage> python h_count.py [yards, default 250] [yards on 1413]

Counts what the server sends (within the visibility distance, height included), from every spawn's own place.
"""
import re
import sqlite3
import sys

import numpy as np

from legion_common import STAGE

ZONES = ["Azsuna", "Dalaran", "Valsharah", "Dalaran_Valsharah", "Highmountain", "Dalaran_Highmountain", "Stormheim", "Dalaran_Stormheim", "Suramar", "Dalaran_Suramar"]


def staged():
    """[creatures], [objects] of map 1220 near the city"""
    out = {"creature": [], "gameobject": []}
    files = ["%s/sql/%s/04_spawns.sql" % (STAGE, z) for z in ZONES] + ["K:/tmp/legion_step3/world/sql/W0%s.sql" % x for x in ("3_flight_masters", "4_graveyards")]
    for f in files:
        table = None
        for line in open(f, encoding="utf-8"):
            m = re.match(r"INSERT INTO `(\w+)` \((.*?)\) VALUES", line)
            if m:
                table, cols = m[1], [c.strip(" `") for c in m[2].split(",")]
                at = [cols.index(c) for c in ("map", "position_x", "position_y", "position_z", "phaseMask")] if table in out else None
            elif line.startswith("DELETE"):
                table = None
            elif table in out and at and line.startswith("("):
                v = [x.strip() for x in line[1:].split(",")]
                if v[at[0]] == "1220" and int(v[at[4]]) & 1:
                    out[table].append([float(v[k]) for k in at[1:4]])
    return out


def live():
    db = sqlite3.connect(STAGE + "/db/live1413.sqlite")
    return {t: [list(r) for r in db.execute("SELECT position_x, position_y, position_z FROM %s WHERE map = 1413 AND phaseMask & 1" % t)] for t in ("creature", "gameobject")}


def busiest(rows, r, name, inside=None):
    c, o = (np.array(rows[t], float).reshape(-1, 3) for t in ("creature", "gameobject"))
    p = c if inside is None else c[inside(c)]
    n = [((np.linalg.norm(c - q, axis=1) <= r).sum(), (np.linalg.norm(o - q, axis=1) <= r).sum()) for q in p]
    k = max(range(len(p)), key=lambda i: sum(n[i]))
    print("%-22s %4d yd: busiest (%.0f, %.0f, %.0f): %d creatures + %d objects = %d; middle of all places %d" %
          (name, r, *p[k], *n[k], sum(n[k]), int(np.median([sum(x) for x in n]))))


def main():
    a = [float(x) for x in sys.argv[1:]] or [250.0]
    new, old = staged(), live()
    city = lambda c: (np.abs(c[:, 0] + 840) < 330) & (np.abs(c[:, 1] - 4470) < 330) & (c[:, 2] > 500)  # noqa: E731
    for r in sorted({a[0], a[-1], 100.0}):
        busiest(new, r, "1220 with all zones", city)
        busiest(old, r, "1413 today")


if __name__ == "__main__":
    main()
