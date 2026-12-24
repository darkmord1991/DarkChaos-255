"""The Nighthold (map 1530, raid): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py, d_rules.py, d_raid.py and d_raid_loot.py; the method and the state stand in BrokenIsles/TheNighthold/.
What belongs to one boss (its summons, spell changes, health, notes for bots) stands in the folder 1530_bosses, one file for each
boss file of the C++; it is joined at the end of this file."""
import glob
import os
import re
import runpy

MAP = 1530
ZONE = 8025
GUID = 6050000
ZONES_BEFORE = (7334, 7558, 7503, 7541, 7637)          # Suramar holds the entrance and is live before it
CPP = "K:/tmp/legion_step3/dungeons/TheNighthold/cpp/BrokenIsles/TheNighthold"
# The spell rows of this raid carry no scaling flag: their amounts are final Legion numbers against a player of that raid.
PLAYER_HP_735 = 4000000

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {45417: "The Nighthold: Lord of the Shadow Council"}
GOALS = {}

_FIGHT = "its boss's script summons it; the dump caught it in the middle of a fight"
_MYTHIC = "only the Mythic version of the raid has it"
_VOICE = "the voice of a player's artifact weapon"
_FOREIGN = "a leftover of another map or of a player in the dump"
_OUTSIDE = "stands far outside of the raid"
_HELPER = "an invisible helper without a script"
LEFT_OUT = {("creature", 73400): _FOREIGN, ("creature", 105422): _FOREIGN, ("creature", 116710): _FOREIGN,
            ("creature", 108144): _MYTHIC, ("creature", 108303): _MYTHIC, ("creature", 108469): _FIGHT,
            ("creature", 114440): _FIGHT, ("creature", 116156): _FIGHT, ("creature", 116233): _FIGHT, ("creature", 114437): _FIGHT,
            ("creature", 106330): _FIGHT, ("creature", 104271): _FIGHT, ("creature", 104214): _FIGHT,
            ("creature", 109164): "the health of Tel'arn's fight in Legion: the script keeps it itself",
            ("creature", 110341): "the health of Tel'arn's fight in Legion: the script keeps it itself",
            ("creature", 64367): _HELPER, ("creature", 68553): _HELPER, ("creature", 92879): _HELPER, ("creature", 103999): _HELPER,
            ("creature", 112767): _HELPER,
            ("creature", 111221): _VOICE, ("creature", 111374): _VOICE, ("creature", 111833): _VOICE, ("creature", 111936): _VOICE,
            ("gameobject", 242174): _OUTSIDE, ("gameobject", 251033): _OUTSIDE, ("gameobject", 251844): _OUTSIDE,
            ("gameobject", 266919): _OUTSIDE}
LEFT_OUT.update({("creature", e): _FIGHT for e in (
    104326, 105315, 105364, 105367, 105370, 105630, 105958, 106545, 106680, 107754, 107980, 108591, 108739, 108934, 109075, 109583,
    109804)})
LEFT_OUT[("creature", 112973)] = "the dump caught them in the fight; HAND sets them where they channel before it"
LEFT_OUT[("gameobject", 266483)] = "Gul'dan's chest: the loot lies on the body, which falls where the raid stands"
LEFT_OUT.update({("gameobject", e): "a boat of Suramar's canals, outside of the raid" for e in (
    254145, 254147, 254148, 254149, 254238, 254239, 254276, 259929, 265469, 265470)})

# bfa_world has the raid from its second half on, but neither the first three bosses nor their trash. Reforged has them; the
# Pulsaurons and the sludge of Trilliax's room are only in Argus.
FROM = {("creature", e): "reforged" for e in (
    102263, 104288, 104415, 103685, 108359, 108360, 108361, 111075, 111081, 111210, 113367, 113512, 115847, 115850, 115914, 116819,
    115499)}
# Thalyssra and her company: only Argus has them on the way in as well as in the catacombs
FROM.update({("creature", e): "argus" for e in (111071, 111073, 112251, 112255, 110791, 110792, 113605, 113608)})
FROM.update({("gameobject", e): "reforged" for e in (
    252323, 252324, 252325, 252326, 253128, 256870, 256884, 256885, 256886, 256888, 256889, 256890, 256891, 256895, 256896, 256897,
    256900, 258846)})

_OPEN = "stands open: nobody would open it again"
_EDGE = "the raid ends here"
DOORS = {252105: (0, "Skorpyron: shut while he fights"), 252103: (1, "behind Skorpyron: open once he is dead"),
         254240: (1, "short way from the entrance up to the courtyard: open once Aluriel is dead"),
         251519: (1, "to the Anomaly: opens once Torm is dead"),
         252349: (0, "the Anomaly: shut while it fights"), 252348: (1, "behind the Anomaly: open once it is dead"),
         251397: (0, "Trilliax: shut while he fights"), 251398: (0, "Trilliax, the second entrance: shut while he fights"),
         250243: (1, "behind Trilliax: open once he is dead"),
         250241: (1, "the cell of an imprint: only Mythic opens it"), 250242: (1, "the cell of an imprint: only Mythic opens it"),
         248932: (0, "Etraeus: shut while he fights"), 252435: (1, "the dome of Etraeus holds the players"),
         251832: (0, "Tel'arn: shut while he fights"), 251833: (0, "Tel'arn: shut while he fights"),
         253178: (0, "Tichondrius: shut while he fights"), 251686: (0, "Tichondrius: shut while he fights"),
         251687: (0, "Tichondrius: shut while he fights"), 253923: (0, "Tichondrius: shut while he fights"),
         253924: (0, "Tichondrius: shut while he fights"),
         251612: (0, "Elisande: shut while she fights"), 252315: (0, "Elisande: shut while she fights"),
         252316: (0, "Elisande: shut while she fights"), 251608: (0, _OPEN), 251610: (0, _OPEN),
         251609: (0, _OPEN), 251611: (0, _OPEN), 251683: (0, _OPEN), 251684: (0, _OPEN), 251685: (0, _OPEN), 251981: (0, _OPEN),
         251982: (0, _OPEN), 251983: (0, _OPEN), 251984: (0, _OPEN), 254242: (0, _OPEN), 254243: (0, _OPEN), 258847: (0, _OPEN),
         266173: (0, _OPEN), 254241: (0, _OPEN), 253988: (0, _OPEN), 253989: (1, _EDGE), 243403: (1, _EDGE)}

# ---- creatures only the C++ brings (their templates are written all the same) ----------------------------------------
SUMMONED = ()
SUMMONED_GO = (248513,)      # Krosus' chest: the instance script sets the one of the running difficulty
HAND = [("creature", dict(id=110791, x=283.6, y=3108.4, z=465.9, o=1.66, secs=604800, area=8025))]        # the third Thalyssra, on the top
DROP_NEAR = [("creature", 106522, 282.1, 3185.8, "a second Khadgar on the way to the top, only for a scene")]
SOURCE_SLIPS = [
    ("UPDATE gameobject SET id = 256872 WHERE map = 1530 AND id IN (256870, 256888, 256889, 256890, 256891, 256895, 256896, 256897, 256900)",
     "nine benches whose template only Reforged has: they did not come at all; 256872 is the same bench, word for word"),
    ("UPDATE quest_objective SET type = 0, objectId = 104154, description = 'Gul''dan slain' WHERE questId = 45417", "a criterion of retail -> Gul'dan's death"),
    ("UPDATE quest_template SET PrevQuestId = 0, NextQuestId = 0, NextQuestIdChain = 0, Level = -1 WHERE Id = 45417",
     "the campaign before and after it is not in the game; as high as the player, like the other instances' quests"),
    ("DELETE FROM creature_queststarter WHERE quest = 45417", "its giver stands on another map"),
    ("INSERT INTO creature_queststarter (id, quest) VALUES (110791, 45417)", "Thalyssra, on the way in"),
    ("UPDATE creature_template SET questItem1 = 0, questItem2 = 0, questItem3 = 0, questItem4 = 0, questItem5 = 0, questItem6 = 0 "
     "WHERE entry IN (111295, 112804, 112955, 112956)", "things of quests that are not in the game"),
    ("DELETE FROM gossip_menu_option WHERE menu_id = 20187", "Suramar's training of the withered, paid with Ancient Mana"),
    ("UPDATE gossip_menu_option SET action_menu_id = 0 WHERE menu_id = 20644 AND id = 1", "the way into that menu"),
    ("UPDATE gameobject_template SET data0 = 0 WHERE entry = 266959", "a lock only for a quest of Legion; nobody can click the field"),
    # auras the dump saw in the middle of a fight, kept as if they were for ever; the scripts lay on what belongs there
    ("UPDATE creature_template_addon SET auras = '' WHERE entry IN (104154, 104528, 106643, 107754, 114437, 114438)", "auras of a running fight"),
    ("UPDATE creature_addon SET auras = '' WHERE guid IN (SELECT guid FROM creature WHERE map = 1530 AND id IN (104154, 104528, 106522, 106643, 116146))",
     "the same, by spawn"),
    ("DELETE FROM gameobject WHERE map = 1530 AND id = 248513", "Krosus' chest from the start: his loot without a fight; the script sets it at his death"),
    # weekly: nobody comes back behind the raid
    ("UPDATE creature SET spawntimesecs = 604800 WHERE map = 1530", "the raid is locked for a week, its creatures stay dead as long")]

# The four pieces of Krosus' walkway (247970 to 247973, type 33) change their look when they crack and break. The looks stand only in
# Legion's DestructibleModelData; these eight pieces of scenery bring them into the lists of the looks (they are never spawned).
_PIECES = [(247970, 32501, 35271), (247971, 32499, 35269), (247972, 32498, 32471), (247973, 32500, 35270)]
for _n, (_e, *_looks) in enumerate(_PIECES):
    for _k, _d in enumerate(_looks):
        _id = 8149901 + 2 * _n + _k
        SUMMONED_GO += (_id,)
        SOURCE_SLIPS += [(s, "the walkway of Krosus: the look of a %s piece" % ("broken" if _k else "cracked")) for s in (
            "CREATE TEMP TABLE nh_piece AS SELECT * FROM gameobject_template WHERE entry = %d" % _e,
            "UPDATE nh_piece SET entry = %d, type = 5, displayId = %d, data0 = 0, data2 = 0, data18 = 0, name = 'Nighthold - Walkway, %s piece %d'"
            % (_id, _d, "broken" if _k else "cracked", _n + 1),
            "INSERT INTO gameobject_template SELECT * FROM nh_piece", "DROP TABLE nh_piece")]
# The light of the Nightwell (251330) stood in Suramar's files, and Suramar's helper took it out again: nothing out there uses it. The raid
# brings its own copy. Its look 34930 comes with map_rows/GameObjectDisplayInfo.csv (tools/nighthold_walkway.py), the model with the map.
SOURCE_SLIPS += [(s, "the light of the Nightwell: a copy of 251330 that belongs to the raid") for s in (
    "CREATE TEMP TABLE nh_light AS SELECT * FROM gameobject_template WHERE entry = 251330", "UPDATE nh_light SET entry = 8149909",
    "INSERT INTO gameobject_template SELECT * FROM nh_light", "DROP TABLE nh_light",
    "UPDATE gameobject SET id = 8149909 WHERE map = 1530 AND id = 251330")]
# bfa_world has no weapon for Torm, Reforged has. (Kuraz'mal, 104537, has one there as well, item 124529, but it has no model in Legion.)
SOURCE_SLIPS += [("INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES (115914, 1, 133982, 0, 0)", "Torm's mace"),
                 ("UPDATE creature SET equipment_id = 1 WHERE map = 1530 AND id = 115914", "and in his hands")]
# bfa_world has 0 as the reach of these looks, and the core makes 1.5 yards of it: Skorpyron's tank would have to stand inside him.
# {look: (bounding radius, reach)} out of ArgusCore and Reforged; the second group is not known there (1, 1) and takes the measure of other
# looks of the same model, by size. work/reach.py lists all of it.
REACH = {
    58623: (0.506, 1.5), 67031: (2.26, 1.5), 67087: (10.401, 11), 67384: (1.93, 4), 68089: (2.08, 2.2), 68101: (3.12, 3.3), 68501: (8, 8), 68565:
    (6.5, 8), 68566: (6.5, 8), 68567: (6.5, 8), 68616: (3.043, 7.5), 68891: (4.16, 4.4), 68903: (2.576, 5.625), 68970: (6.089, 12.5), 69634: (1.25,
    2.5), 69885: (1.522, 3.75), 70177: (2.002, 2), 70244: (1.613, 6), 70667: (1, 12), 70822: (1.346, 4.5), 70823: (1.346, 4.5), 70824: (1.346, 4.5),
    70825: (1.346, 4.5), 71794: (2.029, 5), 72850: (0.811, 2), 73210: (0.542, 5.25), 73967: (2.452, 2.5), 74015: (1.015, 2), 75437: (2.536, 6.25),
    # by the model
    66277: (1.09, 1.73), 68372: (1.01, 4.06), 68625: (2.83, 7.5), 68626: (4.37, 9), 68627: (3.1, 8.4), 68819: (1.61, 6), 69080: (4.21, 3.75), 69877:
    (4.21, 3.75), 69878: (4.21, 3.75)}
SOURCE_SLIPS += [("UPDATE creature_model_info SET bounding_radius = %r, combat_reach = %r WHERE modelid = %d" % (_b, _r, _d), "reach of look %d" % _d)
                 for _d, (_b, _r) in REACH.items()]
# the tower above Gul'dan is one more object of type 33 in Legion; it stays whole here, so it is plain scenery
GO_TEMPLATE = {253462: {"type": (5, "never breaks here: without a row in DestructibleModelData"), "Data18": (0, "the row of that table")}}

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
BOSSES = {102263: "Skorpyron", 104415: "Chronomatic Anomaly", 104288: "Trilliax", 104881: "Spellblade Aluriel",
          103758: "Star Augur Etraeus", 104528: "High Botanist Tel'arn", 101002: "Krosus", 103685: "Tichondrius",
          106643: "Grand Magistrix Elisande", 104154: "Gul'dan"}
HEALTH = {}
LEVELLED = set()

# ---- d_raid.py, d_raid_loot.py ---------------------------------------------------------------------------------------
INSTANCE_SCRIPT = "instance_the_nighthold"
TITLE = "The Nighthold"
CREDIT = [(1849, 102263, "Skorpyron"), (1865, 104415, "Chronomatic Anomaly"), (1867, 104288, "Trilliax"), (1871, 104881, "Spellblade Aluriel"),
          (1863, 103758, "Star Augur Etraeus"), (1886, 104528, "High Botanist Tel'arn"), (1842, 101002, "Krosus"), (1862, 103685, "Tichondrius"),
          (1872, 106643, "Grand Magistrix Elisande"), (1866, 104154, "Gul'dan")]
JOURNAL = {1706: 102263, 1725: 104415, 1731: 104288, 1751: 104881, 1732: 103758, 1761: 104528, 1713: ("gameobject", 248513), 1762: 103685,
           1743: 106643, 1737: 104154}
# weapons instead of relics: look, primary stat (3 agility, 4 strength, 5 intellect), 31 hit / 32 crit / 36 haste / 37 expertise
WEAPONS = {102263: [(112922, 3, (32, 36), "Sting of the Nightwell Scorpid"), (124362, 3, (36, 31), "Chitin-Bound Arbalest")],
           104415: [(118402, 5, (36, 32), "Staff of Stolen Hours"), (112787, 4, (32, 37), "Blade of the Broken Minute")],
           104288: [(113606, 4, (31, 32), "Cleaver of the Perfect Host"), (112769, 5, (32, 36), "Sceptre of the Caretaker")],
           104881: [(124386, 3, (32, 36), "Blade of the Third Enchantment"), (124387, 4, (36, 37), "Aluriel's Parting Edge")],
           103758: [(124381, 5, (32, 36), "Staff of the Last Constellation"), (150488, 3, (36, 32), "Longbow of the Star Augur")],
           104528: [(113652, 3, (32, 31), "Bow of the Midnight Garden"), (150509, 5, (36, 32), "Stem of the Lunar Lotus")],
           248513: [(124388, 4, (32, 37), "Blade of the Shattered Walkway"), (150484, 4, (31, 32), "Fist of the Doom Lord")],
           103685: [(118405, 3, (32, 37), "Talon of the Nathrezim"), (119448, 5, (36, 32), "Reaper of the Endless Night")],
           106643: [(152342, 5, (36, 32), "Staff of the Grand Magistrix"), (152336, 4, (32, 36), "Blade of the Final Hour"),
                    (150521, 3, (31, 32), "Shard of a Rewound Moment")],
           104154: [(141002, 5, (32, 36), "Rod of the Darkness Incarnate"), (124378, 4, (32, 37), "Glaive of the Shadow Council"),
                    (124370, 3, (36, 32), "Hellfire Cannon of the Legion"), (128197, 3, (32, 36), "Edge of the Consumed Soul")]}
GRAVEYARD = (5708, "Suramar - The Nighthold, entrance", (1220, 1226.82, 4210.8, -66.9462))

# ---- d_import.py -----------------------------------------------------------------------------------------------------
_SEAT = "a seat for a scene of retail: a click on it would do nothing here"
TEMPLATE = {e: {"npcflag": (0, _SEAT), "VehicleId": (0, _SEAT)} for e in (102263, 104154, 111071, 111073, 112255)}
TEMPLATE.update({104596: {"npcflag": (0, "a ride for players in Legion's Mythic: here nobody sits on it")},
                 106522: {"npcflag": (3, "without the ride of a scene")},
                 110791: {"faction": (35, "a guest: 2799 is not in our FactionTemplate")},
                 112660: {"faction": (35, "servants of the palace: 2847 is not in our FactionTemplate")},
                 113406: {"faction": (35, "the same: a noble at the Nightwell's wine")},
                 117085: {"faction": (35, "a guest: 2799 is not in our FactionTemplate")}})
SCRIPT_NAMES, GO_SCRIPT_NAMES, SPELL_SCRIPTS = {}, {}, {}
# spells and script names out of the C++ itself, so that the lists cannot part from it
SPELLS = {}
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")):
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    for _name, _id in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", _t):
        SPELLS[int(_id)] = _name
    for _name, _kind, _ids in re.findall(r"^ \*   (\w+)\s+(creature|object) (\d[\d, ]*)$", _t, re.M):
        _ids = tuple(int(x) for x in _ids.split(","))
        if _kind == "creature":
            SCRIPT_NAMES[_name] = SCRIPT_NAMES.get(_name, ()) + _ids
        else:
            GO_SCRIPT_NAMES.update({x: _name for x in _ids})

# ---- the parts of the bosses -----------------------------------------------------------------------------------------
SECONDS = {102263: (300, "one big fight, scorpids beside it")}
WORN, GROUND, SPELL_FIX, BOT_NOTES, RAID_STATES = {}, {}, {}, {}, []
_BOSS = {"anomaly": 104415, "trilliax": 104288, "aluriel": 104881, "etraeus": 103758, "krosus": 101002, "tichondrius": 103685, "telarn": 104528,
         "elisande": 106643, "guldan": 104154}
for _p in sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(__file__)), "1530_bosses", "*.py"))):
    _m, _n = runpy.run_path(_p), os.path.basename(_p)[:-3]
    SUMMONED += tuple(x for x in _m.get("SUMMONED", ()) if x not in SUMMONED)
    SUMMONED_GO += tuple(_m.get("SUMMONED_GO", ()))
    HAND += [(k, dict(dict(secs=604800, area=8025), **v)) for k, v in _m.get("HAND", ())]
    LEFT_OUT.update(_m.get("LEFT_OUT", {}))
    for _mine, _k in ((WORN, "WORN"), (GROUND, "GROUND"), (SPELL_FIX, "SPELL_FIX"), (TEMPLATE, "TEMPLATE"), (SECONDS, "ADD_SHARE")):
        for _e, _v in _m.get(_k, {}).items():
            if _k == "TEMPLATE" and _e in _mine:
                assert not set(_mine[_e]) & set(_v), ("two parts give", _e, _v)
                _v = dict(_mine[_e], **_v)
            else:
                assert _k == "WORN" or _e not in _mine, ("two parts give", _k, _e)
            _mine[_e] = _v
    _s = _m.get("SECONDS")
    if _s:
        SECONDS.update(_s if isinstance(_s, dict) else {_BOSS[_n]: (_s, "the boss alone")})
    RAID_STATES += _m.get("RAID_STATES", ())
    BOT_NOTES[_n] = _m.get("BOT_NOTES", "")


def fixes():
    """What HAND names: the weavers before Tel'arn and the third Thalyssra. Numbers 6,050,001 up."""
    import gen_pandaria_import as G
    rows = G.HAND_SPAWNS.setdefault(ZONE, [])
    for n, (kind, s) in enumerate(HAND, 1):
        assert kind == "creature"
        rows.append(dict(guid=GUID + n, id=s["id"], area=s["area"], at=(s["x"], s["y"], s["z"], s["o"]), secs=s["secs"], quest=0,
                         why="by hand: dungeons/1530.py"))
    return {}
