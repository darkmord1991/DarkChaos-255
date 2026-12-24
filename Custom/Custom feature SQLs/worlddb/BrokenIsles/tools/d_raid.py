#!/usr/bin/env python3
"""Broken Isles raids: the four difficulties of a raid (10 / 25 / 10 heroic / 25 heroic). Used by all five raids of d_setup.RAIDS.

    .venv/Scripts/python.exe -B -X utf8 d_raid.py 1520 [--live] </dev/null         after d_zone.py; about 20 s

Two halves. The first works inside the zone tools (d_setup.py calls it): spells() gives legion_spells.py the raid's scale and the rows
of Normal and Heroic (d_raid_spells.py), apply() gives the importer the raid's health. The second, this program, reads the staged
02_templates.sql and writes into <stage>/sql/<Folder>/, each with a _revert:
  20_raid_difficulties.sql   creature_template rows for 25, 10 heroic, 25 heroic (entry + 1,400,000 / 1,500,000 / 1,600,000) with their
                             copies of model, movement, addon, equipment, spells, resistances; difficulty_entry_1..3 of the base rows
  21_raid_instance.sql       instance_template, encounters, access (level 255), group finder, graveyard, .tele, vault item levels
  22_raid_spell_scripts.sql  spell_script_names of SPELL_SCRIPTS, also for the heroic spell ids
Loot (23, 24): d_raid_loot.py. Table rows (MapDifficulty with the weekly lock, DungeonEncounter, LFGDungeons): d_map_rows.py.

Names in dungeons/<map>.py (all optional but CREDIT and INSTANCE_SCRIPT):
  INSTANCE_SCRIPT  name of the instance script
  CREDIT           [(Legion's DungeonEncounter id, creature whose death counts, name)] in fight order; d_map_rows takes ENCOUNTERS
                   from map_<map>.py: the same ids in the same order (checked)
  SECONDS          {entry: (seconds, why)}: how long a boss lasts against the whole raid of 10; its health follows (instead of Health_mod)
  HP4              {entry: ((10, 25, 10 heroic, 25 heroic) factors on the 10-player health, why)} where the usual ones do not fit
  PLAYER_HP_735    a player's health in Legion's raid: the scale of the spells without the creature flag (3 million if not named)
  CAP, UNCAPPED    highest share of a player's health per hit (0.9), {spell: why} without it (damage the raid shares)
  GRAVEYARD        (game_graveyard id, name) where the dead wake; with a third part (map, x, y, z) the graveyard is made too
TYPE 10  Legion's aberrations (type 15) stand as type 10 in our templates, which the five-mans' rule takes for helpers. Here such a
         creature fights when players can attack it: faction not 35 (after TEMPLATE), no trigger flag, neither immune nor hidden.
  SPELL_SCRIPTS    {script name: (spell ids)}
HEALTH  = HP_K 1.5 x Health_mod x growth of the raid's gear, all in players' health (d_rules.py), then x 2.77 for 25 players, x 1.25 heroic.
          The printed seconds are for ten players in the gear of the raid before: REF_DPS each, 6.5 full dealers, 85 % of the time.
          No health above MAX_HEALTH in any difficulty (a 32-bit number).
DAMAGE  swings: bosses 10.8 % of a player's health, elites 7.3 %; heroic x 1.2. Spells: Legion's Normal and Heroic rows.
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import d_setup as D  # noqa: E402

MODES = (("10", 0), ("25", 1400000), ("10 heroic", 1500000), ("25 heroic", 1600000))      # difficulty 0..3 and its entries
HP_FACTOR = (1.0, 2.77, 1.25, 2.77 * 1.25)
SWING_FACTOR = (1.0, 1.0, 1.2, 1.2)
MAX_HEALTH = 2130000000
# map -> (item level normal, heroic, of the gear the raid is entered with, block of own items)
GEAR = {1520: (829, 837, 820, 455000), 1648: (837, 845, 829, 456000), 1530: (845, 853, 837, 457000), 1676: (857, 865, 845, 458000),
        1712: (869, 877, 857, 459000)}
REF_DPS = 33000 * 1.9305                     # one bot: measured at 230, melee column of dc_balance_reference up to 255 (item level 805)
PER_ITEM_LEVEL = 1.007                       # damage per item level above that (its budget grows with the power 2.13)
DEALERS, UPTIME = 6.5, 0.85                  # of ten: five and a half, two tanks at half
COPIES = ("creature_template_addon", "creature_template_model", "creature_template_movement", "creature_template_resistance",
          "creature_template_spell", "creature_equip_template", "npc_spellclick_spells")


def growth(map_id):
    """How much more health than the first raid's, so that better gear does not shorten the fights."""
    return PER_ITEM_LEVEL ** (GEAR[map_id][2] - GEAR[1520][2])


def raid_dps(map_id):
    return REF_DPS * PER_ITEM_LEVEL ** (GEAR[map_id][2] - 805) * DEALERS * UPTIME


# ---- inside the zone tools (d_setup.py) ------------------------------------------------------------------------------
def spells(S, m):
    """For legion_spells.py, before it is loaded: rows of Normal and Heroic, the raid's own scale and cap."""
    m.D_RAID = S.map
    m.D_PLAYER_HP = float(S.data.get("PLAYER_HP_735", 3000000))
    m.D_CAP = S.data.get("CAP", 0.9)
    m.D_UNCAPPED = S.data.get("UNCAPPED", {})


def aberration(S, t):
    """Type 10, but no helper: players can fight it."""
    fac = S.data.get("TEMPLATE", {}).get(t["entry"], {}).get("faction", (t["faction"],))[0]
    return t["type"] == 10 and fac != 35 and not (t["flags_extra"] & 128 or t["unit_flags"] & 0x2000002)


def apply(S, LS):
    """After d_rules.apply(): the health of 10 players on normal."""
    import legion_band
    PB, plain, wanted = LS.PB, LS.PB.ratios, S.data.get("SECONDS", {})

    def ratios(t, *rest):
        got = plain(dict(t, type=7) if aberration(S, t) else t, *rest)
        if got is None:
            return None
        hp = got[0] * growth(S.map)
        if t["entry"] in wanted:
            hp = wanted[t["entry"]][0] * raid_dps(S.map) / (PB.player_hp(255) * legion_band.health_factor(255))
        return (hp,) + tuple(got[1:])

    PB.ratios = ratios


# ---- the SQL ---------------------------------------------------------------------------------------------------------
def lit(v):
    if v is None:
        return "NULL"
    if isinstance(v, float):
        s = ("%.6f" % v).rstrip("0").rstrip(".")
        return s if s not in ("", "-0") else "0"
    if isinstance(v, int):
        return str(v)
    if v.startswith("@"):
        return v
    return "'%s'" % v.replace("\\", "\\\\").replace("'", "''").replace("\n", "\\n")


class File:
    """One staged file and its undo."""

    def __init__(self, S, stem, title, lines=()):
        self.S, self.stem = S, stem
        self.do = ["-- Broken Isles: %s (map %d): %s" % (S.name, S.map, title), "-- Generated by BrokenIsles/tools/%s; re-run it, do not hand-edit." % os.path.basename(
            sys.argv[0])] + ["-- " + x for x in lines]
        self.undo = [self.do[0], "-- Undo: %s.sql" % stem]

    def add(self, *lines):
        self.do += lines

    def put(self, table, where, cols, rows, undo=True):
        gone = "DELETE FROM `%s` WHERE %s;" % (table, where)
        self.do += ["", gone]
        if rows:
            self.do += ["INSERT INTO `%s` (%s) VALUES" % (table, ", ".join("`%s`" % c for c in cols)),
                        ",\n".join("(%s)" % ",".join(lit(v) for v in r) for r in rows) + ";"]
        if undo:
            self.undo += ["", gone]

    def write(self):
        d = "%s/sql/%s/" % (self.S.stage, self.S.folder)
        for name, lines in ((self.stem + ".sql", self.do), (self.stem + "_revert.sql", self.undo)):
            with open(d + name, "w", encoding="utf-8", newline="\n") as fh:
                fh.write("\n".join(lines) + "\n")
        print("wrote", self.stem + ".sql")


def inside(ids):
    return "(%s)" % ",".join(str(i) for i in sorted(set(ids)))


def staged(S, name, missing=None):
    path = "%s/sql/%s/%s" % (S.stage, S.folder, name)
    if missing is not None and not os.path.exists(path):
        return missing
    with open(path, encoding="utf-8") as fh:
        return fh.read()


def fights(S, t):
    """Has a row of its own per difficulty: what players fight."""
    if t["entry"] in S.data.get("BOSSES", {}) or t["entry"] in S.data.get("FIGHTS", ()):
        return True
    if aberration(S, t):
        return True
    return not (t["type"] in (8, 10, 11, 12) or t["flags_extra"] & 128 or t["unit_flags"] & 0x2000002)


def base_health(LS):
    db = LS.PC.connect()
    got = {r["class"]: r["basehp2"] for r in LS.q(db, "SELECT class, basehp2 FROM acore_world.creature_classlevelstats WHERE level = 255")}
    db.close()
    return got


def difficulties(S, LS, rows_of):
    text = staged(S, "02_templates.sql")
    ct = {t["entry"]: t for t in rows_of(text, "creature_template")}
    hp4, base = S.data.get("HP4", {}), base_health(LS)
    lost = sorted(e for e in list(S.data.get("BOSSES", {})) if e not in ct)
    assert not lost, ("bosses without a staged template", lost)
    mine = {e: t for e, t in ct.items() if fights(S, t)}
    f = File(S, "20_raid_difficulties", "25 players, 10 heroic, 25 heroic", (
        "%d creatures fight; entries + 1,400,000 (25), + 1,500,000 (10 heroic), + 1,600,000 (25 heroic). Health x %s, swings x %s." % (
            len(mine), " / ".join("%.2f" % x for x in HP_FACTOR), " / ".join("%g" % x for x in SWING_FACTOR)),
        "Script and AI names stand on the base row only, as the core wants it. Needs 02_templates.sql."))
    rows, cols, table = [], list(next(iter(ct.values()))), []
    # The core saves a raid for its players only when a creature with flags_extra 1 dies. A boss that yields has to do it in his script.
    lock = [c[1] for c in S.data.get("CREDIT", ()) if c[1] in mine and not ct[c[1]]["flags_extra"] & 1]
    own = {r["Entry"] for r in rows_of(staged(S, "24_raid_loot.sql", ""), "creature_loot_template") if r["Reference"]}
    for e, t in sorted(mine.items()):
        k4, _why = hp4.get(e, (HP_FACTOR, ""))
        health = [t["HealthModifier"] * k for k in k4]
        for k, h in enumerate(health):
            assert h * base[t["unit_class"]] < MAX_HEALTH or t["maxlevel"] < 200, ("health overflows", e, t["name"], MODES[k][0], h)
        for k in (1, 2, 3):
            r = dict(t, entry=e + MODES[k][1], HealthModifier=round(health[k], 4), DamageModifier=round(t["DamageModifier"] * SWING_FACTOR[k], 4))
            r.update({c: "" for c in ("ScriptName", "AIName")}, flags_extra=t["flags_extra"] | (e in lock))
            r.update({"difficulty_entry_%d" % n: 0 for n in (1, 2, 3)})
            if r["entry"] in own:
                r["lootid"] = r["entry"]                       # d_raid_loot.py writes a table for each difficulty of a boss
            elif e in S.data.get("BOSSES", {}):
                r["lootid"] = 0                                # one of several that share the loot, or a chest holds it
            rows.append([r[c] for c in cols])
        table.append((e, t["name"], S.data.get("BOSSES", {}).get(e), [round(h * base[t["unit_class"]]) for h in health]))
    ids = [r[cols.index("entry")] for r in rows]
    f.put("creature_template", "`entry` IN " + inside(ids), cols, rows)
    for t in COPIES:
        got = rows_of(text, t)
        key = next((c for c in ("CreatureID", "CreatureId", "entry", "npc_entry") if got and c in got[0]), None)
        new = [dict(r, **{key: r[key] + off}) for r in got if r[key] in mine for _n, off in MODES[1:]]
        if new:
            f.put(t, "`%s` IN %s" % (key, inside(r[key] for r in new)), list(new[0]), [list(r.values()) for r in sorted(new, key=lambda r: r[key])])
    f.add("", "UPDATE `creature_template` SET %s WHERE `entry` IN %s;" % (
        ", ".join("`difficulty_entry_%d` = `entry` + %d" % (k, MODES[k][1]) for k in (1, 2, 3)), inside(mine)))
    if lock:
        f.add("", "-- their death saves the raid for the week", "UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 1 WHERE `entry` IN %s;" % inside(lock))
        f.undo += ["", "UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~1 WHERE `entry` IN %s;" % inside(lock)]
    bare = [e for e in mine if e in S.data.get("BOSSES", {}) and e not in own and ct[e]["lootid"]]
    if own and bare:
        f.add("UPDATE `creature_template` SET `lootid` = 0 WHERE `entry` IN %s;" % inside(bare))
    f.undo += ["", "UPDATE `creature_template` SET `difficulty_entry_1` = 0, `difficulty_entry_2` = 0, `difficulty_entry_3` = 0 WHERE `entry` IN %s;" % inside(mine)]
    f.write()
    dps = raid_dps(S.map)
    lines = ["%d creatures with rows for four difficulties; a raid of ten does %d a second" % (len(mine), dps), "",
             "| Boss | health 10 | 25 | 10 heroic | 25 heroic | seconds for ten |", "|---|---|---|---|---|---|"]
    lines += ["| %s | %s | %d |" % (b, " | ".join("{:,}".format(x) for x in h), h[0] / dps) for _e, _n, b, h in table if b]
    top = sorted((x for x in table if not x[2]), key=lambda x: -x[3][0])[:12]
    lines += ["", "Highest of the others, seconds for ten: " + ", ".join("%s %d" % (n, h[0] / dps) for _e, n, _b, h in top)]
    print("\n".join(lines))
    with open(LS.OUT + "/raid_health.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    return mine


def map_data(S):
    import runpy
    path = "%s/map_%d.py" % (D.DIR, S.map)
    return runpy.run_path(path) if os.path.exists(path) else None


def instance(S, LS):
    """21_raid_instance.sql; needs map_<map>.py (ENCOUNTERS, TRIGGERS, POINTS, OUTSIDE, LFG)."""
    md = map_data(S)
    if md is None:
        print("21_raid_instance.sql: not written, dungeons/map_%d.py is missing" % S.map)
        return
    import d_map_rows as MR
    credit = S.data["CREDIT"]
    assert [c[0] for c in credit] == [e for e, _b in md["ENCOUNTERS"]], "CREDIT and ENCOUNTERS differ"
    il, hero, _enter, _items = GEAR[S.map]
    n, i = len(credit), D.ORDER.index(S.map)
    first = {t: MR.BLOCKS[t][0] + MR.BLOCKS[t][1] * i for t in ("DungeonEncounter", "AreaTrigger")}
    name = S.data.get("TITLE", md["NAME"])
    arrive, out = md["POINTS"]["arrival"], md["OUTSIDE"]
    f = File(S, "21_raid_instance", "instance, ways in and out, encounters, access, group finder", (
        "The weekly lock is the 604,800 seconds of the four MapDifficulty rows (map_rows). Ids of encounters, triggers and finder rows",
        "are those of the staged tables."))
    f.put("instance_template", "`map` = %d" % S.map, ("map", "parent", "script", "allowMount"), [(S.map, S.data.get("PARENT", 1220), S.data["INSTANCE_SCRIPT"], 0)])
    # 04_spawns.sql (written by the zones' importer) says 1 = 10 normal only: without this the other three difficulties are empty
    f.add("", *("UPDATE `%s` SET `spawnMask` = 15 WHERE `map` = %d AND `spawnMask` = 1;" % (t, S.map) for t in ("creature", "gameobject")))
    # Legion's bosses and their guards have an hour: a dead boss would come back in the same evening and take his DONE with him
    f.add("UPDATE `creature` SET `spawntimesecs` = 604800 WHERE `map` = %d AND `spawntimesecs` BETWEEN 1800 AND 604799;" % S.map)
    trig, tele = [], []
    for k, (what, (mp, x, y, z, s)) in enumerate(md["TRIGGERS"].items()):
        t = first["AreaTrigger"] + k
        trig.append((t, mp, x, y, z) + ((float(s), 0, 0, 0, 0) if not isinstance(s, tuple) else (0,) + tuple(s)))
        goal = (S.map, *arrive) if mp != S.map else (S.data.get("PARENT", 1220), *out)
        if what not in md.get("NO_TELEPORT", ()):
            tele.append((t, "%s - %s" % (name, "Exit" if mp == S.map else "Entrance"), *goal))
    f.put("areatrigger", "`entry` IN " + inside(r[0] for r in trig), ("entry", "map", "x", "y", "z", "radius", "length", "width", "height", "orientation"), trig)
    f.put("areatrigger_teleport", "`ID` IN " + inside(r[0] for r in tele), ("ID", "Name", "target_map", "target_position_x", "target_position_y",
                                                                             "target_position_z", "target_orientation"), tele)
    if "GRAVEYARD" in S.data:
        g, gn, *where = S.data["GRAVEYARD"]
        if where:
            f.put("game_graveyard", "`ID` = %d" % g, ("ID", "Map", "x", "y", "z", "Comment"), [(g, *where[0], "Broken Isles - %s" % gn)])
        f.put("graveyard_zone", "`GhostZone` = %d" % S.zone, ("ID", "GhostZone", "Faction", "Comment"), [(g, S.zone, 0, "DC%d %s - %s" % (S.map, name, gn))])
    else:
        print("no GRAVEYARD in the data file: no graveyard_zone row")
    enc = [(first["DungeonEncounter"] + d * n + k, 0, c[1], md["LFG"][d] if k == n - 1 and d < 2 else 0, "%s (%s)" % (c[2], MODES[d][0]))
           for d in range(4) for k, c in enumerate(credit)]
    f.put("instance_encounters", "`entry` IN " + inside(r[0] for r in enc), ("entry", "creditType", "creditEntry", "lastEncounterDungeon", "comment"), enc)
    f.put("lfg_dungeon_template", "`dungeonId` IN " + inside(md["LFG"]), ("dungeonId", "name", "position_x", "position_y", "position_z", "orientation"),
          [(g, "%s (%s)" % (name, MODES[k][0]), *arrive) for k, g in enumerate(md["LFG"])])
    # the ids behind everybody else's; a second run keeps the four it has
    m = S.map
    f.add("", "SET @DAT_ID := (SELECT `id` - 1 FROM `dungeon_access_template` WHERE `map_id` = %d AND `difficulty` = 0 ORDER BY `id` LIMIT 1);" % m)
    f.add(*("SET @DAT_ID := (SELECT @DAT_ID FROM `dungeon_access_template` WHERE `map_id` = %d AND `difficulty` = %d AND `id` = @DAT_ID + %d LIMIT 1);" % (
        m, k, k + 1) for k in (1, 2, 3)))
    f.add("SET @DAT_ID := CASE WHEN @DAT_ID IS NULL THEN (SELECT `id` FROM `dungeon_access_template` WHERE `map_id` <> %d ORDER BY `id` DESC LIMIT 1) ELSE @DAT_ID END;" % m)
    f.do += ["DELETE FROM `dungeon_access_template` WHERE `map_id` = %d;" % m,
             "INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES",
             ",\n".join("(@DAT_ID + %d,%d,%d,255,0,0,%s)" % (k + 1, m, k, lit("%s - %s" % (name, MODES[k][0]))) for k in range(4)) + ";"]
    f.undo += ["", "DELETE FROM `dungeon_access_template` WHERE `map_id` = %d;" % m]
    a = re.sub(r"\W", "", S.data.get("TELE", S.folder))
    b = a + "Inside"
    f.add("", "SET @TELE_ID := (SELECT `id` - 1 FROM `game_tele` WHERE `name` = '%s' ORDER BY `id` LIMIT 1);" % a,
          "SET @TELE_ID := (SELECT @TELE_ID FROM `game_tele` WHERE `name` = '%s' AND `id` = @TELE_ID + 2 LIMIT 1);" % b,
          "SET @TELE_ID := CASE WHEN @TELE_ID IS NULL THEN (SELECT `id` FROM `game_tele` WHERE `name` NOT IN ('%s','%s') ORDER BY `id` DESC LIMIT 1) ELSE @TELE_ID END;" % (a, b),
          "DELETE FROM `game_tele` WHERE `name` IN ('%s','%s');" % (a, b),
          "INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES",
          "(@TELE_ID + 1,%s,%d,'%s'),\n(@TELE_ID + 2,%s,%d,'%s');" % (",".join(lit(float(v)) for v in out), S.data.get("PARENT", 1220), a,
                                                                       ",".join(lit(float(v)) for v in arrive), m, b))
    f.undo += ["", "DELETE FROM `game_tele` WHERE `name` IN ('%s','%s');" % (a, b)]
    f.put("dc_vault_raid_item_level", "`map_id` = %d" % m, ("map_id", "difficulty", "item_level", "comment"),
          [(m, k, (il, il, hero, hero)[k], "%s %s" % (name, MODES[k][0])) for k in range(4)])
    f.write()


def variants(LS):
    path = LS.OUT + "/spell_variants.json"
    if not os.path.exists(path):
        return {}
    with open(path, encoding="utf-8") as fh:
        return {int(k): v for k, v in json.load(fh).items()}


def spell_scripts(S, LS):
    own, var = S.data.get("SPELL_SCRIPTS", {}), variants(LS)
    rows = sorted({(i, name) for name, ids in own.items() for s in (ids if isinstance(ids, (tuple, list, set)) else (ids,)) for i in var.get(s, [s])})
    if not rows:
        return
    f = File(S, "22_raid_spell_scripts", "scripts of spells", ("%d scripts; a spell with an id of its own on heroic has a row for both." % len(own),))
    f.put("spell_script_names", "`ScriptName` IN (%s)" % ",".join(lit(x) for x in sorted(own)), ("spell_id", "ScriptName"), rows)
    f.write()


def main():
    S = D.activate(int(sys.argv[1]))
    assert S.map in D.RAIDS, "not a raid"
    LS = S.LS
    sys.path.insert(0, os.path.join(LS.PANDARIA_TOOLS, "..", "..", "Uldum", "tools"))
    from sqlrows_lite import table_rows
    difficulties(S, LS, table_rows)
    instance(S, LS)
    spell_scripts(S, LS)


if __name__ == "__main__":
    main()
