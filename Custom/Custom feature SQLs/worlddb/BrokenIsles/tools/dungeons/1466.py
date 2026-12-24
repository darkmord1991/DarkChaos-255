"""Darkheart Thicket (map 1466): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py, d_import.py
and d_rules.py; the method and the state stand in BrokenIsles/DarkheartThicket/."""
MAP = 1466
ZONE = 7673

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
ZONES_BEFORE = (7334, 7558)                  # Val'sharah holds the entrance and is live before it
MINE = (99192,)                              # Val'sharah's quest 40567 asks for the Shade, so the zone brings a plain copy of it
QUESTS = {}                                  # 40567 "Enter the Nightmare" belongs to Val'sharah's story and comes with the zone
_KEYSTONE = "belongs to retail's keystone run"
_EVENT = "belongs to an event that this port does not have"
LEFT_OUT = {("creature", 111221): _EVENT, ("creature", 111833): _EVENT, ("creature", 111001): _EVENT,
            ("creature", 101329): "Malfurion's cage: his script summons it in its place",
            ("gameobject", 246779): _KEYSTONE, ("gameobject", 252668): _KEYSTONE, ("gameobject", 239323): _KEYSTONE,
            ("gameobject", 253982): "a box for a profession of retail's"}
FROM = {("creature", 101072): "argus",       # bfa's sniff has none of the 105 eggs round Dresaron
        ("creature", 100403): "argus", ("creature", 107638): "argus"}           # nor the druids who die at the first gate
DOORS = {e: (0, "Glaidalis: the thorns round his grove, shut while he fights") for e in range(254984, 255000)}
DOORS.update({254851: (0, "Glaidalis: an invisible dome over his grove, shut while the druids die"),
              254849: (0, "Dresaron: the way in, shut while he fights"), 254850: (0, "Dresaron: the way on, shut while he fights"),
              254855: (0, "the Shade of Xavius: the way in, shut while he fights")})

def _text(entry, group, line, sound, text=None):
    return ("UPDATE creature_text SET sound = %d%s WHERE entry = %d AND text_group = %d AND id = %d"
            % (sound, ", text = '%s'" % text.replace("'", "''") if text else "", entry, group, line), "the line's own voice")


SOURCE_SLIPS = [
    ("UPDATE creature_template_addon SET auras = '' WHERE entry = 96512", "197709 is the leap of his cat's form, not an aura he wears"),
    ("UPDATE creature_template_addon SET auras = '218987' WHERE entry = 103344",
     "his script puts him to sleep once; the row would do it again after every lost fight"),
    ("UPDATE creature_addon SET auras = '' WHERE guid IN (SELECT guid FROM creature WHERE map = 1466 AND id IN (96512, 100533, 99360))",
     "auras of one moment in the dump: Glaidalis' leap, whelplings hatching, blossoms held by roots"),
    ("UPDATE creature_addon SET auras = '218987' WHERE guid IN (SELECT guid FROM creature WHERE map = 1466 AND id = 103344)", "as his template"),
    ("UPDATE creature_addon SET bytes1 = 0 WHERE guid IN (SELECT guid FROM creature WHERE map = 1466 AND id = 99200)",
     "Dresaron stands on the floor of his nest; in the dump he hovers eight yards up, where nobody could fight him hand to hand"),
    ("UPDATE creature_template_addon SET bytes1 = 0 WHERE entry = 99200", "as his spawn"),
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1466 AND spawntimesecs < 86400",
     "a boss that comes back while the group is inside would shut his doors and could be looted again"),
    ("UPDATE creature_template SET flags_extra = 0, modelid1 = 11686, modelid2 = 0 WHERE entry IN (100404, 102851, 111042)",
     "invisible helpers that wear a picture: the green fires, the shield and the rays; as triggers they would show none"),
    ("UPDATE creature_template SET InhabitType = 4 WHERE entry = 111042", "the fires hang in the branches of the tree"),
    ("UPDATE creature_template SET modelid1 = 67054, modelid2 = 0 WHERE entry = 101329", "the cage; the other look is a test cube"),
    ("UPDATE creature_text SET text = '%s is casting |cFFFF0000|Hspell:191325|h[Breath of Corruption]|h|r!' WHERE entry = 99200 AND "
     "text_group = 0", "3.3.5 does not have the picture in the line"),
    _text(96512, 0, 0, 54145), _text(96512, 1, 0, 54146), _text(96512, 2, 0, 54151), _text(96512, 2, 1, 54156),
    _text(96512, 3, 0, 54149), _text(96512, 4, 0, 54148), _text(96512, 5, 0, 54147), _text(96512, 6, 0, 54154),
    _text(107638, 3, 0, 54407),
    # Oakheart's lines stand in the source as somebody's translation back into English
    _text(103344, 0, 0, 57872, "My bark is worse than my bite."),
    _text(103344, 1, 0, 57885), _text(103344, 1, 1, 57886), _text(103344, 1, 2, 57884),
    _text(103344, 2, 0, 57887, "I will snap you like a twig!"), _text(103344, 2, 1, 57888, "I will crush you to splinters."),
    _text(103344, 2, 2, 57879), _text(103344, 2, 3, 57878),
    _text(103344, 3, 0, 57880), _text(103344, 4, 0, 57889), _text(103344, 5, 0, 57873),
]

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {96512: "Archdruid Glaidalis", 103344: "Oakheart", 99200: "Dresaron", 99192: "Shade of Xavius"}
SUMMONED = {100991: "Oakheart: Strangling Roots", 107288: "Oakheart: a Vilethorn Sapling", 101074: "Dresaron: a whelpling from an egg",
            100528: "the corridor: a whelpling from an egg", 102962: "Glaidalis on Mythic: the Nightmare Abomination",
            100960: "a Rotheart Keeper's mushroom", 101958: "a Vilethorn Blossom's Root Burst", 100532: "a Bloodtainted Fury's remains",
            113398: "a Bloodseeker on Mythic", 101756: "a Dreadsoul Poisoner's spiders", 102277: "a Taintheart Deadeye's decoy",
            100652: "Malfurion", 101329: "Malfurion's cage", 100739: "Glaidalis: his cat's look",
            100763: "Glaidalis: his bear's look", 101739: "a Dreadsoul Poisoner as a spider"}
_FOE = {"faction": (16, "the source's own row is empty: an enemy that a script summons")}
FIGHTS = {100991, 107288, 101074, 100528, 102962, 100532, 113398, 101756, 102277}
LEVELLED = {100960, 101958, 111042}
HEALTH = {100991: (0.35, "two roots have to be cut down in a few seconds, or the five stand still for the whole fight"),
          102277: (0.6, "a decoy, not a second hunter")}
TEMPLATE = {e: dict(_FOE) for e in sorted(FIGHTS)}
TEMPLATE[102962]["type"] = (10, "type 15 does not exist here")
TEMPLATE[111042] = {"faction": (35, "a fire nobody can fight")}
_EGG = {"faction": (35, "an egg"), "rank": (0, "an egg"), "AIName": ("NullCreatureAI", "an egg: scripts look after it")}
TEMPLATE[100533], TEMPLATE[101072] = dict(_EGG), dict(_EGG)
TEMPLATE[101329] = {"faction": (35, "a cage nobody can open by force"), "rank": (0, "a cage"),
                    "unit_flags": (0x2000000 | 0x100 | 0x200, "a cage nobody can open by force"),
                    "VehicleId": (0, "Malfurion stands in it, nobody rides on it")}
TEMPLATE[103344] = {"VehicleId": (0, "his grip holds nobody in a seat: bots cannot fight from one")}
TEMPLATE[100652] = {"npcflag": (0, "his script lets him talk when he is free")}
TEMPLATE[100960] = {"unit_flags": (0x2000000, "a mushroom to walk round")}
TEMPLATE[101958] = {"faction": (35, "an invisible helper; not out of reach, for the Root Burst is cast at it")}
SCRIPT_NAMES = {"boss_archdruid_glaidalis_dc": 96512, "npc_dht_nightmare_abomination": 102962,
                "boss_oakheart_dc": 103344, "npc_dht_strangling_roots": 100991,
                "boss_dresaron_dc": 99200, "npc_dht_hatespawn_whelpling": 101074,
                "boss_shade_of_xavius_dc": 99192, "npc_dht_malfurion": 100652,
                "npc_dht_rotheart_keeper": 99359, "npc_dht_vile_mushroom": 100960, "npc_dht_vilethorn_blossom": 99360,
                "npc_dht_root_burst": 101958}
SPELL_SCRIPTS = {"spell_dht_grievous_tear": 196376, "spell_dht_crushing_grip": 204611, "spell_dht_crushing_throw": 204658,
                 "spell_dht_breath_of_corruption": 191325, "spell_dht_breath_hit": 191326, "spell_dht_growing_paranoia": 200289,
                 "spell_dht_waking_nightmare": 200243, "spell_dht_charge_line": (200769, 201229), "spell_dht_frantic_leap": 200618,
                 "spell_dht_star_shower": 200658, "spell_dht_nightmare_toxin": 200684, "spell_dht_curse_of_isolation": 201839,
                 "spell_dht_tormenting_eye": 204243}
CONES = {191326: 80, 198376: 60, 200589: 90, 204667: 60}         # degrees of Legion's cones, without a row they would be 104
INSTANCE = {"script": "instance_darkheart_thicket", "short": "DHT", "timer": 1800,
            "credits": {0: 96512, 1: 103344, 2: 99200, 3: 99192}}
# Ground areas (AreaTriggers in Legion): spell -> (yards, the spell whose auras it lays on who stands in it)
GROUND = {198402: (4, 198408), 198464: (3, 198408), 199458: (8, 199460)}
SPELLS = {s: "" for s in (
    # Glaidalis
    197709, 196346, 196348, 196354, 196376, 198095, 198269, 198360, 198376, 198379, 198386, 198400, 198401, 198402, 198408,
    198464, 198477, 212464, 197642, 210262, 203257,
    # Oakheart
    165950, 165953, 204666, 204574, 199063, 199067, 204667, 204611, 204658, 212786, 212788,
    # Dresaron
    191325, 191326, 199389, 218587, 199458, 199460, 199345, 220855, 199304, 199313, 212797,
    # the Shade of Xavius
    195106, 200182, 200185, 200238, 200289, 200329, 200243, 200273, 200050, 204502, 200111, 221063, 221315, 204511, 199752,
    # the enemies on the way
    220369, 198910, 198937, 198916, 201123, 201129, 201145, 200684, 200686, 200666, 204243, 204246, 201837, 201839, 201842,
    200768, 200769, 200771, 201226, 201227, 201229, 201272, 201250, 201885, 201191, 204402, 201298, 225562)}


def fixes():
    """The trash's own spells: the source rows are tests of others (comments "DH - ever 13-14 - cast") and name wrong ones."""
    import gen_pandaria_import as G
    _sr = G._sr
    F = G.SMART_FIXES
    CAST, VICTIM, ME, FAR = 11, 2, 1, 5

    def cast(n, spell, first, again, what, tgt=VICTIM, flags=0):
        return _sr(n, 0, CAST, what, ep=first + again, ap=(spell, flags), tgt=tgt)

    F[(95766, 0)] = [cast(0, 200768, (4000, 7000), (15000, 19000), "Crazed Razorbeak - Propelling Charge straight ahead")]
    F[(95769, 0)] = [cast(0, 200630, (6000, 9000), (14000, 17000), "Mindshattered Screecher - Unnerving Screech")]
    F[(95771, 0)] = [cast(0, 200642, (500, 1500), (3200, 4200), "Dreadsoul Ruiner - Despair", flags=64),
                     cast(1, 200658, (9000, 13000), (24000, 28000), "Dreadsoul Ruiner - Star Shower", ME)]
    F[(95772, 0)] = [cast(0, 200618, (4000, 7000), (14000, 18000), "Frenzied Nightclaw - leaps at somebody", FAR)]
    F[(95779, 0)] = [cast(0, 200580, (7000, 10000), (20000, 24000), "Festerhide Grizzly - Maddening Roar", ME),
                     cast(1, 200589, (3000, 6000), (12000, 15000), "Festerhide Grizzly - Festering Swipe")]
    F[(99358, 0)] = [cast(0, 198723, (500, 1000), (3500, 4100), "Rotheart Dryad - Throw Spear", flags=64),
                     cast(1, 198904, (5000, 8000), (12000, 15000), "Rotheart Dryad - Poison Spear", FAR)]
    F[(99365, 0)] = [cast(0, 201517, (6000, 10000), (15000, 20000), "Taintheart Stalker - Dark Hunt", FAR)]
    F[(99366, 0)] = [cast(0, 201837, (500, 1500), (3400, 4700), "Taintheart Summoner - Shadow Bolt", flags=64),
                     cast(1, 201839, (6000, 9000), (15000, 19000), "Taintheart Summoner - Curse of Isolation", FAR)]
    F[(100526, 0)] = [cast(0, 201361, (5000, 9000), (15000, 18000), "Tormented Bloodseeker - Darksoul Bite")]
    F[(100527, 0)] = [cast(0, 201411, (500, 1500), (3400, 4700), "Dreadfire Imp - Firebolt", flags=64),
                      cast(1, 201399, (7000, 11000), (15000, 20000), "Dreadfire Imp - Dread Inferno", FAR)]
    F[(100529, 0)] = [_sr(0, 6, CAST, "Hatespawn Slime - on death - its remains on the floor", ap=(201191, 2), tgt=ME)]
    F[(100539, 0)] = [cast(0, 201858, (500, 1000), (2300, 3900), "Taintheart Deadeye - Shoot", flags=64),
                      cast(1, 201902, (5000, 8000), (12000, 15000), "Taintheart Deadeye - Scorching Shot", FAR),
                      cast(2, 201885, (12000, 16000), (30000, 34000), "Taintheart Deadeye - leaves a decoy", ME)]
    F[(101679, 0)] = [_sr(0, 4, CAST, "Dreadsoul Poisoner - in combat - becomes a spider", ap=(200666, 2), tgt=ME),
                      cast(1, 200684, (4000, 7000), (17000, 19000), "Dreadsoul Poisoner - Nightmare Toxin", FAR)]
    F[(100531, 0)] = [cast(0, 201226, (4500, 6000), (12000, 15000), "Bloodtainted Fury - Blood Assault straight ahead"),
                      cast(1, 201272, (8000, 10000), (15000, 20000), "Bloodtainted Fury - Blood Bomb", FAR),
                      _sr(2, 6, CAST, "Bloodtainted Fury - on death - what is left of it fights on", ap=(201250, 2), tgt=ME)]
    F[(100532, 0)] = [cast(0, 201298, (2000, 3500), (4500, 5500), "Bloodtainted Burster - Bloodbolt", FAR),
                      _sr(1, 2, CAST, "Bloodtainted Burster - below half on Mythic - Blood Metamorphosis", ep=(0, 50, 0, 0),
                          ap=(225562, 0), tgt=ME, link=2, flags=0x9),
                      _sr(2, 61, 41, "Bloodtainted Burster - linked - gone when it has changed", ap=(3300,), tgt=ME)]
    F[(101641, 0)] = [cast(0, 200642, (500, 1500), (3200, 4200), "Mythana - Despair", flags=64),
                      cast(1, 200658, (9000, 13000), (24000, 28000), "Mythana - Star Shower", ME)]
    F[(101991, 0)] = [cast(0, 204243, (6000, 10000), (16000, 24000), "Nightmare Dweller - Tormenting Eye", FAR)]
    return {}
