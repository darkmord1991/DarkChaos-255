#!/usr/bin/env python3
"""Broken Isles five-mans, step 4: the instance itself: difficulties, encounters, ways in and out, group finder, graveyard, profile.

    .venv/Scripts/python.exe -B -X utf8 d_instance.py 1456 </dev/null           writes files only, asks nobody

Writes <stage>/sql/<Folder>/13_instance.sql and its revert file. Raids have d_raid.py for this. Ids come from the client rows of
d_map_rows.py (<stage>/map_rows: AreaTrigger, DungeonEncounter, LFGDungeons, MapDifficulty) and points from dungeons/map_<map>.py, so
run that tool first.

Difficulties 0 normal, 1 heroic, 2 Mythic. All three hold the same spawns (spawnMask 7) and the same creature rows, written for the
instance's own levels; heroic and Mythic lift every creature to 253 / 254 / 255 (normal enemy / elite / boss) through
dc_dungeon_mythic_profile. What the profile has to carry besides:
  health   A creature's base health grows slower from S.hi to 255 than what players do, so the row alone would make fights shorter.
           base_health_mult (Mythic) = grow(hi) x 1.35, DC's usual step; grow(234) = 1.56 keeps the length of the fight. Heroic has a
           fixed 1.15 in the C++ (dc_mythicplus_difficulty_scaling.cpp): the column heroic_health_mult = grow(hi) x 1.15 is filled when
           it exists (dungeons/common/, a small patch that waits for the owner's yes); without it heroic fights last 1.15 / 1.79.
  spells   spell_level = the level the spells are written for: the C++ raises them by the same growth as swings.
  loot     reward_band 0: heroic and Mythic drop the normal list until the endgame of 255 brings its band and pool.

INSTANCE in dungeons/<map>.py: {
  "script": name of the instance script,      "short": three or four letters for the keystone window,
  "credits": {bit: creature entry or ("spell", id)}    whose death (or which cast) counts for the encounter with that bit; without it
                                              BOSSES in its order,
  "last": bit of the boss that ends the group finder run (default: the last encounter); a tuple when the run has more than one
                                              last boss,
  "graveyard": (x, y, z)                      on map 1220 (default: in front of the entrance, OUTSIDE),
  "teleports": {trigger name: (map, x, y, z, o)}, "at_scripts": {trigger name: script}      triggers inside (TRIGGERS of map_<map>.py),
  "lfg": {LFGDungeons id: (bit of the boss that ends it, (x, y, z, o) where it starts)}      an instance in parts (LFG_PARTS of
                                              map_<map>.py): name out of the client row; "last" is then not asked,
  "timer": seconds (1800), "stars": 3, "min_level": S.lo,
  "quest_master": {"display": id, "quests": [ids]}     quests the follower 700100 offers inside (only quests that start or end inside)}
SPELL_SCRIPTS in dungeons/<map>.py: {script name: spell id or (ids)} -> spell_script_names.
CONES in dungeons/<map>.py: {spell: degrees} -> spell_cone, for cones that are not as wide as their target type says (104, 54, 24 or 60).
A trigger whose name begins with "way out" leads to OUTSIDE, one with "way in" to the arrival point; others need an entry above or only
get their shape.
"""
import csv
import os
import re
import runpy
import sys

import d_setup as D

W07 = "K:/tmp/legion_step3/world/sql/W07_instance_doors.sql"
ISLES, MODES = 1220, ("", " (Heroic)", " (Mythic)")
GEN = "BrokenIsles/tools/d_instance.py"


def esc(s):
    return s.replace("'", "''")


def num(v):
    return ("%.4f" % float(v)).rstrip("0").rstrip(".") if v else "0"


def table(S, name):
    with open("%s/map_rows/%s.csv" % (S.stage, name), encoding="utf-8-sig", newline="") as fh:
        return list(csv.DictReader(fh))


def grow(level):
    """What a creature's row of this level lacks at 255 for a fight of the same length."""
    import legion_band as LB
    base = {230: 246459, 234: 252027, 238: 257595, 244: 265947, 248: 271515, 255: 281259}      # creature_classlevelstats, warrior

    def share(k):
        return (13134 + (k - 80) * 515) * LB.health_factor(k) / base[k]
    return share(255) / share(min(level, 255))


def insert(name, cols, rows, gone):
    head = "DELETE FROM `%s` WHERE %s;\n" % (name, gone)
    return head + "INSERT INTO `%s` (%s) VALUES\n%s;\n" % (name, ", ".join("`%s`" % c for c in cols), ",\n".join("(%s)" % ",".join(r) for r in rows))


def q(s):
    return "'%s'" % esc(s)


def world_side(ports, shapes):
    """The world layer's W07_instance_doors.sql was made from the same files: say it when a door stands elsewhere there."""
    if not os.path.exists(W07):
        return
    with open(W07, encoding="utf-8") as fh:
        text = fh.read()
    for t, got in (("areatrigger", shapes), ("areatrigger_teleport", ports)):
        block = re.search(r"INSERT INTO `%s` [^\n]*VALUES\n(.*?);\n" % t, text, re.S)
        theirs = {}
        for x in block.group(1).split("\n") if block else ():
            v = [float(n) for n in re.sub(r"'(?:[^']|'')*',", "", x.strip().strip("(),")).split(",")]
            theirs[int(v[0])] = v[1:]
        for r in got:
            mine, other = [float(v) for v in r[1:] if not v.startswith("'")], theirs.get(int(r[0]))
            if other is None or any(abs(a - b) > 0.02 for a, b in zip(mine, other)):
                print("NOTE %s %s differs from W07_instance_doors.sql: %s | %s" % (t, r[0], mine, other))


def main():
    S = D.activate(int(sys.argv[1]))
    assert S.map not in D.RAIDS, "raids: d_raid.py"
    M = runpy.run_path(os.path.join(D.DIR, "map_%d.py" % S.map))
    I, m, name = S.data["INSTANCE"], S.map, S.name
    outside = M.get("OUTSIDE_MAP", ISLES)       # the map the door stands on: parent map, way out, graveyard
    fwd, back = [], []

    def add(text, *gone):
        fwd.append(text)
        back.extend(gone)

    # ---- map, triggers -------------------------------------------------------------------------------------------------
    mount = 0
    import legion_common as LC
    for r in LC.Db("bfa").q("SELECT * FROM instance_template WHERE map = ?", (m,)):
        mount = LC.I(dict(r).get("allowMount", 0))
    add(insert("instance_template", ("map", "parent", "script", "allowMount"), [(str(m), str(outside), q(I["script"]), str(mount))], "`map` = %d" % m),
        "DELETE FROM `instance_template` WHERE `map` = %d;" % m)
    # 04_spawns.sql (written by the zones' importer) says 1 = normal only: without this heroic and Mythic are empty
    add("".join("UPDATE `%s` SET `spawnMask` = 7 WHERE `map` = %d AND `spawnMask` = 1;\n" % (t, m) for t in ("creature", "gameobject")))
    shapes, ports, scripts = [], [], []
    rows = table(S, "AreaTrigger")
    assert len(rows) == len(M["TRIGGERS"]), "map_rows/AreaTrigger.csv is older than TRIGGERS: run d_map_rows.py"
    near = [M["POINTS"]["arrival"]] if "arrival" in M["POINTS"] else []
    todo = dict(M["TRIGGERS"])
    for r in rows:
        key = next(k for k, t in todo.items() if t[0] == int(r["ContinentID"]) and all(abs(a - float(r[c])) < 0.06 for a, c in zip(t[1:4], "XYZ")))
        todo.pop(key)
        shapes.append([r["ID"], r["ContinentID"]] + [num(r[c]) for c in ("X", "Y", "Z", "Radius", "Box_Length", "Box_Width", "Box_Height", "Box_Yaw")])
        to = I.get("teleports", {}).get(key)
        if key.startswith("way out"):
            to = to or (outside,) + tuple(M["OUTSIDE"])
        elif key.startswith("way in"):
            to = to or (m,) + tuple(near[0])
        if to:
            ports.append([r["ID"], q("%s - %s" % (name, key)), str(to[0])] + [num(v) for v in to[1:]])
        if key in I.get("at_scripts", {}):
            scripts.append([r["ID"], q(I["at_scripts"][key])])
    assert set(I.get("teleports", {})) | set(I.get("at_scripts", {})) <= set(M["TRIGGERS"]), "INSTANCE names a trigger that TRIGGERS lacks"
    for t, cols, k, got in (("areatrigger", ("entry", "map", "x", "y", "z", "radius", "length", "width", "height", "orientation"), "entry", shapes),
                            ("areatrigger_teleport", ("ID", "Name", "target_map", "target_position_x", "target_position_y", "target_position_z",
                                                      "target_orientation"), "ID", ports), ("areatrigger_scripts", ("entry", "ScriptName"), "entry", scripts)):
        if got:
            gone = "`%s` IN (%s)" % (k, ",".join(r[0] for r in got))
            add(insert(t, cols, got, gone), "DELETE FROM `%s` WHERE %s;" % (t, gone))

    world_side(ports, shapes)

    # ---- encounters, group finder ----------------------------------------------------------------------------------------
    enc = table(S, "DungeonEncounter")
    bits = sorted({int(r["Bit"]) for r in enc})
    credits = I.get("credits") or dict(zip(bits, S.data["BOSSES"]))
    assert set(credits) == set(bits), ("INSTANCE credits", sorted(credits), "DungeonEncounter bits", bits)
    last, lfg = I.get("last", bits[-1]), sorted(table(S, "LFGDungeons"), key=lambda r: int(r["Difficulty"]))
    parts, out = I.get("lfg", {}), []
    for r in sorted(enc, key=lambda r: int(r["ID"])):
        d, c = int(r["Difficulty"]), credits[int(r["Bit"])]
        kind, entry = (1, c[1]) if isinstance(c, tuple) else (0, c)
        ends = next((x["ID"] for x in lfg if int(x["Difficulty"]) == d), "0") if int(r["Bit"]) in (last if isinstance(last, tuple) else (last,)) else "0"
        if parts:
            ends = next((x["ID"] for x in lfg if int(x["Difficulty"]) == d and parts[int(x["ID"])][0] == int(r["Bit"])), "0")
        out.append([r["ID"], str(kind), str(entry), ends, q(r["Name_Lang_enUS"] + MODES[d])])
    ids = [int(r[0]) for r in out]
    gone = "`entry` BETWEEN %d AND %d" % (min(ids), max(ids))
    assert len(ids) == max(ids) - min(ids) + 1, "DungeonEncounter ids are not in one run"
    add(insert("instance_encounters", ("entry", "creditType", "creditEntry", "lastEncounterDungeon", "comment"), out, gone),
        "DELETE FROM `instance_encounters` WHERE %s;" % gone)
    at = M["POINTS"]["arrival"]
    if lfg:
        gone = "`dungeonId` IN (%s)" % ",".join(r["ID"] for r in lfg)
        add(insert("lfg_dungeon_template", ("dungeonId", "name", "position_x", "position_y", "position_z", "orientation", "VerifiedBuild"),
                   [[r["ID"], q((r["Name_Lang_enUS"] if parts else name) + MODES[int(r["Difficulty"])])] +
                    [num(v) for v in (parts[int(r["ID"])][1] if parts else at)] + ["26972"] for r in lfg], gone),
            "DELETE FROM `lfg_dungeon_template` WHERE %s;" % gone)

    # ---- who may go in: three rows after the highest id there is; a second run keeps them ----------------------------------------
    lo = I.get("min_level", S.lo)
    add("""SET @DAT_ID := (SELECT `id` - 1 FROM `dungeon_access_template` WHERE `map_id` = {m} AND `difficulty` = 0 ORDER BY `id` LIMIT 1);
SET @DAT_ID := (SELECT @DAT_ID FROM `dungeon_access_template` WHERE `map_id` = {m} AND `difficulty` = 1 AND `id` = @DAT_ID + 2 LIMIT 1);
SET @DAT_ID := (SELECT @DAT_ID FROM `dungeon_access_template` WHERE `map_id` = {m} AND `difficulty` = 2 AND `id` = @DAT_ID + 3 LIMIT 1);
SET @DAT_ID := CASE WHEN @DAT_ID IS NULL THEN (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` <> {m} ORDER BY `id` DESC LIMIT 1) ELSE @DAT_ID END;
DELETE FROM `dungeon_access_template` WHERE `map_id` = {m};
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(@DAT_ID + 1,{m},0,{lo},0,0,'{n}'),
(@DAT_ID + 2,{m},1,255,255,0,'{n} - Heroic'),
(@DAT_ID + 3,{m},2,255,255,0,'{n} - Mythic');
""".format(m=m, lo=lo, n=esc(name)), "DELETE FROM `dungeon_access_template` WHERE `map_id` = %d;" % m)

    # ---- where the dead wake, .tele ----------------------------------------------------------------------------------------
    gy, spot = 6200 + S.index, I.get("graveyard", M["OUTSIDE"][:3])
    add(insert("game_graveyard", ("ID", "Map", "x", "y", "z", "Comment"),
               [[str(gy), str(outside)] + [num(v) for v in spot] + [q("DC%d in front of %s" % (outside, name))]], "`ID` = %d" % gy) +
        insert("graveyard_zone", ("ID", "GhostZone", "Faction", "Comment"), [[str(gy), str(S.zone), "0", q("DC%d %s" % (m, name))]],
               "`ID` = %d AND `GhostZone` = %d" % (gy, S.zone)),
        "DELETE FROM `graveyard_zone` WHERE `ID` = %d AND `GhostZone` = %d;" % (gy, S.zone), "DELETE FROM `game_graveyard` WHERE `ID` = %d;" % gy)
    names = (S.folder + "Dungeon", S.folder + "Inside")
    add("""SET @TELE_ID := (SELECT `id` - 1 FROM `game_tele` WHERE `name` = '{a}' ORDER BY `id` LIMIT 1);
SET @TELE_ID := (SELECT @TELE_ID FROM `game_tele` WHERE `name` = '{b}' AND `id` = @TELE_ID + 2 LIMIT 1);
SET @TELE_ID := CASE WHEN @TELE_ID IS NULL THEN (SELECT `id` FROM `game_tele` WHERE `name` NOT IN ('{a}', '{b}') ORDER BY `id` DESC LIMIT 1) ELSE @TELE_ID END;
DELETE FROM `game_tele` WHERE `name` IN ('{a}', '{b}');
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(@TELE_ID + 1,{out},{isles},'{a}'),
(@TELE_ID + 2,{inn},{m},'{b}');
""".format(a=names[0], b=names[1], out=",".join(num(v) for v in M["OUTSIDE"]), inn=",".join(num(v) for v in at), isles=outside, m=m),
        "DELETE FROM `game_tele` WHERE `name` IN ('%s', '%s');" % names)

    # ---- heroic, Mythic, keystones -------------------------------------------------------------------------------------------
    g, count = grow(S.hi), len(bits)
    cols = ("map_id", "name", "heroic_enabled", "mythic_enabled", "base_health_mult", "base_damage_mult", "heroic_level_normal", "heroic_level_elite",
            "heroic_level_boss", "mythic_level_normal", "mythic_level_elite", "mythic_level_boss", "death_budget", "wipe_budget", "loot_ilvl",
            "reward_band", "spell_level", "token_reward")
    add(insert("dc_dungeon_mythic_profile", cols, [[str(m), q(name), "1", "1", num(round(g * 1.35, 2)), "1.2", "253", "254", "255", "253", "254", "255",
                                                    "12", "3", "821", "0", str(min(S.hi, 255)), "300311"]], "`map_id` = %d" % m) + """SET @s = (SELECT IF(COUNT(*) = 1, 'UPDATE `dc_dungeon_mythic_profile` SET `heroic_health_mult` = %s WHERE `map_id` = %d', 'DO 0') FROM `information_schema`.`COLUMNS`
  WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` = 'heroic_health_mult');
PREPARE st FROM @s;
EXECUTE st;
DEALLOCATE PREPARE st;
""" % (num(round(g * 1.15, 2)), m), "DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = %d;" % m)
    short = I.get("short") or "".join(w[0] for w in name.split()).upper()
    add(insert("dc_mplus_dungeons", ("dungeon_id", "dungeon_name", "short_name", "min_level", "base_timer", "trash_count", "boss_count",
                                     "difficulty_rating", "season_enabled", "teleport_x", "teleport_y", "teleport_z", "teleport_o", "icon_path"),
               [[str(m), q(name), q(short), "255", str(I.get("timer", 1800)), "0", str(count), str(I.get("stars", 3)), "0"] + [num(v) for v in at] + ["NULL"]],
               "`dungeon_id` = %d" % m), "DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = %d;" % m)

    # ---- spell scripts of the C++ ----------------------------------------------------------------------------------------------
    ss = S.data.get("SPELL_SCRIPTS", {})
    if ss:
        gone = "`ScriptName` IN (%s)" % ",".join(q(n) for n in sorted(ss))
        add(insert("spell_script_names", ("spell_id", "ScriptName"), [[str(i), q(n)] for n in sorted(ss) for i in (
            sorted(ss[n]) if isinstance(ss[n], (tuple, list, set)) else (ss[n],))], gone), "DELETE FROM `spell_script_names` WHERE %s;" % gone)

    cones = S.data.get("CONES", {})
    if cones:
        gone = "`ID` IN (%s)" % ",".join(map(str, sorted(cones)))
        add(insert("spell_cone", ("ID", "ConeDegrees"), [[str(k), str(v)] for k, v in sorted(cones.items())], gone), "DELETE FROM `spell_cone` WHERE %s;" % gone)

    # ---- creatures of the zones that start or end a quest of the instance --------------------------------------------------------
    import d_base
    path, givers = "%s/sql/%s/05_quests.sql" % (S.stage, S.folder), set()
    if os.path.exists(path):
        with open(path, encoding="utf-8") as fh:
            text = fh.read()
        for t in ("creature_queststarter", "creature_questender"):
            givers |= {int(r["id"]) for r in d_base.rows_tool()(text, t)}
    givers &= d_base.before_ids("creature_template", "entry")
    if givers:
        add("UPDATE `creature_template` SET `npcflag` = `npcflag` | 2 WHERE `entry` IN (%s);\n" % ",".join(map(str, sorted(givers))))

    # ---- quests of the follower inside ---------------------------------------------------------------------------------------
    qm = I.get("quest_master")
    if qm:
        ids = ",".join(map(str, sorted(qm["quests"])))
        gone = ["`map_id` = %d AND `quest_master_entry` = 700100" % m, "`quest_id` IN (%s)" % ids, "`id` = 700100 AND `quest` IN (%s)" % ids]
        add(insert("dc_dungeon_npc_mapping", ("map_id", "quest_master_entry", "dungeon_name", "expansion", "min_level", "max_level", "enabled", "display_id"),
                   [[str(m), "700100", q(name), "6", str(S.lo), str(S.hi), "1", str(qm["display"])]], gone[0]) +
            insert("dc_dungeon_quest_mapping", ("quest_id", "dungeon_id", "enabled"), [[str(k), str(m), "1"] for k in sorted(qm["quests"])], gone[1]) +
            "".join(insert(t, ("id", "quest"), [["700100", str(k)] for k in sorted(qm["quests"])], gone[2]) for t in (
                "creature_queststarter", "creature_questender")),
            "DELETE FROM `creature_questender` WHERE %s;" % gone[2], "DELETE FROM `creature_queststarter` WHERE %s;" % gone[2],
            "DELETE FROM `dc_dungeon_quest_mapping` WHERE %s;" % gone[1], "DELETE FROM `dc_dungeon_npc_mapping` WHERE %s;" % gone[0])

    head = ["-- %s (map %d): instance, ways in and out, encounters, group finder, access, graveyard, .tele, heroic and Mythic" % (name, m),
            "-- Generated by %s; re-run it, do not hand-edit." % GEN, "--",
            "-- Needs 02_ (the bosses) and the client rows of <stage>/map_rows. Heroic and Mythic: entry level 255, creatures 253 / 254 / 255,",
            "-- health x%.2f (Mythic) so that a boss lasts as long as at %d and the usual step longer (%.2f x 1.35; heroic %.2f x 1.15, see the" % (
                g * 1.35, min(S.hi, 255), g, g),
            "-- head of the tool). reward_band 0 and season_enabled 0 until the endgame of 255. Undo: 13_instance_revert.sql.", ""]
    folder = "%s/sql/%s" % (S.stage, S.folder)
    for n, text in (("13_instance.sql", "\n".join(head) + "\n" + "\n".join(fwd)),
                    ("13_instance_revert.sql", "-- %s (map %d): undo 13_instance.sql\n-- Generated by %s; re-run it, do not hand-edit.\n\n%s\n" % (
                        name, m, GEN, "\n".join(back)))):
        with open("%s/%s" % (folder, n), "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text)
    print("%s: %d triggers, %d teleports, %d encounters, group finder %s, graveyard %d, health at 255 x%.2f (Mythic), x%.2f (heroic wanted)" % (
        name, len(shapes), len(ports), len(out), [r["ID"] for r in lfg], gy, g * 1.35, g * 1.15))


if __name__ == "__main__":
    main()
