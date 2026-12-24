#!/usr/bin/env python3
"""World bosses of the Broken Isles: is each place good for a fight? Reads the staged server maps, collision files and spawns; writes nothing.

    .venv/Scripts/python.exe -B -X utf8 o_places.py [name ...] </dev/null

Per spawn of o_bosses.py: the floor under it, how even the ground is up to 40 yards, water, dark water (the server drains the breath of
who swims there), and the creatures and special places of the zone within 150 yards.
"""
import collections
import math
import os
import runpy
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.abspath(os.path.join(HERE, "..", "..", "Uldum", "tools"))]
import numpy as np  # noqa: E402
import o_setup as O  # noqa: E402
import p1_floor_check as F  # noqa: E402
from sqlrows_lite import table_rows  # noqa: E402

RINGS, STEPS, NEAR = (0, 5, 10, 15, 20, 30, 40), 12, 150
DARK = 0x10                              # MAP_LIQUID_TYPE_DARK_WATER, GridTerrainData.h
ZONE = {7334: "Azsuna", 7558: "Valsharah", 7503: "Highmountain", 7541: "Stormheim", 7637: "Suramar"}
_tiles = {}


def tile(x, y):
    k = int(32 - x / F.GRID), int(32 - y / F.GRID)
    if k not in _tiles:
        _tiles[k] = F.Tile("%s/maps/1220%02d%02d.map" % (F.SRV, *k))
    return _tiles[k]


def liquid(t, x, y):
    """the liquid flags of the server's cell"""
    if not t.liq:
        return 0
    xi, yi = int(128 * (32 - x / F.GRID)) & 127, int(128 * (32 - y / F.GRID)) & 127
    return t.liq[0] if t.liq[1] is None else int(t.liq[1][(xi // 8) * 16 + yi // 8])


def ground(spawn):
    g, e, x, y, z = spawn[:5]
    pts = [(x + r * math.cos(a * math.tau / STEPS), y + r * math.sin(a * math.tau / STEPS), z + 2) for r in RINGS for a in range(STEPS if r else 1)]
    out, k = [], 0
    floors = F.model_floors(np.array(pts))
    for r in RINGS:
        off, wet, dark = [], 0, 0
        for _ in range(STEPS if r else 1):
            (px, py, _pz), h, t = pts[k], floors[k], tile(*pts[k][:2])
            terrain, water, _area = t.at(px, py)
            fl = [q for q, _m in h] + ([terrain] if terrain is not None else [])
            near = min(fl, key=lambda q: abs(q - z)) if fl else None
            off.append(None if near is None else near - z)
            wet += water is not None and near is not None and water > near + 1.2
            dark += bool(liquid(t, px, py) & DARK)
            k += 1
        have = [abs(q) for q in off if q is not None]
        out.append("r%d %s%s%s" % (r, "off %.1f" % max(have) if have else "no floor", " wet %d/%d" % (wet, len(off)) if wet else "",
                                   " DARK %d" % dark if dark else ""))
    print("  %d (%d): %s" % (g, e, "; ".join(out)))


def around(zone, spawn):
    rows = collections.defaultdict(list)
    for z, p in O.zone_files():
        if z == zone:
            with open(p, encoding="utf-8") as fh:
                text = fh.read()
            for t in ("creature_template", "creature"):
                if "INTO `%s`" % t in text:
                    rows[t] += table_rows(text, t)
    ct, near = {r["entry"]: r for r in rows["creature_template"]}, collections.defaultdict(list)
    for r in rows["creature"]:
        d = math.dist(spawn[2:4], (r["position_x"], r["position_y"]))
        t = ct.get(r["id"])
        if t and d < NEAR and r["id"] != spawn[1]:
            near[t["name"], r["id"], t["faction"], t["minlevel"], t["npcflag"]].append(round(d))
    for k, d in sorted(near.items(), key=lambda q: min(q[1]))[:14]:
        print("      %-34s %6d faction %-4d level %d%s: %d within %d yd, next %d" % (*k[:4], " npcflag %d" % k[4] if k[4] else "", len(d), NEAR, min(d)))


def main():
    bosses = runpy.run_path(O.DATA)["BOSSES"]
    for key, b in bosses.items():
        if sys.argv[1:] and key not in sys.argv[1:]:
            continue
        print("== %s, zone %d" % (b["name"], b["spawns"][0][6]))
        for s in b["spawns"]:
            ground(s)
        around(ZONE[b["spawns"][0][6]], b["spawns"][0])


if __name__ == "__main__":
    main()
