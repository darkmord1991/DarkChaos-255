#!/usr/bin/env python3
"""Floor check of the staged spawns and paths of one zone against the staged server maps and collision files.

    LEGION_STAGE=<stage> python p1_floor_check.py <zone> [--live] [--limit 3.0] [--sql <folder>] [--set server]
                          <zone>  the area id (7334, 7558, 7503, 7541, 7637, hub 7502) or the name of the folder below sql/
    python p1_floor_check.py --source 7558[,7846 ...]      the spawns of HavenCore's dump instead of staged SQL: tells whether
                                                          the maps fit before a zone has any SQL (floor_source_<zone>.*)

--sql   the folder that holds the zone's folder (default <stage>/sql; without LEGION_STAGE the joint one, K:/tmp/legion_step1)
--live  asks the live world database (SELECT only) for the entries that have no template in 02_ and keeps the answer in
        live_entries.json (next to the report); without it such entries count as walkers and are listed in the report
--set   the folder of p1_server_maps.py to check against

Reads   <stage>/sql/<zone>/02_templates.sql, 04_spawns.sql, 08_smartai.sql               (never writes there)
        K:/tmp/legion_step1/servermaps/server/{maps,vmaps}   always these                (p1_server_maps.py)
Writes  floor_<zone>.csv   every point: nearest floor, distance, water, class
        floor_<zone>.txt   the points off by more than the limit, by class
        into <stage>/floor when LEGION_STAGE is set, else into K:/tmp/legion_step1/servermaps

A floor is the terrain (holes left out) or any model triangle that is not steeper than 72 degrees. Not known here:
gameobjects with collision (ships, bridges, platforms placed as objects) - a point on one of those shows as floating.
"""
import argparse
import collections
import csv
import glob
import json
import os
import sqlite3
import struct
import subprocess
import sys
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..", "..", "Uldum", "tools")))
from sqlrows_lite import table_rows  # noqa: E402

JOINT = "K:/tmp/legion_step1"
STAGE = os.environ.get("LEGION_STAGE", JOINT).replace("\\", "/").rstrip("/")
OUT = JOINT + "/servermaps" if STAGE.lower() == JOINT.lower() else STAGE + "/floor"
SRV = JOINT + "/servermaps/server"
FOLDERS = {"7334": "Azsuna", "7558": "Valsharah", "7503": "Highmountain", "7541": "Stormheim", "7637": "Suramar", "7502": "Dalaran"}
MAP = 1220
GRID = 533.3333333
MID = 32 * GRID
# entries the staged spawns take from the live world database (checked there 2026-12-23): name, class or object type
LIVE_NPC = {17213: ("Broom", "walker"), 31889: ("Grizzly Squirrel", "walker"), 64782: ("Bandicoon", "walker"),
            64806: ("Rapana Whelk", "walker"), 23837: ("ELM General Purpose Bunny", "trigger"),
            24021: ("ELM General Purpose Bunny (scale x0.01)", "trigger"), 38821: ("Dave's Bunny (Sessile)", "trigger"),
            41200: ("Generic Bunny - PRK", "trigger"), 55370: ("General Purpose Bunny ZTO", "trigger")}
LIVE_GO = {1684: ("Blacksmith's Anvil", 8), 1685: ("Forge", 8), 181600: ("Rune", 5), 186746: ("Blue Ground Rune", 5),
           186747: ("Icy Rune", 5), 190228: ("Cannon - 0.50", 5), 276234: ("Riverbud", 3), 276236: ("Star Moss", 3),
           276621: ("Rich Monelite Deposit", 3), 276622: ("Rich Storm Silver Deposit", 3),
           276623: ("Rich Platinum Deposit", 3)}
LIVE_FILES = [JOINT + "/servermaps/live_entries.json", OUT + "/live_entries.json"]    # more of them; the last file is written
HOST = ["ssh", "-o", "BatchMode=yes", "wowcore@192.168.178.175", "nice mysql -N -B acore_world"]
SOURCE = "file:K:/tmp/legion_step0/db/bfa.sqlite?mode=ro"
MIN_NZ = 0.3                                    # cos of the steepest triangle that counts as a floor


# ---- terrain (GridTerrainData.cpp) -----------------------------------------------------------------------------------
class Tile:
    def __init__(self, path):
        d = open(path, "rb").read()
        h = struct.unpack_from("<11I", d, 0)
        a, g, q, ho, hs = h[3], h[5], h[7], h[9], h[10]
        fl, ga = struct.unpack_from("<HH", d, a + 4)
        self.area = np.full(256, ga) if fl & 1 else np.frombuffer(d, "<u2", 256, a + 8)
        _, fl, lo, hi = struct.unpack_from("<IIff", d, g)
        o, n9, n8 = g + 16, 129 * 129, 128 * 128
        if fl & 1:
            self.v9 = np.full((129, 129), lo)
            self.v8 = np.full((128, 128), lo)
        else:
            t, m = ("<u2", (hi - lo) / 65535) if fl & 2 else ("u1", (hi - lo) / 255) if fl & 4 else ("<f4", None)
            size = np.dtype(t).itemsize
            v9 = np.frombuffer(d, t, n9, o).astype(float)
            v8 = np.frombuffer(d, t, n8, o + n9 * size).astype(float)
            self.v9 = (v9 if m is None else v9 * m + lo).reshape(129, 129)
            self.v8 = (v8 if m is None else v8 * m + lo).reshape(128, 128)
        self.holes = np.frombuffer(d, "<u2", 256, ho) if hs else None
        self.liq = None
        if q:
            _, lf, gf, gt, ox, oy, w, hh, lev = struct.unpack_from("<IBBHBBBBf", d, q)
            o = q + 16
            flags = None
            if not lf & 1:
                flags = np.frombuffer(d, "u1", 256, o + 512)
                o += 768
            grid = None if lf & 2 else np.frombuffer(d, "<f4", w * hh, o).reshape(hh, w)
            self.liq = (gf, flags, ox, oy, w, hh, lev, grid)

    def at(self, x, y):
        """(terrain height or None in a hole, water level or None, area id)"""
        fx, fy = 128 * (32 - x / GRID), 128 * (32 - y / GRID)
        xi, yi = int(fx), int(fy)
        fx, fy = fx - xi, fy - yi
        xi, yi = xi & 127, yi & 127
        area = int(self.area[(xi // 8) * 16 + yi // 8])
        water = None
        if self.liq:
            gf, flags, ox, oy, w, hh, lev, grid = self.liq
            f = gf if flags is None else int(flags[(xi // 8) * 16 + yi // 8])
            lx, ly = xi - oy, yi - ox
            if f and 0 <= lx < hh and 0 <= ly < w:
                water = lev if grid is None else float(grid[lx, ly])
                if water <= -499:                    # the extractor's value for a cell without liquid
                    water = None
        if self.holes is not None:
            m = int(self.holes[(xi // 8) * 16 + yi // 8])
            if m & (0x1111 << (yi % 8 // 2)) & (0xF << (4 * (xi % 8 // 2))):
                return None, water, area
        v9, h5 = self.v9, 2 * self.v8[xi, yi]
        h1, h2, h3, h4 = v9[xi, yi], v9[xi + 1, yi], v9[xi, yi + 1], v9[xi + 1, yi + 1]
        if fx + fy < 1:
            a, b, c = (h2 - h1, h5 - h1 - h2, h1) if fx > fy else (h5 - h1 - h3, h3 - h1, h1)
        else:
            a, b, c = (h2 + h4 - h5, h4 - h2, h5 - h4) if fx > fy else (h4 - h3, h3 + h4 - h5, h5 - h4)
        return float(a * fx + b * fy + c), water, area


# ---- collision models ------------------------------------------------------------------------------------------------
def instances():
    out = {}
    for f in sorted(glob.glob("%s/vmaps/%03d_*.vmtile" % (SRV, MAP))):
        b = open(f, "rb").read()
        n, = struct.unpack_from("<I", b, 8)
        o = 12
        for _ in range(n):
            fl, _adt, uid = struct.unpack_from("<IHI", b, o)
            v = struct.unpack_from("<7f", b, o + 10)
            o += 38 + (24 if fl & 4 else 0)
            nl, = struct.unpack_from("<I", b, o)
            name = b[o + 4:o + 4 + nl].decode("latin-1") + ".vmo"
            if "\0" in name:                              # a prop of a building whose list says .mdx: the server's file has no .vmo
                name = name[:name.index("\0")]
            o += 8 + nl
            out[uid, name] = v
    return out


def model(path):
    """triangles (n,3,3) of one .vmo in model space"""
    b = open(path, "rb").read()
    o = 20
    if b[o:o + 4] != b"GMOD":
        return np.zeros((0, 3, 3))
    n, = struct.unpack_from("<I", b, o + 4)
    o += 8
    res = []
    for _ in range(n):
        o += 32
        assert b[o:o + 4] == b"VERT", path
        c, = struct.unpack_from("<I", b, o + 8)
        o += 12
        if not c:
            continue
        v = np.frombuffer(b, "<f4", 3 * c, o).reshape(-1, 3).astype(float)
        o += 12 * c
        assert b[o:o + 4] == b"TRIM", path
        c, = struct.unpack_from("<I", b, o + 8)
        o += 12
        t = np.frombuffer(b, "<u4", 3 * c, o).reshape(-1, 3)
        o += 12 * c
        assert b[o:o + 4] == b"MBIH", path
        o += 28
        c, = struct.unpack_from("<I", b, o)
        o += 4 + 4 * c
        c, = struct.unpack_from("<I", b, o)
        o += 4 + 4 * c
        assert b[o:o + 4] == b"LIQU", path
        o += 8 + struct.unpack_from("<I", b, o + 4)[0]
        res.append(v[t])
    return np.concatenate(res) if res else np.zeros((0, 3, 3))


def rotation(rx, ry, rz):
    (p, y, r) = np.radians([rx, ry, rz])
    cy, sy, cp, sp, cr, sr = np.cos(y), np.sin(y), np.cos(p), np.sin(p), np.cos(r), np.sin(r)
    return np.array([[cy, -sy, 0], [sy, cy, 0], [0, 0, 1]]) @ np.array([[cp, 0, sp], [0, 1, 0], [-sp, 0, cp]]) \
        @ np.array([[1, 0, 0], [0, cr, -sr], [0, sr, cr]])


def model_floors(P):
    """per point the list of (z, model) of every floor triangle over or under it"""
    hits = [[] for _ in P]
    cache = {}
    order = np.argsort(P[:, 0])
    xs = P[order, 0]
    for (_uid, name), v in instances().items():
        if name not in cache:
            t = model(SRV + "/vmaps/" + name)
            cache[name] = (t, float(np.sqrt((t ** 2).sum(-1)).max()) if len(t) else 0.0)
        tri, rad = cache[name]
        if not len(tri):
            continue
        cx, cy, rad = MID - v[0], MID - v[1], rad * v[6]
        near = order[np.searchsorted(xs, cx - rad):np.searchsorted(xs, cx + rad)]
        near = near[np.abs(P[near, 1] - cy) <= rad]
        if not len(near):
            continue
        w = tri @ rotation(*v[3:6]).T * v[6] + np.array(v[:3])
        w[..., 0], w[..., 1] = MID - w[..., 0], MID - w[..., 1]
        n = np.cross(w[:, 1] - w[:, 0], w[:, 2] - w[:, 0])
        ln = np.sqrt((n ** 2).sum(1))
        w = w[np.abs(n[:, 2]) > MIN_NZ * np.maximum(ln, 1e-9)]
        if not len(w):
            continue
        a, b, c = w[:, 0], w[:, 1], w[:, 2]
        lo, hi = w.min(1), w.max(1)
        d = (b[:, 1] - c[:, 1]) * (a[:, 0] - c[:, 0]) + (c[:, 0] - b[:, 0]) * (a[:, 1] - c[:, 1])
        for i in near:
            x, y = P[i, 0], P[i, 1]
            k = np.nonzero((lo[:, 0] <= x) & (hi[:, 0] >= x) & (lo[:, 1] <= y) & (hi[:, 1] >= y) & (np.abs(d) > 1e-6))[0]
            if not len(k):
                continue
            A, B, C, D = a[k], b[k], c[k], d[k]
            u = ((B[:, 1] - C[:, 1]) * (x - C[:, 0]) + (C[:, 0] - B[:, 0]) * (y - C[:, 1])) / D
            t = ((C[:, 1] - A[:, 1]) * (x - C[:, 0]) + (A[:, 0] - C[:, 0]) * (y - C[:, 1])) / D
            ok = (u >= -1e-4) & (t >= -1e-4) & (u + t <= 1.0001)
            z = u * A[:, 2] + t * B[:, 2] + (1 - u - t) * C[:, 2]
            hits[i] += [(float(q), name.removesuffix(".vmo")) for q in z[ok]]
    return hits


# ---- the staged rows -------------------------------------------------------------------------------------------------
def live_entries():
    for f in LIVE_FILES:
        if not os.path.exists(f):
            continue
        with open(f, encoding="utf-8") as fh:
            d = json.load(fh)
        for k, to in (("npc", LIVE_NPC), ("go", LIVE_GO)):
            for e, v in d[k].items():
                to.setdefault(int(e), tuple(v))


def ask_live(unknown):
    """name and class of the entries the staged spawns take from the live database; one small SELECT"""
    npc, go = (sorted(e for k, e in unknown if k == w) for w in ("creature", "gameobject"))
    q = []
    if npc:
        q.append("SELECT 'npc', t.entry, t.name, IF(t.flags_extra & 128, 'trigger', IF(IFNULL(m.Flight, 0), 'flyer', "
                 "IF(IFNULL(m.Ground, 1) = 0 AND m.Swim, 'swim-only', 'walker'))) FROM creature_template t LEFT JOIN "
                 "creature_template_movement m ON m.CreatureId = t.entry WHERE t.entry IN (%s);" % ",".join(map(str, npc)))
    if go:
        q.append("SELECT 'go', entry, name, type FROM gameobject_template WHERE entry IN (%s);" % ",".join(map(str, go)))
    if not q:
        return
    out = subprocess.run(HOST, input="\n".join(q).encode(), stdout=subprocess.PIPE, check=True).stdout.decode("utf-8")
    d = {"npc": {}, "go": {}}
    if os.path.exists(LIVE_FILES[-1]):
        with open(LIVE_FILES[-1], encoding="utf-8") as fh:
            d = json.load(fh)
    for line in out.splitlines():
        k, e, n, c = line.split("\t")
        d[k][e] = [n, int(c) if k == "go" else c]
    with open(LIVE_FILES[-1], "w", encoding="utf-8") as fh:
        json.dump(d, fh, indent=0, ensure_ascii=False)


def load_source(zones):
    """the same points from the source dump: spawns only; class from the movement tier, "npc" when nothing tells more"""
    db = sqlite3.connect(SOURCE, uri=True)
    q = ",".join(str(int(z)) for z in zones)
    pts = []
    for g, e, n, x, y, z, a, b in db.execute(
            "SELECT c.guid, c.id, t.name, c.position_x, c.position_y, c.position_z, c.areaId, IFNULL(a.bytes1, 0) FROM creature c "
            "LEFT JOIN creature_template t ON t.entry = c.id LEFT JOIN creature_template_addon a ON a.entry = c.id "
            "WHERE c.map = %d AND c.zoneId IN (%s)" % (MAP, q)):
        pts.append(dict(kind="creature", cls="hoverer" if int(b or 0) >> 24 in (2, 3) else "npc", entry=e, name=n or "?", guid=g, pt="",
                        x=x, y=y, z=z, area=a, map=MAP, note=""))
    for g, e, n, t, x, y, z, a in db.execute(
            "SELECT c.guid, c.id, t.name, t.type, c.position_x, c.position_y, c.position_z, c.areaId FROM gameobject c "
            "LEFT JOIN gameobject_template t ON t.entry = c.id WHERE c.map = %d AND c.zoneId IN (%s)" % (MAP, q)):
        pts.append(dict(kind="object", cls="type %s" % t, entry=e, name=n or "?", guid=g, pt="", x=x, y=y, z=z, area=a, map=MAP, note=""))
    return pts, collections.Counter()


def load(zone, sql=STAGE + "/sql"):
    live_entries()
    d = sql + "/" + zone + "/"
    assert os.path.exists(d + "04_spawns.sql"), "no staged spawns: " + d + "04_spawns.sql"
    t2, t4, t8 = (open(d + f, encoding="utf-8").read() if os.path.exists(d + f) else "" for f in ("02_templates.sql", "04_spawns.sql", "08_smartai.sql"))
    ct = {r["entry"]: r for r in table_rows(t2, "creature_template")}
    gt = {r["entry"]: r for r in table_rows(t2, "gameobject_template")}
    mv = {r["CreatureId"]: r for r in table_rows(t2, "creature_template_movement")}
    ta = {r["entry"]: r for r in table_rows(t2, "creature_template_addon")}
    ca = {r["guid"]: r for r in table_rows(t4, "creature_addon")}
    pts, byguid, unknown = [], {}, collections.Counter()
    for e, (n, c) in LIVE_NPC.items():
        ct.setdefault(e, {"name": n, "cls": c})
    for e, (n, c) in LIVE_GO.items():
        gt.setdefault(e, {"name": n, "type": c})

    def creature_class(e, guid):
        m, a = mv.get(e, {}), ca.get(guid) or ta.get(e) or {}
        t = ct.get(e, {})
        if t.get("cls"):
            return t["cls"]
        if int(t.get("flags_extra") or 0) & 0x80:
            return "trigger"
        if m.get("Flight"):
            return "flyer"
        if int(a.get("bytes1") or 0) >> 24 in (2, 3):                   # animation tier hover or fly, no Flight in the template
            return "hoverer"
        if m and not m.get("Ground") and m.get("Swim"):
            return "swim-only"
        return "walker"

    for r in table_rows(t4, "creature"):
        e = r["id"]
        if e not in ct:
            unknown["creature", e] += 1
        c = creature_class(e, r["guid"])
        byguid[r["guid"]] = (e, c)
        pts.append(dict(kind="creature", cls=c, entry=e, name=ct.get(e, {}).get("name", "?"), guid=r["guid"], pt="",
                        x=r["position_x"], y=r["position_y"], z=r["position_z"], area=r["areaId"], map=r["map"],
                        note="wander %s" % r["wander_distance"] if r["wander_distance"] else ""))
    for r in table_rows(t4, "gameobject"):
        e = r["id"]
        if e not in gt:
            unknown["gameobject", e] += 1
        pts.append(dict(kind="object", cls="type %s" % gt.get(e, {}).get("type", "?"), entry=e,
                        name=gt.get(e, {}).get("name", "?"), guid=r["guid"], pt="", x=r["position_x"], y=r["position_y"],
                        z=r["position_z"], area=r["areaId"], map=r["map"], note=str(r.get("Comment") or "")[:60]))
    for r in table_rows(t4, "waypoint_data"):
        g = r["id"] // 10
        e, c = byguid.get(g, (0, "walker"))
        if r["move_type"] in (2, 3) and c == "walker":                 # land, take off
            c = "flyer"
        pts.append(dict(kind="path", cls=c, entry=e, name=ct.get(e, {}).get("name", "?"), guid=g, pt=r["point"],
                        x=r["position_x"], y=r["position_y"], z=r["position_z"], area=None, map=MAP, note=""))
    for r in table_rows(t8, "waypoints"):
        e = r["entry"] if r["entry"] in ct else r["entry"] // 100
        pts.append(dict(kind="smartpath", cls=creature_class(e, 0), entry=e, name=ct.get(e, {}).get("name", "?"),
                        guid=r["entry"], pt=r["pointid"], x=r["position_x"], y=r["position_y"], z=r["position_z"],
                        area=None, map=MAP, note=str(r.get("point_comment") or "")[:60]))
    return pts, unknown


def main():
    global SRV
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("zone", nargs="?", default="Azsuna")
    ap.add_argument("--limit", type=float, default=3.0)
    ap.add_argument("--sql", default=STAGE + "/sql")
    ap.add_argument("--live", action="store_true")
    ap.add_argument("--set", default="server")
    ap.add_argument("--source")
    a = ap.parse_args()
    SRV = JOINT + "/servermaps/" + a.set
    a.zone = FOLDERS.get(a.zone, a.zone)
    os.makedirs(OUT, exist_ok=True)
    print("stage %s, server maps %s of %s" % (STAGE, SRV, time.strftime("%m-%d %H:%M", time.localtime(os.path.getmtime(SRV + "/vmaps/%d.vmtree" % MAP)))))
    if a.source:
        a.zone = "source_" + a.source.split(",")[0]
        pts, unknown = load_source(a.source.split(","))
    else:
        pts, unknown = load(a.zone, a.sql)
        if unknown and a.live:
            ask_live(unknown)
            pts, unknown = load(a.zone, a.sql)
    tiles = {}
    for p in glob.glob("%s/maps/%d????.map" % (SRV, MAP)):
        n = os.path.basename(p)[len(str(MAP)):-4]
        tiles[int(n[:2]), int(n[2:])] = Tile(p)
    P = np.array([[p["x"], p["y"], p["z"]] for p in pts], float)
    hits = model_floors(P)
    for p, h in zip(pts, hits):
        t = tiles.get((int(32 - p["x"] / GRID), int(32 - p["y"] / GRID))) if p["map"] == MAP else None
        p.update(terrain=None, water=None, garea=None, floor=None, off=None, on="", tile=bool(t))
        if not t:
            continue
        p["terrain"], p["water"], p["garea"] = t.at(p["x"], p["y"])
        f = [(z, n) for z, n in h] + ([(p["terrain"], "terrain")] if p["terrain"] is not None else [])
        if f:
            p["floor"], p["on"] = min(f, key=lambda q: abs(q[0] - p["z"]))
            p["off"] = p["z"] - p["floor"]
    out = OUT + "/floor_" + a.zone
    keys = ["kind", "cls", "entry", "name", "guid", "pt", "x", "y", "z", "terrain", "floor", "on", "off", "water", "area", "garea", "tile", "note"]
    with open(out + ".csv", "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, keys)
        w.writeheader()
        for p in pts:
            w.writerow({k: ("" if p[k] is None else round(p[k], 2) if isinstance(p[k], float) else p[k]) for k in keys})

    def state(p):
        if not p["tile"]:
            return "outside the tiles"
        if p["off"] is None:
            return "no floor at all"
        if abs(p["off"]) <= a.limit:
            return "ok"
        if p["water"] is not None and p["off"] > 0 and p["z"] <= p["water"] + 1.5:
            return "in water"
        return "above" if p["off"] > 0 else "below"

    tab = collections.Counter()
    for p in pts:
        p["state"] = state(p)
        tab[p["kind"], p["cls"], p["state"]] += 1
    lines = ["Floor check of %s: %d points, limit %.1f yd" % (a.zone, len(pts), a.limit), ""]
    states = ["ok", "in water", "above", "below", "no floor at all", "outside the tiles"]
    lines.append("%-10s %-10s " % ("kind", "class") + " ".join("%17s" % s for s in states))
    for k in sorted({q[:2] for q in tab}):
        lines.append("%-10s %-10s " % k + " ".join("%17d" % tab[k + (s,)] for s in states))
    if unknown:
        lines += ["", "entries without a template in 02_: " + ", ".join("%s %s x%d" % (*k, v) for k, v in sorted(unknown.items()))]
    for s in states[2:]:
        sel = [p for p in pts if p["state"] == s]
        lines += ["", "== %s: %d" % (s, len(sel))]
        for p in sorted(sel, key=lambda p: (p["kind"], p["cls"], p["entry"], p["guid"], p["pt"] or 0)):
            lines.append("%-9s %-8s %6d %-34s guid %-9s %-4s (%.1f, %.1f, %.1f) %s" % (
                p["kind"], p["cls"], p["entry"], str(p["name"])[:34], p["guid"], p["pt"], p["x"], p["y"], p["z"],
                "floor %.1f (%s) off %+.1f%s" % (p["floor"], p["on"][:40], p["off"], "" if p["water"] is None else " water %.1f" % p["water"])
                if p["floor"] is not None else ""))
    dry = collections.defaultdict(list)
    for p in pts:
        if p["cls"] == "swim-only" and p["kind"] == "creature" and p["tile"]:
            dry[p["entry"], p["name"]].append(p["water"] is None or p["water"] < p["z"] - 1)
    lines += ["", "== swim-only templates (Ground 0, Swim 1) with spawns on dry ground: entry, dry of all"]
    lines += ["%6d %-40s %d of %d" % (*k, sum(v), len(v)) for k, v in sorted(dry.items(), key=lambda q: -sum(q[1])) if any(v)]
    diff = [p for p in pts if p["area"] is not None and p["garea"] is not None and p["area"] != p["garea"]]
    lines += ["", "== staged areaId differs from the terrain's: %d" % len(diff)]
    c = collections.Counter((p["area"], p["garea"]) for p in diff)
    lines += ["area %s in the SQL, %s in the terrain: %d" % (*k, n) for k, n in c.most_common(40)]
    with open(out + ".txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("\n".join(lines[:lines.index("", 3)]))
    print("written", out + ".txt / .csv")


if __name__ == "__main__":
    main()
