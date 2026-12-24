"""World bosses of the Broken Isles: everything the tools o_*.py cannot know by themselves. Read by o_setup.py.

BOSSES    in the order they were built. Per boss:
  file, name, event (game event), week (which week of its rotation it has), say (the event's text for the realm)
  spawns    [(guid, entry, x, y, z, o, zone, area)]; the first is the one that carries the loot and is registered
  fights    {entry: (script, seconds)}: attackable from the start; health = seconds x what ten players do (o_sql.py)
  adds      {entry: (script, health in a player's, swing as a share of a player's health)}: summoned, players can fight them
  props     {entry: script}: summoned carriers of an effect, invisible and not attackable
  own       {our entry: (Legion's entry, name)}: a helper Legion made without a creature; a copy with a name of its own
  shown     {entry: display}: a prop players see; display 0 = Legion's own ones
  vehicle   {entry: (our Vehicle row, passenger)}
  move      {entry: (ground, swim, flight, rooted)} where it is not (1, 1, 0, 0)
  spells    what the script casts; triggered ones follow by themselves
  scripts   {spell: script name}
  texts     [(entry, group, text, type)]: 12 say, 14 yell, 16 emote, 41 raid warning
  swing     a blow in two seconds as a share of a player's health, 0.11 where it is not said
  loot      the journal's items
GROUND, WORN, SPELL_FIX   see d_spell_fix.py
LOOK      {spell: (visual, [(start, end, on, kit)])}: a visual of Legion (None = the spell's own, 0 = nothing) with more of Legion's kits,
          for a look that Legion paints on the ground or that its scripts add (o_setup.own_looks)
"""
MAP = 1220
AREA, PLACE, FRONT, NARROW, BEHIND, LANE, SPARE, FLOOR, BEAT = ("spell_legion_boss_%s_dc" % x for x in (
    "area", "place", "front", "narrow", "behind", "lane", "spare", "ground", "beat"))
START = "2026-12-24 06:00:00"            # a Thursday, week 0 of both rotations
ROTATION = {"A": 5, "B": 6}              # A: Azsuna and Val'sharah, B: Highmountain, Stormheim and Suramar

GROUND, WORN, SPELL_FIX, LOOK = {}, {}, {}, {}
AROUND = {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15}             # for a cone: everybody around, its script keeps those in the arc
ON_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}      # the script picks the targets
BOSSES = {}
SHARED = dict(own={8600002: (109456, "Mark on the ground")}, props={8600002: "npc_legion_boss_mark_dc"})
# {spell: (Legion's kit with the ring, boss)}: Legion's empty helper spells, here the look of the ring that shows where a blow will land
MARK = {217920: (67562, "Calamir, frost"), 223634: (49844, "Withered J'im, arcane"),
        215872: (73571, "Shar'thos, the edge of Burning Earth"), 215856: (73906, "Shar'thos, the ground inside"),
        223357: (72052, "Flotsam, water")}

# ---- Levantus --------------------------------------------------------------------------------------------------------
BOSSES["levantus"] = dict(
    file="10_levantus", name="Levantus", quest=43192, event=221, week=("A", 0),
    say="The kraken Levantus has surfaced off the coast of Azsuna.",
    spawns=[(6090001, 108829, -1161.93, 6992.62, 0.02, 0.387, 7334, 8274)],
    fights={108829: ("boss_levantus_dc", 390)},
    props={109211: "npc_levantus_gust_of_wind_dc"},
    spells=(217198, 217206, 217229, 217235, 217249, 217277, 217344, 217352, 217361),
    scripts={217229: AREA, 217235: AREA, 217277: SPARE, 217352: SPARE, 217362: PLACE},
    loot=(141431, 141441, 141435, 141440, 141545, 141473))
WORN.update({217198: "a gust of wind on the water, its helper creature wears it", 217249: "the breath turns with her, the script looks for whom it hits",
             217344: "the script looks who swims"})

# ---- Calamir ---------------------------------------------------------------------------------------------------------
BOSSES["calamir"] = dict(
    file="11_calamir", name="Calamir", quest=43193, event=223, week=("A", 2),
    say="The ancient elemental Calamir rages at the southern shore of Azsuna.",
    spawns=[(6090002, 109331, -1919.25, 7326.46, -0.79, 0.270, 7334, 8147)],
    fights={109331: ("boss_calamir_dc", 390)},
    props={109456: "npc_calamir_wandering_flame_dc", 8600001: "npc_calamir_arcanopulse_dc"},
    own={8600001: (109456, "Arcanopulse")},
    spells=(217563, 217831, 217834, 217874, 217877, 217893, 217907, 217966, 217928, 217922, 218003, 218012, 217986, 217995),
    scripts={217879: PLACE, 217907: BEAT, 217968: AREA, 217922: (PLACE, FLOOR), 218012: SPARE, 217995: SPARE},
    loot=(141430, 141432, 141437, 141438, 141533, 141443))
WORN.update({218003: "a pulse on its way around Calamir, our helper wears it"})
GROUND.update({217922: (5, 217925)})
LOOK.update({217922: (None, [(9, 10, 3, 12954)])})      # frozen ground: Legion paints it on the ground, here the small ice trap
SPELL_FIX.update({
    217874: {"why": "the script picks two fighters", "effects": {0: ON_SELF}},
    217893: {"why": "the script picks ten fighters", "effects": {0: ON_SELF}},
    217986: {"why": "the script strikes those who fight him", "effects": {0: ON_SELF}},
    217879: {"why": "around the bearer, thrown by Calamir himself", "effects": {
        0: {"ImplicitTarget_0": 53, "ImplicitTarget_1": 16}, 1: {"ImplicitTarget_0": 53, "ImplicitTarget_1": 16}}},
    217907: {"why": "the flame wears it and burns who stands in it, every two seconds anew", "effects": {
        0: {"EffectAura": 4, "EffectBasePoints": 0, "EffectAuraPeriod": 0},
        1: {"Effect": 2, "EffectAura": 0, "EffectBasePoints": 229675, "EffectAuraPeriod": 0, "ImplicitTarget_0": 22, "ImplicitTarget_1": 15,
            "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 26}}},
    217966: {"why": "the wind that pulls is an AreaTrigger", "effects": {1: None}},
    217928: {"why": "the falling comet; the script lets it strike", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}, "SpellMisc": {"Speed": 0.5}},
    218012: {"why": "the script throws the player aside", "effects": {1: None}},
})

# ---- Withered J'im ---------------------------------------------------------------------------------------------------
BOSSES["jim"] = dict(
    file="12_withered_jim", name="Withered J'im", quest=44287, event=225, week=("A", 4),
    say="Withered J'im has found a manashard in a cave of southern Azsuna.",
    spawns=[(6090003, 102075, -1766.25, 6371.18, 57.36, 5.649, 7334, 8147)],
    fights={102075: ("boss_withered_jim_dc", 330)},
    adds={112350: ("npc_withered_jim_clone_dc", 72, 0.11), 112313: ("npc_withered_jim_resonance_dc", 5, 0)},
    props={112342: "npc_withered_jim_nightstable_dc"},
    spells=(223599, 223623, 223628, 223708, 223614, 223652, 223689, 223686, 223685, 223715, 223723),
    scripts={223708: PLACE, 223652: AREA, 223685: BEAT},
    loot=(141459, 141492, 141482, 141449, 141453, 141455, 141543))
LOOK.update({223708: (None, [(6, 13, 3, 73619)])})       # the burst at the place itself
SPELL_FIX.update({
    223623: {"why": "the script picks the places", "effects": {0: dict(ON_SELF, EffectAura=4, EffectTriggerSpell=0, EffectAuraPeriod=0)}},
    223628: {"why": "only the flying ball, the script lets it strike", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}, "SpellMisc": {"Speed": 2.5}},
    223708: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
    223652: {"why": "the script takes the helper away", "effects": {1: None}},
    223689: {"why": "the script picks the places", "effects": {0: ON_SELF}},
    223686: {"why": "only the look, the script lets it beat", "effects": {0: {"EffectAura": 4, "EffectAuraPeriod": 0}}},
    223715: {"why": "the shard is a creature of the zone, he needs no target", "effects": {0: dict(ON_SELF, EffectAura=4, EffectAuraPeriod=0)}},
    223723: {"why": "only the column of light where the copy arrives", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}, 1: None}},
})

# ---- Humongris ---------------------------------------------------------------------------------------------------------
BOSSES["humongris"] = dict(
    file="13_humongris", name="Humongris", quest=42819, event=222, week=("A", 1),
    say="Humongris stomps through Val'sharah, a wizard in his fist.",
    spawns=[(6090004, 108879, 2412.66, 8254.6, 42.69, 2.877, 7558, 8368)],
    fights={108879: ("boss_humongris_dc", 390)},
    props={108880: "npc_humongris_padawsen_dc"}, shown={108880: 0},
    vehicle={108879: (2109, 108880)},        # Legion's 4841 is not here; 2109 has the same flags and the same hand
    spells=(216428, 216430, 216432, 216817, 216822, 227177, 216467, 216471),
    scripts={216429: PLACE, 216430: PLACE, 216432: PLACE, 216822: (PLACE, "spell_humongris_you_go_bang_dc"), 216471: FLOOR},
    texts=[(108879, 0, "Make the boomy fire thing! Make the boom!", 14),
           (108879, 1, "I want snow! Make it snow! Make it snow! Make it snow!", 14), (108879, 1, "I want snow! Make the snow!", 14),
           (108879, 2, "Have a taste of my icy fist!", 14),
           (108880, 0, "Whaaaaaaaaaaaaa!", 14), (108880, 0, "Stop shaking me!", 14),
           (108880, 1, "Come on, don't stand in the Blizzard!", 14),
           (108880, 2, "It is called Ice Block, you big dumb... Argh!", 14)],
    loot=(141422, 141540, 141426, 141445, 141536, 141416))
GROUND.update({216471: (5, 216476)})
LOOK.update({227177: (0, [])})               # Legion shows the blast here a second time
SPELL_FIX.update({
    216471: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87}, 1: {"ImplicitTarget_0": 87}}},
    216817: {"why": "Humongris himself lets it burst around the bearer", "effects": {
        0: {"EffectAura": 23, "EffectTriggerSpell": 216822}, 1: None}},
    216822: {"why": "around the bearer", "effects": {0: {"ImplicitTarget_0": 53, "ImplicitTarget_1": 16}}},
    227177: {"why": "on each whom the blast struck, by its script", "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0,
                                                                                 "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}}},
    216467: {"why": "the script picks the places", "effects": {0: dict(ON_SELF, EffectAura=4, EffectTriggerSpell=0, EffectAuraPeriod=0)}},
})

# ---- Shar'thos ---------------------------------------------------------------------------------------------------------
# Radius index 10 = 30 yards, 23 = 40 (SpellRadius); the tool takes _1 for an area around the caster
BOSSES["sharthos"] = dict(
    file="14_sharthos", name="Shar'thos", quest=42779, event=224, week=("A", 3),
    say="Shar'thos, a dragon lost to the Nightmare, has landed in Val'sharah.",
    spawns=[(6090006, 108678, 3383.6, 6552.63, 201.30, 3.982, 7558, 8333)],
    fights={108678: ("boss_sharthos_dc", 390)},
    props={8600003: "npc_sharthos_burning_earth_dc"}, own={8600003: (109456, "Burning Earth")},
    spells=(215806, 216044, 216043, 215821, 215860, 215876),
    scripts={215806: BEHIND, 216044: AREA, 216043: SPARE, 215821: FRONT},
    loot=(141542, 141487, 141481, 141495, 141491, 141547))
SPELL_FIX.update({
    215806: {"why": "behind him, by its script", "effects": {0: dict(AROUND, EffectRadiusIndex_1=10), 1: dict(AROUND, EffectRadiusIndex_1=10)}},
    216044: {"why": "effect 226 is not here", "effects": {1: None}},
    216043: {"why": "the script picks the others it leaps to; the length of the cast is not in the tables", "effects": {0: {"EffectChainTargets": 0}},
             "SpellMisc": {"CastingTimeIndex": 16}},
    215821: {"why": "in front of him, by its script; the length of the cast is not in the tables", "effects": {
        0: dict(AROUND, EffectRadiusIndex_1=23), 1: dict(AROUND, EffectRadiusIndex_1=23)}, "SpellMisc": {"CastingTimeIndex": 5}},
    215876: {"why": "the area holds it on whoever stands in it", "SpellMisc": {"DurationIndex": 28}},
    215860: {"why": "only the flying fire, the script lets the ground burn", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 6}}, "SpellMisc": {"CastingTimeIndex": 16}},
})

# ---- Flotsam -----------------------------------------------------------------------------------------------------------
BOSSES["flotsam"] = dict(
    file="20_flotsam", name="Flotsam", quest=43985, event=226, week=("B", 0),
    say="The sea giant Flotsam wades ashore in Highmountain.",
    spawns=[(6090007, 99929, 6603.04, 4223.48, -0.43, 3.081, 7503, 7883)],
    fights={99929: ("boss_flotsam_dc", 390)},
    adds={112128: ("npc_flotsam_marshstomper_dc", 10, 0.05)},
    props={110772: "npc_flotsam_jetsam_dc"},
    spells=(220295, 220354, 220340, 220367, 223317, 223373, 223374, 223391, 223355, 223364),
    scripts={220354: AREA, 220367: AREA, 223317: LANE, 223374: NARROW, 223364: PLACE},
    texts=[(99929, 0, "Why I eat so many murlocs?", 14), (99929, 0, "Tummy too rumbly...", 14), (99929, 1, "Eternal... sleep...", 12)],
    loot=(141539, 141475, 141544, 141470, 141466, 141476))
LOOK.update({223364: (0, [(6, 13, 3, 73429)])})          # Legion shows nothing where the bile lands
SPELL_FIX.update({
    220354: {"why": "only enemies", "effects": {0: {"ImplicitTarget_1": 15}}},
    220340: {"why": "the script breaks the pieces", "effects": {0: ON_SELF | {"Effect": 3, "EffectTriggerSpell": 0}}},
    223317: {"why": "a lane in front of him, by its script", "effects": {0: dict(AROUND, EffectRadiusIndex_1=9), 1: dict(AROUND, EffectRadiusIndex_1=9)}},
    223374: {"why": "a narrow cone, by its script", "effects": {0: dict(AROUND, EffectRadiusIndex_1=9)}},
    223391: {"why": "only the flying murloc, the script lets it stand up", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    223355: {"why": "only the look, the script throws the bile", "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0}}},
    223364: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
})

# ---- Drugon the Frostblood -----------------------------------------------------------------------------------------------
BOSSES["drugon"] = dict(
    file="21_drugon", name="Drugon the Frostblood", quest=43448, event=229, week=("B", 3),
    say="Drugon the Frostblood has come down to the snowfields of Highmountain.",
    spawns=[(6090008, 110378, 3550.14, 3591.84, 831.60, 4.457, 7503, 8089)],
    fights={110378: ("boss_drugon_dc", 390)},
    props={110452: "npc_drugon_avalanche_dc", 110549: ""}, shown={110549: 0},       # 110549: what a frozen player looks like
    spells=(219803, 219493, 219497, 219542, 219553, 219812, 219687, 219691, 219601, 219602, 219612, 219625, 219610),
    scripts={219803: SPARE, 219497: PLACE, 219553: PLACE, 219691: PLACE, 219625: SPARE},
    texts=[(110378, 0, "Oooh shiny!", 14), (110378, 0, "That one mine!", 14), (110378, 1, "Pfff... too ugly.", 14),
           (110378, 1, "Yuck... too hairy.", 14), (110378, 1, "Ew... too stinky.", 14)],
    loot=(141439, 141428, 141538, 141429, 141433, 141535))
LOOK.update({219497: (0, [(6, 13, 3, 71578)]),           # Legion only shakes the camera; the crack of his avalanche
             219602: (0, [(7, 8, 2, 74048)]), 219612: (0, [(7, 8, 2, 71606)])})     # one look on whom he chases, one on himself
SPELL_FIX.update({
    219497: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16, "EffectRadiusIndex_1": 32},
                                                              1: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16, "EffectRadiusIndex_1": 32}}},
    219542: {"why": "only the flying ice, the script lets it strike", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    219553: {"why": "the script freezes and throws the shards", "effects": {3: None, 4: None}},
    219812: {"why": "on whom the script names", "effects": {i: {"ImplicitTarget_0": 6} for i in range(3)}},
    219687: {"why": "only the flying shard, the script lets it strike", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    219691: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
    219601: {"why": "the script picks the player", "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}}},
    219602: {"why": "the script chases; no channel, or he would stand still", "effects": {0: {"EffectAura": 4}, 1: None},
             "SpellMisc": {"Attributes_1": 0}},
    219612: {"why": "Legion seats the caught player in his fist; here the look of the running giant", "effects": {0: dict(ON_SELF, EffectAura=4)},
             "SpellMisc": {"DurationIndex": 1}},
    219610: {"why": "no seat in his fist", "effects": {0: None}},
})

# ---- Nithogg -----------------------------------------------------------------------------------------------------------
BOSSES["nithogg"] = dict(
    file="22_nithogg", name="Nithogg", quest=42270, event=227, week=("B", 1),
    say="Storms gather over Stormheim: the dragon Nithogg is on the hunt.",
    spawns=[(6090009, 107023, 4025.1, 2347.16, 358.33, 2.926, 7541, 8095)],
    fights={107023: ("boss_nithogg_dc", 390)},
    props={107338: "npc_nithogg_storm_dc", 107353: "npc_nithogg_orb_dc"},
    spells=(212836, 212852, 212867, 212872, 212877, 212884, 212887, 212925, 212915, 212943, 212948, 212841),
    scripts={212836: BEHIND, 212852: FRONT, 212925: PLACE, 212948: AREA, 212841: PLACE},
    texts=[(107023, 0, "Nithogg unleashes a |cFFFF0404[Crackling Jolt]|r!", 41)],
    loot=(141541, 141420, 141424, 141418, 141414, 141546))
MARK[212889] = (72052, "Nithogg, lightning")
WORN.update({212915: "a ball of lightning on its way, its helper creature wears it"})
LOOK.update({212877: (0, [(9, 10, 3, 35677)])})          # the storm: Legion's whirl of lightning, nine yards wide as its area
SPELL_FIX.update({
    212836: {"why": "behind him, by its script", "effects": {0: dict(AROUND, EffectRadiusIndex_1=10), 1: dict(AROUND, EffectRadiusIndex_1=10)}},
    212852: {"why": "in front of him, by its script", "effects": {0: dict(AROUND, EffectRadiusIndex_1=23), 1: dict(AROUND, EffectRadiusIndex_1=23)}},
    212867: {"why": "the script picks the places", "effects": {0: ON_SELF}},
    212872: {"why": "only the flying bolt, the script brings the storm", "effects": {0: {
        "Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    212877: {"why": "the look of the storm, its helper creature wears it", "effects": {0: dict(ON_SELF, Effect=6, EffectAura=4, EffectMiscValue_0=0,
                                                                                    EffectMiscValue_1=0)}},
    212884: {"why": "the storm holds it on whoever stands in it", "effects": {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}}},
    212887: {"why": "Nithogg himself lets it burst around the bearer; the script brings the orb", "effects": {1: None}},
    212915: {"why": "only the look", "effects": {0: None}},
    212925: {"why": "around the bearer", "effects": {0: {"ImplicitTarget_0": 53, "ImplicitTarget_1": 16}}},
    212943: {"why": "the orb walks to the player; a channel would hold it", "SpellMisc": {"Attributes_1": 0}},
    212948: {"why": "around the orb, only enemies", "effects": {i: AROUND for i in range(3)}},
    212841: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
})

# ---- the Soultakers ------------------------------------------------------------------------------------------------------
# One pool of health for the three, so a blow that strikes two of them counts twice: therefore more seconds than the others
BOSSES["soultakers"] = dict(
    file="23_soultakers", name="The Soultakers", quest=42269, event=230, week=("B", 4), swing=0.08,
    say="The Soultakers, three kvaldir, gather souls in a tomb under Stormheim.",
    spawns=[(6090010, 106981, 4861.92, 510.40, -48.90, 2.346, 7541, 7857)],
    fights={106981: ("boss_captain_hring_dc", 480), 106982: ("npc_reaver_jdorn_dc", 480), 106984: ("npc_soultrapper_mevra_dc", 480)},
    adds={107569: ("npc_cursed_crewman_dc", 6, 0.05)},
    spells=(213420, 213522, 213532, 213533, 213665, 213588, 213584, 213590, 215681, 213625, 213648, 213606, 213611),
    scripts={213420: LANE, 213533: BEAT, 213665: AREA, 213590: SPARE, 213648: PLACE, 213611: PLACE},
    loot=(141436, 141506, 141434, 141442, 141537, 141444))
MARK[213609] = (82425, "Soultrapper Mevra, shadow")
LOOK.update({213611: (None, [(6, 13, 3, 68690)])})       # the burst at the place itself: Legion's of Expel Soul
SPELL_FIX.update({
    213420: {"why": "a lane in front of him, by its script", "effects": {0: None, 1: dict(AROUND, EffectRadiusIndex_1=20), 2: dict(AROUND, EffectRadiusIndex_1=20)}},
    213522: {"why": "the script calls the crew", "effects": {0: ON_SELF}},
    213532: {"why": "the script shatters the crew", "effects": {0: ON_SELF}, "SpellMisc": {"Speed": 0}},
    213588: {"why": "the script lets him run", "effects": {0: None}},
    213590: {"why": "the script marks the next one", "effects": {2: None}},
    215681: {"why": "the script moves her", "effects": {0: None}},
    213625: {"why": "Mevra herself strikes around the player, every one and a half seconds", "effects": {
        0: {"EffectTriggerSpell": 213648, "EffectAuraPeriod": 1500}}},
    213648: {"why": "the source does not say how often it strikes; this sum is half of a player's health", "effects": {
        0: {"EffectBasePoints": 200000, "ImplicitTarget_0": 53, "ImplicitTarget_1": 16}}},
    213606: {"why": "the script opens the rifts", "effects": {0: {"EffectAura": 4, "EffectAuraPeriod": 0}}},
    213611: {"why": "at the place the script names", "effects": {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
})

# ---- Ana-Mouz ------------------------------------------------------------------------------------------------------------
BOSSES["ana_mouz"] = dict(
    file="24_ana_mouz", name="Ana-Mouz", quest=43512, event=228, week=("B", 2),
    say="Ana-Mouz, the mother of the imps, has made her nest in southern Suramar.",
    spawns=[(6090013, 109943, 947.8, 4840.0, 34.7, 1.02, 7637, 7844)],
    fights={109943: ("boss_ana_mouz_dc", 390)},
    adds={109948: ("npc_ana_mouz_imp_dc", 2, 0.03)},
    spells=(218823, 226018, 218888, 219254, 219257, 220044, 219045, 219068, 203368),
    scripts={226018: PLACE, 218888: FRONT, 219257: (PLACE, FLOOR), 219045: "spell_ana_mouz_embrace_dc"},
    loot=(141448, 141419, 141413, 141427, 141423, 141486))
MARK[218872] = (55103, "Ana-Mouz, the green ring")
GROUND.update({219257: (8, 220044)})
LOOK.update({226018: (None, [(6, 13, 3, 61256)])})       # the pillar of fire at the place itself
SPELL_FIX.update({
    218823: {"why": "the script lets the geysers break out", "effects": {0: dict(ON_SELF, EffectAura=4, EffectTriggerSpell=0, EffectAuraPeriod=0)},
             "SpellMisc": {"Speed": 0}},
    226018: {"why": "three yards, or nobody is ever struck", "effects": {0: {"EffectRadiusIndex_0": 15, "EffectRadiusIndex_1": 15}}},
    218888: {"why": "in front of her, by its script", "effects": {0: dict(AROUND, EffectRadiusIndex_1=48), 1: dict(AROUND, EffectRadiusIndex_1=48)}},
    219254: {"why": "only the flying breath, the script brings cloud and imps", "effects": {
        0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}, 1: None, 2: None, 3: None, 4: None}},
    219068: {"why": "the script ends it", "effects": {2: None}},
})

# ---- Na'zak the Fiend ----------------------------------------------------------------------------------------------------
BOSSES["nazak"] = dict(
    file="25_nazak", name="Na'zak the Fiend", quest=43513, event=231, week=("B", 5),
    say="Na'zak the Fiend feeds on the ley lines in the catacombs of Falanaar.",
    spawns=[(6090014, 110321, 1693.34, 5638.36, -57.89, 4.308, 7637, 7843)],
    replaces=(5780566,),                 # the spawn that Suramar imported (level 250-252)
    fights={110321: ("boss_nazak_dc", 390)},
    adds={110578: ("npc_nazak_web_dc", 3, 0), 110417: ("npc_nazak_rubble_dc", 2, 0)},
    spells=(219349, 219861, 219865, 219591, 219600, 219813, 219836, 220027),
    scripts={219349: FRONT, 220027: BEAT},
    loot=(141415, 141488, 141421, 141417, 141425, 141534))
LOOK.update({219600: (0, [(6, 13, 3, 28092)])})          # Legion shows nothing; crashing rocks
SPELL_FIX.update({
    219349: {"why": "in front of him, by its script", "effects": {0: None, 1: dict(AROUND, EffectRadiusIndex_1=10), 2: dict(AROUND, EffectRadiusIndex_1=10)}},
    219861: {"why": "the script picks the players", "effects": {0: dict(ON_SELF, Effect=3, EffectTriggerSpell=0)}},
    219865: {"why": "the web around the player is a creature, the script brings it", "effects": {0: {"ImplicitTarget_0": 6}, 1: None, 2: None}},
    219591: {"why": "the script drops the rubble", "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0}}},
    219600: {"why": "only the look, the script brings the stone", "effects": {0: {"Effect": 3, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0,
                                                                              "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    219813: {"why": "the script takes the stones", "effects": {0: ON_SELF}},
    219836: {"why": "on himself; the script lets it burst", "effects": {0: {"ImplicitTarget_0": 1}, 1: None}},
    220027: {"why": "around him, only enemies", "effects": {0: ON_SELF, 1: AROUND}},
})

# ---- the rings -------------------------------------------------------------------------------------------------------
WORN.update({s: "a ring on the ground" for s in MARK})
LOOK.update({s: (0, [(9, 10, 3, kit)]) for s, (kit, _who) in MARK.items()})
SPELL_FIX.update({s: {"why": "the look of a ring", "effects": {0: dict(ON_SELF, Effect=6, EffectAura=4, EffectTriggerSpell=0), 1: None, 2: None},
                      "SpellMisc": {"DurationIndex": 21, "Speed": 0}} for s in MARK})
