"""The Arcway (map 1516): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py, d_import.py and
d_rules.py; the method and the state stand in BrokenIsles/TheArcway/."""
MAP = 1516
ZONE = 7855

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
# The two quests that lead here, 42490 "Opening the Arcway" and 42491 "Long Buried Knowledge", are Suramar's: they start and end in Shal'Aran.
QUESTS = {}
_ARTIFACT = "belongs to an artifact weapon"
_KEYSTONE = "belongs to retail's keystone run"
_EVENT = "belongs to a world quest that this port does not have"
_CAUGHT = "a script summons it; the dump caught it in the middle of a fight"
LEFT_OUT = {("creature", 68553): "an invisible helper without a script", ("creature", 111221): _ARTIFACT, ("creature", 111639): _ARTIFACT,
            ("creature", 120652): _KEYSTONE, ("creature", 98781): _EVENT, ("creature", 98779): _EVENT, ("creature", 111021): _EVENT,
            ("creature", 111057): _EVENT, ("creature", 113699): _EVENT, ("creature", 99628): _CAUGHT, ("creature", 100393): _CAUGHT,
            ("creature", 110966): _CAUGHT, ("creature", 98759): "Nal'tira's script lets them down from the ceiling",
            ("gameobject", 246779): _KEYSTONE, ("gameobject", 252683): _KEYSTONE, ("gameobject", 246024): "no source has a template for it",
            ("gameobject", 250581): "a chest of a class quest, 200 yards outside of the dungeon"}
FROM = {("gameobject", 251641): "argus"}
_LAYOUT = "state set by the instance: two ways through the Arcway"
DOORS = {250272: (1, "door A, south of the round hall. " + _LAYOUT), 250278: (1, "door B, behind A. " + _LAYOUT),
         250434: (1, "door C, north of the round hall. " + _LAYOUT), 245968: (0, "the door behind C stands open"),
         250273: (1, "door D, bottom of the northern stairs"), 250274: (1, "door D, top of the northern stairs"),
         250634: (0, "door F, stands open"), 250275: (1, "door G"), 250277: (0, "door H, stands open"),
         250635: (0, "door I, the way to Corstilax, stands open"), 250636: (0, "door J of the small round room, to the north"),
         250276: (1, "door K of the small round room, to the south"), 250637: (0, "door L of the small round room, to the west"),
         250633: (0, "the door at the entrance stands open"),
         252164: (1, "the grate between the small round room and Vandros: open once the first four bosses are dead")}
_SUMMONED = {99628: "Corstilax: the Suppression Protocol", 99560: "Corstilax: the prison of the Quarantine",
             110863: "Corstilax: the Destabilized Orb", 100342: "Xakal: a Fel Fissure", 100393: "Xakal: a Dread Felbat",
             98759: "Nal'tira: her brood from the ceiling", 110966: "Nal'tira: a Vicious Manafang of the fight",
             102849: "Vandros: a Chrono Shard", 103130: "Vandros: the wraiths on the way back",
             98426: "the Unstable Amalgamation splits into four", 98435: "an Unstable Ooze splits into four"}
SCRIPTS = {"scripts": {}, "stock_bindings": {}, "arrival": {}, "spell_script_names": [], "template_fixes": {},
           "needs": {"tracking_quests": {"ids": []}}, "smart_scripts_ac": {}, "spellclick_ac": {}, "new_spawns": {}, "loot": {},
           "import_items": {"items": []},
           "import_creatures": {"items": [dict(entry=e, zone="TheArcway", why=w) for e, w in _SUMMONED.items()]}}

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
# The bits are Legion's (DungeonEncounter), the order of the first four is free. Retail's keystone run had 45 minutes.
CONES = {199812: 60}                          # Legion's own angle
INSTANCE = {"script": "instance_the_arcway", "short": "ARC", "timer": 2700,
            "credits": {0: 98205, 1: 98207, 2: 98203, 3: 98206, 4: 98208}}
ZONES_BEFORE = (7334, 7558, 7503, 7541, 7637)          # Suramar is live before it: the door, the quest giver and some spells are the zone's
SOURCE_SLIPS = [("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1516 AND spawntimesecs < 86400",
                 "Legion's hour: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
                ("UPDATE gameobject SET spawntimesecs = 60 WHERE map = 1516 AND id = 251641", "the leyline map: every player of the group takes one"),
                ("UPDATE smart_scripts SET event_param3 = 20000, event_param4 = 25000 WHERE source_type = 0 AND entryorguid = 106059 AND id = 1",
                 "Parallel Dimension lasts a minute on the whole group; every six seconds would mean that nobody can be healed")]
BOSSES = {98203: "Ivanyr", 98205: "Corstilax", 98206: "General Xakal", 98207: "Nal'tira", 98208: "Advisor Vandros"}
FIGHTS = {98759, 105876, 100393, 110966, 103130, 98426, 98435, 98425}
LEVELLED = {98734, 99446, 99628, 110863, 100342, 102849}
_FOE = "the source has 35: it takes the summoner's side there"
_SEEN = "a trigger is never sent to a player, and the look of its spell would be missing with it"
_THING = "a helper of the script: nobody's target"
TEMPLATE = {e: {"faction": (16, _FOE)} for e in (98776, 106546, 106757)}
for _e in (99628, 100342, 110863, 99446):
    TEMPLATE[_e] = {"flags_extra": (0, _SEEN), "unit_flags": (0x2000302, _THING), "faction": (16, _FOE)}
TEMPLATE[98734] = {"unit_flags": (0x2000302, "Ivanyr's crystal: something to look at")}
TEMPLATE[98207] = dict(TEMPLATE.get(98207, {}), flags_extra=(0x1 | 0x200, "Nal'tira hangs under the ceiling: it flies for a time by its script: without 0x200 the core brings it down at the next step (d_floaters.py, 12-24)"))
SCRIPT_NAMES = {"npc_arcway_helper": (98734, 99446, 99628, 110863),
                "boss_ivanyr_dc": 98203, "boss_corstilax_dc": 98205, "npc_arcway_quarantine": 99560,
                "boss_general_xakal_dc": 98206, "npc_arcway_fel_fissure": 100342, "npc_arcway_dread_felbat": 100393,
                "boss_naltira_dc": 98207, "npc_arcway_naltira_brood": 98759, "npc_arcway_vicious_manafang": 110966,
                "boss_advisor_vandros_dc": 98208, "npc_arcway_chrono_shard": 102849,
                "npc_arcway_unstable_ooze": (98425, 98426)}
GO_TEMPLATE = {251641: {"Data0": (43, "Legion's lock 2412 asks for a spell, which 3.3.5 does not know: the lock of the usual quest chest"),
                        "Data3": (1, "gone when everybody has it, else it fills up again after a second")}}
SPELLS = {s: "" for s in (
    # Ivanyr
    202679, 196357, 196562, 196570, 196392, 196396, 196804, 196805, 196824, 196549, 196877, 196882, 220581, 220569, 220597,
    # Corstilax
    196068, 196070, 196074, 196213, 195791, 195804, 195826, 196115, 196142, 203649, 220481, 220482, 220500, 195516, 195523, 195362,
    # General Xakal
    197776, 197542, 197573, 197579, 212030, 212071, 220443, 197810, 197787, 197788, 220533,
    # Nal'tira
    209833, 209834, 199864, 199811, 199812, 199956, 200024, 200040, 200227, 200230, 200284, 200237, 211543, 224425,
    # Advisor Vandros
    203176, 203254, 203833, 203835, 203878, 202974, 202975, 196806, 220441, 200036, 203087, 203090, 203139, 203882, 203922, 203914, 220871, 220875, 203957,
    203952,
    # the oozes
    193938, 193942, 194006, 193852)}
# ground areas (legion_spells.py): spell -> (yards, the spell whose damage goes in). Sizes: Reforged's areatrigger_template; the
# Nether Link's area is a triangle between the three players in Legion, here a circle around the middle
GROUND = {193942: (4, 194006), 200036: (4.5, 200040), 220441: (4, 220443), 196806: (8, 196824)}
_POOL = "it took a quarter to a third of a player's health a second: 8% now, bots need a moment to step out"
_LINK = "the target comes from the conditions table in Legion: the script names it"
_LEFT = "the script does it"
_AREA = {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}
SPELL_FIX = {
    # Ivanyr
    202679: {"why": _LINK, "effects": {0: {"ImplicitTarget_0": 25}}},
    196392: {"why": _LINK, "effects": {0: {"ImplicitTarget_0": 25, "EffectAuraPeriod": 1000}}},
    196562: {"why": "in 3.3.5 the burst would come from the player and hit whoever is near them, friend or foe: " + _LEFT,
             "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0}}},
    196570: {"why": "burst at the place of the marked player", "effects": {0: _AREA}, "SpellMisc": {"RangeIndex": 13}},
    196806: {"why": _POOL + "; twenty seconds instead of two minutes", "effects": {0: {"EffectBasePoints": 120000}}, "SpellMisc": {"DurationIndex": 18}},
    196824: {"why": _POOL, "effects": {0: {"EffectBasePoints": 120000}}},
    220597: {"why": _POOL + "; it lasts as long as somebody stands in the bolt", "effects": {0: {"EffectBasePoints": 60000}}, "SpellMisc": {"DurationIndex": 36}},
    # Corstilax
    195804: {"why": "the prison holds (Legion: a vehicle seat); two thirds of the damage, a healer has to keep up",
             "effects": {1: {"EffectAura": 12, "EffectBasePoints": 0}, 2: {"EffectBasePoints": 60000}}},
    196070: {"why": _LINK, "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "ImplicitTarget_0": 25}}},
    196115: {"why": "only who still wears Nightwell Energy is stunned: " + _LEFT, "effects": {1: None}},
    203649: {"why": "one player, whom the script names, not everybody near him; four seconds instead of twelve",
             "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}}, "SpellMisc": {"DurationIndex": 35, "RangeIndex": 13}},
    220482: {"why": "the look only: 220500 is a lying area", "effects": {1: None, 2: None}},
    220500: {"why": "the orb's field as a lying area, so that bots step out by themselves",
             "effects": {0: {"Effect": 27, "EffectAura": 3, "EffectBasePoints": 120000, "EffectAuraPeriod": 1000, "ImplicitTarget_0": 87,
                             "ImplicitTarget_1": 28, "EffectRadiusIndex_0": 29, "EffectRadiusIndex_1": 29}},
             "SpellMisc": {"DurationIndex": 9, "RangeIndex": 13}},
    # General Xakal
    197579: {"why": "target 8 asks the conditions table and hits friends too", "effects": {i: {"ImplicitTarget_1": 16} for i in range(2)}},
    220441: {"why": _POOL, "effects": {0: {"EffectBasePoints": 120000}}}, 220443: {"why": _POOL, "effects": {0: {"EffectBasePoints": 120000}}},
    # Nal'tira
    200036: {"why": "half a minute instead of five", "SpellMisc": {"DurationIndex": 9}},
    200284: {"why": "it hurts until the two are apart: 5% of a player's health a second instead of 8%", "effects": {0: {"EffectBasePoints": 75000}}},
    200237: {"why": "the web between two players: a helper that walks with the first one holds it, so it may move (attribute 5, bit 1)",
             "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0}}, "SpellMisc": {"Attributes_5": 393225}},
    211543: {"why": "aura 296 makes the player a vehicle: the script puts the manafang beside its prey", "effects": {0: {"EffectAura": 4, "EffectMiscValue_0": 0}}},
    # the Warp Shades
    211125: {"why": "takes in 350,000 of healing in Legion; our damage scale leaves this aura (301) alone, 21,570 is the same share",
             "effects": {0: {"EffectBasePoints": 21570}}},
    # Advisor Vandros
    203139: {"why": "a wave that passes: one second instead of ten", "SpellMisc": {"DurationIndex": 36}},
    203922: {"why": "three seconds, until everybody is sent away", "SpellMisc": {"DurationIndex": 27}},
    220871: {"why": "one enemy of the area around him", "effects": {i: {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15} for i in range(2)}},
    220875: {"why": "target 8 asks the conditions table and hits friends too", "effects": {0: _AREA}}}
WORN = {195523: "Corstilax: ten pools of energy, the first who steps in takes one", 197542: "Xakal: a fissure that waits for somebody",
        202975: "Vandros: the bomb at a player's place", 203090: "Vandros: the ring that grows out of the bomb",
        212030: "Xakal: the wave of the Shadow Slash runs through the hall", 220569: "Ivanyr: bolts that fly out of the crystal",
        220482: "Corstilax: the orb", 203882: "Vandros: the bubble he waits in"}
SUMMONED = (99847,)                         # what Ivanyr turns into (196549)
