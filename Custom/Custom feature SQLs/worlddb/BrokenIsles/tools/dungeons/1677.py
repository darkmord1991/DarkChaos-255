"""Cathedral of Eternal Night (map 1677): everything the tools d_*.py cannot know by themselves. Names are explained in
d_build.py, d_import.py and d_rules.py; the method and the state stand in BrokenIsles/CathedralOfEternalNight/."""
import glob
import re
import sqlite3

MAP = 1677
CPP = "K:/tmp/legion_step3/dungeons/CathedralOfEternalNight/cpp/BrokenIsles/CathedralOfEternalNight"

# ---- out of the C++ itself, so that the lists cannot part from it ----------------------------------------------------
SPELLS, SCRIPT_NAMES, SPELL_SCRIPTS, _NPC = {}, {}, {}, set()
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")):
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    SPELLS.update({int(_id): _name for _name, _id in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", _t)})
    _NPC |= {int(_id) for _id in re.findall(r"\bNPC_\w+\s*=\s*(\d{5,6})\b", _t)}
    for _name, _ids in re.findall(r"^ \*   ((?:boss|npc|spell)_\w+)((?: *(?:\(\w+\))?,?\s*\*?\s+\d{6})+)", _t.split("*/")[1], re.M):
        _ids = tuple(int(x) for x in re.findall(r"\d{6}", _ids))
        (SPELL_SCRIPTS if _name.startswith("spell_") else SCRIPT_NAMES)[_name] = _ids

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {46244: "Cathedral of Eternal Night: Altar of the Aegis"}
_ARTIFACT = "belongs to an artifact weapon"
_KEYSTONE = "belongs to retail's keystone run"
_CAUGHT = "a script summons it; the dump caught it in the middle of a fight"
LEFT_OUT = {("creature", 111221): _ARTIFACT, ("creature", 120241): _ARTIFACT, ("creature", 120246): _ARTIFACT,
            ("creature", 120652): _KEYSTONE, ("creature", 119190): _CAUGHT, ("creature", 119169): _CAUGHT,
            ("creature", 120207): "an invisible helper of the bats; instance_cathedral_of_eternal_night does its work",
            ("creature", 121102): "an invisible helper of the last scene; the instance script holds the place itself",
            ("creature", 118642): "circles forty yards above the summit: nobody reaches it, and it would keep the group in combat",
            ("gameobject", 211989): _KEYSTONE, ("gameobject", 246779): _KEYSTONE, ("gameobject", 269843): _KEYSTONE,
            ("gameobject", 268726): "no source has a template for it"}
_IDLE = "stands open: Legion lets a click open it for three seconds, bots do not click"
DOORS = {269221: (1, "garden, to the stairs: Agronox"), 268709: (0, "library, west: shut while Thrashbite fights"),
         268710: (1, "library, east: Thrashbite"), 268680: (0, "top, west: shut while Domatrax or Mephistroth fights"),
         269121: (0, "fel barrier west of Nal'asha: shut while she fights"), 269122: (1, "fel barrier east of Nal'asha: her death"),
         268711: (0, _IDLE), 268712: (0, _IDLE), 268713: (0, _IDLE), 268714: (0, _IDLE), 269042: (0, _IDLE),
         268372: (1, "bookcase"), 268373: (1, "bookcase"), 268374: (1, "bookcase"), 268375: (1, "bookcase")}

# ---- wrong rows of the sources ---------------------------------------------------------------------------------------
# bfa_world holds only empty shells (type 0, rank 0, level 1, faction 7) for most creatures of this dungeon. Reforged has
# them from the 7.3.5 client's own cache (creature_template_wdb) and from its creature_template.
_DB = "K:/tmp/legion_step0/db/%s.sqlite"
_CON = sqlite3.connect("file:" + _DB % "bfa" + "?mode=ro", uri=True)
_SPAWNED = {r[0] for r in _CON.execute("SELECT DISTINCT id FROM creature WHERE map = ?", (MAP,))} - {
    e for k, e in LEFT_OUT if k == "creature"}
# 119883 lends its look to the portals of Domatrax (235827, 235881), 120646 is the book of the Wondrous Library, 120650 comes out of it
SUMMONED = tuple(sorted(_NPC - _SPAWNED | {119883, 120646, 120650}))
_OBJECTS = {269173: "the Aegis of the last scene", 268708: "the fel fire of the last room", 269939: "the Legion Cache"}


def _templates():
    con = {}
    for name in ("bfa", "reforged"):
        con[name] = sqlite3.connect("file:" + _DB % name + "?mode=ro", uri=True)
        con[name].row_factory = sqlite3.Row
    ref, out = con["reforged"], []
    here = _SPAWNED | set(SUMMONED)
    empty = [r[0] for r in con["bfa"].execute(
        "SELECT entry FROM creature_template WHERE type = 0 AND `rank` = 0 AND HealthModifier IN (1, 3) AND entry IN (%s)" %
        ",".join(map(str, sorted(here))))]
    for e in sorted(empty):
        w = ref.execute("SELECT * FROM creature_template_wdb WHERE Entry = ?", (e,)).fetchone()
        t = ref.execute("SELECT * FROM creature_template WHERE entry = ?", (e,)).fetchone()
        if not w:
            continue
        rank = 1 if w["Classification"] == 3 else w["Classification"]
        new = {"type": w["Type"], "rank": 0 if rank > 4 else rank, "Health_mod": w["HpMulti"], "Mana_mod": w["PowerMulti"],
               "family": w["Family"], "type_flags": w["TypeFlags"] & 0x7FFFFFFF}
        if t:
            new.update({"faction": t["faction"], "minlevel": t["minlevel"], "maxlevel": t["maxlevel"], "unit_class": t["unit_class"],
                        "unit_flags": t["unit_flags"] & 0x7FFFFFFF, "unit_flags2": t["unit_flags2"], "npcflag": t["npcflag"],
                        "flags_extra": t["flags_extra"], "speed_walk": t["speed_walk"], "speed_run": t["speed_run"],
                        "baseattacktime": t["baseattacktime"] or 2000, "rangeattacktime": t["rangeattacktime"] or 2000,
                        "lootid": t["lootid"], "mingold": t["mingold"], "maxgold": t["maxgold"], "HoverHeight": t["HoverHeight"]})
        out.append(("UPDATE creature_template SET %s WHERE entry = %d" % (
            ", ".join("`%s` = %r" % kv for kv in new.items()), e), "template %d %s from Reforged" % (e, w["Name1"])))
    for e, what in _OBJECTS.items():
        t = ref.execute("SELECT * FROM gameobject_template WHERE entry = ?", (e,)).fetchone()
        out.append(("UPDATE gameobject_template SET type = %d, displayId = %d, size = %r WHERE entry = %d" % (
            t["type"], t["displayId"], t["size"], e), "look of %d, %s, from Reforged" % (e, what)))
    return out


def _addons():
    """bfa_world has no creature_template_addon for this dungeon; Reforged has. bytes1 50331648 = flies."""
    out = []
    for e, bytes1, emote, auras, why in (
            (117590, 0, 0, "234034", "the dark look of the Shadows"), (118418, 0, 0, "238406", "the shine of the Aegis"),
            (120793, 50331648, 0, "", "Mephistroth hovers in the first scene"), (121982, 50331648, 0, "", "Illidan fights in the air"),
            (121231, 50331648, 0, "", "circles above the summit"), (120556, 50331648, 0, "", "circles in the shaft"),
            (120776, 0, 438, "", "fights in the hall"), (121023, 0, 0, "35356", "lies dead at the foot of the tower")):
        out += [("DELETE FROM creature_template_addon WHERE entry = %d" % e, "addon %d" % e),
                ("INSERT INTO creature_template_addon (entry, path_id, mount, bytes1, bytes2, emote, ai_anim_kit, movement_anim_kit, "
                 "melee_anim_kit, auras) VALUES (%d, 0, 0, %d, 1, %d, 0, 0, 0, '%s')" % (e, bytes1, emote, auras), "addon %d: %s" % (e, why))]
    # ten of the fourteen soldiers of entry 119768 are dead; the four before the Dreadwings live
    gone = "SELECT guid FROM creature WHERE map = 1677 AND id = 119768 AND NOT (position_x > -540 AND position_y < 2390)"
    out += [("DELETE FROM creature_addon WHERE guid IN (%s)" % gone, "the dead soldiers"),
            ("INSERT INTO creature_addon (guid, path_id, mount, bytes1, bytes2, emote, ai_anim_kit, movement_anim_kit, melee_anim_kit, auras) "
             "SELECT guid, 0, 0, 0, 1, 0, 0, 0, 0, '35356' FROM (%s)" % gone, "the dead soldiers lie in the hall")]
    return out


SOURCE_SLIPS = _templates() + [
    # the dump wrote the rotation of the building into every door and shelf; the orientation is the object's own
    ("UPDATE gameobject SET rotation0 = 0, rotation1 = 0, rotation2 = 0, rotation3 = 0 WHERE map = 1677 AND rotation2 "
     "BETWEEN -0.72 AND -0.70", "objects turned by their orientation"),
    # Legion's own goal is a line of a criteria tree (58079) that 3.3.5 does not have
    ("UPDATE quest_objective SET type = 0, objectId = 116944, description = 'Mephistroth slain' WHERE id = 289603",
     "quest 46244: Mephistroth himself is the goal"),
    ("UPDATE quest_template SET Level = -1 WHERE Id = 46244", "quest 46244: as high as the player, like the other instances' quests"),
    ("UPDATE creature_template SET InhabitType = 4 WHERE entry IN (120556, 120793, 121231, 121982)", "they hang in the air"),
    ("UPDATE creature_template SET gossip_menu_id = 0, npcflag = 0 WHERE entry = 120792", "Illidan of the first scene: menu 21173 is another one's here"),
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1677 AND spawntimesecs < 86400",
     "Legion's hour: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
    ("DELETE FROM creature_loot_template WHERE item IN (129117, 129140, 129864, 129888)", "things for quests of Legion's professions, which nobody has here"),
    ("DELETE FROM creature_loot_template WHERE item = 137677", "Fel Blood: a quest item of Azsuna without a chance and without its quest here"),
    ("UPDATE creature_loot_template SET groupid = 1 WHERE entry IN (120366, 120779)", "their grey things belong to one group, as on 118714 and 118724"),
    ("UPDATE creature_template SET lootid = 0 WHERE entry IN (118717, 118719)", "imp and scavenger: only things without a chance; money stays"),
    # the Dreadhunter flies a round over the open shaft; nobody on foot can follow him there: he keeps to the ledge
    ("DELETE FROM waypoint_data WHERE id = 9000060 AND point IN (1, 2, 3, 7)", "121553: no way over the shaft"),
    ("UPDATE creature SET position_x = -582.868, position_y = 2417.36, position_z = 334.45, orientation = 5.58 WHERE map = 1677 AND id = 121553",
     "121553: stands on the ledge"),
    ("UPDATE waypoint_data SET position_z = CASE point WHEN 5 THEN 334.45 ELSE 334.2 END WHERE id = 9000060", "121553: his way was three yards above the floor"),
] + _addons()

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
BOSSES = {117193: "Agronox", 117194: "Thrashbite the Scornful", 118804: "Domatrax", 116944: "Mephistroth"}
_LONG = "Legion's own %s would make the fight longer than 90 seconds for five"
HEALTH = {117194: (45, _LONG % 60), 118804: (50, _LONG % 80.4), 116944: (45, _LONG % 60 + ", besides the shadow phases")}

# ---- d_import.py -----------------------------------------------------------------------------------------------------
_SKY = "circles in the air as a picture; it would drag the group into a fight nobody can reach"
_AIR = {"unit_flags": (0x2 | 0x40 | 0x100 | 0x200 | 0x8000 | 0x2000000, _SKY)}
_SEEN = "retail shows it to everybody; with flag 128 our client would not get it at all"
TEMPLATE = {121231: _AIR, 120556: _AIR,
            118418: {"npcflag": (0, "npc_cen_aegis_of_mephistroth gives it to the tank by itself: bots do not click")},
            121102: {"flags_extra": (0, _SEEN), "faction": (14, "carries Mephistroth's orb")},
            121318: {"flags_extra": (0, _SEEN)},
            121710: {"unit_flags": (0x2000002, "Thrashbite's cudgel hits players; who is immune to them (0x100) cannot")},
            121553: {"npcflag": (0, "nothing to click on him")}}

# ---- d_zone.py, legion_spells.py: spells ------------------------------------------------------------------------------
SPELLS.update({s: "read by its script" for ids in SPELL_SCRIPTS.values() for s in ids})
# cast by those above or by the look of a creature
SPELLS.update(dict.fromkeys((239037, 236482, 236551, 233177, 240279, 238655, 239320), "second spell of one in the C++"))
# areas on the ground: spell -> (yards, the spell that hurts whoever stands there)
GROUND = {236640: (3.5, 239037), 233176: (4, 233177), 238655: (4, 233177), 240294: (2, 240295), 237320: (4, 237325),
          236966: (3, 213124), 237573: (9, 237583)}
# looks of areas that move or do something special: a dummy aura on whoever carries them, the script does the rest
WORN = {239350: "the dome of the Aegis against Chaotic Energy", 236233: "the orb a Shadow of Mephistroth sends at Illidan",
        239323: "the burning orb of the Felblaze Orb", 241598: "the shield of the Shadow Wall"}
SPELL_FIX = {
    238469: {"why": "Scornful Charge hits everybody on a line (target 134, which 3.3.5 does not know): everybody around the caster, and "
                    "spell_cen_scornful_charge keeps who stood on his way",
             "effects": {0: {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15}, 1: {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15}}},
    234705: {"why": "a teleport without a place: boss_mephistroth moves him", "effects": {0: None}}}

CONES = {233155: 60, 236543: 45, 236975: 60, 237596: 60, 237599: 60, 238653: 60, 239558: 60}      # Legion's own angles

# ---- d_instance.py ---------------------------------------------------------------------------------------------------
INSTANCE = {"script": "instance_cathedral_of_eternal_night", "short": "CEN", "timer": 1980,
            "quest_master": {"display": 65834, "quests": [46244]}}          # Khadgar's look: the quest is his
