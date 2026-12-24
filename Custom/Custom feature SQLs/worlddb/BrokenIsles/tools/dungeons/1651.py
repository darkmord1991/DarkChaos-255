"""Return to Karazhan (map 1651): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py, d_rules.py, d_instance.py and d_loot.py; the method and the state stand in BrokenIsles/ReturnToKarazhan/."""
import glob
import re
import sqlite3

MAP = 1651
CPP = "K:/tmp/legion_step3/dungeons/ReturnToKarazhan/cpp/BrokenIsles/ReturnToKarazhan"

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
# Both start at Khadgar beside the entrance (115496) and end there or at the Khadgar who comes after the last boss (115497).
QUESTS = {44734: "Fragments of the Past", 44735: "Return to Karazhan: In the Eye of the Beholder"}
GOALS = {"44734": {"goals": [286889, 286890, 287656, 287655], "why": "3.3.5 holds four goals of this kind: the fragment of the "
                   "Menagerie goes, so the four others all lie in the lower half"}}

_STOCK = "a creature of the stock raid (map 532) that the dump holds here too"
_FOREIGN = "a leftover of the stock raid or of another map in the dump"
_FIGHT = "its boss's script summons it; the dump caught it in the middle of a fight"
_HELPER = "an invisible helper without a script"
_SCENE = "belongs to a scene (3.3.5 has none); the scripts bring who is needed"
_KEYSTONE = "belongs to retail's keystone run"
_NO_LOOK = "no source has a look for it"
LEFT_OUT = {("creature", 16424): _STOCK, ("creature", 16425): _STOCK, ("creature", 17672): _STOCK, ("creature", 18342): _STOCK,
            ("creature", 18654): _STOCK, ("creature", 63420): _HELPER, ("creature", 73400): _FOREIGN, ("creature", 79535): _HELPER,
            ("creature", 105422): _FOREIGN, ("creature", 111345): _HELPER, ("creature", 114938): _HELPER,
            ("creature", 114940): _FOREIGN, ("creature", 115115): "spiders at the zero point of the map",
            ("creature", 114834): _FOREIGN, ("creature", 114835): _FOREIGN, ("creature", 114839): _FOREIGN,
            ("creature", 114842): _FOREIGN, ("creature", 114843): _FOREIGN, ("creature", 114844): _FOREIGN,
            ("creature", 116418): _FOREIGN, ("creature", 116494): "stands outside the room, behind its walls",
            ("creature", 115386): "the board of the chess game: the King's script does its work",
            ("creature", 115213): _SCENE, ("creature", 115487): _SCENE, ("creature", 115489): _SCENE, ("creature", 115490): _SCENE,
            ("creature", 115491): _SCENE, ("creature", 114462): _SCENE, ("creature", 116804): _SCENE, ("creature", 116124): _SCENE,
            ("creature", 114463): _SCENE,
            ("gameobject", 265486): "the ship itself: a creature shows it (114913), the map holds the deck"}
LEFT_OUT.update({("creature", e): _FIGHT for e in (
    114260, 114261, 114264, 114265, 114266, 114317, 114318, 114319, 114321, 114408, 114471, 114895, 114913, 115694, 115730, 115734,
    115789)})

# Reforged holds this instance once and complete; bfa_world has nearly everything twice (104 Phantom Guests for 80) and no doors.
_CREATURES = (
    113971, 114247, 114252, 114312, 114334, 114338, 114339, 114350, 114364, 114526, 114541, 114542, 114544, 114552, 114554, 114555,
    114556, 114584, 114616, 114624, 114625, 114626, 114627, 114628, 114629, 114632, 114633, 114634, 114636, 114637, 114646, 114647,
    114648, 114649, 114714, 114715, 114716, 114783, 114790, 114792, 114794, 114796, 114799, 114801, 114802, 114803, 114804, 114815,
    115013, 115019, 115020, 115030, 115032, 115033, 115034, 115038, 115057, 115059, 115061, 115062, 115063, 115101, 115103, 115105,
    115113, 115118, 115123, 115124, 115388, 115395, 115401, 115402, 115406, 115407, 115417, 115418, 115419, 115484, 115486, 115488,
    115496, 115501, 115743, 115746, 115757, 115765, 115831, 115967, 115976, 115981, 115982, 115983, 115984, 115985, 115986, 116002,
    116003, 116491, 116495, 116549, 116550, 116551, 116573, 116864, 116865)
_NO_OBJECTS = {211988: _KEYSTONE, 239408: _KEYSTONE, 246779: _KEYSTONE, 269852: _KEYSTONE, 269871: _KEYSTONE, 269940: _KEYSTONE,
               267924: "an invisible wall of the keystone run", 269904: "an invisible wall of the keystone run",
               265486: "the ship itself", 266295: _NO_LOOK, 266576: _NO_LOOK, 266577: _NO_LOOK, 267190: _NO_LOOK,
               266878: "a book of retail's riddle", 266826: "a chest without loot in every source",
               **{e: "a closed book of a retail world quest" for e in (265597, 265598, 265599, 265600, 265602, 265603, 265604, 265605)}}
_DB = "K:/tmp/legion_step0/db/%s.sqlite"


def _con(name):
    con = sqlite3.connect("file:" + _DB % name + "?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


_REF, _BFA = _con("reforged"), _con("bfa")
FROM = {("creature", e): "reforged" for e in _CREATURES}
FROM.update({("gameobject", r[0]): "reforged" for r in _REF.execute("SELECT DISTINCT id FROM gameobject WHERE map = 1651 ORDER BY id")
             if r[0] not in _NO_OBJECTS})
LEFT_OUT.update({("gameobject", e): w for e, w in _NO_OBJECTS.items()})

_IDLE = "stands open: Legion lets a click open it for three seconds, bots do not click"
_LOWER = "to the upper half: open once Moroes is dead"
DOORS = {259694: (1, "stage door, left: open once the opera is over"), 259702: (0, "stage door, right: shut while the opera plays"),
         259684: (1, "the curtain: opens when the play starts"), 259730: (1, "to the ballroom of Moroes: open once the opera is over"),
         269977: (0, "ballroom: shut while Moroes fights"), 269978: (0, "ballroom: shut while Moroes fights"),
         259689: (1, _LOWER), 266803: (1, _LOWER), 266804: (1, _LOWER),
         266508: (1, "the wall behind the Curator: open once he is dead"), 266806: (0, "a wall of the library that stands open"),
         266846: (0, "the Shade's door: shut while he fights"), 266510: (1, "the bookcase behind the Shade: open once he is dead"),
         266656: (1, "the Nether Barrier behind the chess board: open once the King has fallen"),
         266593: (0, "the tower of Viz'aduum: shut while he fights"),
         259690: (0, _IDLE), 259697: (0, _IDLE), 259728: (0, _IDLE), 259985: (0, _IDLE), 265488: (0, _IDLE)}

# ---- wrong rows of the sources ---------------------------------------------------------------------------------------
# Creatures only the C++ brings (their templates are written all the same)
SUMMONED = (
    114264, 114315,                                                                     # Midnight, Intangible Presence
    114251, 114284, 114324, 115005, 115007, 115022,                                     # opera: Wikket
    114261, 114265, 114260, 114266, 114471,                                             # opera: Westfall Story
    114328, 114329, 114330, 114522, 114545, 114551, 114583, 116574,                     # opera: Beautiful Beast
    114316, 114317, 114318, 114319, 114320, 114321, 114327, 115426, 115427,             # Moroes
    114249, 114675, 114408,                                                             # the Curator, the Shade, Loose Mana
    115274, 114913, 115694, 115730, 115734, 115493, 115789, 115497, 114463,             # Viz'aduum
    114895, 114903, 115213)                                                             # Nightbane
_FAR = "hangs 70 yards and more below the library, where nobody comes"
DROP_NEAR = [("creature", 115484, x, y, _FAR) for x, y in ((-4593.4, -2214.7), (-4581.1, -2173.8), (-4700.4, -2243.3), (-4693.8, -2133.9),
                                                          (-4615.6, -2285.8))]
DROP_NEAR.append(("creature", 115831, 4151.0, -2032.0, "stands seven yards from the place where a group arrives"))


def _templates():
    """bfa_world has only empty shells of some creatures; Reforged has them out of the 7.3.5 client's own cache."""
    ref, out = _REF, []
    here = {e for k, e in FROM if k == "creature"} | set(SUMMONED) | {114262}
    empty = [r[0] for r in _BFA.execute("SELECT entry FROM creature_template WHERE type = 0 AND `rank` = 0 AND entry IN (%s)" %
                                        ",".join(map(str, sorted(here))))]
    for e in sorted(empty):
        w = ref.execute("SELECT * FROM creature_template_wdb WHERE Entry = ?", (e,)).fetchone()
        t = ref.execute("SELECT * FROM creature_template WHERE entry = ?", (e,)).fetchone()
        rank = 1 if w["Classification"] == 3 else w["Classification"]
        new = {"type": w["Type"], "rank": 0 if rank > 4 else rank, "Health_mod": w["HpMulti"], "Mana_mod": w["PowerMulti"],
               "family": w["Family"], "type_flags": w["TypeFlags"] & 0x7FFFFFFF, "faction": t["faction"],
               "minlevel": t["minlevel"], "maxlevel": t["maxlevel"], "unit_class": t["unit_class"],
               "unit_flags": t["unit_flags"] & 0x7FFFFFFF, "unit_flags2": t["unit_flags2"], "npcflag": t["npcflag"],
               "flags_extra": t["flags_extra"], "speed_walk": t["speed_walk"], "speed_run": t["speed_run"],
               "baseattacktime": t["baseattacktime"] or 2000, "rangeattacktime": t["rangeattacktime"] or 2000,
               "lootid": t["lootid"], "mingold": t["mingold"], "maxgold": t["maxgold"], "HoverHeight": t["HoverHeight"]}
        out.append(("UPDATE creature_template SET %s WHERE entry = %d" % (
            ", ".join("`%s` = %r" % kv for kv in new.items()), e), "template %d %s from Reforged" % (e, w["Name1"])))
    return out


# The stage's decor of two plays has no template in any source; the looks have telling file names (7du_karazhanb_opera2/3_*).
_DECOR = {260298: ("Beauty and the Beast - background", 38485), 260299: ("Beauty and the Beast - stone", 38486),
          260300: ("Beauty and the Beast - stone", 38487), 260301: ("Beauty and the Beast - Tree", 38488),
          260303: ("Beauty and the Beast - flower", 38489), 260311: ("Background", 38495), 260312: ("Furnace", 38496),
          260313: ("Mechanisms", 38497)}
SOURCE_SLIPS = _templates()
for _e, (_n, _d) in _DECOR.items():
    SOURCE_SLIPS += [("DELETE FROM gameobject_template WHERE entry = %d" % _e, "decor %d" % _e),
                     ("INSERT INTO gameobject_template (entry, type, displayId, name, size) VALUES (%d, 5, %d, '%s', 1)" % (_e, _d, _n),
                      "decor of the opera's stage: look by its file name")]
SOURCE_SLIPS += [
    ("UPDATE gameobject_template SET type = 3, displayId = 259 WHERE entry = 266592",
     "the chest after the Mana Devourer: bfa_world has an empty shell; Legion's look 10315 (treasurechest04) is not on the server, 259 is its brother of 3.3.5"),
    ("UPDATE gameobject SET spawntimesecs = 604800 WHERE id = 266592", "it stands behind the Mana Devourer, where nobody comes before he is dead: opened once"),
    ("DELETE FROM creature_loot_template WHERE entry = (SELECT lootid FROM creature_template WHERE entry = 114252)",
     "the Mana Devourer: what he has lies in that chest"),
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1651 AND spawntimesecs < 86400",
     "Legion's two hours: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
    ("UPDATE quest_objective SET type = 0, objectId = 114790 WHERE questId = 44735", "a criterion of retail -> Viz'aduum's death"),
    ("DELETE FROM creature_queststarter WHERE quest IN (44734, 44735)", "their giver stands in Dalaran's Violet Citadel"),
    ("DELETE FROM creature_questender WHERE quest IN (44734, 44735)", "the same"),
    ("INSERT INTO creature_queststarter (id, quest) VALUES (115496, 44734), (115496, 44735)", "Khadgar beside the entrance"),
    ("INSERT INTO creature_questender (id, quest) VALUES (115496, 44734), (115496, 44735), (115497, 44734), (115497, 44735)",
     "Khadgar beside the entrance, and the one who comes after the last boss")]

# bfa_world holds no weapon for anybody here; Reforged has them (hands in columns 1, 3 and 5)
_HERE = {e for k, e in FROM if k == "creature"} | set(SUMMONED) | {114262}
SOURCE_SLIPS += [("INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES (%d, %d, %d, %d, %d)" % tuple(r),
                  "weapons of %d from Reforged" % r[0])
                 for r in _REF.execute("SELECT CreatureID, ID, ItemID1, ItemID3, ItemID5 FROM creature_equip_template ORDER BY CreatureID, ID")
                 if r[0] in _HERE]

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
# 7.1 opened this instance on Mythic only: its Health_mod is three times that of the other five-mans (28-40). Each fight gets what
# they have.
BOSSES = {114262: "Attumen the Huntsman", 114264: "Midnight", 113971: "Maiden of Virtue", 114312: "Moroes", 114247: "The Curator",
          114350: "Shade of Medivh", 114252: "Mana Devourer", 114790: "Viz'aduum the Watcher", 114895: "Nightbane",
          114251: "Galindre", 114284: "Elfyra", 114261: "Toe Knee", 114260: "Mrrgria", 114328: "Coggleston", 114329: "Luminore",
          114330: "Babblet", 114522: "Mrs. Cauldrons"}
_M = "Legion's %s is made for its Mythic only version"
HEALTH = {114262: (30, "Attumen 35, his horse 24.5: together one boss"), 114264: (12, "see Attumen"),
          113971: (38, _M % 118), 114312: (28, _M % 85 + "; four guests fight beside him"), 114247: (45, _M % 145 + ", and he takes "
          "double damage while he recharges"), 114350: (36, _M % 110), 114790: (45, _M % 120), 114895: (45, _M % 125),
          114251: (38, "one pool for both witches"), 114284: (38, "one pool for both witches"),
          114261: (17, "two bosses and six helpers share the play"), 114260: (17, "the same"),
          114328: (14, "four bosses share the play"), 114329: (10, "the same"), 114330: (8, "the same"), 114522: (9, "the same"),
          114903: (10, "57 for a skeleton that has to die before Nightbane lands"), 114675: (4, "three of them at once"),
          114249: (1.6, "one every ten seconds"), 114324: (1, "three at once"), 114471: (3, "a wave of the play"),
          114265: (4, "three at once"), 114266: (4, "three at once")}
HEALTH.update({e: (5, "four of the six guests fight beside Moroes") for e in range(114316, 114322)})
HEALTH.update({115388: (9, "takes a tenth of the damage while his pieces stand"), 115395: (5, "one of seven pieces"),
               115401: (3.5, "one of seven pieces"), 115402: (3.5, "one of seven pieces"), 115406: (3.5, "one of seven pieces"),
               115407: (3.5, "one of seven pieces")})
HEALTH.update({115730: (3.5, "one every three seconds while the rift is open, four at most"), 116574: (1, "a fork that Coggleston throws")})
LEVELLED = {114315, 114327, 115274, 114913, 115694, 114471, 114408}

_AIR = "stands in the air in every source, and none of them says that it flies"
FLOOR = {"inhabit": {"115484": [4, _AIR], "116551": [4, _AIR], "116864": [4, _AIR], "116865": [4, _AIR],
                     "115419": [5, "two of the Ancient Tomes hang nine yards above the floor"]}, "spawns": []}

# ---- d_import.py -----------------------------------------------------------------------------------------------------
_QUIET = 0x2000300 | 2                    # not attackable by anybody, not selectable, no fight
_SIGHT = "only to be looked at"
TEMPLATE = {114262: {"type_flags": (270532716 | 0x800, "Attumen fights on Midnight's back: without this flag the core lets him dismount at once")},
            114584: {"faction": (14, "bfa_world has a shell with a friendly faction")},
            114633: {"faction": (14, "bfa_world has a shell with a friendly faction")},
            114555: {"faction": (35, "one of the five ghost hunters; the others are friendly")},
            114649: {"faction": (35, "one of the five ghost hunters; the others are friendly")},
            115743: {"unit_flags": (_QUIET, _SIGHT)}, 115746: {"unit_flags": (_QUIET, _SIGHT)},
            114913: {"unit_flags": (_QUIET, _SIGHT)}, 115694: {"unit_flags": (_QUIET, "cannot be harmed in Legion either")},
            115496: {"npcflag": (3, "gives and ends the quests, takes a group to the upper half")},
            115497: {"npcflag": (3, "ends the quests, brings the group out")},
            115038: {"npcflag": (1, "starts Nightbane")}, 114339: {"npcflag": (1, "starts the opera")}}
TEMPLATE.update({e: {"unit_flags": (_QUIET, _SIGHT)} for e in (115030, 115032, 115033, 115034, 115057, 115118, 115123, 115124,
                                                               116551, 116864, 116865)})
TEMPLATE[115213] = dict(TEMPLATE.get(115213, {}), flags_extra=(0x200, "it flies for a time by its script: without 0x200 the core brings it down at the next step (d_floaters.py, 12-24)"))
_OWN = "the script does it (go_portal_to_entrance_rtk)"
_CLICK = "the script does it (go_moroes_ghost_trap_rtk)"
_CHEST = "a chest everybody in the group may open once"
GO_TEMPLATE = {266858: {"Data0": (0, _OWN)}, 259928: {"Data0": (0, _CLICK), "Data1": (0, _CLICK)},
               266592: {"Data0": (57, _CHEST), "Data2": (0, _CHEST), "Data3": (1, _CHEST), "Data15": (1, _CHEST)}}
SCRIPT_NAMES = {}
GO_SCRIPT_NAMES = {}
# ground areas (effect 179): spell -> (yards, the spell whose auras go in; 0 = only shown, the script does the rest)
GROUND = {227789: (5, 227848),     # Maiden: Sacred Ground
          227289: (3, 227465),     # the Curator: Power Discharge
          228257: (4, 228261),     # the Shade: Flame Wreath
          227523: (10, 227524),    # Mana Devourer: Energy Void
          227296: (2, 0),          # Mana Devourer: Loose Mana
          229249: (4, 229250),     # Viz'aduum: Fel Flames
          228864: (8, 228808),     # Nightbane: Charred Earth
          227471: (3, 227480),     # Toe Knee: Dashing Flame Gale
          228197: (2, 228200),     # Luminore: Burning Blaze
          229570: (3, 0), 229564: (3, 0), 229560: (3, 0), 229546: (3, 0), 229392: (3, 0), 229426: (3, 0)}      # chess: burning tiles
GROUND.update({229611: (5, 0),           # Erudite Slayer: Heavy Smash (the pull itself is left out)
               227927: (5, 227931)})     # Ghostly Understudy: a spotlight, who stands in it deals half as much again
WORN = {227779: "the Shade: the blizzard of Ceaseless Winter; the script looks who stands still"}

_NEARBY = "3.3.5 has no list of who is meant (target 38 without conditions takes whoever is nearest, players too)"
_POOL = "a pool that would kill within three or four seconds: bots need a moment to step out"
SPELL_FIX = {
    228001: {"why": "Pennies From Heaven: Legion names its targets by entry, and without the list the ghosts were hit too: the players there",
             "effects": {0: {"ImplicitTarget_1": 16}}},
    227404: {"why": "Attumen: the spectre is a creature of its own here, nobody has to be made a vehicle", "effects":
             {0: {"EffectAura": 4, "EffectMiscValue_0": 0}}},
    227502: {"why": "Mana Devourer: the damage of Unstable Mana is effect 3, 3.3.5 has three effects; the one for pets makes room", "effects":
             {2: {"EffectAura": 3, "EffectAuraPeriod": 3000, "EffectBasePoints": 29000}, 3: None}},
    227578: {"why": _NEARBY + ": the script names Moroes", "effects": {0: {"ImplicitTarget_0": 25}}},
    227616: {"why": _NEARBY + ": the script names Moroes", "effects": {0: {"ImplicitTarget_0": 25}, 1: {"ImplicitTarget_0": 25}}},
    228362: {"why": _NEARBY + ": the wyrms only show it", "effects": {0: {"EffectAura": 4, "EffectBasePoints": 0, "ImplicitTarget_0": 1}}},
    232695: {"why": _NEARBY, "effects": {0: {"ImplicitTarget_0": 3}}},
    233210: {"why": _NEARBY, "effects": {0: {"ImplicitTarget_0": 3}}},
    230084: {"why": _NEARBY + ": Viz'aduum channels by himself", "effects": {0: {"ImplicitTarget_0": 1}}},
    230089: {"why": _NEARBY, "effects": {0: {"ImplicitTarget_0": 1}}},
    228837: {"why": "Nightbane's fear: target 7 without conditions takes his own skeletons too", "effects":
             {0: {"ImplicitTarget_1": 15, "EffectRadiusIndex_0": 12}, 1: {"ImplicitTarget_1": 15, "EffectRadiusIndex_0": 12}}},
    227257: {"why": "50,000 yards: the whole instance", "effects": {0: {"EffectRadiusIndex_0": 12}}},
    228524: {"why": "50,000 yards: the whole instance", "effects": {0: {"EffectRadiusIndex_0": 12}}},
    229298: {"why": "chess: the script casts the second spell itself", "effects": {1: None, 2: None}},
    228835: {"why": "Absorb Vitality: the tools do not scale what swallows healing: eleven times a player's health", "effects":
             {1: {"EffectBasePoints": 40000}}},
    228844: {"why": "Burning Bones: a quarter of a player's health every two seconds for half a minute", "effects": {0: {"EffectBasePoints": 130000}}},
    228864: {"why": _POOL, "effects": {0: {"EffectBasePoints": 80000}}},
    229249: {"why": _POOL, "effects": {0: {"EffectBasePoints": 215000}}}}
# degrees of Legion's cones; Will Breaker, the steeds' charge and Disintegrate are lines there (15, 4 and 5 yards wide)
CONES = {227339: 35, 227493: 60, 227672: 30, 228603: 20, 228625: 53, 228785: 30, 228986: 30, 229151: 15, 229608: 120, 229623: 30,
         230002: 90, 241774: 60}

# ---- d_journal.py: one play an evening, so each has a boss of its own that holds its list ----------------------------------
JOURNAL = {1820: 114251, 1826: 114261, 1827: 114328, 1818: ("gameobject", 266592)}

# ---- d_instance.py -------------------------------------------------------------------------------------------------------
_LOWER_START, _UPPER_START = (-11055.9, -1977.38, 101.35, 0.8488), (-11144.8, -1887.55, 165.77, 0.6444)
INSTANCE = {"script": "instance_return_to_karazhan", "short": "KARA", "timer": 3600,
            # bits as in ENCOUNTERS of map_1651.py; the opera has other actors in each play, so Barnes stands for it (credited by the script)
            "credits": {0: 114339, 1: 113971, 2: 114262, 3: 114312, 4: 114247, 5: 114252, 6: 114350, 7: 114790, 8: 114895},
            "lfg": {1475: (3, _LOWER_START), 1476: (3, _LOWER_START), 1474: (7, _UPPER_START), 1477: (7, _UPPER_START)},
            "quest_master": {"display": 65834, "quests": sorted(QUESTS)}}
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
            SCRIPT_NAMES[_name] = _ids
        else:
            GO_SCRIPT_NAMES.update({x: _name for x in _ids})
