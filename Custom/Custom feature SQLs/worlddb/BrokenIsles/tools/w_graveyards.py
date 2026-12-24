#!/usr/bin/env python3
"""Broken Isles (map 1220): graveyards, whom they serve, spirit healers. STAGE ONLY, about 15 seconds.

    python w_graveyards.py

Writes K:/tmp/legion_step3/world/sql/W04_graveyards.sql (+ _revert) and graveyards.md.

Yards keep Legion's ids (WorldSafeLocs; free here). A yard is taken when Argus' or the bfa core's dump links it to a zone of the
map; both agree on the sides (Argus: conditions of type 27, bfa: its Faction column). The many other points of that table are exits
of quests and class halls. Healers (entry 6491) come from the bfa dump, one per yard; a yard without one gets a healer beside it.
Checks: every yard and healer on the floor of the staged server maps; then the server's own choice (area links, then zone links,
nearest yard of the player's side) is replayed for every cell of the terrain and both sides.
"""
import json
import math
import sqlite3
from collections import Counter, defaultdict

import numpy as np

import w_common as C

ZONES = [7334, 7503, 7541, 7558, 7637, 7543, 7578, 7502, 8392]
SEAS = [7656, 8445, 8600]
HOLD, HOLD_YARD = 7679, 5046                 # the Ebon Hold: only Reforged links its yard, and nobody but a flyer gets there
NOT_HERE = {5687}                            # exit of the Emerald Nightmare
GUID = 5716000                               # 5,716,000-5,716,169; the rest up to -199: w_taxi.py and w_places.py
HEALER = 6491
SIDES = {469: "Alliance", 67: "Horde", 0: "both"}


def db(name):
    c = sqlite3.connect("file:K:/tmp/legion_step0/db/%s.sqlite?mode=ro" % name, uri=True)
    c.row_factory = sqlite3.Row
    return c


def main():
    ground = C.Ground()
    areas = {int(r["ID"]): r for r in C.staged("AreaTable")}
    zone_of = lambda a: int(areas[a]["ParentAreaID"]) or a  # noqa: E731
    bfa, argus = db("bfa"), db("argus")
    locs = {r["ID"]: r for r in bfa.execute("SELECT * FROM world_safe_locs WHERE MapID = 1220")}
    links = defaultdict(lambda: defaultdict(dict))
    for r in bfa.execute("SELECT * FROM graveyard_zone"):
        if r["ID"] in locs:
            links[r["ID"]][r["GhostZone"]]["bfa"] = r["Faction"]
    side = {(r["SourceGroup"], r["SourceEntry"]): r["ConditionValue1"] for r in argus.execute(
        "SELECT * FROM conditions WHERE SourceTypeOrReferenceId = 27 AND ConditionTypeOrReference = 6")}
    for r in argus.execute("SELECT * FROM graveyard_zone"):
        if r["ID"] in locs:
            links[r["ID"]][r["GhostZone"]]["argus"] = side.get((r["GhostZone"], r["ID"]), 0)
    yards, differ = {}, []
    for y, zs in sorted(links.items()):
        if y in NOT_HERE:
            continue
        for z, who in zs.items():
            # Argus and bfa also hang seven yards of Highmountain on Azsuna: a yard belongs to the zone it stands in
            if z not in ZONES:
                continue
            here = ground.tile(locs[y]["LocX"], locs[y]["LocY"]).at(locs[y]["LocX"], locs[y]["LocY"])[2]
            if z not in (DAL := (7502, 8392)) and zone_of(here) != z and not (z == 7334 and zone_of(here) in SEAS):
                continue
            if len(set(who.values())) > 1:
                differ.append((y, z, dict(who)))
            yards.setdefault(y, {})[z] = who.get("argus", who.get("bfa"))
    yards[HOLD_YARD] = {HOLD: 0}
    missing = [z for z in ZONES if not any(z in v for v in yards.values())]
    assert not missing, ("a zone without a yard", missing)

    # the seas: every yard that is the nearest one for some cell of them
    cells = []
    for t, v in json.load(open(C.MR.CENSUS))["tiles"].items():
        tx, ty = map(int, t.split("_"))
        for k, a in enumerate(v["area"]):
            i, j = k // 16, k % 16
            cells.append((C.FC.GRID * (32 - ty) - (i + 0.5) * C.FC.GRID / 16, C.FC.GRID * (32 - tx) - (j + 0.5) * C.FC.GRID / 16, v["top"][k], a))
    P, A = np.array([c[:3] for c in cells]), np.array([c[3] for c in cells])
    Z = np.array([zone_of(a) for a in A])
    ids = sorted(yards)
    pos = np.array([[locs[y][k] for k in ("LocX", "LocY", "LocZ")] for y in ids])
    open_to_all = [n for n, y in enumerate(ids) if set(yards[y].values()) == {0} and not set(yards[y]) & {7502, 8392, HOLD}]
    for s in SEAS:
        q = P[Z == s]
        d = ((q[:, None, :2] - pos[None, open_to_all, :2]) ** 2).sum(2)
        for n in sorted(set(d.argmin(1))):
            yards[ids[open_to_all[n]]][s] = 0

    # ---- healers
    spawns = [r for r in bfa.execute("SELECT * FROM creature WHERE map = 1220 AND id = %d" % HEALER)]
    look = ground.look(pos)
    healers, notes = [], []
    for n, (y, p, g) in enumerate(zip(ids, pos, look)):
        near = [r for r in spawns if math.dist((r["position_x"], r["position_y"], r["position_z"]), p) < 45]
        if near:
            r = min(near, key=lambda r: math.dist((r["position_x"], r["position_y"], r["position_z"]), p))
            healers.append([y, r["position_x"], r["position_y"], r["position_z"], r["orientation"], "bfa"])
        else:
            o = locs[y]["Facing"]
            healers.append([y, p[0] + 4 * math.cos(math.radians(o)), p[1] + 4 * math.sin(math.radians(o)), p[2], (math.radians(o) + math.pi) % (2 * math.pi), "beside the yard"])
        if g["off"] is None or abs(g["off"]) > 2:
            notes.append("yard %d %s: %.1f yd over the nearest floor" % (y, locs[y]["Comment"], g["off"] if g["off"] is not None else 999))
    for h, g in zip(healers, ground.look([h[1:4] for h in healers])):
        if h[5] != "bfa":
            h[3] = g["floor"]
        elif g["off"] is None or abs(g["off"]) > 3:
            notes.append("healer of %d %s: %.1f yd over the nearest floor (%s)" % (h[0], locs[h[0]]["Comment"], g["off"] if g["off"] is not None else 999, g["on"]))
        h.append(g["area"])

    # ---- live and staged ids
    taken = C.live("SELECT ID, Comment FROM game_graveyard WHERE ID IN (%s)" % ", ".join(map(str, ids)))
    assert not taken, ("yard ids taken", taken)
    assert not C.live("SELECT ID, GhostZone FROM graveyard_zone WHERE GhostZone IN (%s)" % ", ".join(map(str, ZONES + SEAS + [HOLD]))), "links there already"
    assert not C.live("SELECT guid FROM creature WHERE guid BETWEEN 5716000 AND 5716199")
    old = [r for r in C.zones()["creature"] if r["id"] == HEALER]
    assert not old, ("the zone import brings healers of its own", len(old))
    assert len(ids) <= 170

    # ---- replay
    where = defaultdict(list)
    for n, y in enumerate(ids):
        for z, f in yards[y].items():
            where[z].append((n, f))
    table, worst = [], []
    for z in ZONES + [HOLD] + SEAS:
        m = np.nonzero(Z == z)[0]
        if not len(m):
            continue
        row = [areas[z]["AreaName_Lang_enUS"], len(where[z])]
        for team in (469, 67):
            mine = [n for n, f in where[z] if f in (0, team)]
            assert mine, (z, SIDES[team], "has no yard")
            d = np.sqrt(((P[m][:, None, :] - pos[None, mine]) ** 2).sum(2)).min(1)
            land = P[m][:, 2] > 0
            row += [len(mine), "%d" % np.median(d[land]) if land.any() else "-", "%d" % d[land].max() if land.any() else "-"]
            if land.any() and z not in SEAS:
                k = m[land][d[land].argmax()]
                worst.append("%s, %s: farthest land cell %d, %d in %s, %d yd" % (row[0], SIDES[team], P[k][0], P[k][1], areas[A[k]]["AreaName_Lang_enUS"], d[land].max()))
        table.append(row)

    # ---- SQL
    sql = C.Sql("W04_graveyards", ["Broken Isles (map 1220): graveyards with Legion's ids, whom they serve, spirit healers.",
                                   "Written by tools/w_graveyards.py. Faction 469 = Alliance, 67 = Horde, 0 = both.",
                                   "Needs the staged AreaTable rows on the server (GhostZone is checked against them at the start)."])
    sql.put("game_graveyard", "ID", [{"ID": y, "Map": C.MAP, "x": locs[y]["LocX"], "y": locs[y]["LocY"], "z": round(float(locs[y]["LocZ"]), 3),
                                      "Comment": "Broken Isles - " + locs[y]["Comment"].replace("7.0 ", "").replace("Broken Isles: ", "")} for y in ids])
    sql.put("graveyard_zone", ["ID", "GhostZone"], [{"ID": y, "GhostZone": z, "Faction": f, "Comment": "%s - %s" % (
        areas[z]["AreaName_Lang_enUS"], locs[y]["Comment"].replace("7.0 ", ""))} for y in ids for z, f in sorted(yards[y].items())])
    like = C.zones()["creature"][0]
    sql.put("creature", "guid", [{k: v for k, v in dict(like, guid=GUID + n, id=HEALER, map=C.MAP, zoneId=zone_of(h[6]), areaId=h[6], position_x=h[1], position_y=h[2],
                                                      position_z=round(h[3], 3), orientation=h[4], wander_distance=0, MovementType=0, curhealth=1, curmana=0, equipment_id=0,
                                                      phaseMask=1, spawnMask=1, spawntimesecs=300, VerifiedBuild=0,
                                                      Comment="BI-WORLD spirit healer of graveyard %d" % h[0]).items() if k != "_zone"} for n, h in enumerate(healers)])
    sql.write()
    md = ["# Graveyards of the Broken Isles", "", "Written by tools/w_graveyards.py.", "",
          "%d yards, %d links, %d healers (%d from the bfa dump, %d put beside a yard that had none)." % (
              len(ids), sum(len(v) for v in yards.values()), len(healers), sum(h[5] == "bfa" for h in healers), sum(h[5] != "bfa" for h in healers)),
          "Sides: %s. Argus and bfa name different sides: %s." % (dict(Counter(SIDES[f] for v in yards.values() for f in v.values())), differ or "never"), "",
          "| Zone | yards | Alliance: usable | median way | longest | Horde: usable | median way | longest |", "|---|---|---|---|---|---|---|---|"]
    md += ["| " + " | ".join(str(x) for x in r) + " |" for r in table]
    md += ["", "Ways in yards, straight, from every land cell (33 yd) to the yard the server picks.", ""] + ["- " + w for w in worst] + ["", "Notes:", ""] + ["- " + n for n in notes or ["none"]]
    with open(C.WORLD + "/graveyards.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("\n".join(md))


if __name__ == "__main__":
    main()
