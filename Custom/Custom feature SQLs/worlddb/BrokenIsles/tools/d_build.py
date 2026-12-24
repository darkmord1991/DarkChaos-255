#!/usr/bin/env python3
"""Broken Isles five-mans, step 1: the Legion sources of one instance as <stage>/db/legion548.sqlite (build_legion548.py's work).

    .venv/Scripts/python.exe -B -X utf8 d_build.py 1456 </dev/null                 about 40 s

What differs from a zone, all from the hand-made file dungeons/<map>.py:
  QUESTS       the quests that belong to the instance
  LEFT_OUT     {("creature" | "gameobject", entry): why}: spawns of the source that do not come (artifact and challenge things)
  FROM         {("creature" | "gameobject", entry): source}: take this entry's spawns from another dump, not from bfa_world
  DROP_NEAR    [(kind, entry, x, y, why)]: one single spawn that does not come
  DOORS        {entry: (state at the start: 0 open, 1 shut, what it is)}
  HAND         [(kind, dict(id, x, y, z, o, secs, area))]: spawns by hand (numbers 1..899 of the block)
What the bosses drop comes from the dungeon journal: names JOURNAL, LOOT_COUNT, LOOT_KEEP, LOOT_OUT in d_journal.py.
Two creatures of one entry within half a yard are one: the dumps hold some spawns twice (SWARMS excepted); objects on the same spot too.
RESPAWN: Legion's bosses have 3600 seconds. Our core would bring a dead boss back while the group is still inside, and its Reset takes
the DONE along (doors shut again). So a creature comes back after a day, in a raid after a week, objects too when they had 1800 or more.
The corrections of the floor step (servermaps/floor.json) go in after SOURCE_SLIPS. The spawns as they were before that stay in
db/floor_raw.sqlite: d_map.py floor measures those, so it may run as often as one likes.
bfa_world lacks two things that Reforged and ArgusCore know: the reach of many looks (0 there, and the core makes 1.5 yards of it) and the
weapons of some creatures. Both are filled in, only where there is nothing (fill()); UNARMED {entry: why} keeps somebody empty-handed.
"""
import json
import math
import os
import shutil
import sqlite3
import sys
import time
from contextlib import closing

import d_journal
import d_setup as D

_old = D.stage_of(int(sys.argv[1])) + "/db/legion548.sqlite"
RAW = os.path.dirname(_old) + "/floor_raw.sqlite"
for _f in (_old, RAW):                       # activate() would open the first, and both are made anew
    if os.path.exists(_f):
        os.remove(_f)
S = D.activate(int(sys.argv[1]))
import build_legion548 as B  # noqa: E402
import legion_common as LC  # noqa: E402

DATA = S.data
RESPAWN = 604800 if S.map in (1520, 1530, 1648, 1676, 1712) else 86400


def quests():
    """The quest list step 0 made for the zones, here only the instance's own quests."""
    os.makedirs(LC.OUT, exist_ok=True)
    rows = [{"id": k, "title": v, "verdict": "instance"} for k, v in sorted(DATA.get("QUESTS", {}).items())]
    with open(LC.OUT + "/p0_quests.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(rows, fh, indent=1)


def spawns(kind, rows, say, source):
    """The source's rows of one kind -> the instance's (see the head)."""
    out, seen, gone = [], {}, {}
    swarms = DATA.get("SWARMS", ())
    for r in rows:
        key = (kind, r["id"])
        why = DATA.get("LEFT_OUT", {}).get(key)
        if key in DATA.get("FROM", {}):
            why = why or "taken from " + DATA["FROM"][key]
        for k, e, x, y, w in DATA.get("DROP_NEAR", ()):
            if (k, e) == key and math.dist((x, y), (r["position_x"], r["position_y"])) < 1:
                why = w
        near = [p for p in seen.get(r["id"], ()) if math.dist(p, (r["position_x"], r["position_y"], r["position_z"])) < 0.5]
        if kind == "creature" and near and r["id"] not in swarms:
            why = why or "a second copy"
        if kind == "gameobject" and near and min(math.dist(p, (r["position_x"], r["position_y"], r["position_z"])) for p in near) < 0.05:
            why = why or "a second copy"
        if why:
            gone.setdefault((r["id"], why), []).append(r["guid"])
            continue
        seen.setdefault(r["id"], []).append((r["position_x"], r["position_y"], r["position_z"]))
        out.append(r)
    for (k, e), name in sorted(DATA.get("FROM", {}).items()):
        if k == kind:
            got = source(name, kind, e)
            say("%s %d from %s: %d spawns" % (kind, e, name, len(got)))
            out += got
    for (e, why), g in sorted(gone.items()):
        say("%s %d left out x%d: %s" % (kind, e, len(g), why))
    for r in out:                            # one zone; phases of the dumps say nothing in an instance
        r["zoneId"], r["phaseMask"] = S.zone, 1
        if kind == "creature" or r["spawntimesecs"] >= 1800:                                     # see RESPAWN in the head
            r["spawntimesecs"] = max(r["spawntimesecs"], RESPAWN)
        if r["areaId"] in (0, -1):
            r["areaId"] = S.zone
        if kind == "gameobject" and r["id"] in DATA.get("DOORS", {}):
            r["state"] = DATA["DOORS"][r["id"]][0]
    return out


def patch():
    """build_legion548.main() calls stand_always(rows) once per kind right after it has read the spawns: that is our place."""
    always, first = B.legion_merge.stand_always, {}

    def source(name, kind, entry):
        db = LC.Db(name)
        olds = [r[0] for r in db.q("SELECT guid FROM %s WHERE map = ? ORDER BY guid" % kind, (S.map,))]
        num = {g: B.BASE[name] + n for n, g in enumerate(olds, 1)}
        rows = []
        for r in db.q("SELECT * FROM %s WHERE map = ? AND id = ? ORDER BY guid" % kind, (S.map, entry)):
            r = dict(r)
            row = {"guid": num[r["guid"]], "id": entry, "map": S.map, "zoneId": S.zone, "areaId": LC.I(r["areaId"]), "spawnMask": 1,
                   "phaseMask": 1, "orientation": r["orientation"], "spawntimesecs": LC.I(r["spawntimesecs"])}
            row.update({c: r[c] for c in ("position_x", "position_y", "position_z")})
            if kind == "creature":
                row.update(modelid=LC.I(r.get("modelid")), equipment_id=LC.I(r["equipment_id"]),
                           wander_distance=r.get("spawndist", r.get("wander_distance")) or 0, movement_type=LC.I(r["MovementType"]),
                           npcflag=LC.I(r["npcflag"]), unit_flags=LC.I(r["unit_flags"]), ScriptName="")
            else:
                row.update({c: r[c] for c in ("rotation0", "rotation1", "rotation2", "rotation3")}, animprogress=LC.I(r["animprogress"]),
                           state=LC.I(r["state"]), phaseId=0, ScriptName="")
            rows.append(row)
        return rows

    def stand_always(rows):
        kind = "gameobject" if first else "creature"
        first[kind] = 1
        got = always(rows)
        rows[:] = spawns(kind, rows, B.say, source)
        return got

    rules, set_down = B.load_rules, B.floor_fixes

    def load_rules(T):
        rules(T)                             # ends with SOURCE_SLIPS
        T.con.commit()
        with closing(sqlite3.connect(RAW)) as raw:
            for t, cols in (("creature", "guid, id, map, position_x, position_y, position_z, areaId"), ("creature_template", "entry, name, InhabitType"),
                            ("gameobject", "guid, id, map, position_x, position_y, position_z, areaId"), ("gameobject_template", "entry, name, type")):
                raw.execute("CREATE TABLE %s (%s)" % (t, cols))
                raw.executemany("INSERT INTO %s VALUES (%s)" % (t, ", ".join("?" * len(cols.split(",")))), T.con.execute("SELECT %s FROM %s" % (cols, t)))
            raw.commit()
        set_down(T, B.say)

    B.load_rules, B.floor_fixes = load_rules, lambda *a: None
    B.legion_merge.stand_always = stand_always
    B.legion_merge.more_nodes = lambda *a, **k: None         # ore and herbs: none in a five-man


def fill(db):
    """Reach and weapons that bfa_world does not know (see the head)."""
    con = sqlite3.connect(db)
    empty, reach = {r[0] for r in con.execute("SELECT modelid FROM creature_model_info WHERE combat_reach < 0.1")}, {}
    for name in ("reforged", "argus"):
        for d, b, c in LC.Db(name).q("SELECT DisplayID, BoundingRadius, CombatReach FROM creature_model_info WHERE CombatReach > 0.1"):
            if d in empty:
                reach[d] = (b, c, d)
    con.executemany("UPDATE creature_model_info SET bounding_radius = ?, combat_reach = ? WHERE modelid = ?", reach.values())
    mine = {r[0] for r in con.execute("SELECT DISTINCT id FROM creature WHERE map = ?", (S.map,))} | set(DATA.get("SUMMONED", ()))
    mine -= {r[0] for r in con.execute("SELECT DISTINCT entry FROM creature_equip_template")} | set(DATA.get("UNARMED", ()))
    no_model = {150764, 118289, 124529}          # items without a model in Legion
    arms = [tuple(r) for r in LC.Db("reforged").q("SELECT CreatureID, ItemID1, ItemID3, ItemID5 FROM creature_equip_template WHERE ID = 1")
            if r[0] in mine and any(r[1:]) and not no_model & set(r[1:])]             # Reforged: item and its look in turn
    con.executemany("INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES (?, 1, ?, ?, ?)", arms)
    con.executemany("UPDATE creature SET equipment_id = 1 WHERE map = ? AND id = ?", [(S.map, r[0]) for r in arms])
    # "can be skinned", taken from a corpse (build_legion548.py does it for its own rows, not for those of FROM and the other sources)
    con.execute("UPDATE creature_template SET unit_flags = unit_flags & ~0x4000000 WHERE unit_flags & 0x4000000")
    con.commit()
    con.close()
    print("reach of %d looks (of %d without), weapons of %d creatures: %s" % (len(reach), len(empty), len(arms), sorted(r[0] for r in arms)))


def main():
    if not os.path.exists(B.SHAPE):
        os.makedirs(os.path.dirname(B.SHAPE), exist_ok=True)
        shutil.copyfile(D.JOINT + "/out/shape548.json", B.SHAPE)
    quests()
    patch()
    argv, sys.argv = sys.argv, sys.argv[:1]
    t = time.time()
    B.main()
    d_journal.write(S, B.OUT)
    fill(B.OUT)
    sys.argv = argv
    with open(S.stage + "/db/floor_used.json", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(DATA.get("FLOOR") or {"inhabit": {}, "spawns": []}, fh, indent=1, ensure_ascii=False)
    print("%s: %s, %.0f s" % (S.name, B.OUT, time.time() - t))


if __name__ == "__main__":
    main()
