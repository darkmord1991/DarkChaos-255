#!/usr/bin/env python3
"""Broken Isles (map 1220): flight points and flight lines. STAGE ONLY, about 20 seconds.

    python w_taxi.py

Writes K:/tmp/legion_step3/world/
  map_rows/TaxiNodes.csv, TaxiPath.csv, TaxiPathNode.csv (+ check/*.dbc)    only the new rows, ids behind our highest
  sql/W03_flight_masters.sql (+ _revert)    masters the zone import could not bring, and those of our own two points
  taxi.md                                   nodes, mounts, own lines with their clearance, checks

Nodes: Legion's public points of map 1220 (Flags 1 = shown to the Alliance, 2 = to the Horde, no condition), plus Trueshot Lodge
and the Dreamgrove (class halls in Legion; open country here, their flight masters are imported). Left out: the "Quest Path"
nodes, the pick-up points of the flight whistle and Acherus. Two points of our own stand on the city side of Suramar.
Lines: Blizzard's way points as they are. A line of an own point follows Blizzard's nearest line and leaves it with a climb or
descent of its own, which is tested against terrain and buildings.
Every pair Blizzard links directly is one line; the client chains them. Fares like our other maps: at most 2,000 copper.
"""
import json
import math
from collections import Counter, defaultdict

import numpy as np

import w_common as C

MR = C.MR
CLASS_HALLS = {1760, 1815}
OWN = [("The Waning Crescent, Suramar", 424.0, 4030.0), ("The Grand Promenade, Suramar", 1284.0, 4393.0)]
CRESCENT, PROMENADE = -1, -2
DAL, MER, THICKET = 1774, 1858, 1879
# line of an own point: (from, to, Blizzard's line it uses, first and last way point it may join or leave at, "join" or "leave")
OWN_LINES = [(CRESCENT, DAL, 5990, 7, 11, "join"), (DAL, CRESCENT, 5989, 2, 6, "leave"),
             (CRESCENT, THICKET, 5989, 6, 9, "join"), (THICKET, CRESCENT, 5990, 4, 7, "leave"),
             (CRESCENT, MER, 5856, 6, 10, "join"), (MER, CRESCENT, 5857, 4, 8, "leave"),
             (PROMENADE, MER, 5981, 6, 10, "join"), (MER, PROMENADE, 5982, 2, 6, "leave"),
             (PROMENADE, THICKET, 5982, 6, 10, "join"), (THICKET, PROMENADE, 5981, 2, 6, "leave"),
             (PROMENADE, DAL, 5857, 5, 9, "join"), (DAL, PROMENADE, 5856, 4, 8, "leave"),
             (CRESCENT, PROMENADE, None, 0, 0, "arc"), (PROMENADE, CRESCENT, None, 0, 0, "arc")]
STEEP = 1.6                                  # height won per yard of way, at most (one in ten of Blizzard's lines here is steeper)
FREE = 6.0                                   # yards over everything below, outside the first and last 30 yards
# Legion's mounts that we have no creature for -> the nearest look that is there (template: staged with the zones, or stock)
MOUNT = {31694: 31694, 27179: 27179, 27491: 27491, 541: 541, 3837: 3837, 111675: 111675, 114718: 114718, 113833: 113833,
         109682: 109682, 117083: 3837, 117082: 3837, 54271: 3837, 99257: 113833, 69067: 541, 109680: 27179, 69066: 2224,
         57156: 541, 98937: 109682, 0: 0}
FARE = (50, 2000)
SEND_TAXI = 123
# flight masters of Legion the fullest source lacks: node -> (entry, name, faction, x, y, z, o, template that lends row and look)
# positions from Reforged's spawns (Hafr Fjall: Argus')
MASTERS = {1615: (90639, "Stagtamer Maliana", 35, 1411.44, 7142.12, 61.42, 3.42, 93447),
           1778: (100559, "Lassa Skymane", 2785, 3896.98, 3501.42, 800.49, 3.37, 97868),
           1855: (111314, "Visser the Scalekeeper", 35, 4764.16, -180.46, 17.03, 4.25, 98161),
           1860: (111418, "Trainee Starwhisper", 35, -1801.61, 6421.05, 178.75, 4.01, 108888),
           1861: (110971, "Adept Jena Moonrath", 35, -227.23, 7734.89, 139.27, 3.09, 111624),
           1863: (111420, "Fluga the Scalekeeper", 35, 1800.12, 1809.34, 298.34, 2.64, 98161)}
OWN_MASTER = 111675                          # Ancient Cloudwing, the flight master of Meredil and the Crimson Thicket
GUID = 5716180                               # hand-made spawns of the world layer: 5,716,000-169 healers, 180-199 these


def spline(pts, step=8.0):
    """points every ~8 yards of the Catmull-Rom curve the client flies"""
    p = np.array([pts[0]] + list(pts) + [pts[-1]], float)
    out = []
    for i in range(1, len(p) - 2):
        a, b, c, d = p[i - 1:i + 3]
        n = max(2, int(np.linalg.norm(c - b) / step))
        for t in np.arange(n) / n:
            out.append(0.5 * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t ** 3))
    return np.array(out + [p[-2]])


def gates(hub):
    """turning points around a square: none, or 75 / 140 yards out and 110 up, in eight directions"""
    return [None] + [np.array(hub) + np.array([r * math.cos(w), r * math.sin(w), 110.0]) for r in (75, 140) for w in np.arange(8) * math.pi / 4]


def climb(hub, top):
    """way points on the straight way from a hub (or its gate) to a point of a line"""
    hub, top = np.array(hub, float), np.array(top, float)
    n = max(2, int(np.linalg.norm(top[:2] - hub[:2]) / 80))
    return [hub + (top - hub) * t for t in np.arange(n) / n]


class Roofs:
    """the highest thing (terrain, water, building) in cells of 6 yards over the country our own lines cross; kept in scratch/roofs.npy.
    A rasterised roof: every triangle is sampled at 3 yards, so a thin spire is not missed."""
    X0, X1, Y0, Y1, CELL = -1100.0, 2500.0, 2500.0, 5300.0, 6.0

    def __init__(self, ground):
        f = C.KEEP + "/roofs.npy"
        if C.os.path.exists(f) and C.os.path.getmtime(f) > max(C.os.path.getmtime(p) for p in C.glob.glob(C.FC.SRV + "/vmaps/1220_*.vmtile")):
            self.top = np.load(f)
            return
        nx, ny = int((self.X1 - self.X0) / self.CELL), int((self.Y1 - self.Y0) / self.CELL)
        self.top = np.full((nx, ny), -500.0)
        for i in range(nx):
            for j in range(ny):
                x, y = self.X0 + (i + 0.5) * self.CELL, self.Y0 + (j + 0.5) * self.CELL
                t = ground.tile(x, y)
                if t:
                    g, w, _a = t.at(x, y)
                    self.top[i, j] = max(-500.0 if g is None else g, -500.0 if w is None else w)
        cache = {}
        for (_uid, name), v in C.FC.instances().items():
            if name not in cache:
                t = C.FC.model(C.FC.SRV + "/vmaps/" + name + ".vmo")
                cache[name] = (t, float(np.sqrt((t ** 2).sum(-1)).max()) if len(t) else 0.0)
            tri, rad = cache[name]
            cx, cy, rad = C.FC.MID - v[0], C.FC.MID - v[1], rad * v[6]
            if not len(tri) or cx + rad < self.X0 or cx - rad > self.X1 or cy + rad < self.Y0 or cy - rad > self.Y1:
                continue
            w = tri @ C.FC.rotation(*v[3:6]).T * v[6] + np.array(v[:3])
            w[..., 0], w[..., 1] = C.FC.MID - w[..., 0], C.FC.MID - w[..., 1]
            size = np.maximum(np.linalg.norm(w[:, 1] - w[:, 0], axis=1), np.linalg.norm(w[:, 2] - w[:, 0], axis=1))
            for n in (1, 2, 4, 8, 16, 32, 64, 128):
                part = w[(size <= 3 * n) & (size > (0 if n == 1 else 1.5 * n))] if n < 128 else w[size > 192]
                if not len(part):
                    continue
                for i in range(n + 1):
                    for j in range(n + 1 - i):
                        q = part[:, 0] + (part[:, 1] - part[:, 0]) * (i / n) + (part[:, 2] - part[:, 0]) * (j / n)
                        gx, gy = ((q[:, 0] - self.X0) / self.CELL).astype(int), ((q[:, 1] - self.Y0) / self.CELL).astype(int)
                        ok = (q[:, 0] >= self.X0) & (q[:, 1] >= self.Y0) & (gx < nx) & (gy < ny)
                        np.maximum.at(self.top, (gx[ok], gy[ok]), q[ok, 2])
        np.save(f, self.top)

    def free(self, pts):
        """(smallest free height, where) of the curve, over its cell and the eight around, away from its two ends"""
        s = spline(pts, 4.0)
        s = np.array([q for q in s if math.dist(q[:2], pts[0][:2]) > 30 and math.dist(q[:2], pts[-1][:2]) > 30])
        s = s[(s[:, 0] > self.X0 + 12) & (s[:, 0] < self.X1 - 12) & (s[:, 1] > self.Y0 + 12) & (s[:, 1] < self.Y1 - 12)]
        i, j = ((s[:, 0] - self.X0) / self.CELL).astype(int), ((s[:, 1] - self.Y0) / self.CELL).astype(int)
        top = np.max([self.top[i + a, j + b] for a in (-1, 0, 1) for b in (-1, 0, 1)], axis=0)
        k = int(np.argmin(s[:, 2] - top))
        return float(s[k, 2] - top[k]), tuple(np.round(s[k]))


def main():
    ground, zones, md = C.Ground(), C.zones(), []
    all_nodes = {int(r["ID"]): r for r in C.wago("TaxiNodes") if int(r["ContinentID"]) == C.MAP}
    pub = [i for i, r in sorted(all_nodes.items()) if int(r["Flags"]) & 3 and (r["ConditionID"] == "0" or i in CLASS_HALLS)]
    legs = {}
    for p in C.wago("TaxiPath"):
        a, b = int(p["FromTaxiNode"]), int(p["ToTaxiNode"])
        if a in all_nodes and b in all_nodes:
            legs[int(p["ID"])] = (a, b, int(p["Cost"]))
    way = defaultdict(list)
    for r in C.wago("TaxiPathNode"):
        if int(r["PathID"]) in legs:
            assert int(r["ContinentID"]) == C.MAP and r["Flags"] == r["Delay"] == "0" or legs[int(r["PathID"])][0] not in pub, r
            way[int(r["PathID"])].append((int(r["NodeIndex"]), float(r["Loc_0"]), float(r["Loc_1"]), float(r["Loc_2"])))
    for v in way.values():
        v.sort()
        assert [q[0] for q in v] == list(range(len(v)))

    # ---- nodes
    have = {t: MR.ours(t) for t in ("TaxiNodes", "TaxiPath", "TaxiPathNode")}
    top = {t: max(int(r[0]) for r in have[t][2]) for t in have}
    spots = ground.look([(x, y, 60.0) for _n, x, y in OWN])
    own_pos = {}
    for k, ((_n, x, y), g) in zip((CRESCENT, PROMENADE), zip(OWN, spots)):
        z = [z for z, _m in g["floors"] if z > -20]
        assert max(z) - min(z) < 2, ("a roof over the own point", g["floors"])
        own_pos[k] = (x, y, max(z for z, _m in g["floors"]))
    new_id = {n: top["TaxiNodes"] + 1 + i for i, n in enumerate(pub + [CRESCENT, PROMENADE])}
    pos = {i: tuple(float(all_nodes[i]["Pos_%d" % k]) for k in range(3)) for i in pub}
    pos.update(own_pos)
    live = {int(r[0]): r[1:] for r in C.live("SELECT t.entry, t.name, m.CreatureDisplayID FROM creature_template t JOIN creature_template_model m "
                                             "ON m.CreatureID = t.entry WHERE t.entry IN (%s)" % ", ".join(str(m) for m in sorted(set(MOUNT.values())) if m))}
    models = {r["CreatureID"] for r in zones["creature_template_model"]}
    mounts, rows = {}, []
    for i, k in new_id.items():
        if i > 0:
            f, m = int(all_nodes[i]["Flags"]), [int(all_nodes[i]["MountCreatureID_%d" % s]) for s in (0, 1)]   # 0 = Horde, 1 = Alliance
            mounts[i] = (MOUNT[m[0]] if f & 2 else 0, MOUNT[m[1]] if f & 1 else 0)
            name = all_nodes[i]["Name_lang"].replace(" (Druids Only)", "")
        else:
            mounts[i], name = (111675, 111675), OWN[-i - 1][0]
        assert any(mounts[i]) and all(m == 0 or m in live or m in models for m in mounts[i]), (i, mounts[i])
        rows.append(MR.make(have["TaxiNodes"][1], ID=k, ContinentID=C.MAP, X="%.4f" % pos[i][0], Y="%.4f" % pos[i][1], Z="%.4f" % pos[i][2],
                            Name_Lang_enUS=name, Name_Lang_Mask="16712190", MountCreatureID_1=mounts[i][0], MountCreatureID_2=mounts[i][1]))
    names = {i: r[have["TaxiNodes"][1].index("Name_Lang_enUS")] for i, r in zip(new_id, rows)}

    # ---- lines
    def sides(i):
        return {s for s in (0, 1) if mounts[i][s]}

    lines, crossed = [], []
    for p, (a, b, cost) in sorted(legs.items()):
        if a in new_id and b in new_id:
            if sides(a) & sides(b):
                lines.append((a, b, min(max(cost, FARE[0]), FARE[1]), [q[1:] for q in way[p]]))
            else:
                crossed.append((names[a], names[b]))
    md += ["## Our own lines", "", "| From | To | Blizzard's line, joined or left at | smallest height over the ground and roofs | steepest | yards |", "|---|---|---|---|---|---|"]
    tries = []                                  # (own line, what it does, way points, those of our own part)
    for n, (a, b, p, lo, hi, how) in enumerate(OWN_LINES):
        if how == "arc":
            s, e = np.array(pos[a]), np.array(pos[b])
            for g1 in gates(s):
                for g2 in gates(e):
                    mid = [] if g1 is None or g2 is None else [(g1 + g2) / 2 + np.array([0, 0, 60.0])]
                    pts = [s] + [g for g in (g1, *mid, g2) if g is not None] + [e]
                    tries.append((n, "own line", pts, pts))
            continue
        assert legs[p][0 if how == "leave" else 1] == (a if how == "leave" else b), (a, b, p)
        v = [np.array(q[1:]) for q in way[p]]
        hub = np.array(pos[a if how == "join" else b])
        for k in range(lo, hi + 1):
            for g in gates(hub):
                c = climb(hub, v[k]) if g is None else [hub, g] + climb(g, v[k])[1:]
                tries.append((n, "%s -> %s, way point %d of %d%s" % (
                    all_nodes[legs[p][0]]["Name_lang"].split(",")[0], all_nodes[legs[p][1]]["Name_lang"].split(",")[0], k, len(v) - 1,
                    "" if g is None else ", turn at %d, %d" % tuple(g[:2])), *((c + v[k:], c + v[k:k + 2]) if how == "join" else (v[:k + 1] + c[::-1], v[k - 1:k + 1] + c[::-1]))))
    roofs, fit, seen = Roofs(ground), {}, defaultdict(list)
    for n, what, pts, mine in tries:                  # the shortest one that is gentle and free
        steps = np.diff(spline(mine), axis=0)
        flat = np.linalg.norm(steps[:, :2], axis=1)
        steep = float(np.max(np.abs(steps[:, 2]) / np.maximum(flat, 1e-6)))
        length = float(np.linalg.norm(np.diff(np.array(pts)[:, :2], axis=0), axis=1).sum())
        height, where = roofs.free(mine)
        seen[n].append((round(steep, 2), round(height), what))
        if steep <= STEEP and height >= FREE and (n not in fit or length < fit[n][0]):
            fit[n] = (length, steep, what, pts, height, where)
    for n, (a, b, *_x) in enumerate(OWN_LINES):
        assert n in fit, ("no free way", names[a], names[b], sorted(seen[n], key=lambda t: -t[1])[:12])
        length, steep, what, pts, height, where = fit[n]
        lines.append((a, b, FARE[1], [tuple(q) for q in pts]))
        md.append("| %s | %s | %s | %.0f yd at %s | %.2f | %.0f |" % (names[a], names[b], what, height, "%d, %d, %d" % where, steep, length))
    assert len({(a, b) for a, b, *_x in lines}) == len(lines), "a pair twice"
    paths, points = [], []
    pid, nid = top["TaxiPath"], top["TaxiPathNode"]
    for a, b, cost, pts in lines:
        pid += 1
        paths.append(MR.make(have["TaxiPath"][1], ID=pid, FromTaxiNode=new_id[a], ToTaxiNode=new_id[b], Cost=cost))
        for k, q in enumerate(pts):
            nid += 1
            points.append(MR.make(have["TaxiPathNode"][1], ID=nid, PathID=pid, NodeIndex=k, ContinentID=C.MAP, LocX="%.4f" % q[0], LocY="%.4f" % q[1], LocZ="%.4f" % q[2]))
    # flights a spell of the zones starts (the ley portals of Zarkhenar ...): Legion's line numbers, because the spells name them.
    # Their points carry no mount, so no flight master ever offers them.
    _b, h, sp = MR.read(C.STAGE + "/client_rows/Spell.csv")
    eff = [(h.index("Effect_%d" % n), h.index("EffectMiscValue_%d" % n)) for n in (1, 2, 3)]
    flights = {int(r[m]): int(r[0]) for r in sp for e, m in eff if r[e] == str(SEND_TAXI)}
    ours = {int(r[0]) for r in have["TaxiPath"][2]}
    events = {r["PathID"] for r in C.wago("TaxiPathNode") if int(r["PathID"]) in flights and (r["ArrivalEventID"] != "0" or r["DepartureEventID"] != "0")}
    spell_lines = []
    HALLS = {202752: "flight to the hunters' hall; only a menu line that does not exist casts it",      # class halls are left out
             215597: "Dalaran to Valdisdall, a menu line that does not exist", 229829: "Black Rook Hold, nobody casts it"}
    for p, spell in sorted(flights.items()):
        if p in ours:
            continue
        if spell in HALLS:
            continue
        assert p in legs, ("a spell flies a line that is not on this map", spell, p)
        for i in {legs[p][0], legs[p][1]} - set(new_id):
            new_id[i] = max(new_id.values()) + 1
            q = [float(all_nodes[i]["Pos_%d" % k]) for k in range(3)]
            rows.append(MR.make(have["TaxiNodes"][1], ID=new_id[i], ContinentID=C.MAP, X="%.4f" % q[0], Y="%.4f" % q[1], Z="%.4f" % q[2],
                                Name_Lang_enUS=all_nodes[i]["Name_lang"], Name_Lang_Mask="16712190"))
        paths.append(MR.make(have["TaxiPath"][1], ID=p, FromTaxiNode=new_id[legs[p][0]], ToTaxiNode=new_id[legs[p][1]], Cost=0))
        for r in sorted((r for r in C.wago("TaxiPathNode") if int(r["PathID"]) == p), key=lambda r: int(r["NodeIndex"])):
            nid += 1
            points.append(MR.make(have["TaxiPathNode"][1], ID=nid, PathID=p, NodeIndex=r["NodeIndex"], ContinentID=C.MAP, LocX="%.4f" % float(r["Loc_0"]),
                                  LocY="%.4f" % float(r["Loc_1"]), LocZ="%.4f" % float(r["Loc_2"]), Flags=r["Flags"], Delay=r["Delay"]))
        spell_lines.append("%d (spell %d%s)" % (p, spell, ", its events are left out" if str(p) in events else ""))
    # points the shared table holds already (they are in the test client) keep their numbers; the rest fills up around them
    released = {int(r[0]) for r in paths}
    kept = {(int(r[1]), int(r[2])): int(r[0]) for r in MR.read(MR.LC.REPO + "/Custom/CSV DBC/TaxiPathNode.csv")[2] if int(r[1]) in released}
    taken, nid = set(kept.values()), top["TaxiPathNode"]
    for r in points:
        i = kept.get((int(r[1]), int(r[2])))
        while i is None:
            nid += 1
            i = nid if nid not in taken else None
        r[0] = str(i)
    assert len({r[0] for r in points}) == len(points), "a point number twice"
    points.sort(key=lambda r: (int(r[1]), int(r[2])))
    new = {"TaxiNodes": rows, "TaxiPath": sorted(paths, key=lambda r: int(r[0])), "TaxiPathNode": points}

    # ---- checks
    checks = []
    for t, r in new.items():
        MR.write("%s/map_rows/%s.csv" % (C.WORLD, t), have[t][0], have[t][1], r)
        n_old, n_new = MR.compile_check(t, have[t][1], r, order=(lambda q: (int(q[1]), int(q[2]))) if t == "TaxiPathNode" else None)
        ids = {int(x[0]) for x in r}
        for d in (MR.LC.REPO + "/Custom/DBCs", MR.LC.SERVER_DBC):
            assert not ids & MR.dbc_ids("%s/%s.dbc" % (d, t), t), ("ids taken", t, d)
        checks.append("%s: %d new rows, ids %d-%d; compiled and read back, the %d old rows unchanged" % (t, len(r), min(ids), max(ids), n_old))
    keys = [(int(r[1]), int(r[2])) for r in have["TaxiPathNode"][2]]
    assert keys == sorted(keys) and not {k[0] for k in keys} & {int(r[0]) for r in paths}, "TaxiPathNode"
    assert max(new_id.values()) <= 1024, "beyond the server's taxi mask"
    for side, label in ((0, "Horde"), (1, "Alliance")):
        mine = {i for i in names if mounts[i][side]}
        nxt = defaultdict(set)
        for a, b, *_x in lines:
            if a in mine and b in mine:
                nxt[a].add(b)
        for start in mine:
            seen, todo = {start}, [start]
            while todo:
                for b in nxt[todo.pop()] - seen:
                    seen.add(b)
                    todo.append(b)
            assert seen == mine, (label, names[start], [names[i] for i in mine - seen])
        checks.append("%s: %d points, %d lines, every point reaches every other" % (label, len(mine), sum(len(v) for v in nxt.values())))
    ends = [(math.dist(pts[0], pos[a]), math.dist(pts[-1], pos[b])) for a, b, _c, pts in lines]
    checks.append("lines begin at most %.0f and end at most %.0f yards from their point" % (max(e[0] for e in ends), max(e[1] for e in ends)))
    curve = np.concatenate([spline(pts, 25.0) for *_x, pts in lines])
    under = off = 0
    for q in curve:
        t = ground.tile(q[0], q[1])
        if t is None:
            off += 1
            continue
        g = t.at(q[0], q[1])[0]
        under += g is not None and q[2] < g - 1
    checks.append("all lines: %d points of the curves tested, %d outside the tiles, %d under the terrain" % (len(curve), off, under))
    box = next(r for r in C.staged("WorldMapContinent"))
    outside = [names[i] for i, p in pos.items() if not (float(box["TaxiMinX"]) < p[0] < float(box["TaxiMaxX"]) and float(box["TaxiMinY"]) < p[1] < float(box["TaxiMaxY"]))]
    assert not outside, ("not on the flight map", outside)
    checks.append("all points lie on the picture of the flight map")
    _b, h, sp = MR.read(MR.LC.CSV_DIR + "/Spell.csv")
    eff = [(h.index("Effect_%d" % n), h.index("EffectMiscValue_%d" % n)) for n in (1, 2, 3)]
    wrong = {(int(r[0]), int(r[m])) for r in sp for e, m in eff if r[e] == str(SEND_TAXI)} - {(v, k) for k, v in flights.items()}
    assert not {int(r[0]) for r in paths} & {p for _s, p in wrong}, "one of our spells flies a new line"
    checks.append("lines that a spell of the zones flies, with Legion's number: %s. They stand between older numbers: TaxiPathNode has to be "
                  "merged in the order of PathID and NodeIndex" % (", ".join(spell_lines) or "none"))

    # ---- flight masters
    sql = C.Sql("W03_flight_masters", ["Broken Isles: flight masters the zone import could not bring, and the masters of our own two points.",
                                       "Written by tools/w_taxi.py. After the zones' 02_ and 04_ files (their templates and looks are used).",
                                       "Needs the staged TaxiNodes, TaxiPath and TaxiPathNode rows on the server and in the clients."])
    tpl, tm, spawn = [], [], []
    like = zones["creature"][0]
    for n, (node, m) in enumerate(sorted(MASTERS.items())):
        e, name, faction, x, y, z, o, lender = m
        assert e not in zones["creature_template"], ("the import has it now", e)
        tpl.append(dict(zones["creature_template"][lender], entry=e, name=name, subname="Flight Master", faction=faction, npcflag=C.FLIGHTMASTER, gossip_menu_id=0, lootid=0,
                        AIName="", ScriptName=""))
        look = [r for r in zones["creature_template_model"] if r["CreatureID"] == lender]
        tm += [{k: v for k, v in dict(r, CreatureID=e).items() if k != "_zone"} for r in look]
        spawn.append((e, x, y, z, o, "flight master of %s" % names[node]))
    for k in (CRESCENT, PROMENADE):
        x, y, z = pos[k]
        spawn.append((OWN_MASTER, x + 3, y + 3, z, 3.9, "flight master of %s" % names[k]))
    taken = C.live("SELECT entry FROM creature_template WHERE entry IN (%s)" % ", ".join(str(r["entry"]) for r in tpl))
    assert not taken, ("entries taken live", taken)
    cre = []
    for n, ((e, x, y, z, o, why), g) in enumerate(zip(spawn, ground.look([s[1:4] for s in spawn]))):
        assert g and abs(g["off"]) < 1.5, (why, g and g["off"])
        zone = next(int(r["ParentAreaID"]) or int(r["ID"]) for r in C.staged("AreaTable") if int(r["ID"]) == g["area"])
        cre.append({k: v for k, v in dict(like, guid=GUID + n, id=e, map=C.MAP, zoneId=zone, areaId=g["area"], position_x=x, position_y=y, position_z=round(g["floor"] + 0.05, 3),
                                          orientation=o, wander_distance=0, MovementType=0, curhealth=1, curmana=0, equipment_id=0, phaseMask=1, spawnMask=1,
                                          spawntimesecs=300, VerifiedBuild=0, Comment="BI-WORLD " + why).items() if k != "_zone"})
    assert not C.live("SELECT guid FROM creature WHERE guid BETWEEN 5716000 AND 5716199") and not [r for r in zones["creature"] if 5716000 <= r["guid"] < 5716200]
    sql.put("creature_template", "entry", tpl)
    sql.put("creature_template_model", ["CreatureID", "Idx"], tm)
    sql.put("creature", "guid", cre)
    sql.write()

    # the node a master hands out: the nearest one of the player's side (ObjectMgr::GetNearestTaxiNode)
    flag = {e: int(t["npcflag"] or 0) for e, t in zones["creature_template"].items()}
    flag.update({t["entry"]: C.FLIGHTMASTER for t in tpl})
    masters = [r for r in zones["creature"] + cre if flag.get(r["id"], 0) & C.FLIGHTMASTER and r["map"] == C.MAP]
    far, served = [], set()
    for r in masters:
        p = (r["position_x"], r["position_y"], r["position_z"])
        for side in (0, 1):
            i = min((i for i in names if mounts[i][side]), key=lambda i: math.dist(pos[i], p))
            if math.dist(pos[i], p) > 15:
                far.append("%s (%d) for the %s: %s, %d yd away" % ((zones["creature_template"].get(r["id"]) or {}).get("name"), r["id"], ("Horde", "Alliance")[side],
                                                                names[i], math.dist(pos[i], p)))
            else:
                served.add(i)
    checks.append("%d flight masters; points without one: %s" % (len(masters), ", ".join(sorted(names[i] for i in names if i not in served)) or "none"))
    md = ["# Flight points of the Broken Isles", "", "Written by tools/w_taxi.py.", ""] + ["- " + c for c in checks] + \
        ["- lines between a point of the Horde and one of the Alliance, left out: %d" % len(crossed), "",
         "A master hands out the nearest point of the player's side. Masters whose point belongs to the other side (they are hostile to that side):", ""] + \
        ["- " + f for f in far] + [""] + md + ["", "## Points", "", "| Id | Name | Horde | Alliance | Legion |", "|---|---|---|---|---|"] + \
        ["| %d | %s | %s | %s | %s |" % (new_id[i], names[i], mounts[i][0] or "-", mounts[i][1] or "-", i if i > 0 else "own") for i in names]
    looks = Counter((int(all_nodes[i]["MountCreatureID_%d" % s]), mounts[i][s]) for i in pub for s in (0, 1) if mounts[i][s])
    md += ["", "## Mounts we have no look for, and what flies instead", ""] + ["- Legion %d -> %d: %d uses" % (a, b, n) for (a, b), n in looks.items() if a != b]
    with open(C.WORLD + "/taxi.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("\n".join(md[:24 + len(far) + 16]))


if __name__ == "__main__":
    main()
