#!/usr/bin/env python3
"""Broken Isles (map 1220): the ways into and out of the instances, one table and the rows. STAGE ONLY, about 30 seconds.

    python w_doors.py

Source: the instance helpers' own files dungeons/map_<map>.py (TRIGGERS, POINTS, OUTSIDE), so nothing here can differ from what the
instances stage; ids as d_map_rows.py gives them (10700 + 20 x place in d_setup.ORDER). Compared with Legion's data: the enter and
exit triggers of Argus' dump (name "... - Enter") and the exit points of world_safe_locs.
Checks per way in: the box reaches the floor of the staged server maps, the point where the way out ends stands on the floor, outside
the way in (else a player who leaves is sent back in at once), at most FAR yards from it; inside, the arrival is outside the way out.
Writes sql/W07_instance_doors.sql (areatrigger, areatrigger_teleport, graveyard_zone of the instance's zone) + _revert, doors.json
and doors.md. The client rows are in every instance's own map_rows/AreaTrigger.csv. `instance_template` is the instance helpers'.
"""
import ast
import csv
import glob
import json
import math
import os

import w_common as C

FIRST, STEP = 10700, 20
FAR = 110.0                                  # the Vault of the Wardens: 102 yards, Legion's own points
RAIDS = {1520, 1648, 1530, 1676, 1712}
STOCK_GHOSTS = {1651: 3457}                  # map -> zone id whose graveyard links it shares (the stock Karazhan)


def setup_tables():
    """ORDER and INFO of d_setup.py without running it"""
    out = {}
    for n in ast.parse(open(C.HERE + "/d_setup.py", encoding="utf-8").read()).body:
        if isinstance(n, ast.Assign) and getattr(n.targets[0], "id", "") in ("ORDER", "INFO"):
            out[n.targets[0].id] = ast.literal_eval(n.value)
    return out["ORDER"], out["INFO"]


def constants(path):
    out = {}
    for n in ast.parse(open(path, encoding="utf-8").read()).body:
        if isinstance(n, ast.Assign) and hasattr(n.targets[0], "id"):
            try:
                out[n.targets[0].id] = ast.literal_eval(n.value)
            except ValueError:
                pass
    return out


def inside(p, shape, at, delta=0.0):
    """Player::IsInAreaTriggerRadius"""
    if not isinstance(shape, tuple):
        return math.dist(p, at) <= shape + delta
    a, b, h, yaw = shape
    s, c = math.sin(-yaw), math.cos(-yaw)
    dx, dy = p[0] - at[0], p[1] - at[1]
    return abs(dx * c - dy * s) <= a / 2 + delta and abs(dy * c + dx * s) <= b / 2 + delta and abs(p[2] - at[2]) <= h / 2 + delta


def main():
    order, info = setup_tables()
    ground = C.Ground()
    areas = {int(r["ID"]): r["AreaName_Lang_enUS"] for r in C.staged("AreaTable")}
    argus = C.MR.LC.Db("argus")
    legion = [dict(r) for r in argus.q(
        "SELECT a.*, c.Shape, c.ShapeData0 a0, c.ShapeData1 a1, c.ShapeData2 a2 FROM areatrigger a LEFT JOIN areatrigger_create_properties c "
        "ON c.Id = a.AreaTriggerCreatePropertiesId AND c.IsCustom = a.IsCustom")]
    locs = [dict(r) for r in C.MR.LC.Db("bfa").q("SELECT * FROM world_safe_locs")]
    # the yards of W04 and, for the ghosts of an instance, Reforged's links
    text = open(C.SQL_OUT + "/W04_graveyards.sql", encoding="utf-8").read()
    yards = {r["ID"]: r for r in C.table_rows(text, "game_graveyard")}
    side = {}
    for r in C.table_rows(text, "graveyard_zone"):
        side.setdefault(r["ID"], set()).add(r["Faction"])
    ghosts = {}
    ref = C.MR.LC.Db("reforged")
    cols = [r[1] for r in ref.q("PRAGMA table_info(game_graveyard_zone)")]
    for r in ref.q("SELECT * FROM game_graveyard_zone"):
        d = {k.lower(): r[k] for k in cols}
        ghosts.setdefault(d.get("ghost_zone", d.get("ghostzone")), []).append(d["id"])
    trig, tele, ghost, table, faults, missing = [], [], [], [], [], []
    doors = []
    for m in order:
        f = "%s/dungeons/map_%d.py" % (C.HERE, m)
        d = constants(f) if os.path.exists(f) else {}
        by = "the instance"
        if "TRIGGERS" not in d and "OUTSIDE" in d and "arrival" in d.get("POINTS", {}):
            # its helper has not written them yet: Legion's own boxes (half lengths in Argus) in the order all others use
            got = {}
            for what, word, mp in (("way out", "Exit", m), ("way in (on the isles)", "Enter", C.MAP)):
                for q in legion:
                    if q["MapId"] == mp and q["Comment"].strip() == "%s - %s" % (d["NAME"], word) and q["Shape"] == 1:
                        got[what] = (mp, q["PosX"], q["PosY"], q["PosZ"], (2 * q["a0"], 2 * q["a1"], 2 * q["a2"], q["Orientation"]))
            if len(got) == 2:
                d["TRIGGERS"], by = got, "Legion's box, the instance's file has none yet"
        if "TRIGGERS" not in d or "OUTSIDE" not in d:
            missing.append((m, info[m][0]))
            continue
        name, out_map, zone = d["NAME"], d.get("OUTSIDE_MAP", C.MAP), info[m][1]
        arrive, out = d["POINTS"]["arrival"], d["OUTSIDE"]
        for k, (what, (mp, x, y, z, s)) in enumerate(d["TRIGGERS"].items()):
            i = FIRST + STEP * order.index(m) + k
            way_in = mp != m
            if m not in RAIDS and what not in d.get("NO_TELEPORT", ()):
                box = (s, 0, 0, 0, 0) if not isinstance(s, tuple) else (0,) + s
                trig.append(dict(zip(("entry", "map", "x", "y", "z", "radius", "length", "width", "height", "orientation"),
                                     (i, mp, x, y, z) + tuple(float(v) for v in box))))
                goal = (m, *arrive) if way_in else (out_map, *out)
                tele.append(dict(zip(("ID", "Name", "target_map", "target_position_x", "target_position_y", "target_position_z", "target_orientation"),
                                     (i, "DC%d %s - %s" % (m, name, "Entrance" if way_in else "Exit")) + goal)))
            best = min((q for q in legion if q["MapId"] == mp), key=lambda q: math.dist((q["PosX"], q["PosY"], q["PosZ"]), (x, y, z)), default=None)
            dist = math.dist((best["PosX"], best["PosY"], best["PosZ"]), (x, y, z)) if best else None
            here = arrive if not way_in else out
            if inside(here[:3], s, (x, y, z)):
                faults.append((m, what, "the arrival point is inside this trigger"))
            row = dict(map=m, name=name, what=what, id=i, at=(mp, x, y, z), shape=s, legion=None if dist is None or dist > 5 else best["Comment"].strip(),
                       legion_off=dist, by=by, off=None, area=None, far=None)
            if way_in and mp == C.MAP:
                a, b = ground.look([(x, y, z), out[:3]])
                reach = [h[0] for h in a["floors"] if inside((x, y, h[0]), s, (x, y, z), 0.5)]
                if not reach:
                    faults.append((m, what, "no floor inside the trigger", a["floors"]))
                if b["off"] is None or abs(b["off"]) > 1.5:
                    faults.append((m, "the exit point is off the floor", b["off"]))
                row.update(off=b["off"], area="%s %d" % (areas.get(b["area"], "?"), b["area"]), far=math.dist(out[:3], (x, y, z)))
                loc = min((q for q in locs if q["MapID"] == C.MAP), key=lambda q: math.dist((q["LocX"], q["LocY"], q["LocZ"]), out[:3]))
                row["safe_loc"] = loc["ID"], math.dist((loc["LocX"], loc["LocY"], loc["LocZ"]), out[:3])
                if row["far"] > FAR:
                    faults.append((m, "exit point %.0f yards from the way in" % row["far"]))
                doors.append({"map": m, "name": name, "in": (x, y, z), "out": out[:3]})
            table.append(row)
        # who dies inside: Legion's link when we have the yard, else the nearest yard for each side
        if m in RAIDS:
            continue
        if m in STOCK_GHOSTS:
            for g, fac in C.live("SELECT ID, Faction FROM graveyard_zone WHERE GhostZone = %d" % STOCK_GHOSTS[m]):
                ghost.append((int(g), zone, int(fac), name, "as the stock raid", None))
            continue
        legions = [g for g in ghosts.get(zone, ()) if g in yards]
        for fac in (469, 67):
            mine = [g for g in yards if side.get(g, set()) & {0, fac}]
            near = min(mine, key=lambda g: math.dist(out[:3], tuple(float(yards[g][k]) for k in ("x", "y", "z"))))
            pick = next((g for g in legions if g in mine), near)
            ghost.append((pick, zone, fac, name, "Legion's link" if pick in legions else "nearest",
                          math.dist(out[:3], tuple(float(yards[pick][k]) for k in ("x", "y", "z")))))
    both = {}
    for g, z, fac, name, why, far in ghost:
        both.setdefault((z, g), [set(), name, why, far])[0].add(fac)
    links = [{"ID": g, "GhostZone": z, "Faction": 0 if len(v[0]) == 2 or 0 in v[0] else min(v[0]), "Comment": "DC %s - %s" % (v[1], v[2])}
             for (z, g), v in sorted(both.items())]
    assert not faults, faults

    # ---- ids
    ids = ", ".join(str(r["entry"]) for r in trig)
    taken = []
    for tb, k in (("areatrigger", "entry"), ("areatrigger_teleport", "ID"), ("areatrigger_tavern", "id"), ("areatrigger_scripts", "entry")):
        taken += C.live("SELECT %s FROM %s WHERE %s IN (%s)" % (k, tb, k, ids))
    taken += C.live("SELECT ID, GhostZone FROM graveyard_zone WHERE GhostZone IN (%s)" % ", ".join(str(r["GhostZone"]) for r in links))
    assert not taken, ("taken", taken)
    # the instances' staged client rows must say the same
    said, other = 0, []
    want = {r["entry"]: r for r in trig}
    for f in glob.glob("K:/tmp/legion_step3/dungeons/*/map_rows/AreaTrigger.csv"):
        for r in csv.DictReader(open(f, encoding="utf-8-sig", newline="")):
            w = want.get(int(r["ID"]))
            if w:
                said += 1
                if int(r["ContinentID"]) != w["map"] or max(abs(float(r[a]) - w[b]) for a, b in zip(("X", "Y", "Z", "Radius", "Box_Length", "Box_Width", "Box_Height", "Box_Yaw"), (
                        "x", "y", "z", "radius", "length", "width", "height", "orientation"))) > 0.01:
                    other.append((os.path.basename(os.path.dirname(os.path.dirname(f))), r["ID"]))
    s = C.Sql("W07_instance_doors", ["Broken Isles: ways into and out of the five-mans, and where their dead go. Built by w_doors.py from dungeons/map_<map>.py.",
                                     "Load each instance's rows only together with the instance (map, instance_template with the same parent map).",
                                     "Needs W04 (the yards). If the instances' own files (d_instance.py) bring the same ids, this file is not needed: same rows."])
    s.put("areatrigger", "entry", trig)
    s.put("areatrigger_teleport", "ID", tele)
    s.put("graveyard_zone", ["ID", "GhostZone"], links)
    s.write()
    json.dump(doors, open(C.WORLD + "/doors.json", "w"), indent=1)
    with open(C.WORLD + "/doors.md", "w", encoding="utf-8", newline="\n") as fh:
        w = lambda *x: fh.write("".join(x) + "\n")  # noqa: E731
        w("# Ways into and out of the instances (w_doors.py)", "\n")
        w("| Instance | Way | Trigger | Place | Legion's trigger | Exit point: area, floor, yards from the way in, world_safe_locs |\n|---|---|---|---|---|---|")
        for r in table:
            leg = "-" if r["legion"] is None else "%s (%.1f yards off)" % (r["legion"], r["legion_off"])
            ex = "" if r["off"] is None else "%s, %.2f, %.0f, %d (%.1f)" % (r["area"], r["off"], r["far"], *r["safe_loc"])
            w("| %s %d | %s%s | %d | %d: %.1f %.1f %.1f | %s | %s |" % (r["name"], r["map"], r["what"], "" if r["by"] == "the instance" else " (%s)" % r["by"], r["id"], *r["at"], leg, ex))
        w("\n## Where the dead of an instance go\n\n| Instance zone | Yard | Side | Why | Yards from the door |\n|---|---|---|---|---|")
        for (z, g), v in sorted(both.items()):
            w("| %s %d | %d | %s | %s | %s |" % (v[1], z, g, "both" if len(v[0]) == 2 or 0 in v[0] else "Alliance" if 469 in v[0] else "Horde", v[2], "" if v[3] is None else "%.0f" % v[3]))
        w("\nNo file or no TRIGGERS yet: %s" % (", ".join("%s (%d)" % (n, m) for m, n in missing) or "none"))
        w("Client rows staged by the instances with the same id: %d, different: %s" % (said, other or "none"))
    print("%d ways, %d into instances from 1220; ghosts %d links; missing %s; staged client rows equal %d, different %s" % (
        len(table), len(doors), len(links), missing, said - len(other), other))


if __name__ == "__main__":
    main()
