#!/usr/bin/env python3
"""Broken Isles (map 1220): inns, rest areas and mailboxes. STAGE ONLY, about 90 seconds.

    python w_places.py

Writes K:/tmp/legion_step3/world/sql/W05_inns_mailboxes.sql and W06_own_mailboxes.sql (each with _revert), map_rows/AreaTrigger.csv
(client rows; they go behind the last row of map 1220's run, see below) and places.md.

Rest. A player rests (1) in a city zone (Dalaran), (2) in an area whose AreaTable row has a rest flag (p1_map_rows.py copies Legion's
flags; a house is such an area through WMOAreaTable) or (3) in an area trigger of `areatrigger_tavern`. Every innkeeper of the five
zones' staged spawns that (1) and (2) do not cover for a side it serves gets a trigger of ours: a turned box around a house up to
HOUSE yards, else a ball of CAMP yards around the innkeeper. Illidari Stand has Legion's own (Argus' areatrigger 231).
The client reports a trigger only when its AreaTrigger.dbc has it, and reads one map's rows as one run (memory areatrigger-dbc-must-
be-map-sorted): the rows of map 1220 have to stand together behind those of the lower maps.

Mailboxes. W05 has the ones a dump knows and no zone's staged spawns have (Dalaran's are the Dalaran helper's). No source has more.
W06 has OWN ones: one for each inn that still has none within NEAR yards, on free floor beside the innkeeper.
"""
import glob
import json
import math
import os
import struct

import numpy as np

import w_common as C
import h_floor

FC, MR = C.FC, C.MR
IDS = 11100                                  # areatrigger ids (live up to 10606, instances 10700-11059)
GUID = 5716000                               # gameobject guids -199: free of objects (that block's creatures are healers)
HOUSE, CAMP, NEAR = 55.0, 15.0, 80.0
LEGION_SHAPE = {89639: ((-62.13, 7000.73, 19.81), 15.0)}
REST = {1: 0x800000, 0: 0x400000}            # side (1 Alliance, 0 Horde) -> AreaTable flag
SIDE_NAME = {6: "both", 2: "Alliance", 4: "Horde"}
CITY = 7502
STAGED_LOOK = {e: (142109, "look 35502 is not staged: the stock night elf mailbox") for e in (251831, 266418)}      # entry -> stock entry instead
OWN = {"Valsharah": 142109, "Azsuna": 255795, "Highmountain": 260302, "Stormheim": 266466, "Suramar": 257977}   # look of own ones
DAL = "K:/tmp/legion_step3/dalaran/stage/sql"


def groups(path):
    """[(group id, triangles)] of a .vmo in model space, and its root id"""
    b = open(path, "rb").read()
    root, = struct.unpack_from("<I", b, 16)
    o, out = 20, []
    if b[o:o + 4] != b"GMOD":
        return root, out
    n, = struct.unpack_from("<I", b, o + 4)
    o += 8
    for _ in range(n):
        gid = MR.WA.s32(struct.unpack_from("<I", b, o + 28)[0])
        o += 32
        c, = struct.unpack_from("<I", b, o + 8)
        o += 12
        if not c:
            continue
        v = np.frombuffer(b, "<f4", 3 * c, o).reshape(-1, 3).astype(float)
        o += 12 * c
        c, = struct.unpack_from("<I", b, o + 8)
        o += 12
        t = np.frombuffer(b, "<u4", 3 * c, o).reshape(-1, 3)
        o += 12 * c + 28
        c, = struct.unpack_from("<I", b, o)
        o += 4 + 4 * c
        c, = struct.unpack_from("<I", b, o)
        o += 4 + 4 * c
        o += 8 + struct.unpack_from("<I", b, o + 4)[0]
        out.append((gid, v[t]))
    return root, out


def buildings():
    """[(name, name set, (x, y, z, rx, ry, rz, scale), box of the bounds)] of the WMOs on the map"""
    out = {}
    for f in sorted(glob.glob("%s/vmaps/%03d_*.vmtile" % (FC.SRV, C.MAP))):
        b = open(f, "rb").read()
        n, = struct.unpack_from("<I", b, 8)
        o = 12
        for _ in range(n):
            fl, ns, uid = struct.unpack_from("<IHI", b, o)
            v = struct.unpack_from("<7f", b, o + 10)
            bound = struct.unpack_from("<6f", b, o + 38) if fl & 4 else None
            o += 38 + (24 if fl & 4 else 0)
            nl, = struct.unpack_from("<I", b, o)
            name = b[o + 4:o + 4 + nl].decode("latin-1").rstrip("\0")
            o += 8 + nl
            if not fl & MR.WA.MOD_M2:
                out[uid, name] = (name, ns, v, bound)
    return list(out.values())


class Houses:
    def __init__(self):
        self.all, self.models = buildings(), {}
        self.area = {}
        for r in C.staged("WMOAreaTable"):
            self.area[int(r["WMOID"]), int(r["NameSetID"]), MR.WA.s32(r["WMOGroupID"])] = int(r["AreaTableID"])
        _b, h, have = MR.ours("WMOAreaTable")
        for r in have:
            self.area.setdefault((MR.WA.s32(r[1]), MR.WA.s32(r[2]), MR.WA.s32(r[3])), int(r[h.index("AreaTableID")]))

    def at(self, p):
        """the building under p: (name, area id of the group or None, box (centre, length, width, height, yaw)), None outside"""
        best = None
        for name, ns, v, bound in self.all:
            q = FC.MID - p[0], FC.MID - p[1]
            if bound and not all(bound[k] <= q[k] <= bound[k + 3] for k in (0, 1)):
                continue
            if name not in self.models:
                root, g = groups("%s/vmaps/%s.vmo" % (FC.SRV, name))
                self.models[name] = root, g, max((float(np.sqrt((t ** 2).sum(-1)).max()) for _i, t in g if len(t)), default=0)
            root, g, rad = self.models[name]
            if math.dist((FC.MID - v[0], FC.MID - v[1]), p[:2]) > rad * v[6]:
                continue
            R = FC.rotation(*v[3:6])
            for gid, t in g:
                w = t @ R.T * v[6] + np.array(v[:3])
                w[..., 0], w[..., 1] = FC.MID - w[..., 0], FC.MID - w[..., 1]
                for z in under(w, p[0], p[1]):
                    if p[2] - 3 <= z <= p[2] + 1.0 and (best is None or z > best[0]):
                        best = z, name, ns, root, gid, v, R
        if best is None:
            return None
        _z, name, ns, root, gid, v, R = best
        pts = np.concatenate([t.reshape(-1, 3) for _i, t in self.models[name][1]]) * v[6]
        lo, hi = pts.min(0), pts.max(0)
        c = R @ ((lo + hi) / 2) + np.array(v[:3])
        # model x axis in the world: the world mirrors both axes, so the direction turns by 180 degrees (a box does not care)
        yaw = math.atan2(R[1, 0], R[0, 0]) % math.pi
        level = abs(R[2, 2]) > 0.99
        box = ((FC.MID - c[0], FC.MID - c[1], c[2]), *(hi - lo), yaw) if level else None
        return name, self.area.get((root, ns, gid)), box


def under(w, x, y):
    n = np.cross(w[:, 1] - w[:, 0], w[:, 2] - w[:, 0])
    w = w[np.abs(n[:, 2]) > FC.MIN_NZ * np.maximum(np.sqrt((n ** 2).sum(1)), 1e-9)]
    if not len(w):
        return []
    a, b, c = w[:, 0], w[:, 1], w[:, 2]
    d = (b[:, 1] - c[:, 1]) * (a[:, 0] - c[:, 0]) + (c[:, 0] - b[:, 0]) * (a[:, 1] - c[:, 1])
    ok = np.abs(d) > 1e-6
    a, b, c, d = a[ok], b[ok], c[ok], d[ok]
    u = ((b[:, 1] - c[:, 1]) * (x - c[:, 0]) + (c[:, 0] - b[:, 0]) * (y - c[:, 1])) / d
    t = ((c[:, 1] - a[:, 1]) * (x - c[:, 0]) + (a[:, 0] - c[:, 0]) * (y - c[:, 1])) / d
    k = (u >= -1e-4) & (t >= -1e-4) & (u + t <= 1.0001)
    return (u * a[:, 2] + t * b[:, 2] + (1 - u - t) * c[:, 2])[k]


def in_box(p, at, length, width, height, yaw, delta=0.0):
    """WorldObject::IsWithinBox"""
    s, c = math.sin(-yaw), math.cos(-yaw)
    dx, dy = p[0] - at[0], p[1] - at[1]
    x, y = dx * c - dy * s, dy * c + dx * s
    return abs(x) <= length / 2 + delta and abs(y) <= width / 2 + delta and abs(p[2] - at[2]) <= height / 2 + delta


def sides():
    """faction template -> mask of the sides that are not its enemies (2 Alliance, 4 Horde); our row first, else Legion's"""
    _b, h, have = MR.ours("FactionTemplate")
    out = {int(r["ID"]): 6 & ~int(r["EnemyGroup"]) for r in C.wago("FactionTemplate")}
    out.update((int(r[0]), 6 & ~int(r[h.index("EnemyGroup")])) for r in have)
    return out


def dalaran(table):
    out = []
    for f in sorted(glob.glob(DAL + "/Dalaran*/04_spawns.sql")):
        out += C.table_rows(open(f, encoding="utf-8").read(), table)
    return out


def main():
    xyz = lambda r: tuple(float(r[k]) for k in ("position_x", "position_y", "position_z"))  # noqa: E731
    Z, houses, side = C.zones(), Houses(), sides()
    T, GT = Z["creature_template"], Z["gameobject_template"]
    areas = {int(r["ID"]): r for r in C.staged("AreaTable")}
    ground = C.Ground()
    keepers = [c for c in Z["creature"] if int(T.get(c["id"], {"npcflag": 0})["npcflag"]) & C.INNKEEPER]
    looks = ground.look([xyz(c) for c in keepers])
    lines, trig, tavern, rows, faults = [], [], [], [], []
    _b, header, have = MR.ours("AreaTrigger")
    for c, l in sorted(zip(keepers, looks), key=lambda q: (q[0]["_zone"], q[0]["guid"])):
        t, p = T[c["id"]], xyz(c)
        serve = side[int(t["faction"])]
        h = houses.at(p)
        area = h[1] if h and h[1] else l["area"]
        flags = int(areas[area]["Flags"])
        rests = sum(m for s, m in ((1, 2), (0, 4)) if flags & REST[s])
        need = serve & ~rests
        name = "%s - %s" % (areas[area]["AreaName_Lang_enUS"], t["name"])
        if not serve:
            faults.append((c["guid"], t["name"], "enemy of both sides", t["faction"]))
            continue
        if not need:
            lines.append((c, t, area, SIDE_NAME[serve], "area flag", ""))
            continue
        i = IDS + len(trig)
        if c["id"] in LEGION_SHAPE:
            (x, y, z), rad = LEGION_SHAPE[c["id"]]
            shape, how = (x, y, z, rad, 0, 0, 0, 0), "Legion's ball, %.0f yards" % rad
        elif h and h[2] and max(h[2][1:4]) <= HOUSE:
            at, a, b, hh, yaw = h[2]
            shape, how = (*at, 0, a, b, hh, yaw), "box %.0f x %.0f x %.0f around the house" % (a, b, hh)
            assert in_box(p, at, a, b, hh, yaw), ("the innkeeper is not in the box", name)
        else:
            shape, how = (*p, CAMP, 0, 0, 0, 0), "ball of %.0f yards" % CAMP
        shape = [round(float(v), 4) for v in shape]
        trig.append(dict(zip(("entry", "map", "x", "y", "z", "radius", "length", "width", "height", "orientation"), [i, C.MAP] + shape)))
        tavern.append({"id": i, "name": "DC1220 - " + name, "faction": need})
        rows.append(MR.make(header, ID=i, ContinentID=C.MAP, **dict(zip(header[2:], ["%g" % v for v in shape]))))
        lines.append((c, t, area, SIDE_NAME[serve], how, i))
    assert not faults, faults

    # ---- mailboxes
    box = {e for e, g in GT.items() if int(g["type"]) == 19}
    here = [xyz(g) for g in Z["gameobject"] if g["id"] in box]
    dgo = dalaran("gameobject")
    known = {int(r[0]) for r in C.live("SELECT entry FROM gameobject_template WHERE type = 19")}
    dal = [xyz(g) for g in dgo if g["id"] in known]
    found, tpl = [], {}
    for n in ("bfa", "reforged", "argus"):
        d = MR.LC.Db(n)
        t19 = {r["entry"]: r for r in d.q("SELECT * FROM gameobject_template WHERE type = 19")}
        for r in d.q("SELECT * FROM gameobject WHERE map = 1220 AND id IN (%s)" % ",".join(map(str, t19))):
            p = xyz(r)
            at = ground.tile(p[0], p[1]).at(p[0], p[1])[2]
            zone = int(areas[at]["ParentAreaID"]) or at
            if zone in (CITY, 8392) or p[2] > 600 and math.dist(p[:2], (-850, 4473)) < 400:
                continue
            if min(math.dist(p, q) for q in here + [f[0] for f in found]) < 15:
                continue
            e = STAGED_LOOK.get(r["id"], (r["id"], ""))[0]
            if e == r["id"] and e not in GT:
                tpl[e] = {"entry": e, "type": 19, "displayId": t19[e]["displayId"], "name": "Mailbox", "size": t19[e]["size"]}
            found.append((p, float(r["orientation"]), e, n, areas[at]["AreaName_Lang_enUS"], r["id"]))
    own = []
    for c, t, area, _s, _how, _i in lines:
        p = xyz(c)
        near = min(math.dist(p, q) for q in here + [f[0] for f in found] + [o[0] for o in own])
        if near <= NEAR:
            continue
        FC_SRV, FC_MAP = FC.SRV, FC.MAP
        room = h_floor.Room(C.MAP, p, 22, FC.SRV)
        FC.SRV, FC.MAP = FC_SRV, FC_MAP
        busy = [xyz(q) for q in Z["creature"] + Z["gameobject"] if math.dist(xyz(q), p) < 25]
        spot = None
        for r in (4, 5, 6, 7, 8, 10, 12, 14):
            for k in range(16):
                a = float(c["orientation"]) + math.pi / 2 + k * math.pi / 8
                x, y = p[0] + r * math.cos(a), p[1] + r * math.sin(a)
                z = room.floor(x, y, p[2], 1.0, 1.0)
                if z is None or not room.free(x, y, z, 1.0) or room.hits((p[0], p[1], p[2] + 1.5), (x, y, z + 1.5)):
                    continue
                if any(math.dist((x, y, z), q) < 2.5 for q in busy):
                    continue
                spot = (x, y, z)
                break
            if spot:
                break
        if spot is None:
            faults.append(("no free floor for a mailbox", t["name"]))
            continue
        own.append((spot, math.atan2(p[1] - spot[1], p[0] - spot[0]) % (2 * math.pi), OWN[c["_zone"]], "own", areas[area]["AreaName_Lang_enUS"], t["name"]))
    assert not faults, faults

    def spawns(items, first):
        out = []
        for n, (p, o, e, src, where, what) in enumerate(items):
            t = ground.tile(p[0], p[1]).at(p[0], p[1])[2]
            zone = int(areas[t]["ParentAreaID"]) or t
            out.append({"guid": first + n, "id": e, "map": C.MAP, "zoneId": zone, "areaId": t, "spawnMask": 1, "phaseMask": 1,
                        "position_x": round(p[0], 4), "position_y": round(p[1], 4), "position_z": round(p[2], 4), "orientation": round(o, 4),
                        "rotation0": 0, "rotation1": 0, "rotation2": round(math.sin(o / 2), 6), "rotation3": round(math.cos(o / 2), 6),
                        "spawntimesecs": 180, "animprogress": 255, "state": 1, "ScriptName": "", "VerifiedBuild": None,
                        "Comment": "DC1220 mailbox - %s (%s)" % (where, "own place beside %s" % what if src == "own" else "%s %s" % (src, what))})
        return out

    look = ground.look([f[0] for f in found] + [o[0] for o in own])
    worst = max(abs(q["off"]) for q in look)
    assert worst < 1.5, [(f, q["off"]) for f, q in zip(found + own, look) if abs(q["off"]) >= 1.5]
    # ---- ids
    ids = [r["entry"] for r in trig]
    csv_ids = {int(r[0]) for r in have}
    for d in (MR.LC.REPO + "/Custom/DBCs", MR.LC.SERVER_DBC):
        csv_ids |= MR.dbc_ids(d + "/AreaTrigger.dbc", "AreaTrigger")
    inside = ", ".join(map(str, ids))
    taken = [i for i in ids if i in csv_ids]
    for tb, k in (("areatrigger", "entry"), ("areatrigger_tavern", "id"), ("areatrigger_teleport", "ID"), ("areatrigger_scripts", "entry"),
                  ("areatrigger_involvedrelation", "id")):
        taken += C.live("SELECT %s FROM %s WHERE %s IN (%s)" % (k, tb, k, inside))
    spawn, more = spawns(found, GUID), spawns(own, GUID + 50)
    gs = [r["guid"] for r in spawn + more]
    taken += C.live("SELECT guid FROM gameobject WHERE guid BETWEEN %d AND %d" % (GUID, GUID + 199))
    taken += [g for g in (int(x["guid"]) for x in Z["gameobject"] + dgo) if g in set(gs)]
    for f in glob.glob("K:/tmp/legion_step3/dungeons/*/map_rows/AreaTrigger.csv"):
        import csv
        taken += [(f, r["ID"]) for r in csv.DictReader(open(f, encoding="utf-8-sig", newline="")) if int(r["ID"]) in ids]
    assert not taken, ("ids taken", taken)
    if tpl:
        there = C.live("SELECT entry, type, displayId FROM gameobject_template WHERE entry IN (%s)" % ", ".join(map(str, tpl)))
        assert not there, there
    stock = C.live("SELECT entry, type FROM gameobject_template WHERE entry = 142109")
    assert stock == [["142109", "19"]], stock

    # ---- files
    s = C.Sql("W05_inns_mailboxes", ["Broken Isles (1220): rest areas of the inns, mailboxes that a source knows and no zone has. Built by w_places.py.",
                                    "After the five zones' files (02, 04). The triggers need AreaTrigger.csv's rows in the client, else nobody rests.",
                                    "areatrigger_tavern.faction: 2 Alliance, 4 Horde, 6 both. Restart needed (loaded at the start)."])
    s.put("areatrigger", "entry", trig)
    s.put("areatrigger_tavern", "id", tavern)
    if tpl:
        s.put("gameobject_template", "entry", list(tpl.values()))
    if spawn:
        s.put("gameobject", "guid", spawn)
    s.write()
    s2 = C.Sql("W06_own_mailboxes", ["Broken Isles (1220): OWN mailboxes for inns that have none in any source. Built by w_places.py.",
                                     "Not Legion's: leave the file out if mail at every inn is not wanted. After the zones' files and W05."])
    s2.put("gameobject", "guid", more)
    s2.write()
    MR.write("%s/map_rows/AreaTrigger.csv" % C.WORLD, _b, header, rows)
    # behind the last row of the map, else in front of the first row of a higher map
    run = [k for k, r in enumerate(have) if int(r[1]) == C.MAP] or [min((k for k, r in enumerate(have) if int(r[1]) > C.MAP), default=len(have)) - 1]
    place = {r[0]: k for k, r in enumerate(have)}
    n_old, _n = MR.compile_check("AreaTrigger", header, rows, order=lambda r: place.get(r[0], run[-1] + int(r[0]) / 1e6))
    with open(C.WORLD + "/places.md", "w", encoding="utf-8", newline="\n") as fh:
        w = lambda *x: fh.write("".join(x) + "\n")  # noqa: E731
        w("# Inns, rest areas, mailboxes (w_places.py)", "\n")
        w("| Zone | Innkeeper | Area | Serves | Rest by | Trigger | Mailbox (yards) |\n|---|---|---|---|---|---|---|")
        boxes = here + [f[0] for f in found] + [o[0] for o in own]
        for c, t, area, who, how, i in lines:
            d = min((math.dist(xyz(c), q), k) for k, q in enumerate(boxes))
            src = "zone" if d[1] < len(here) else "W05" if d[1] < len(here) + len(found) else "W06 own"
            w("| %s | %s (%d) | %s %d | %s | %s | %s | %.0f %s |" % (c["_zone"], t["name"], c["id"], areas[area]["AreaName_Lang_enUS"], area, who, how, i, d[0], src))
        w("\nMailboxes: %d in the zones' files, %d in Dalaran's, %d more from sources (W05), %d own (W06); the worst stands %.2f yards off its floor."
          % (len(here), len(dal), len(found), len(own), worst))
        for f in found:
            w("- %s, %s %s: %.1f %.1f %.1f%s" % (f[4], f[3], f[5], *f[0], " (entry %d instead)" % f[2] if f[2] != f[5] else ""))
    print("%d innkeepers, %d by area flags, %d triggers (%d-%d); mailboxes %d staged, %d + %d new; worst floor %.2f; %d old AreaTrigger rows" % (
        len(lines), sum(not q[5] for q in lines), len(trig), ids[0], ids[-1], len(here), len(found), len(own), worst, n_old))
    json.dump({"triggers": ids, "guids": gs}, open(C.WORLD + "/map_rows/places.json", "w"))


if __name__ == "__main__":
    main()
