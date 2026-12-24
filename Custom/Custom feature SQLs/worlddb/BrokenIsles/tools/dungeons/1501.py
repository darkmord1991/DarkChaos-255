"""Black Rook Hold (map 1501): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py, d_import.py,
d_rules.py and d_spell_fix.py; the method and the state stand in BrokenIsles/BlackRookHold/."""
MAP = 1501
ZONE = 7805

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
ZONES_BEFORE = (7334, 7558)                  # Val'sharah holds the entrance and is live before it
QUESTS = {}
_KEYSTONE = "belongs to retail's keystone run"
_EVENT = "belongs to a quest or an event that this port does not have"
_SCRIPT = "the script of the fight brings it"
LEFT_OUT = {("creature", 98965): _SCRIPT, ("creature", 111193): _EVENT, ("creature", 98637): _EVENT, ("creature", 111068): _EVENT,
            ("creature", 111290): _EVENT, ("creature", 111361): _EVENT, ("creature", 101549): _EVENT, ("creature", 98806): _EVENT,
            ("creature", 120652): _EVENT, ("creature", 111833): _EVENT,
            ("gameobject", 246779): _KEYSTONE, ("gameobject", 252677): _KEYSTONE, ("gameobject", 211988): _KEYSTONE,
            ("gameobject", 239408): _KEYSTONE, ("gameobject", 232552): "a second portal beside 252247",
            ("gameobject", 243007): _EVENT, ("gameobject", 249460): _EVENT, ("gameobject", 252300): _EVENT, ("gameobject", 252385): _EVENT,
            ("gameobject", 252386): _EVENT, ("gameobject", 252387): _EVENT, ("gameobject", 252388): _EVENT, ("gameobject", 252390): _EVENT,
            ("gameobject", 252391): _EVENT, ("gameobject", 252852): _EVENT, ("gameobject", 252266): _EVENT, ("gameobject", 252878): _EVENT}
FROM = {}
SWARMS = (98677,)                            # the spiderlings of the webbed stair stand on heaps on purpose
_AMALGAM, _ILLYSANNA, _SMASHSPITE = "the Amalgam of Souls: ", "Illysanna: ", "Smashspite: "
DOORS = {e: (0, _AMALGAM + "a gate of his round hall, shut while he fights") for e in range(247403, 247407)}
DOORS.update({247407: (1, _AMALGAM + "the wall that opens for the group after him"),
              245079: (1, _ILLYSANNA + "the portcullis of the courtyard, open when her guards are dead"),
              245080: (1, _ILLYSANNA + "the portcullis of the courtyard, open when her guards are dead"),
              247400: (0, _ILLYSANNA + "the way in, shut while she fights"),
              247399: (1, _ILLYSANNA + "the way on, open when she is dead"), 247401: (1, _ILLYSANNA + "the way on, open when she is dead"),
              247402: (0, _SMASHSPITE + "the way in, shut while he fights"),
              245104: (1, _SMASHSPITE + "the way on, open when he is dead"), 245105: (1, _SMASHSPITE + "the way on, open when he is dead"),
              247498: (0, "Kur'talos: the way in, shut while he fights"),
              252327: (0, "the crypts: the left wing; one of the two wings is open in every instance"),
              252328: (1, "the crypts: the right wing; one of the two wings is open in every instance"),
              253921: (1, "the rusty gate before Kalyndras; the button on the table opens it")})


def _say(entry, group, line, kind, text, sound, comment):
    q = text.replace("'", "''")
    return ("INSERT INTO creature_text (entry, text_group, id, text, text_female, text_range, type, language, probability, emote, duration, "
            "sound, comment) VALUES (%d, %d, %d, '%s', '', 0, %d, 0, 100, 0, 0, %d, '%s')"
            % (entry, group, line, q, kind, sound, comment.replace("'", "''")), "a line of broadcast_text with its own voice")


_YELL, _TALK = 14, 12
_LINES = {
    (99857, "Lord Etheldrin Ravencrest"): [
        [(_TALK, "I... understand now. You... you must find Kur'talos. You must put a stop to this.", 54558)],
        [(_TALK, "Here - father showed me this passage! Take it, and find him!", 54559)]],
    (99858, "Lady Velandras Ravencrest"): [
        [(_TALK, "The darkness... it is gone.", 54520)],
        [(_TALK, "As for us... we do not belong here. Farewell, and may Elune's light guide you.", 54557)]],
    (99426, "Staellis Rivermoor"): [[(_TALK, "Now... now I see...", 54508)]],
    (98965, "Kur'talos Ravencrest"): [
        [(_YELL, "Fiends, you shall never have our world!", 54536)],
        [(_YELL, "I shall cleave you in twain!", 54526), (_YELL, "You will not take our world!", 54528)],
        [(_YELL, "What am I? This is... not...", 54534)],
        [(_YELL, "My ancestors... Illysanna! No, forgive me...", 54533)]],
    (98970, "Latosius"): [
        [(_YELL, "Burn away!", 54539)],
        [(_YELL, "Kur'talos... they come for you.", 54540)],
        [(_YELL, "Enough! I tire of this.", 54538)],
        [(_YELL, "Ravencrest, you worthless husk. Ten thousand years have not been kind.", 54537)]],
    (99611, "Dantalionax"): [
        [(_YELL, "Now, you.", 54546)],
        [(_YELL, "You cannot comprehend that which you face, mortals...", 54541), (_YELL, "We are legion!", 54543)],
        [(_YELL, "Sleep, now...", 54499)],
        [(_YELL, "Your skin crawls...", 54542)],
        [(_YELL, "Ha! You expect these worthless mortals to defy the Legion?", 54545)],
        [(_YELL, "I... will... return!", 54547)]],
    (101054, "Soul of Ravencrest"): [
        [(_YELL, "Heroes! You must defeat him!", 54532)],
        [(_YELL, "Souls of my ancestors! To me! Aid our champions!", 54530)],
        [(_TALK, "I will count on it. Whenever you come, we will meet you. And we WILL defend our world.", 54525)],
        [(_TALK, "Thank you, heroes. A great veil has been lifted from our eyes.", 54524)]],
    (98792, "Wyrmtongue Scavenger"): [
        [(_TALK, "Ha! We'll get 'em wit' these big rocks!", 0)], [(_TALK, "Ahh! They coming! RUN!", 0)]],
}
SOURCE_SLIPS = [("DELETE FROM creature_text WHERE entry IN (%s)" % ", ".join(str(e) for e, _n in _LINES), "written anew below")]
SOURCE_SLIPS += [_say(e, g, i, k, t, s, "%s - %d" % (n, g)) for (e, n), groups in _LINES.items() for g, lines in enumerate(groups)
                 for i, (k, t, s) in enumerate(lines)]
SOURCE_SLIPS += [
    ("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1501 AND spawntimesecs < 86400",
     "a boss that comes back while the group is inside would shut his doors and could be looted again"),
    ("UPDATE creature_template SET modelid1 = 64055, modelid2 = 0 WHERE entry = 111706", "the boulder; the other look is invisible"),
    ("UPDATE creature_template SET InhabitType = 4 WHERE entry = 103857", "bats in the air for the picture"),
    ("UPDATE creature_template_addon SET auras = '' WHERE entry = 100861", "scythe or glaive: the script says what it wears"),
    ("UPDATE creature_template SET modelid1 = 11686, modelid2 = 0 WHERE entry = 103662", "invisible; the other look is a test cube")]
_MARK = "raid warnings: our client has neither the picture nor the link in them"
SOURCE_SLIPS += [("UPDATE creature_text SET text = '%s' WHERE entry = %d AND text_group = %d" % (text.replace("'", "''"), e, g), _MARK) for e, g, text in (
    (98521, 4, "You are afflicted by |cFFFF0000Soul Echoes|r!"),
    (98696, 3, "Illysanna Ravencrest prepares to |cFFFF0000Dark Rush|r towards you!"),
    (98696, 6, "Illysanna Ravencrest's |cFFFF0000Eye Beams|r begin tracking you!"),
    (98949, 2, "Smashspite's |cFFFF0000Hateful Gaze|r falls on |cFFFF0000$n|r!"))]
SOURCE_SLIPS += [("UPDATE creature_text SET sound = %d WHERE entry = 98542 AND text_group = %d" % (s, g), "the voice of that line")
                 for g, s in enumerate((54518, 54516, 54564, 54522))]

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {98542: "Amalgam of Souls", 98696: "Illysanna Ravencrest", 98949: "Smashspite the Hateful", 98970: "Latosius",
          98965: "Kur'talos Ravencrest", 99611: "Dantalionax"}
SUMMONED = {99090: "the Amalgam: a soul echo", 99664: "the Amalgam on Heroic: a Restless Soul", 99857: "after the Amalgam: Lord Etheldrin",
            99858: "after the Amalgam: Lady Velandras", 99426: "after the Amalgam: Staellis", 100436: "Illysanna: where her eyes burn",
            100485: "Illysanna: a guard", 100486: "Illysanna on Heroic: a guard", 98965: "Kur'talos", 99611: "Latosius unmasked",
            101054: "Kur'talos' soul", 101028: "Dantalionax: an image", 100861: "a flying blade or scythe", 100994: "Dantalionax: a cloud",
            101008: "Dantalionax on Heroic: a swarm", 111706: "the stairs: a boulder"}
FIGHTS = {99664, 100485, 100486, 101008}
LEVELLED = {99090, 100436, 100861, 100994, 101028, 101054, 111706, 99857, 99858, 99426}
HEALTH = {98965: (20, "only four fifths of him are fought; with Legion's 12 his first phase ends in fifteen seconds")}
_FOE = {"faction": (16, "the source's own row is empty: an enemy that a script summons")}
_HELPER = {"faction": (16, "an invisible helper that hurts players"),
           "unit_flags": (0x2000000 | 0x2, "nobody can fight it; who is immune to players could not hurt them either"),
           "flags_extra": (0, "with the trigger flag players do not see what it wears"), "rank": (0, "a helper")}
_FRIEND = {"faction": (35, "a friend"), "unit_flags": (0x2000000 | 0x100 | 0x200, "nobody can fight it")}
TEMPLATE = {99664: dict(_FOE), 100485: dict(_FOE), 100486: dict(_FOE), 101008: dict(_FOE, type=(10, "a swarm; type 15 does not exist here")),
            99090: dict(_HELPER), 100436: dict(_HELPER), 100861: dict(_HELPER), 100994: dict(_HELPER),
            111706: dict(_HELPER, AIName=("NullCreatureAI", "the instance script rolls it")),
            98696: {"VehicleId": (0, "nobody rides on her")}, 98949: {"VehicleId": (0, "nobody rides on him")},
            101028: dict(_HELPER), 101054: dict(_FRIEND), 99857: dict(_FRIEND), 99858: dict(_FRIEND), 99426: dict(_FRIEND),
            100759: {"unit_flags": (0x2000000 | 0x2, "immune to players it could not spit at them")},
            103662: {"flags_extra": (0, "the spirits' rays end at it, which players only see without the trigger flag")}}
TEMPLATE[98696]["flags_extra"] = (0x1 | 0x200, "it flies for a time by its script: without 0x200 the core brings it down at the next step (d_floaters.py, 12-24)")
TEMPLATE[100861]["flags_extra"] = (0x200, "as above; no trigger flag, or players do not see what it wears")
SCRIPT_NAMES = {"boss_amalgam_of_souls_dc": 98542, "npc_brh_soul_echo": 99090, "npc_brh_restless_soul": 99664,
                "boss_illysanna_ravencrest_dc": 98696, "npc_brh_eye_beam": 100436,
                "boss_smashspite_dc": 98949, "npc_brh_vomiting_bat": 100759,
                "boss_latosius_dc": 98970, "npc_brh_kurtalos": 98965, "npc_brh_soul_of_ravencrest": 101054,
                "npc_brh_image_of_latosius": 101028, "npc_brh_cloud_of_hypnosis": 100994, "npc_brh_stinging_swarm": 101008,
                "npc_brh_flying_blade": 100861, "npc_brh_wyrmtongue_scavenger": 98792}
SPELL_SCRIPTS = {"spell_brh_soul_echo_hit": 194960, "spell_brh_dark_strip": (198820, 199567), "spell_brh_stinging_swarm": 201733,
                 "spell_brh_arrow_barrage": 200343, "spell_brh_leap": (225962, 214001), "spell_brh_internal_rupture": 225917,
                 "spell_brh_sacrifice_soul": 200105, "spell_brh_brutal_assault": 201139, "spell_brh_sic_bats": 203163}

# ---- d_journal.py, d_instance.py ----------------------------------------------------------------------------------------
JOURNAL = {1518: 98542, 1672: 99611}         # "The Amalgam of Souls"; "Lord Kur'talos Ravencrest": who falls in the end is Dantalionax
INSTANCE = {"script": "instance_black_rook_hold", "short": "BRH", "timer": 2340,
            "credits": {0: 98542, 1: 98696, 2: 98949, 3: 99611}}
CONES = {197974: 40, 200261: 40, 200344: 25, 200914: 25}         # degrees of Legion's cones, without a row they would be 104

# ---- spells ------------------------------------------------------------------------------------------------------------
GROUND = {197703: (2, 197821), 198502: (3, 198501)}
WORN = {195254: "the scythe flies through the hall", 198782: "Kur'talos' blade flies to and fro", 222378: "goes with the boulder",
        201063: "goes with a Scavenger that spins", 196925: "round the Amalgam while he calls the souls", 199092: "the cloud",
        241672: "the mark on the floor before a Dark Blast"}
_AIM = {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_ANY = {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0}
_STRIP = {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15, "EffectRadiusIndex_0": 12, "EffectRadiusIndex_1": 12}
_SELF = {"Effect": 6, "EffectAura": 4, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0}


def _fix(why, effects, **tables):
    return dict({"why": why, "effects": effects, "all_difficulties": True}, **tables)


SPELL_FIX = {
    195254: _fix("the boss throws nothing at a target: a helper wears the scythe", {0: None}),
    196517: _fix("cast by the player on himself in Legion", {0: dict(_AIM, Effect=98), 1: _AIM}),
    196930: _fix("the soul gives it to the Amalgam by script", {0: _ANY, 1: _ANY, 2: None}),
    197484: _fix("the script charges, only the blow is left", {0: None, 1: None, 2: _AIM, 3: None}),
    198080: _fix("the script charges and says who stands in the way", {0: None, 1: _AIM, 2: _AIM}),
    198446: _fix("the script says whom the bat marks", {0: _AIM}),
    198820: _fix("a strip before the caster: spell_brh_dark_strip", {0: _STRIP, 1: _STRIP}),
    199567: _fix("a strip before the caster: spell_brh_dark_strip", {0: _STRIP}),
    198961: _fix("the script names Kur'talos", {0: _ANY}),
    199097: _fix("sleep for whoever stands in the cloud, four seconds instead of for ever", {0: _AIM}, SpellMisc={"DurationIndex": 35}),
    199143: _fix("the script sets the cloud down", {0: dict(_AIM, Effect=3, EffectMiscValue_0=0, EffectMiscValue_1=0)}),
    199193: _fix("the script hides him", {0: _SELF, 1: None, 2: None, 3: None}),
    198502: _fix("half a minute: the hall must not fill up", {}, SpellMisc={"DurationIndex": 9}),
    201063: _fix("he spins and runs: no channel, all on himself", {0: _SELF}, SpellMisc={"Attributes[1]": 268435456}),
    201733: _fix("nobody rides on the victim; twelve seconds at most, a bite every two", {1: {"EffectAuraPeriod": 2000}, 2: None},
                 SpellMisc={"DurationIndex": 29}),
    203163: _fix("the script sends the bats", {2: None}),
    205210: _fix("the script names the wall", {0: _ANY}), 205211: _fix("the script names the wall", {0: _ANY}),
    205212: _fix("the script names the wall", {0: _ANY}),
    222397: _fix("cast by the player on himself in Legion", {0: None, 1: dict(_AIM, Effect=98), 2: _AIM}),
    222417: _fix("cast by the player on himself in Legion", {0: _AIM}),
}
SPELLS = {s: "" for s in (
    # the Amalgam of Souls
    195254, 196517, 194966, 194969, 194981, 194960, 194956, 196078, 196925, 196587, 196930, 205210, 205211, 205212,
    # Illysanna
    197546, 197418, 197429, 197478, 197484, 197696, 197703, 197821, 197687, 200261, 225998, 197797, 200248,
    # Smashspite
    198073, 198245, 198079, 198080, 224188, 198446, 198499, 198502, 198501, 203163,
    # Kur'talos, Latosius, Dantalionax
    198635, 198641, 198782, 198781, 199243, 199368, 198835, 198833, 198820, 198961, 199064, 202019, 199143, 199092, 199097, 199193,
    199567, 241672, 201733, 199168,
    # the stairs and the enemies on the way
    222378, 222388, 222397, 222417, 200784, 201064, 201063, 201062, 201070, 200958, 200913, 200914, 201061, 200345, 200344, 200643,
    225963, 214002, 201141, 225909)}


def fixes():
    """The enemies' own spells, from both sources; what the comments there call "every n s" is kept, the casters' first cast comes at once."""
    import gen_pandaria_import as G
    _sr = G._sr
    F = G.SMART_FIXES
    CAST, VICTIM, ME, FAR, RANGED, TRIGGERED = 11, 2, 1, 5, 64, 2

    def cast(n, spell, first, again, what, tgt=VICTIM, flags=0):
        return _sr(n, 0, CAST, what, ep=first + again, ap=(spell, flags), tgt=tgt)

    def worn(n, spell, what):
        return _sr(n, 25, CAST, what, ap=(spell, TRIGGERED), tgt=ME)

    for e, who in ((98243, "Soul-Torn Champion"), (100485, "Soul-torn Vanguard"), (98706, "Commander Shemdah'sohn")):
        F[(e, 0)] = [cast(0, 200261, (7000, 9000), (20000, 24000), who + " - Bonebreaking Strike"),
                     cast(1, 225998, (12000, 13000), (30000, 32000), who + " - Commanding Shout", ME)]
    F[(98275, 0)] = [cast(0, 193633, (500, 1000), (2800, 3600), "Risen Archer - Shoot", flags=RANGED),
                     cast(1, 200343, (12000, 20000), (28000, 32000), "Risen Archer - Arrow Barrage", FAR)]
    for e, spell in ((98280, 200248), (100486, 197797)):
        F[(e, 0)] = [cast(0, spell, (500, 1000), (4000, 5000), "Risen Arcanist - Arcane Blitz", flags=RANGED)]
    F[(98366, 0)] = [cast(0, 200084, (4000, 9000), (13000, 16000), "Ghostly Retainer - Soul Blade", FAR)]
    F[(98368, 0)] = [cast(0, 200105, (12000, 18000), (32000, 36000), "Ghostly Protector - Sacrifice Soul", ME)]
    F[(98370, 0)] = [cast(0, 199663, (500, 1000), (3000, 4000), "Ghostly Councilor - Soul Blast", flags=RANGED),
                     cast(1, 225573, (12000, 18000), (27000, 33000), "Ghostly Councilor - Dark Mending", ME)]
    F[(98521, 0)] = [cast(0, 196883, (500, 1000), (3200, 4000), "Lord Etheldrin - Spirit Blast", flags=RANGED),
                     cast(1, 194966, (12000, 13000), (20000, 22000), "Lord Etheldrin - Soul Echoes", FAR)]
    F[(98538, 0)] = [cast(0, 196916, (5000, 6000), (12000, 14000), "Lady Velandras - Glaive Toss", FAR),
                     cast(1, 225732, (8000, 9000), (10000, 12000), "Lady Velandras - Strike Down")]
    F[(98677, 0)] = [worn(0, 225908, "Rook Spiderling - its bite is Soul Venom"),
                     _sr(1, 6, CAST, "Rook Spiderling - on death - Internal Rupture", ap=(225917, TRIGGERED), tgt=ME)]
    F[(98681, 0)] = [worn(0, 225908, "Rook Spinner - its bite is Soul Venom")]
    F[(98691, 0)] = [cast(0, 200291, (8000, 11000), (15000, 18000), "Risen Scout - Knife Dance", ME)]
    F[(98810, 0)] = [cast(0, 201139, (6000, 8000), (18000, 20000), "Wrathguard Bladelord - Brutal Assault", ME),
                     _sr(1, 2, CAST, "Wrathguard Bladelord - below a quarter - Enrage", ep=(0, 25, 0, 0), ap=(8599, TRIGGERED), tgt=ME, flags=1)]
    F[(101839, 0)] = [cast(0, 225962, (3000, 4000), (9000, 11000), "Risen Companion - Bloodthirsty Leap", FAR)]
    F[(102094, 0)] = [cast(0, 214003, (9000, 11000), (15000, 17000), "Risen Swordsman - Coup de Grace")]
    F[(102095, 0)] = [cast(0, 214001, (7000, 10000), (14000, 17000), "Risen Lancer - Raven's Dive", FAR)]
    F[(102788, 0)] = [cast(0, 227913, (10000, 13000), (20000, 24000), "Felspite Dominator - Felfrenzy", ME),
                      cast(1, 203163, (6000, 8000), (14000, 16000), "Felspite Dominator - Sic Bats", FAR)]
    F[(112725, 0)] = [cast(0, 224428, (3000, 5000), (6000, 8000), "Kalyndras - Ancient Blade"),
                      cast(1, 224426, (10000, 12000), (24000, 28000), "Kalyndras - Ancient Axe", FAR)]
    # The button on the table: any use opens the gate before Kalyndras.
    F[(246505, 1)] = [_sr(0, 70, 9, "Small Red Button - pressed - the rusty gate opens", ep=(2,), tgt=20, tp=(253921, 60))]
    return {}
