"""Halls of Valor (map 1477): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_rules.py, d_instance.py, d_loot.py and d_client.py."""
import glob
import re

MAP = 1477
ZONES_BEFORE = (7334, 7558, 7503, 7541)       # Stormheim is live before it: the portal, Odyn, Eyir and her helpers are also the zone's
MINE = (95676,)                              # Stormheim's quests ask for Odyn, so the zone brings a plain copy of him
CPP = "K:/tmp/legion_step3/dungeons/HallsOfValor/cpp/BrokenIsles/HallsOfValor"

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
# 43349 "The Aegis of Aggramar" (starts at the pedestal) ends in Dalaran's Chamber of the Guardian, which this port does not have yet.
# 40072 "Halls of Valor: Securing the Aegis" is Stormheim's: its rows stand in that zone's files; 14_script_rows.sql ends it here.
QUESTS = {}
LEFT_OUT = {("creature", 97795): "Hymdall's script summons the Static Fields under his drakes",
            ("creature", 101459): "the glow of Odyn's chest: the instance script summons it with the chest"}
FROM = {("creature", 99868): "reforged",          # the Fenryr of the fight; the other two dumps have none
        ("creature", 95832): "reforged", ("creature", 97197): "reforged",       # the whole guard on the stairs to Hyrja
        ("creature", 101637): "reforged", ("creature", 101639): "reforged",
        ("gameobject", 258968): "reforged", ("gameobject", 245847): "reforged",         # the chests of Hymdall and Odyn
        ("gameobject", 251991): "reforged"}                                             # the Aegis on its pedestal
DOORS = {245700: (0, "Hymdall: the way in, shut while he fights"), 245701: (1, "Hymdall: the way on, open once he gave up"),
         245702: (0, "Hyrja: her room, shut while she fights"),
         244664: (1, "the Gateway of Splendor: open once Hyrja and Fenryr are dead"),
         246145: (0, "Skovald and Odyn: their hall, shut while one of them fights"),
         245884: (1, "a gate behind Odyn's hall that never opens"), 246144: (1, "the bridge, whole"),
         245695: (1, "Odyn's rune: yellow"), 245696: (1, "Odyn's rune: blue"), 245697: (1, "Odyn's rune: red"),
         245698: (1, "Odyn's rune: white"), 245699: (1, "Odyn's rune: green")}

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {94960: "Hymdall", 95833: "Hyrja", 95674: "Fenryr (first meeting)", 99868: "Fenryr", 95675: "God-King Skovald",
          95676: "Odyn"}
FIGHTS = {95843, 97081, 97083, 97084, 97202, 97219}
HEALTH = {}
_FOE = {"faction": (16, "bfa_world's shell is friendly; Reforged's faction")}
TEMPLATE = {99922: dict(_FOE), 102019: dict(_FOE), 97788: {"VehicleId": (0, "3.3.5 has no such vehicle and nobody rides it")},
            98364: {"npcflag": (0x1000000, "whoever clicks it takes it up")},
            100956: {"faction": (16, "its lightning has to hit players"), "unit_flags": (0x2000002, "a storm: nobody selects or attacks it"),
                     "flags_extra": (2, "it drifts, it does not hunt")}}
_NO_VEHICLE = (0, "3.3.5 has no such vehicle and nobody rides it")
_NO_RIDER = {"npcflag": (0, "its riders are part of its look: 3.3.5 has no such vehicle, and a click would only show a gear"), "VehicleId": _NO_VEHICLE}
for _e in (97068, 99804):
    TEMPLATE[_e] = dict(_NO_RIDER)
TEMPLATE[97788].update(_NO_RIDER)
TEMPLATE[95675] = {"VehicleId": _NO_VEHICLE}
for _e in (95833, 99868, 95675):              # Hymdall and Odyn give up: their scripts bind
    TEMPLATE.setdefault(_e, {})["flags_extra"] = (1, "heroic: the death binds the group to this copy, as with Pandaria's bosses")
# bfa_world saw these after their fight (immune to players 0x100, a friend of all), Reforged and the scripts want them before it
_FIGHT = (0x8040, "bfa_world has him as he stands there after he gave up: immune to players, nobody could ever fight him")
TEMPLATE[94960] = {"faction": (16, "friendly only after he gave up"), "unit_flags": _FIGHT}
TEMPLATE[95674] = {"unit_flags": _FIGHT}
for _e in (97202, 97219):
    TEMPLATE[_e] = {"faction": (16, "neutral only as a spirit; bots do not begin a fight with a neutral one"), "unit_flags": _FIGHT}
TEMPLATE[96611] = {"unit_flags": (0x8040, "bfa_world saw a dead one; Reforged's flags. Fenryr's script lays out his prey"),
                   "unit_flags2": (0x800, "bit 1 draws it dead")}

# ---- floor (from servermaps/floor.json, decided by hand) -------------------------------------------------------------
FLOOR = {"inhabit": {"99891": [4, "Storm Drake: circles high above the hunting ground"]}, "spawns": []}

# ---- creatures and objects only the C++ brings -----------------------------------------------------------------------
_LIGHTS = {6650001: "Orb of Sanctify", 6650002: "Glowing Fragment"}      # DC's own: Legion has moving areas there (4885, 5413)
SUMMONED = (97788, 97960,                    # Hymdall: Storm Drake, Dancing Blade
            99922,                           # Fenryr: Ebonclaw Packmate
            101326, 98364,                   # the kings: Honored Ancestor; Skovald: the Aegis on the ground
            100575, 102019, 101459) + tuple(_LIGHTS)        # Odyn: spear, Obliterator, the glow of the chest
SOURCE_SLIPS = [("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1477", "a dead boss must not come back while the group is inside"),
                ("UPDATE creature_template_addon SET auras = '123978' WHERE entry IN (96609, 96934)", "stags and trappers: Feign Death in the dump"),
                ("UPDATE creature_template_addon SET auras = '199186' WHERE entry = 96608", "worgs: 199184 is one moment of 199186"),
                ("UPDATE creature_template_addon SET auras = '' WHERE entry = 99868", "Fenryr licks his wounds when the script says so"),
                ("UPDATE creature_template SET unit_flags = 0x2000300, modelid1 = 11686, modelid2 = 0, ScriptName = '' WHERE entry = 100575",
                 "the spear is only its aura; nobody selects it"),
                ("UPDATE creature_template SET unit_flags = 0x2000300 WHERE entry = 97960", "the blade is only its aura; nobody selects it")]
def _smart(entry, row, event, times, action, params, target, comment):
    """One SmartAI line in the source's columns."""
    return "INSERT INTO smart_scripts VALUES (%s, '%s')" % (", ".join(str(x) for x in (
        (entry, 0, row, 0, event, 0, 100, 0) + times + (action,) + params + (0,) * (6 - len(params)) + (target,) + (0,) * 7)), comment)


# The same four stand on the tiers of the raid (1648) and cheer there; the raid has to bring that line and its map condition itself.
_CHEER = "entryorguid IN (95834, 95842, 96574, 97087)"
SOURCE_SLIPS += [("DELETE FROM smart_scripts WHERE source_type = 0 AND id = 2 AND action_type = 10 AND " + _CHEER, "cheering is for the raid (1648)"),
                 ("DELETE FROM conditions WHERE SourceTypeOrReferenceId = 22 AND ConditionTypeOrReference = 22 AND ConditionValue1 = 1648",
                  "a condition on the raid's map, which goes live much later")]
SOURCE_SLIPS += [("DELETE FROM smart_scripts WHERE entryorguid = 97197 AND source_type = 0", "Valarjar Purifier: its list names a player's Taunt"),
                 (_smart(97197, 0, 0, (6000, 9000, 14000, 18000), 11, (192563,), 2, "Valarjar Purifier - In Combat - Cast Cleansing Flames"),
                  "Valarjar Purifier: Cleansing Flames"),
                 (_smart(100956, 2, 37, (0, 0, 0, 0), 8, (0,), 1, "Crackling Storm - On Initialize - Set Reactstate Passive"),
                  "Crackling Storm: it drifts, it does not hunt")]
# looks without a reach in bfa_world (the core would make 1.5 yards of it): Reforged's
SOURCE_SLIPS += [("UPDATE creature_model_info SET bounding_radius = %r, combat_reach = %r WHERE modelid = %d" % (_b, _r, _d), "reach of look %d" % _d)
                 for _d, _b, _r in ((67449, 1.50979, 1.875), (68863, 0.892911, 2.0), (74225, 0.381944, 1.65), (74439, 0.892911, 2.0),
                                    (74440, 0.347222, 1.5), (74490, 0.347222, 1.5))]
for _e, _n in _LIGHTS.items():
    SOURCE_SLIPS += [("CREATE TEMP TABLE _light AS SELECT * FROM creature_template WHERE entry = 100575", _n),
                     ("UPDATE _light SET entry = %d, name = '%s', InhabitType = 4" % (_e, _n), "DC's own creature %d: wears the look of the area" % _e),
                     ("INSERT INTO creature_template SELECT * FROM _light", _n), ("DROP TABLE _light", _n)]

# ---- spells ----------------------------------------------------------------------------------------------------------
GROUND = {193704: (3, 193702),               # Skovald: Infernal Flames
          198934: (4, 198936)}               # Valarjar Mystic: Rune of Healing (SPELL_FIX makes it heal)
WORN = {193214: "Hymdall: the whirl of the blade", 188404: "Hymdall: the breath of the drake", 192163: "Hyrja: an orb of Sanctify flies",
        198078: "Odyn: a fragment flies", 198059: "Odyn: the ring of a spear", 193765: "Skovald: the shield of the Aegis",
        198895: "Storm Drake: the Crackling Storm drifts"}
CONES = {198888: 30, 193092: 120, 192018: 25, 199146: 20, 199210: 15}     # degrees of Legion's cones; the last three are lines there
_NOTHING = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "ImplicitTarget_0": 1,
            "ImplicitTarget_1": 0}
SPELL_FIX = {
    191475: {"why": "Ascendance would turn her into the peaceful Hyrja 96646", "effects": {0: _NOTHING, 1: None}},
    200901: {"why": "the area around a helper in the room; the script asks for the distance", "effects": {1: None}},
    193826: {"why": "two streams of helper spells that only show something", "effects": {0: _NOTHING, 1: None}},
    193783: {"why": "an override of buttons that 3.3.5 does not have", "effects": {0: _NOTHING, 2: None}},
    197558: {"why": "the script leaps itself", "effects": {0: _NOTHING}},
    198088: {"why": "a marker of retail's area", "effects": {2: None}},
    200969: {"why": "the script summons the ancestor", "effects": {0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0}}},
    192067: {"why": "its targets need a list of creatures here, and without one it would hit Hyrja too", "effects": {0: {"ImplicitTarget_1": 16}}},
    198605: {"why": "as 192067: only players and their pets", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
    198934: {"why": "a ground that heals the caster's side", "effects": {0: {"EffectAura": 20, "EffectAuraPeriod": 2000, "EffectBasePoints": 3,
                                                                                "ImplicitTarget_1": 29}}},
    198895: {"why": "the storm burns whoever is near it: a pulse instead of the moving area",
             "effects": {0: {"EffectAura": 23, "EffectAuraPeriod": 2000, "EffectTriggerSpell": 198903}}},
    198903: {"why": "one hit a pulse", "effects": {0: {"Effect": 2, "EffectAura": 0, "EffectAuraPeriod": 0, "ImplicitTarget_1": 15}}},
    199805: {"why": "the line of lightning is an area of retail's: the target takes two of its ticks",
             "effects": {0: {"Effect": 2, "EffectBasePoints": 270000}}},
    199341: {"why": "the trap on the ground would be an area without a look: it bites its target at once",
             "effects": {0: {"Effect": 6, "EffectAura": 3, "EffectAuraPeriod": 2000, "EffectBasePoints": 140000, "EffectTriggerSpell": 0,
                             "ImplicitTarget_0": 6, "ImplicitTarget_1": 0}}, "SpellMisc": {"DurationIndex": 31}},
    196194: {"why": "+200 % damage taken from an elite that also hits hard: +50 %", "effects": {0: {"EffectBasePoints": 50}}}}
# spells and script names out of the C++ itself, so that the lists cannot part from it
SPELLS = {n: "Odyn's brands" for n in range(197963, 197968)}
SCRIPT_NAMES, GO_SCRIPT_NAMES, SPELL_SCRIPTS = {}, {}, {}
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
JOURNAL = {1485: ("gameobject", 258968), 1489: ("gameobject", 245847)}      # Hymdall and Odyn give up: their loot lies in chests
INSTANCE = {"script": "instance_halls_of_valor", "short": "HOV", "timer": 2280,
            "credits": {0: 94960, 1: 95833, 2: 99868, 3: 95675, 4: 95676},
            "quest_master": {"display": 65834, "quests": [40072]}}
