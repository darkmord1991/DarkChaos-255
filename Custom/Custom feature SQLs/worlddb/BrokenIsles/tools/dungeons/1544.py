"""Assault on Violet Hold (map 1544): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py and d_rules.py; the method and the state stand in BrokenIsles/VioletHoldLegion/. Not the Violet Hold of map 608."""
MAP = 1544

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {44400: "Assault on Violet Hold: Purple Pain"}
_CAUGHT = "the script of the event summons it; the dump caught it in the middle of a run"
_STOCK = "a helper of the Violet Hold of map 608; the instance script does its work"
_HELPER = "an invisible helper without a script"
LEFT_OUT = {("creature", 30659): _CAUGHT, ("creature", 30837): _STOCK, ("creature", 30857): _STOCK, ("creature", 30883): _STOCK,
            ("creature", 30896): _STOCK, ("creature", 31118): _STOCK, ("creature", 32204): _STOCK, ("creature", 53488): _HELPER,
            ("creature", 92879): _HELPER, ("creature", 102040): _CAUGHT, ("creature", 102267): _CAUGHT, ("creature", 102269): _CAUGHT,
            ("creature", 102270): _CAUGHT, ("creature", 102272): _CAUGHT, ("creature", 102273): _CAUGHT, ("creature", 102279): _CAUGHT, ("creature", 102281): _CAUGHT,
            ("creature", 102282): _CAUGHT, ("creature", 102302): _CAUGHT, ("creature", 102335): _CAUGHT, ("creature", 102336): _CAUGHT,
            ("creature", 102489): _HELPER, ("creature", 102620): "stands where Sael'orn waits; no script uses him",
            ("creature", 102671): "an invisible enemy that hangs in the air in front of the cells: bots would go for it",
            ("creature", 104529): "belongs to a tailoring quest", ("creature", 113610): _CAUGHT,
            ("gameobject", 212899): "retail's portal with difficulties", ("gameobject", 246430):
            "Millificent gives up in retail and leaves a box; here she dies and her loot is on her",
            ("gameobject", 249733): "belongs to an engineering quest"}
FROM = {("creature", 102278): "reforged", ("creature", 102266): "reforged", ("creature", 102446): "reforged",
        ("creature", 102387): "reforged"}        # bfa's sniff has Sael'orn under the roof, on her way down
DROP_NEAR = [("creature", 4075, 4671.87, 4017.28, "below the floor")]
# floor.json wants the cell doors on the floor and two of them out: they are placed by their middle and stay as Legion has them
FLOOR = {"inhabit": {}, "spawns": []}
SOURCE_SLIPS = [
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1544 AND spawntimesecs < 86400",
     "Legion's hour: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
    ("UPDATE creature_template_addon SET auras = '' WHERE entry IN (102266, 102269, 102272, 102434, 102282)",
     "auras of one moment in the dump: Feign Death on guards and intro demons, the ceiling web, Malgath's shield"),
]
_CELL = "a cell that nobody opens"
DOORS = {247002: (0, "the main door: shut while the event runs"), 246999: (1, "cell of Shivermaw"), 247000: (1, "cell of Kaahrj"),
         246990: (1, "cell of Millificent"), 246998: (1, "cell of Festerface"), 246993: (1, "cell of Sael'orn"),
         247385: (1, "cell of Anub'esset"), 246997: (1, "cell of Thal'ena"), 246992: (1, _CELL), 246994: (1, _CELL), 246995: (1, _CELL),
         246996: (1, _CELL), 247005: (1, _CELL), 247544: (1, "the hatch in the lower floor")}

# ---- creatures the scripts summon ------------------------------------------------------------------------------------
_SUMMONED = {
    102269: "intro: Felstalker Ravener", 102270: "intro: Eredar Invader", 102272: "intro: Felguard Destroyer",
    102273: "intro: Doomguard Infiltrator", 102279: "a portal of the event", 102281: "a portal of the prelude", 102282: "Lord Malgath",
    102302: "Portal Keeper with an axe", 102335: "Portal Guardian of souls", 102336: "Portal Keeper, a dreadlord",
    102337: "Portal Guardian with eyes", 102368: "Felguard Destroyer", 102369: "Felstalker Ravener", 102370: "Eredar Invader",
    102380: "Shadow Council Warlock", 102395: "elite squad: Infiltrator Assassin", 102397: "elite squad: Wrathlord Bulwark",
    102398: "elite squad: Blazing Infernal", 102400: "elite squad: Eredar Shadow Mender", 103312: "Soul Vortex of a guardian",
    103146: "Eyebomb of a guardian", 103561: "Malgath's Shadow Beast",
    101994: "Kaahrj: tendril", 102040: "Millificent: Millhouse's image", 102043: "Millificent: bomb", 102136: "Millificent: overloaded bomb",
    102137: "Millificent: bomb squirrel", 102103: "Millificent: rocket chicken", 102139: "Millificent: reinforced rocket chicken",
    102158: "Festerface: goo", 102169: "Festerface: Black Bile", 102301: "Shivermaw: Ice Block",
    102271: "Anub'esset: Spitting Scarab", 102540: "Anub'esset: Blistering Beetle", 102941: "Thal'ena: Congealed Blood",
    102434: "Sael'orn: Phase Spider", 103672: "Betrug: Stasis Crystal"}
SCRIPTS = {"scripts": {}, "stock_bindings": {}, "arrival": {}, "spell_script_names": [], "template_fixes": {},
           "needs": {"tracking_quests": {"ids": []}}, "smart_scripts_ac": {}, "spellclick_ac": {}, "new_spawns": {}, "loot": {},
           "import_items": {"items": []},
           "import_creatures": {"items": [dict(entry=e, zone="VioletHoldLegion", why=w) for e, w in _SUMMONED.items()]}}

# ---- d_instance.py -----------------------------------------------------------------------------------------------------
# the last boss is Sael'orn or Betrug, one of them per run: either ends the run for the group finder
INSTANCE = {"script": "instance_violet_hold_legion", "short": "AVH", "last": (4, 7), "timer": 2100, "stars": 2,
            "quest_master": {"display": 27214, "quests": [44400]}}
SPELL_SCRIPTS = {"spell_vhl_impale": 202353}

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {101951: "Shivermaw", 101950: "Mindflayer Kaahrj", 101976: "Millificent Manastorm", 101995: "Festerface", 102387: "Sael'orn",
          102246: "Anub'esset", 102431: "Blood-Princess Thal'ena", 102446: "Fel Lord Betrug"}
FIGHTS = {102269, 102270, 102272, 102273, 102282, 102302, 102335, 102336, 102337, 102301, 103672}
LEVELLED = {102282, 103312, 103146}
_KILL = "bots cannot click a thing off: here it is an enemy with little health"
HEALTH = {102282: (15.0, "Lord Malgath: a fight on the way to the last boss, not one of the bosses"), 102043: (1.0, _KILL),
          102136: (1.0, _KILL), 103672: (1.5, _KILL), 102301: (0.8, "the ice around a frozen player"),
          102169: (4.0, "nobody is healed while the Black Bile lives")}
_HOSTILE = {"faction": (16, "the dump has the summoned ones friendly; Reforged's faction 14 or 16"), "unit_flags": (0, "an enemy to fight")}
_LEGION = {"faction": (1720, "Reforged's faction, that of the stock Violet Hold's invaders"), "unit_flags": (0, "an enemy to fight")}
TEMPLATE = {e: _HOSTILE for e in (101994, 102043, 102136, 102137, 102103, 102139, 102158, 102169, 102271, 102301, 102540, 102941,
                                  102434, 103672, 103561)}
TEMPLATE.update({e: _LEGION for e in (102269, 102270, 102272, 102273, 102302, 102335, 102336, 102337, 102368, 102369, 102370, 102380,
                                      102395, 102397, 102398, 102400)})
TEMPLATE.update({e: {"faction": (16, "its spells have to find the players"), "unit_flags": (0x2000002, "nobody can attack it")}
                 for e in (103312, 103146)})
TEMPLATE[102446] = {"faction": (16, "he fights players only"), "rank": (1, "a boss like the other seven")}
TEMPLATE[102282] = {"CreatureImmunitiesId": (-361, "Lord Malgath: the immunities of a boss")}
TEMPLATE[102278] = {"npcflag": (3, "gossip and quest: the script's menu starts the event"),
                    "unit_flags": (0x2 | 0x100 | 0x200, "nobody fights her")}
TEMPLATE[101951] = dict(TEMPLATE.get(101951, {}), flags_extra=(0x1 | 0x200, "it flies for a time by its script: without 0x200 the core brings it down at the next step (d_floaters.py, 12-24)"))
SCRIPT_NAMES = {"boss_shivermaw": 101951, "boss_mindflayer_kaahrj": 101950, "boss_millificent_manastorm": 101976, "boss_festerface": 101995,
                "boss_saelorn": 102387, "boss_anubesset": 102246, "boss_blood_princess_thalena": 102431, "boss_fel_lord_betrug": 102446,
                "npc_vhl_sinclari": 102278, "npc_vhl_guard": 102266, "npc_vhl_portal": (102279, 102281), "npc_vhl_lord_malgath": 102282,
                "npc_vhl_intro_demon": (102269, 102270, 102272, 102273),
                "npc_vhl_invader": (102368, 102369, 102370, 102380), "npc_vhl_elite": (102395, 102397, 102398, 102400),
                "npc_vhl_portal_keeper": (102302, 102335, 102336, 102337), "npc_vhl_soul_vortex": 103312, "npc_vhl_eyebomb": 103146,
                "npc_vhl_shadow_beast": 103561, "npc_vhl_faceless_tendril": 101994, "npc_vhl_squirrel_bomb": (102043, 102136),
                "npc_vhl_bomb_squirrel": 102137, "npc_vhl_rocket_chicken": (102103, 102139), "npc_vhl_congealed_goo": 102158,
                "npc_vhl_black_bile": 102169, "npc_vhl_ice_block": 102301, "npc_vhl_spitting_scarab": 102271,
                "npc_vhl_blistering_beetle": 102540, "npc_vhl_congealed_blood": 102941, "npc_vhl_phase_spider": 102434,
                "npc_vhl_stasis_crystal": 103672}

# ---- spells ----------------------------------------------------------------------------------------------------------
# areas that go with a creature: a mark on the creature that carries them; the C++ looks who stands inside
WORN = {204465: "the soul vortex: npc_vhl_soul_vortex drags and hurts whoever is near", 205115: "whirlwind of an invader",
        205015: "the shadow beast's trail: npc_vhl_shadow_beast"}
# ground areas of Legion's kind (effect 179): spell -> (yards, the second spell whose auras go into the area)
GROUND = {201120: (5, 201121), 201256: (5, 201255), 202487: (4, 202485), 202944: (4, 202947)}
_ENTRY = "its targets stand in conditions that 3.3.5 does not have: without them it hits everybody near, friends too. Enemies now"
SPELL_FIX = {202487: {"why": "Anub'esset's beetle: Legion's target 125 (the ground in front) is not ours and the puddle would have no effect at all; the "
                             "boss lays it at a place. 60 seconds instead of 120, bots would run out of floor",
                      "effects": {0: {"ImplicitTarget_0": 87}, 1: {"ImplicitTarget_0": 87}}, "SpellMisc": {"DurationIndex": 3}},
             201291: {"why": _ENTRY, "effects": {0: {"ImplicitTarget_1": 15}}},
             202065: {"why": _ENTRY, "effects": {0: {"ImplicitTarget_1": 15}, 1: {"ImplicitTarget_1": 15}}},
             210916: {"why": _ENTRY, "effects": {0: {"ImplicitTarget_1": 16}}},
             203462: {"why": "the heal looks for Thal'ena by a condition; she casts it herself", "effects": {1: {"ImplicitTarget_0": 1}}}}
SPELLS = {s: "" for s in (
    57930, 57804, 202268, 202708, 202311, 202312,                                          # the event
    204028, 204140, 204121, 204517, 204465, 204498, 204876, 204895, 204951, 204901,        # keepers and guardians
    205115, 205116, 205123, 205513, 205108, 205097, 205103, 205101, 205099, 182405, 205082, 205015, 205014,   # invaders, elite squads
    205046, 204962, 204961, 204963, 204966,                                                # Lord Malgath
    201120, 201148, 201146, 201153, 201172, 201256,                                # Mindflayer Kaahrj; 201920 stays out: its speed is a flight time and the script lets the crash fall
    201159, 201240, 201432, 201392, 201438, 201572, 201291, 201434, 201303, 201356, 201387, 201369, 201239,   # Millificent
    201598, 205156, 201476, 201495, 202266, 201715, 201729, 201753,                        # Festerface
    201379, 201672, 201852, 201957, 201354, 201355, 201960, 201961, 202037, 202062,        # Shivermaw
    202217, 202341, 202353, 201863, 202300, 202480, 202487,                                # Anub'esset
    203057, 202652, 202676, 202766, 202781, 202659, 203364, 202944, 203381, 203462,        # Blood-Princess Thal'ena
    202414, 202462, 202473, 210504, 210505, 202306,                                        # Sael'orn
    203619, 203641, 202328, 202409, 202361, 202364, 205225, 205226, 210879, 210916)}       # Fel Lord Betrug
