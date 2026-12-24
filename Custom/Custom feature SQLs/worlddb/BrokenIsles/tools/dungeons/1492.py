"""Maw of Souls (map 1492): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_rules.py, d_instance.py, d_loot.py and d_client.py."""
import csv
import glob
import os
import re

MAP = 1492
ZONES_BEFORE = (7334, 7558, 7503, 7541)       # Stormheim is live before it: the portal and Helya are also the zone's
MINE = (96759,)                              # Stormheim's quest 43596 asks for Helya, so the zone brings a plain copy of her
CPP = "K:/tmp/legion_step3/dungeons/MawOfSouls/cpp/BrokenIsles/MawOfSouls"

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
# 43596 "Maw of Souls: Piercing the Mists" (kill Helya) is Stormheim's: its rows stand in that zone's files.
QUESTS = {}
_CREW = "Skjal's script summons the crew"
_HELYA = "Helya's fight, caught in the middle; her script summons it"
LEFT_OUT = {("creature", 59018): "an invisible helper without a script", ("creature", 99307): _CREW,
            ("creature", 114288): _CREW, ("creature", 114289): _CREW, ("creature", 99033): _CREW,
            ("creature", 100733): "Skjal's charge, caught in the middle of a fight; the spell makes them",
            ("creature", 97099): _HELYA, ("creature", 99800): _HELYA, ("creature", 99803): _HELYA, ("creature", 100361): _HELYA,
            ("creature", 101504): _HELYA, ("creature", 101814): _HELYA, ("creature", 102306): _HELYA,
            ("gameobject", 243403): "an invisible wall in the place of the Wall of Souls",
            ("gameobject", 246919): "the ship stands in the map itself (map_1492.py)",
            ("gameobject", 249462): "for a quest of the class halls", ("gameobject", 251960): "for an artifact weapon",
            ("gameobject", 246125): "for a quest of a profession", ("gameobject", 253993): "a box for retail's archaeology event"}
FROM = {("creature", 96754): "reforged", ("creature", 102325): "argus",
        ("gameobject", 246947): "reforged", ("gameobject", 246435): "reforged", ("gameobject", 265477): "reforged",
        ("gameobject", 246763): "reforged", ("gameobject", 246838): "reforged", ("gameobject", 246986): "reforged",
        ("gameobject", 246988): "argus", ("gameobject", 246890): "argus"}
DROP_NEAR = [("creature", e, x, y, _CREW) for e, x, y in (
    (97200, 2940.3, 918.5), (97200, 2925.5, 919.2), (97365, 2940.3, 918.5), (97365, 2925.5, 919.2),
    (98919, 2940.3, 918.5), (98919, 2925.5, 919.2), (98919, 2926.1, 896.6), (98919, 2932.7, 897.0))]
_HOURS = 7200


def _mob(entry, x, y, z, o):
    return "creature", dict(id=entry, x=x, y=y, z=z, o=o, secs=_HOURS, area=7812)


# Spawns that only the other two dumps have
HAND = [_mob(97097, 2938.0, 677.8, 527.9, 1.73), _mob(97097, 2929.5, 678.7, 527.9, 1.43),
        _mob(97043, 7356.3, 7300.1, 43.6, 2.47), _mob(97365, 2906.2, 742.0, 515.1, 1.62),
        _mob(99188, 2930.9, 841.4, 515.2, 1.55), _mob(99188, 2935.7, 841.9, 515.2, 1.58)]
_CAGE = "a cage that never opens"
DOORS = {246947: (1, "the Walls of Souls: open once Harbaron is dead"), 246888: (0, "Harbaron: his deck, shut while he fights"),
         246435: (1, "the fog before Helya: gone once Skjal is dead"), 265476: (1, "the fog before Helya, left"),
         265477: (1, "the fog before Helya, right"), 246889: (0, "a door that stands open"), 246890: (0, "a door that stands open"),
         245062: (1, _CAGE), 245063: (1, _CAGE), 245064: (1, _CAGE), 245065: (1, _CAGE), 245066: (1, _CAGE), 245067: (1, _CAGE),
         246985: (1, _CAGE), 246986: (1, _CAGE), 246987: (1, _CAGE), 246988: (1, _CAGE), 246989: (1, _CAGE)}
DOORS.update({e: (1, "a hatch of Helya's deck, shut") for e in range(246834, 246845)})

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {96756: "Ymiron, the Fallen King", 96754: "Harbaron", 99307: "Skjal", 96759: "Helya"}
_GRASPING = (98363, 100354, 100360, 100362)
FIGHTS = set(_GRASPING) | {99801, 98693, 98761}
LEVELLED = {100188: "its blow comes from itself", 102306: "a pool", 98989: "a scythe", 6800001: "an essence"}
_NO_GEAR = {"npcflag": (0, "a click would only show a gear: nothing answers it"), "VehicleId": (0, "3.3.5 has no such vehicle and nobody rides it")}
_ROWER = {"unit_flags": (0x2008340, "they row and fight nobody")}
_UNSEEN = (0x2000300, "nobody selects it and it fights nobody")
TEMPLATE = {97043: dict(_NO_GEAR), 102108: dict(_NO_GEAR), 98291: dict(_ROWER), 102326: dict(_ROWER),
            103115: {"unit_flags": _UNSEEN, "VehicleId": (0, "3.3.5 has no such vehicle and nobody rides it")},
            114712: {"unit_flags": (0x8340, "they die in Ymiron's first scene, nobody fights them")},
            99447: {"faction": (16, "bfa_world's shell is friendly; Reforged's faction")},
            100188: {"unit_flags": (0x2000002, "its blow has to hit players, nobody fights it")}}
TEMPLATE[97163] = {"unit_flags": (0x8000, "they attack, so players have to be able to target them (Reforged's flags)")}
TEMPLATE[102108].update({"faction": (35, "a prisoner on a spear"), "unit_flags": (0x2000300, "scenery: without this she would attack whoever comes by")})
for _e in (102894, 102896):
    TEMPLATE[_e] = {"faction": (35, "a prisoner in a cage; 83 is a friend of the Horde and a foe of the Alliance"), "unit_flags": (0x300, "scenery")}
for _e in (102742, 102769):
    TEMPLATE[_e] = {"unit_flags": (0x300, "scenery, nobody fights it (Reforged's flags)")}
for _e in (96756, 96754):                      # Helya gives up: her script binds
    TEMPLATE.setdefault(_e, {})["flags_extra"] = (1, "heroic: the death binds the group to this copy, as with Pandaria's bosses")
for _e, _w in ((96759, "Torrent at the bow"), (99307, "Debilitating Shout")):
    TEMPLATE.setdefault(_e, {})["CreatureImmunitiesId"] = (-286, "the set of the bosses without the mechanic 'interrupt': %s can be stopped" % _w)

# ---- floor (from servermaps/floor.json, decided by hand) -------------------------------------------------------------
# What hangs stays where Legion has it: the horn on its stand, the cages on their gallows, the portal, the gate over the cliffs.
# The heights go in after SOURCE_SLIPS (12-24): the rowers have their new entries there.
FLOOR = {"inhabit": {"104906": [4, "Captured Val'kyr: in chains beside Harbaron's deck"], "102896": [4, "Enslaved Shieldmaiden: in a cage that hangs"]},
         "spawns": [
    {"table": "creature", "entry": 98291, "x": 2910.15, "y": 833.02, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 98291, "x": 2909.14, "y": 814.58, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 98291, "x": 2910.78, "y": 793.19, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 98291, "x": 2911.36, "y": 773.13, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 98291, "x": 2911.23, "y": 753.98, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 102326, "x": 2952.94, "y": 832.23, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 102326, "x": 2953.83, "y": 811.56, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 102326, "x": 2953.64, "y": 752.06, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 102326, "x": 2955.68, "y": 771.23, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 102326, "x": 2955.65, "y": 791.93, "z": 515.16, "why": "a rower stands on the floor of the hold"},
    {"table": "creature", "entry": 98291, "x": 2910.15, "y": 851.96, "drop": True, "why": "a rower outside of the hull"},
    {"table": "creature", "entry": 101502, "x": 3023.58, "y": 1233.93, "drop": True, "why": "a tentacle in the sea, 180 yards behind Helya"},
    {"table": "creature", "entry": 101502, "x": 2838.5, "y": 1233.93, "drop": True, "why": "a tentacle in the sea, 180 yards behind Helya"},
    {"table": "gameobject", "entry": 246763, "x": 2933.33, "y": 800.0, "drop": True, "why": "the sea and the sky around the ship: the terrain places the same model"}]}

# ---- creatures only the C++ brings -----------------------------------------------------------------------------------
SUMMONED = (98246,                           # Ymiron, heroic: Risen Warrior
            98989, 98693, 98761,             # Harbaron: a scythe, Shackled Servitor, Soul Fragment
            99307, 99033, 98973, 99447,      # Skjal, one of his crew and his skeletons
            99801, 100188, 102306, 99578, 6800001) + _GRASPING      # Helya: tentacles, a pool, her look at the bow; Ymiron: DC's essence
SOURCE_SLIPS = [
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1492", "a dead boss must not come back while the group is inside"),
    ("UPDATE creature_template_addon SET auras = '' WHERE entry IN (96756, 96759, 97119)", "a kneeling king, a scream, a sleeping hound: moments of the dump"),
    ("UPDATE creature_addon SET auras = '' WHERE guid IN (SELECT guid FROM creature WHERE map = 1492 AND id = 96756)", "the kneeling king"),
    ("UPDATE creature_addon SET auras = replace(auras, '197227 ', '') WHERE guid IN (SELECT guid FROM creature WHERE map = 1492 AND id = 98919)", "a kneeling Swiftblade"),
    ("UPDATE creature SET id = CASE id WHEN 102325 THEN 98291 ELSE 102326 END WHERE id IN (102325, 102327) AND map = 1492",
     "the rowers sit on invisible vehicles: here they stand at their oars themselves"),
    ("UPDATE gameobject SET spawntimesecs = -86400 WHERE id IN (246036, 267034) AND map = 1492", "Helya's chest and the way out: the instance script shows them"),
    ("UPDATE creature_template SET unit_flags = 0x2000300, flags_extra = 0 WHERE entry IN (98989, 102306)", "seen by its spell look, touched by nobody"),
    ("UPDATE smart_scripts SET action_param1 = 199250, target_type = 2 WHERE entryorguid = 98919 AND source_type = 0 AND id = 1", "Swiftblade: 185325 is a rogue's"),
    ("DELETE FROM smart_scripts WHERE entryorguid = 97185 AND source_type = 0 AND id IN (0, 3, 4)", "Grimewalker: passive for good; 115905 is a pandaren's"),
    ("UPDATE smart_scripts SET event_type = 0, event_param1 = 7000, event_param2 = 8000, event_param3 = 15000, event_param4 = 16000 "
     "WHERE entryorguid = 97185 AND source_type = 0 AND id = 1", "Grimewalker: Bile Breath hung on the line above"),
    # DC's own: Legion has areas there (5016)
    ("CREATE TEMP TABLE _light AS SELECT * FROM creature_template WHERE entry = 102306", "Essence of Bane"),
    ("UPDATE _light SET entry = 6800001, name = 'Essence of Bane', modelid1 = 11686, modelid2 = 0, ScriptName = ''", "DC's own creature: wears the look of the area"),
    ("INSERT INTO creature_template SELECT * FROM _light", "Essence of Bane"), ("DROP TABLE _light", "Essence of Bane")]

# ---- spells ----------------------------------------------------------------------------------------------------------
GROUND = {194232: (4, 194235),               # Harbaron, heroic: Nether Rip
          201567: (3, 201566),               # Seacursed Slaver: Swirling Muck, a pool in front instead of one that rolls
          194101: (4, 194102)}               # The Grimewalker: Poisonous Sludge
WORN = {193465: "Ymiron: an essence of Bane"}
CONES = {194099: 45, 199061: 45, 227234: 40}                 # degrees of Legion's cones
_NOTHING = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "ImplicitTarget_0": 1,
            "ImplicitTarget_1": 0}
_SAY = {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0}          # a dummy: the script does the work
_KILLS = "it triggers a kill of everything around (a helper's in Legion)"


def _louder(percent, why, *off):
    fx = {1: {"Effect": 6, "EffectAura": 79, "EffectBasePoints": percent, "EffectMiscValue_0": 127, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0}}
    fx.update({i: None for i in off})
    return {"why": why, "effects": fx}


SPELL_FIX = {
    195167: {"why": "the pool in a hatch: an area that only shows itself (LOOK_OF), the script hurts",
             "effects": {0: {"Effect": 27, "EffectAura": 4, "EffectBasePoints": 0, "EffectAuraPeriod": 0, "EffectTriggerSpell": 0, "EffectMiscValue_0": 0,
                             "ImplicitTarget_0": 18, "ImplicitTarget_1": 28, "EffectRadiusIndex_0": 15, "EffectRadiusIndex_1": 15}, 1: None},
             "SpellMisc": {"DurationIndex": 6}},
    194665: {"why": "the script kills the slaves; the trigger would kill everybody", "effects": {1: None}},
    193460: {"why": "the script summons the essences", "effects": {0: _NOTHING}},
    193566: {"why": "the script raises them", "effects": {0: _SAY}},
    193594: {"why": "the script summons the warrior, the damage stays", "effects": {0: None}},
    194216: {"why": "the script draws the line", "effects": {0: _SAY}},
    194218: {"why": "the script says who stands in the line, each once", "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}}},
    198580: {"why": "the script changes the look", "effects": {1: None}},
    194231: {"why": "the script summons the servitor", "effects": {0: _SAY}},
    194325: {"why": "the script tears the soul", "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}, 1: None}},
    194375: {"why": "the growth is the script's", "effects": {1: None}},
    194266: _louder(15, "Legion's 'this spell only' aura: 3.3.5 can raise all its damage"),
    196534: _louder(20, "as 194266", 2),
    198520: _louder(15, "as 194266", 2),
    196885: {"why": "the script steps through the veil", "effects": {0: {**_SAY, "ImplicitTarget_0": 6}, 1: None}, "SpellMisc": {"Speed": 0}},
    195033: {"why": _KILLS, "effects": {1: None}}, 195035: {"why": _KILLS, "effects": {1: None}}, 195038: {"why": _KILLS, "effects": {1: None}},
    195036: {"why": _KILLS, "effects": {1: None}},
    197112: {"why": "the script casts the blow", "effects": {1: None}},
    197117: {"why": "its targets need a list of creatures here: players and their pets", "effects": {0: {"ImplicitTarget_1": 16}, 1: {"ImplicitTarget_1": 16}}},
    198180: {"why": "a stun would count as crowd control: only the look", "effects": {0: _NOTHING, 1: None}},
    196450: {"why": "as 198180", "effects": {0: _NOTHING, 1: None}},
    197734: {"why": "the script moves her", "effects": {1: None}},
    202470: {"why": "four seconds over a hundred yards (the converter reads seconds for forty)", "effects": {}, "SpellMisc": {"Speed": 1.6}},
    202088: {"why": "the script aims", "effects": {0: _SAY}},
    227233: {"why": "only the channel", "effects": {0: _SAY}},
    227234: {"why": "Legion's 'this spell only' aura", "effects": {1: None}},
    199589: {"why": "its missiles choose friends and foes by scripts of retail: a pulse around the caster",
             "effects": {0: {"EffectAura": 23, "EffectAuraPeriod": 2000, "EffectTriggerSpell": 199519}}},
    199519: {"why": "the pulse of 199589", "effects": {0: {"ImplicitTarget_0": 18, "ImplicitTarget_1": 31, "EffectRadiusIndex_0": 13, "EffectRadiusIndex_1": 13},
                                                           1: {"ImplicitTarget_0": 18, "ImplicitTarget_1": 16, "EffectRadiusIndex_0": 13, "EffectRadiusIndex_1": 13}}},
    202408: {"why": "each of its five flares is a missile of its own in retail", "effects": {0: {"Effect": 2, "EffectBasePoints": 66024, "EffectTriggerSpell": 0}}},
    194442: {"why": "the barrel would roll as an area: it hits its target at once", "effects": {0: {"Effect": 2, "EffectBasePoints": 204249}, 1: None}},
    199061: {"why": "the absorbed healing is not scaled by the converter", "effects": {1: {"EffectBasePoints": 3750}}},
    198405: {"why": "a slow is negative here", "effects": {1: {"EffectBasePoints": -30}}},
    198374: {"why": "a slow is negative here", "effects": {1: {"EffectBasePoints": -20}}}}
# Three things a player has to see have no look that 3.3.5 can draw: they wear the look of a relative. legion_visuals.py reads the
# tables in <stage>/visuals/wago_735 before the common ones; the list of looks is written there.
LOOK_OF = {195167: (52522, "Swirling Pool: the brackish pool of the Slavers' Swirling Muck"),
           198580: (50132, "Cosmic Scythe: the shadow on the ground of the Essence of Bane (Legion shows the scythe itself, an item)"),
           194101: (8964, "Poisonous Sludge: the green pool of Toxic Pool (38718)")}


def _look_of():
    folder, key = os.path.dirname(os.path.dirname(os.path.dirname(CPP))) + "/visuals/wago_735", repr(sorted((s, v) for s, (v, _w) in LOOK_OF.items()))
    if not os.path.isdir(folder) or (os.path.exists(folder + "/look_of.key") and open(folder + "/look_of.key").read() == key):
        return
    with open("K:/tmp/legion_step0/wago_735/SpellXSpellVisual.csv", encoding="utf-8-sig", newline="") as fh:
        rows = list(csv.reader(fh))
    s, v = rows[0].index("SpellID"), rows[0].index("SpellVisualID")
    for r in rows[1:]:
        if int(r[s]) in LOOK_OF:
            r[v] = str(LOOK_OF[int(r[s])][0])
    with open(folder + "/SpellXSpellVisual.csv", "w", encoding="utf-8", newline="") as fh:
        csv.writer(fh, lineterminator="\n").writerows(rows)
    with open(folder + "/look_of.key", "w") as fh:
        fh.write(key)


_look_of()
# spells and script names out of the C++ itself, so that the lists cannot part from it
SPELLS, SCRIPT_NAMES, GO_SCRIPT_NAMES, SPELL_SCRIPTS = {}, {}, {}, {}
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")):
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    for _name, _id in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", _t):
        SPELLS[int(_id)] = _name
    for _name, _kind, _ids in re.findall(r"^ \*   (\w+)\s+(creature|object|spell) (\d[\d, ]*)$", _t, re.M):
        _ids = tuple(int(x) for x in _ids.split(","))
        if _kind == "object":
            GO_SCRIPT_NAMES.update({x: _name for x in _ids})
        else:
            (SCRIPT_NAMES if _kind == "creature" else SPELL_SCRIPTS)[_name] = _ids

# ---- d_journal.py, d_instance.py -------------------------------------------------------------------------------------
JOURNAL = {1663: ("gameobject", 246036)}                     # Helya lets the group go: her loot lies in a chest
INSTANCE = {"script": "instance_maw_of_souls", "short": "MOS", "timer": 1440,
            "credits": {0: 96756, 1: 96754, 2: 96759},
            "quest_master": {"display": 65834, "quests": [43596]}}          # Khadgar's look: the quest is his
