"""Neltharion's Lair (map 1458): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py and d_rules.py; the method and the state stand in BrokenIsles/NeltharionsLair/."""
MAP = 1458
ZONE = 7546

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {}                              # 39781 is Highmountain's own quest, 42454 Dalaran's; this instance only ends the first
_ARTIFACT = "belongs to an artifact weapon"
_EVENT = "belongs to a world quest that this port does not have"
_KEYSTONE = "belongs to retail's keystone run"
_CAUGHT = "a script summons it; the dump caught it in the middle of a run"
_SCENE = "stands there only after a scene: instance_neltharions_lair_dc brings him"
ZONES_BEFORE = (7334, 7558, 7503)        # Highmountain is live before it: quest 39781, its item and the mushrooms are written there
LEFT_OUT = {("creature", 111374): _ARTIFACT, ("creature", 111639): _ARTIFACT, ("creature", 111936): _ARTIFACT,
            ("creature", 103597): _EVENT, ("creature", 103199): _EVENT, ("creature", 103271): _EVENT,
            ("creature", 105688): "an empty helper that retail uses again and again", ("creature", 111865): "an invisible seat for a critter",
            ("creature", 101659): "an invisible helper without a script", ("creature", 100818): _CAUGHT, ("creature", 101075): _CAUGHT,
            ("creature", 109137): _CAUGHT, ("creature", 105300): _CAUGHT,
            ("creature", 113537): "stands on the way of the Emberhusk Dominators of the other source", ("creature", 113998): "a Mightstone Breaker "
            "under a second number, at a place where the other source has one",
            ("gameobject", 212387): _KEYSTONE, ("gameobject", 246779): _KEYSTONE, ("gameobject", 252671): _KEYSTONE,
            ("gameobject", 252672): _KEYSTONE, ("gameobject", 252673): _KEYSTONE,
            ("gameobject", 245935): "belongs to an engineering quest", ("gameobject", 245936): "belongs to an engineering quest",
            ("gameobject", 245937): "belongs to an engineering quest", ("gameobject", 245938): "belongs to an engineering quest",
            ("gameobject", 246251): _CAUGHT, ("gameobject", 249024): "belongs to an alchemy quest",
            ("gameobject", 247500): "belongs to archaeology", ("gameobject", 253999): _EVENT, ("gameobject", 260246): _EVENT,
            ("gameobject", 266885): "stands outside the way", ("gameobject", 232552): "retail's portal with difficulties",
            ("gameobject", 265579): "an invisible wall in the hole under Naraxas; the floor above it is the door",
            ("gameobject", 248833): "an invisible wall in the hole under Naraxas; the floor above it is the door",
            ("gameobject", 251482): "retail's box with Naraxas' loot; here the loot is on her"}
# bfa_world's sniff ended early at some places and holds others in the middle of a fight
FROM = {("creature", e): "argus" for e in (90997, 90998, 91000, 91001, 91008, 91332, 92387, 92610, 102430)}
FROM.update({("creature", e): "reforged" for e in (91006, 102287)})
FROM.update({("gameobject", 250548): "reforged"})
_DEAD = "lies dead there for show; here it would be a foe that plays dead"
DROP_NEAR = [("creature", 100700, 2823.66, 1353.51, _SCENE), ("creature", 100700, 2853.85, 2037.13, _SCENE),
             ("creature", 100700, 2959.87, 1390.53, _SCENE), ("creature", 100701, 2849.89, 2028.60, _SCENE),
             ("creature", 98384, 2554.08, 1395.43, "under the river's bed"), ("creature", 98384, 2542.20, 1434.92, "under the river's bed"),
             ("creature", 96247, 2920.76, 1149.89, _DEAD), ("creature", 96247, 2924.64, 1144.32, _DEAD),
             ("creature", 96247, 2927.21, 1156.49, _DEAD)]
DOORS = {248871: (1, "out of Rokmora's hall: open once he is dead"), 248765: (1, "behind Ularogg: open once he is dead"),
         248763: (0, "into Ularogg's market: shut while he fights"), 248764: (0, "into Naraxas' cave: shut while she fights"),
         248851: (1, "the floor beside Naraxas: open once she is dead"),
         254854: (1, "the rubble in front of the straight way: it stays, the river is the way")}
# objects that the older dump has without a look or as something else
SOURCE_SLIPS = [
    ("UPDATE gameobject_template SET type = 2, displayId = 29572, size = 1.5 WHERE entry = 250548", "look of the Hammer of Khaz'goroth, from Reforged and Argus"),
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1458 AND spawntimesecs < 86400",
     "Legion's hour: a finished boss would come back while the group is inside, and its first Reset takes the DONE away"),
    ("UPDATE creature_template_addon SET auras = trim(replace(' ' || auras || ' ', ' 206150 ', ' ')) WHERE auras LIKE '%206150%'",
     "Challenger's Might, the buff of a keystone run"),
    ("UPDATE creature_addon SET auras = trim(replace(' ' || auras || ' ', ' 206150 ', ' ')) WHERE auras LIKE '%206150%'",
     "Challenger's Might, by spawn"),
]

# ---- creatures the scripts summon ------------------------------------------------------------------------------------
_SUMMONED = {
    97720: "Rokmora: Blightshard Skitter", 105300: "Ularogg above Rokmora's hall, before the fight", 98081: "Ularogg: Bellowing Idol",
    100818: "Ularogg: the idols he hides in", 101075: "Naraxas: Wormspeaker Devout", 101476: "Dargrul: Molten Charskin",
    101593: "Dargrul: a wall of crystal", 108926: "Dargrul: Lava Geyser", 102295: "the rider of an Emberhusk Dominator",
    105811: "Ularogg: an invisible helper where the hands of stone come out of the ground"}
SCRIPTS = {"scripts": {}, "stock_bindings": {}, "arrival": {}, "spell_script_names": [], "template_fixes": {},
           "needs": {"tracking_quests": {"ids": []}}, "smart_scripts_ac": {}, "spellclick_ac": {}, "new_spawns": {}, "loot": {},
           "import_items": {"items": []},
           "import_creatures": {"items": [dict(entry=e, zone="NeltharionsLair", why=w) for e, w in _SUMMONED.items()]}}


def fixes():
    """Ebonhorn at the two places from which he sends the group on; numbers 5,950,001 up."""
    import gen_pandaria_import as G
    rows = G.HAND_SPAWNS.setdefault(ZONE, [])
    for n, (area, at) in enumerate(((8338, (2944.5, 1322.0, 92.6, 4.4)), (8338, (2840.43, 1338.37, -2.38, 0.46))), 1):
        rows.append(dict(guid=5950000 + n, id=113526, area=area, at=at, secs=300, quest=0, why="Ebonhorn, who sends the group on"))
    return {}


# ---- d_instance.py -----------------------------------------------------------------------------------------------------
INSTANCE = {"script": "instance_neltharions_lair_dc", "short": "NL", "timer": 1980, "stars": 3,
            "quest_master": {"display": 63690, "quests": [39781]}}
SPELL_SCRIPTS = {"spell_nl_magma_wave": (200404, 217090), "spell_nl_landslide": 200721}

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {91003: "Rokmora", 91004: "Ularogg Cragshaper", 91005: "Naraxas", 91007: "Dargrul the Underking"}
FIGHTS = {97720, 98081, 100818, 101075, 101476, 91000, 98406, 102287}
LEVELLED = {101593, 108926, 105811}
_KILL = "one comes every five seconds: they have to fall fast, or his Shatter crushes them"
_FIXED = "one comes every seventy seconds and hunts one player: it has to be down before the next one"
HEALTH = {98081: (1.5, "a Bellowing Idol has to fall within ten seconds"), 100818: (2.0, "bots do not choose the right idol: all of them are killed"),
          101476: (2.5, _FIXED), 101075: (1.5, "it dies on its way to Naraxas or she eats it"), 97720: (0.25, _KILL)}
_ENEMY = {"faction": (16, "the dump has the summoned ones friendly; Reforged's faction"), "unit_flags": (0, "an enemy to fight")}
_ALONE = {"VehicleId": (0, "3.3.5 has no such vehicle and nobody rides it here")}
_GUIDE = {"npcflag": (1, "the script's menu: he sends the group on"), "unit_flags": (0x2 | 0x100 | 0x200, "nobody fights him")}
_HELPER = {"faction": (16, "its spells have to find the players"), "unit_flags": (0x2000002, "nobody can attack it")}
TEMPLATE = {e: _ENEMY for e in (97720, 98081, 100818, 101075, 101476)}
TEMPLATE.update({98081: dict(_ENEMY, flags_extra=(0, "an enemy that players see and strike"), type=(9, "a mechanical thing shows a health bar")),
                 100818: dict(_ENEMY, type=(9, "a mechanical thing shows a health bar")),
                 101593: dict(_HELPER, flags_extra=(0, "players see the crystal")), 108926: dict(_HELPER, flags_extra=(0, "players see the geyser")),
                 105811: dict(_HELPER, flags_extra=(0, "players see the hands it casts")),
                 100700: {"npcflag": (0, "he only stands and talks")}, 100701: _GUIDE, 113526: _GUIDE,
                 91000: {"unit_flags": (0, "an enemy to fight")}, 98406: {"unit_flags": (0, "an enemy to fight")},
                 102287: dict(_ALONE, unit_flags=(0, "an enemy to fight")), 91005: _ALONE,
                 105300: {"unit_flags": (0x2000302, "a picture on the ledge before the fight")},
                 92387: {"faction": (35, "a drum: nobody's enemy"), "unit_flags": (0x2000302, "nobody can attack it")},
                 92473: {"npcflag": (1, "a click takes the player down the river"), "unit_flags": (0x2 | 0x100 | 0x200, "nobody can attack it")}})
GO_TEMPLATE = {251734: {"type": (5, "a picture, nothing to click")}, 251735: {"type": (5, "a picture, nothing to click")}}
SCRIPT_NAMES = {"boss_rokmora_dc": 91003, "boss_ularogg_cragshaper_dc": 91004, "boss_naraxas_dc": 91005, "boss_dargrul_the_underking_dc": 91007,
                "npc_nl_guide": (100701, 113526), "npc_nl_empty_barrel": 92473, "npc_nl_helper": 105811,
                "npc_nl_blightshard_skitter": 97720, "npc_nl_bellowing_idol": 98081, "npc_nl_mountain_idol": 100818,
                "npc_nl_wormspeaker_devout": 101075, "npc_nl_molten_charskin": 101476, "npc_nl_crystal_wall": 101593,
                "npc_nl_lava_geyser": 108926,
                "npc_nl_tarspitter_lurker": 91001, "npc_nl_vileshard_hulk": 91000, "npc_nl_vileshard_crawler": 96247,
                "npc_nl_embershard_scorpion": 98406, "npc_nl_rockback_gnasher": 91006, "npc_nl_vileshard_chunk": 101438,
                "npc_nl_mightstone_breaker": 90997, "npc_nl_rockbound_pelter": 91008, "npc_nl_stoneclaw_hunter": 91332,
                "npc_nl_blightshard_shaper": 90998, "npc_nl_stoneclaw_grubmaster": 102404, "npc_nl_understone_drummer": 92610,
                "npc_nl_understone_demolisher": 102253, "npc_nl_emberhusk_dominator": 102287}

# ---- spells ----------------------------------------------------------------------------------------------------------
# ground areas of Legion's kind (effect 179): spell -> (yards, the second spell whose auras go into the area)
GROUND = {226385: (4, 226388), 192799: (5, 192800), 183401: (2.5, 183407), 188493: (4, 188494), 210164: (3, 210166), 216385: (10, 216407)}
# areas that go with a creature: a mark on the creature that carries them; the C++ looks who stands inside
WORN = {198024: "Rokmora: the charged ground hurts whoever moves on it", 216292: "Ularogg: four hands of stone close round the helper",
        200367: "Dargrul: the crystal itself, which stops a Charskin"}
_NO_AREA = "its target needs conditions that 3.3.5 does not have: it would strike the whole group"
SPELL_FIX = {
    226296: {"why": "bots do not step out of the cone: with Legion's ten bleeding ticks of 120000 one throw takes four fifths of a player's health",
             "effects": {2: {"EffectBasePoints": 48000}}},
    198631: {"why": "Ularogg comes out of the idol, dazed for three seconds. The instant kill of the idols is the script's: " + _NO_AREA,
             "effects": {0: {"Effect": 6, "EffectAura": 12, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectTriggerSpell": 0,
                             "EffectBasePoints": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}, 1: None, 2: None, 3: None}},
    200672: {"why": "the stunned Charskin takes double damage; the second effect of Legion is unknown here and the fourth has no room",
             "effects": {1: {"Effect": 6, "EffectAura": 87, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectTriggerSpell": 0,
                             "EffectBasePoints": 100, "EffectMiscValue_0": 127}, 2: None, 3: None}},
    199178: {"why": "the tongue is the picture of a channel; boss_naraxas_dc pulls and eats",
             "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0}}},
    216797: {"why": "the leap into her mouth needs a vehicle; the script feeds her", "effects": {0: {"Effect": 3, "EffectTriggerSpell": 0}}},
    200732: {"why": "the second blow is for tanks without active mitigation, which 3.3.5 does not know", "effects": {1: None}},
    216385: {"why": "Legion draws this lake of lava as a decal: 3.3.5 shows nothing of it, so it gets the look of Lava Extrusion (207298)",
             "SpellXSpellVisual": {"SpellVisualID": 54419}},
    201959: {"why": "a dummy that a server script answers with 201953, one spike for each of three; here the row throws one at its target",
             "effects": {0: {"Effect": 64, "EffectAura": 0, "EffectTriggerSpell": 201953, "EffectBasePoints": 0, "ImplicitTarget_0": 6,
                             "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}}}}
SPELLS = {s: "" for s in (
    187714, 187716, 188114, 200247, 188169, 188207, 197920, 198024, 198028, 215929, 192799, 209390, 209394,                # Rokmora
    198496, 198428, 216290, 216292, 198475, 193375, 193376, 193267, 193271, 193273, 198564, 198565, 198510, 198631,        # Ularogg
    198719, 198717, 198569, 198616,
    209625, 209641, 198963, 199775, 188493, 205549, 205609, 210150, 210159, 210164, 199176, 199178, 199705, 199246,        # Naraxas
    209906, 209902, 216797, 217011,
    200637, 200700, 200722, 200721, 200551, 200338, 200367, 200404, 217090, 209947, 200732, 200723, 216373, 216385,        # Dargrul
    216374, 216375, 216376, 209921, 209930, 200154, 200672, 216369,
    226385, 183433, 183438, 183465, 226296, 226304, 193505, 183401, 193941, 193639, 202181, 226287, 183088, 183095, 183100,  # enemies on the way
    226361, 183633, 226347, 186269, 202230, 183526, 188587, 201983, 226406, 201953)}
