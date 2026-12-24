"""Vault of the Wardens (map 1493): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py, d_rules.py and d_spell_fix.py; the method and the state stand in BrokenIsles/VaultOfTheWardens/."""
import glob
import re

MAP = 1493
ZONE = 7787
CPP = "K:/tmp/legion_step3/dungeons/VaultOfTheWardens/cpp/BrokenIsles/VaultOfTheWardens"

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {}
_KEYSTONE = "belongs to retail's keystone run"
_EVENT = "belongs to a quest or an artifact that this port does not have"
_OTHER_LIFT = "a second lift in the shaft that stands still"
LEFT_OUT = {("gameobject", 246779): _KEYSTONE, ("gameobject", 252674): _KEYSTONE, ("gameobject", 239323): _KEYSTONE,
            ("gameobject", 252443): "it has no picture", ("gameobject", 251655): "it has no picture",
            ("gameobject", 244644): _OTHER_LIFT, ("gameobject", 258979): _EVENT,
            ("creature", 105824): _EVENT, ("creature", 96579): _EVENT, ("creature", 106196): _EVENT, ("creature", 100894): _KEYSTONE,
            ("creature", 111221): _EVENT, ("creature", 111833): _EVENT, ("creature", 109362): _EVENT, ("creature", 109755): _EVENT,
            ("creature", 109453): _EVENT,
            ("creature", 103093): "the instance script sets back who falls off Glazer's platform",
            ("creature", 97689): "an invisible seat in a web that nothing uses here"}
FROM = {("creature", 100525): "argus",       # the statues with Elune's Light: bfa's dump has none of them
        ("creature", 120300): "argus", ("creature", 99872): "argus", ("creature", 99953): "argus",
        ("gameobject", 243907): "argus"}     # bfa's dump holds each of these eleven lights twice
SWARMS = (98963,)
_SHUT = "a door that nothing opens"
_OPEN = "it stands open, nobody may shut it"
DOORS = {246055: (0, "Tirathon: the way in, shut while he fights"),
         246053: (1, "Tirathon: the way on, open when he is dead"), 246054: (1, "Tirathon: the way on, open when he is dead"),
         247081: (1, "Tirathon: the fire before the way on"), 247082: (1, "Tirathon: the fire before the way on"),
         246112: (1, "Tormentorum: the north door to the lift, open when he is dead"),
         246418: (0, "Ash'golm: the icicles, seen while he is frozen"),
         246057: (0, "Ash'golm: his bridge, gone while he fights"), 246727: (0, "Glazer: his bridge, gone while he fights"),
         246049: (1, "the door to Cordana, open when the Spirit of Vengeance before it is dead"),
         246042: (0, _OPEN), 246083: (0, _OPEN), 246084: (0, _OPEN), 246085: (0, _OPEN), 246086: (0, _OPEN), 246110: (0, _OPEN),
         246111: (0, _OPEN), 247080: (0, _OPEN), 246113: (1, _SHUT)}
DOORS.update({e: (1, "Tormentorum: a cell, he opens it") for e in range(246506, 246518)})
DOORS.update({e: (1, "Glazer: a tile of the floor, it opens for a lens") for e in range(246058, 246083)})
DOORS.update({e: (1, _SHUT + " (in the shaft of a lift)") for e in range(246087, 246103)})

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {95885: "Tirathon Saltheril", 96015: "Inquisitor Tormentorum", 95886: "Ash'golm", 95887: "Glazer", 95888: "Cordana Felsong"}
_OWN = {5900001: ("Glaive", 4), 5900002: ("Fel Seed", 3), 5900003: ("Nightmare", 4), 5900004: ("Razors", 3), 5900005: ("Lava", 3),
        5900006: ("Pulse", 4), 5900007: ("Deepening Shadows", 3), 5900008: ("Moonglaive", 4), 5900009: ("Fel Glaive", 4)}
SUMMONED = {96241: "Tirathon: what he looks at", 99728: "Dreadlord Mendacius: a Grimguard",
            99704: "Tormentorum's cells", 99644: "Tormentorum's cells", 99645: "Tormentorum's cells", 99675: "Tormentorum's cells",
            99676: "Tormentorum's cells", 99655: "Tormentorum's cells", 99657: "Tormentorum's cells", 99651: "Tormentorum's cells",
            99678: "Tormentorum's cells", 99233: "Ash'golm: an ember", 99240: "Ash'golm: the countermeasures",
            98082: "Glazer: a lens", 102310: "Glazer: what the beam follows", 100351: "Cordana: an avatar", 104293: "Cordana: an avatar",
            100336: "Cordana: a ghost of the Creeping Doom", 103342: "Cordana: the light on the ground", 103860: "Drelanim at the end",
            98187: "a look: Glayvianna as a demon", 98940: "a look: a Shadow Hunter as a demon", 99957: "a look: a Fury as a demon",
            101591: "a look: Ash'golm frozen", 107594: "a look: Cordana's ghost", 97576: "a look: Tirathon, havoc",
            102637: "a look: Tirathon, vengeance"}
SUMMONED.update({e: "an area of the newer client: " + n for e, (n, _i) in _OWN.items()})
SUMMONED_GO = (247010, 245335)               # Ash'golm: a volcano; the technician's bomb
GO_TEMPLATE = {247010: {"type": (5, "a picture, nothing to click")}, 245518: {"type": (5, "a statue, nothing to click")},
               246047: {"Data0": (0, "the lift runs all the time")}, 246048: {"Data0": (0, "the lift runs all the time")}}
FIGHTS = {99704, 99644, 99645, 99675, 99676, 99655, 99657, 99651, 99678, 99728, 99233, 100351, 104293}
LEVELLED = {5900007}
_AVATAR = "with Legion's 1.54 it would fall in two seconds, before it has done anything"
HEALTH = {100351: (6, _AVATAR), 104293: (6, _AVATAR)}
_ANYBODY = 0x100 | 0x200                     # immune to players and to creatures: a click still works
_NOBODY = 0x2000000                          # cannot be selected
_FOE = {"faction": (16, "the source's own row is empty: an enemy that a script summons"),
        "flags_extra": (0, "no trigger: it fights and is seen")}
_HELPER = {"faction": (16, "an invisible helper that hurts players"),
           "unit_flags": (_NOBODY | 0x2, "nobody can fight it; who is immune to players could not hurt them either"),
           "flags_extra": (0, "with the trigger flag players do not see what it wears"), "rank": (0, "a helper"),
           "type": (10, "no kind of creature")}
_CLICK = {"npcflag": (1, "a click is all it is there for"), "faction": (35, "a friend"),
          "unit_flags": (_ANYBODY, "nobody can fight it, everybody can click it"), "flags_extra": (0, "with the trigger flag nobody sees it")}
_MARK = {"unit_flags": (_NOBODY | _ANYBODY, "an invisible place for a beam"), "flags_extra": (0, "a beam needs an end that is seen")}
TEMPLATE = {e: dict(_HELPER) for e in tuple(_OWN) + (100336,)}
TEMPLATE.update({e: dict(_FOE) for e in (99233, 99675, 99676, 99728, 100351, 104293)})
TEMPLATE.update({e: dict(_FOE, type=(10, "what the void has made of it; its Legion type does not exist here")) for e in (99651, 99655, 99657)})
TEMPLATE.update({e: dict(_CLICK) for e in (98082, 99240, 100525, 120300, 103342)})
TEMPLATE.update({e: dict(_MARK) for e in (96241, 102310, 98118)})
_KICKABLE = "as -361, but its casts can be interrupted: that is what the group has to do"
TEMPLATE.update({e: {"flags_extra": (1, "its death locks a heroic or Mythic run, as Pandaria's bosses do")} for e in (96015, 95886, 95887)})
TEMPLATE.update({e: {"flags_extra": (0x1 | 0x200, "as above; and it hovers for a time: the core must not take that off by itself")} for e in (95885, 95888)})
for _e in (95885, 96015):
    TEMPLATE[_e]["CreatureImmunitiesId"] = (-410, _KICKABLE)


# ---- corrections of the source ---------------------------------------------------------------------------------------
def _say(entry, group, text, sound, comment, kind=14, reach=0):
    return ("INSERT INTO creature_text (entry, text_group, id, text, text_female, text_range, type, language, probability, emote, duration, "
            "sound, comment) VALUES (%d, %d, 0, '%s', '', %d, %d, 0, 100, 0, 0, %d, '%s')"
            % (entry, group, text.replace("'", "''"), reach, kind, sound, comment.replace("'", "''")),
            "a line of broadcast_text with its own voice")


SOURCE_SLIPS = [("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1493", "nothing comes back while a group is inside")]
SOURCE_SLIPS += [("UPDATE creature_template_addon SET auras = '%s' WHERE entry IN (%s)" % (a, ", ".join(str(e) for e in es)), why)
                 for a, es, why in (
    ("", (95886, 96015, 95888, 98177, 97677, 97678, 98533, 100336, 99240), "the script says when it wears them"),
    ("197442", (100364,), "the script veils it"),
    ("", (99649, 102566), "Fel Dissolve In is one moment of a sniff"),
    ("", (102583, 102584, 96480), "Drain is one moment of a sniff"),
    ("42459", (96584, 98926, 99956), "an aura that this client does not have"), ("", (96587,), "an aura that this client does not have"))]
SOURCE_SLIPS += [
    ("UPDATE creature_template SET modelid1 = 11686, modelid2 = 0 WHERE entry = 102310", "invisible; the other look is a test cube"),
    ("UPDATE creature_template SET modelid1 = 66531, modelid2 = 0 WHERE entry = 98082", "the owl with the lens; the other look is invisible"),
    ("UPDATE creature_template SET modelid1 = 11686, modelid2 = 0 WHERE entry = 98118", "invisible; the other look is a test cube"),
    ("UPDATE creature_model_info SET bounding_radius = 1.5, combat_reach = 5 WHERE modelid = 65155",
     "Ash'golm has no reach in the source and would get a man's: too short for a giant"),
    ("DELETE FROM smart_scripts WHERE entryorguid = 246113 AND source_type = 1", "a shut door that nobody clicks: the credit of a quest we do not have")]
for _e, (_n, _i) in _OWN.items():
    SOURCE_SLIPS += [("CREATE TEMP TABLE _own AS SELECT * FROM creature_template WHERE entry = 102310", _n),
                     ("UPDATE _own SET entry = %d, name = '%s', InhabitType = %d" % (_e, _n, _i),
                      "DC's own creature %d: wears the look of the area" % _e),
                     ("INSERT INTO creature_template SELECT * FROM _own", _n), ("DROP TABLE _own", _n)]
_T, _D, _C = "Tirathon Saltheril - ", "Drelanim Whisperwind - ", "Cordana Felsong - "
SOURCE_SLIPS += [
    _say(95885, 6, "I will serve MY people, the exiled and the reviled.", 55448, _T + "on his ledge", reach=3),
    _say(95885, 7, "I will slay you and all your kin; and when I'm done I will fulfill the dreams of my mentor.", 55445, _T + "on his ledge",
         reach=3),
    _say(95885, 8, "I wonder what this pool will reveal about you, Drelanim.", 55455, _T + "in Glayvianna's fight", reach=3),
    _say(95885, 9, "Crimes? Our crime was to sacrifice everything to save this world.", 55454, _T + "in Glayvianna's fight", reach=3),
    _say(99013, 2, "I have committed no crime, Tirathon. Whereas you and your associates have to answer for yours!", 55438,
         _D + "in Glayvianna's fight", reach=3),
    _say(95888, 11, "How utterly predictable! I knew that you would come.", 63242, _C + "somebody comes"),
    _say(95888, 12, "I have what I was after. But I stayed just so that I could put an end to you... once and for all!", 63243,
         _C + "somebody comes"),
    _say(95888, 13, "And now you fools have fallen into my trap. Let's see how you fare in the dark.", 63245, _C + "somebody comes")]
SOURCE_SLIPS += [("UPDATE creature_text SET sound = %d WHERE entry = %d AND text_group = %d" % (s, e, g), "the voice of that line")
                 for e, g, s in ((95885, 0, 55406), (95885, 1, 55416), (95885, 3, 55411), (95885, 4, 55407), (95885, 5, 55418),
                                 (96015, 0, 64824), (96015, 2, 64829), (103860, 0, 55441), (103860, 1, 55440), (103860, 2, 55439),
                                 (95888, 6, 55467), (95888, 7, 55460))]
_WARN = "raid warnings: our client has neither the picture nor the link in them"
SOURCE_SLIPS += [("UPDATE creature_text SET text = '%s' WHERE entry = %d AND text_group = %d" % (t.replace("'", "''"), e, g), _WARN)
                 for e, g, t in (
    (95885, 2, "%s is about to unleash a |cFFFF0000Furious Blast|r!"),
    (95886, 3, "The cell countermeasures freeze the area, turning Ash'golm |cFFFF0000Brittle|r!"),
    (95887, 6, "%s begins |cFFFF0000Focusing|r a beam of energy! Use the Lenses to reflect it back at him!"),
    (95888, 2, "%s |cFFFF0000Shadowsteps|r away from the party. Reveal her with Elune's Light!"),
    (95888, 10, "Spirits materialize in the shadows surrounding the platform!"),
    (96015, 1, "%s |cFFFF0000Teleports|r to nearby cells and begins releasing prisoners!"),
    (96015, 3, "|cFFFF0000Sapped Soul|r will make the next ability you use unavailable!"),
    (96657, 0, "$n |cFFFF0000Rekindles|r a Fel Scorcher!"),
    (102583, 0, "The $n |cFFFF0000Detonates|r as it dies!"))]

# ---- spells ------------------------------------------------------------------------------------------------------------
_AIM = {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_ANY = {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_PLACE = {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}
_ROUND = {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15}
_SHOW = {"Effect": 3, "EffectAura": 0, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0,
         "EffectBasePoints": 0, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_WEAR = dict(_SHOW, Effect=6, EffectAura=4)
_MISSILE = {"Effect": 3, "EffectTriggerSpell": 0}

GROUND = {191823: (3, 191853), 202919: (3, 191853), 192520: (2, 199238), 194946: (4, 194945), 213397: (3, 213395), 193953: (2, 193956),
          194070: (4, 194071), 199917: (4, 199918), 202607: (3, 202608)}
WORN = {192571: "Ash'golm: lava that lies there until somebody steps in", 193238: "Ash'golm: the same, of a fissure",
        194853: "Glazer: the pulse flies", 197513: "Cordana: the moonglaive flies", 213628: "Cordana: a ghost walks",
        193559: "a glaive flies", 193578: "a glaive flies", 193612: "Glayvianna: a seed waits for somebody",
        193968: "Broodmother: razors, they catch everybody once", 194806: "Foul Mother: her stench",
        196796: "Fel-Infused Fury: her gaze, a strip ahead of her", 191641: "Felsworn Infester: a nightmare flies",
        192656: "Elune's Light goes with the player", 197941: "Elune's Light on the ground", 197910: "Elune's Light on the ground"}
CONES = {191538: 60}


def _fix(why, effects, **tables):
    return dict({"why": why, "effects": effects, "all_difficulties": True}, **tables)


_BY_SCRIPT = "the script says whom it strikes"
_SCRIPT_DOES = "only the picture, the script does it"
_MARKER = "an effect that 3.3.5 does not have, or that takes auras off which the script takes off"
_KICK = {"EffectBasePoints": 60, "EffectMiscValue_0": 150}
SPELL_FIX = {
    # Tirathon
    190830: _fix("no moving area: a beam to the creature he looks at", {0: dict(_ANY, EffectAura=4, EffectMiscValue_0=0)}),
    190833: _fix("the script names the creature he looks at", {0: dict(_ANY, EffectMiscValue_0=0)}),
    190836: _fix(_BY_SCRIPT, {0: _AIM}), 202862: _fix(_BY_SCRIPT, {0: _AIM}),
    191766: _fix("the script leaps", {0: None, 1: _SHOW}),
    191767: _fix(_BY_SCRIPT, {0: dict(_AIM, Effect=98, EffectBasePoints=60, EffectMiscValue_0=80), 1: _AIM}),
    191823: _fix("one minute: his hall must not fill up", {}, SpellMisc={"DurationIndex": 3}),
    202919: _fix("one minute: his hall must not fill up", {1: dict(_PLACE, EffectRadiusIndex_0=0, EffectRadiusIndex_1=26)},
                 SpellMisc={"DurationIndex": 3}),
    191941: _fix("the aura that replaces a swing does not exist: his swings bring it along", {0: {"EffectAura": 42, "EffectMiscValue_0": 0}},
                 SpellAuraOptions={"ProcTypeMask_0": 4, "ProcChance": 100}),
    192504: _fix(_MARKER, {3: None, 4: None}), 202740: _fix("the throw of the glaive is not part of this fight", {3: None}),
    # Tormentorum
    206470: _fix("the script says which soul he torments", {0: _WEAR}), 206472: _fix(_BY_SCRIPT, {0: dict(_ANY, EffectBasePoints=0)}),
    200898: _fix("the script teleports", {0: _SHOW, 1: None}),
    202455: _fix("as long as he needs to open the cells", {}, SpellMisc={"DurationIndex": 32}),
    200904: _fix("a dummy that waits for the next ability; the second effect is the longer cooldown",
                 {0: {"EffectAura": 4, "EffectMiscValue_0": 0, "EffectBasePoints": 0}}),
    196821: _fix("the script shoots at the doors", {0: _WEAR}),
    206019: _fix("the script bursts it", {0: {"EffectBasePoints": 0}}), 206020: _fix(_BY_SCRIPT, {0: _AIM}),
    # Ash'golm
    192520: _fix("one minute, not ten", {}, SpellMisc={"DurationIndex": 3}),
    193209: _fix(_MARKER, {1: None}), 195188: _fix(_MARKER, {1: None, 2: None}),
    192517: _fix("more damage taken and the look of ice; the script stops him",
                 {0: {"Effect": 6, "EffectAura": 56, "EffectBasePoints": 0, "EffectMiscValue_0": 101591, "ImplicitTarget_0": 1},
                  **{n: None for n in range(2, 10)}}),
    201523: _fix("more damage taken; the script stops it", {n: None for n in (0, 2, 3, 4, 5, 6, 7)}),
    202169: _fix("only the growth", {1: None}),
    195213: _fix("the script names Ash'golm", {0: _ANY}), 195227: _fix("the script freezes the room", {0: _SHOW, 1: None}),
    # Glazer
    194880: _fix(_BY_SCRIPT, {0: _AIM}), 194149: _fix("the script teleports", {0: _SHOW}),
    194323: _fix("as long as the beam: the script ends it", {}, SpellMisc={"DurationIndex": 21}),
    194333: _fix("the script names Glazer", {0: _ANY, 1: None, 2: None}),
    # Cordana, Elune's Light
    192656: _fix("only the look; half an hour, because an endless aura would be saved with the player", {n: None for n in (1, 2, 3, 4)},
                 SpellMisc={"DurationIndex": 30}),
    197890: _fix(_MARKER, {2: None}), 201359: _fix("the script names the statue", {0: dict(_ANY, Effect=3, EffectBasePoints=0)}),
    197251: _fix("the script kicks on", {2: None, 3: None}),
    197250: _fix("the push has no strength in the data", {1: _KICK, 2: None}),
    213397: _fix("the script says who stands in it; no blow when it is cast, because it is cast anew when it grows", {1: None, 2: None}),
    197823: _fix(_SCRIPT_DOES, {0: _SHOW, 1: None, 2: None, 3: None, 4: None}),
    204461: _fix("a stealth of 100,000 would hide her from everybody; she can be seen as a shadow", {0: _WEAR, 1: None, 2: None}),
    206387: _fix("the script says who carries the light", {0: dict(_ANY, Effect=3), 1: _ANY}),
    204984: _fix("the script summons it", {0: _MISSILE}), 205004: _fix("the script says when", {0: {"ImplicitTarget_0": 1}}),
    197422: _fix("one minute at most: the script ends it", {}, SpellMisc={"DurationIndex": 3}),
    197506: _fix("round the place", {0: _PLACE, 1: dict(_PLACE, EffectBasePoints=80, EffectMiscValue_0=80), 2: None}),
    # Glayvianna
    204879: _fix("only her look: the rays go to a list of creatures, and without one they would pull players into the fight", {0: _WEAR}),
    193559: _fix("a helper wears the glaive", {1: None}), 193578: _fix("a helper wears the glaive", {1: None}),
    193613: _fix("the script sets the seed down", {0: _MISSILE}),
    193610: _fix("round the seed", {0: dict(_PLACE, EffectBasePoints=60), 1: _PLACE}),
    # what stands on the way
    189469: _fix("the push has no strength in the data", {1: _KICK}), 214988: _fix("thrown at whom it fights", {0: _AIM, 1: None}),
    197442: _fix("the script veils it", {2: None}), 193973: _fix("the script sets the razors down", {0: _MISSILE}),
    194070: _fix("where the script says", {0: {"ImplicitTarget_0": 87}}),
    194806: _fix("only the look; the script bears the imps", {1: None, 2: None, 3: None}),
    210202: _fix("ten seconds: the script gives it again", {3: None}, SpellMisc={"DurationIndex": 1}),
    194591: _fix("the script leaps", {0: _SHOW}),
    194592: _fix("round her", {0: _ROUND, 1: dict(_ROUND, Effect=98, EffectBasePoints=60, EffectMiscValue_0=100), 2: None, 3: None}),
    191531: _fix("the script strikes at its end", {0: {"EffectTriggerSpell": 0}}), 191534: _fix(_MARKER, {1: None}),
    191641: _fix("one look instead of four", {1: None, 2: None, 3: None}), 191642: _fix("round the place", {0: _PLACE}),
    193069: _fix("only the sleep; the script lets the nightmares fly", {1: None, 2: None}),
    191639: _fix("the script lets the nightmares fly", {0: dict(_WEAR, ImplicitTarget_0=6)}),
    191595: _fix("a bolt at one of them", {0: _AIM}),
    191743: _fix("a strip ahead: spell_votw_deafening_screech", {0: dict(_ROUND, EffectRadiusIndex_0=0, EffectRadiusIndex_1=48),
                                                                1: dict(_ROUND, EffectRadiusIndex_0=0, EffectRadiusIndex_1=48)}),
    194682: _fix("round the imp", {0: None, 1: dict(_ROUND, EffectRadiusIndex_0=0, EffectRadiusIndex_1=13)}),
    202658: _fix(_MARKER, {2: None}), 202663: _fix("its aura needs a list of creatures", {1: None}),
    # Tormentorum's prisoners
    196208: _fix("no explosion: the prisoner does not live that long", {1: None}), 196157: _fix("at the place", {0: {"ImplicitTarget_1": 0}}),
    203685: _fix(_MARKER, {2: None}), 214739: _fix("round the place", {0: _PLACE}),
}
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

# ---- d_journal.py, d_instance.py ---------------------------------------------------------------------------------------
INSTANCE = {"script": "instance_vault_of_the_wardens", "short": "VOTW", "timer": 1980,
            "credits": {0: 95885, 1: 96015, 2: 95886, 3: 95887, 5: 95888}}


def fixes():
    """The enemies' own spells: the lists of both sources, with first casts early enough for a fight of fifteen seconds."""
    import gen_pandaria_import as G
    _sr = G._sr
    F = G.SMART_FIXES
    TALK, CAST, VICTIM, ME, FAR, RANGED, TRIGGERED = 1, 11, 2, 1, 5, 64, 2

    def cast(n, spell, first, again, what, tgt=VICTIM, flags=0):
        return _sr(n, 0, CAST, what, ep=first + again, ap=(spell, flags), tgt=tgt)

    def dying(n, spell, what):
        return _sr(n, 6, CAST, what, ap=(spell, TRIGGERED), tgt=ME)

    def aggro(n, spell, what):
        return _sr(n, 4, CAST, what, ap=(spell, TRIGGERED), tgt=ME)

    def cry(n, group, what):
        return _sr(n, 4, TALK, what, ap=(group,), tgt=ME)

    F[(96480, 0)] = [cast(0, 191678, (3000, 8000), (14000, 18000), "Viletongue Belcher - Burning Pitch", FAR)]
    F[(96587, 0)] = [cast(0, 191595, (500, 1500), (4000, 5000), "Felsworn Infester - Corrupt", FAR, RANGED),
                     cast(1, 193069, (6000, 8000), (24000, 26000), "Felsworn Infester - Nightmares", FAR),
                     cast(2, 191639, (12000, 14000), (18000, 20000), "Felsworn Infester - Infest", FAR)]
    F[(96657, 0)] = [cast(0, 191524, (4000, 6000), (11000, 13000), "Blade Dancer Illianna - Pierce"),
                     cast(1, 191527, (9000, 11000), (18000, 20000), "Blade Dancer Illianna - Deafening Shout", ME)]
    F[(98954, 0)] = [cast(0, 191735, (6000, 8000), (16000, 18000), "Felsworn Myrmidon - Deafening Screech")]
    F[(98963, 0)] = [cast(0, 194675, (500, 1500), (4000, 6000), "Blazing Imp - Fireblast", FAR, RANGED),
                     _sr(1, 2, CAST, "Blazing Imp - below a quarter - Implosion", ep=(0, 25, 0, 0), ap=(194682, 0), tgt=ME, flags=1)]
    F[(99649, 0)] = [cast(0, 196242, (5000, 7000), (12000, 15000), "Dreadlord Mendacius - Thunderclap", ME),
                     _sr(1, 2, CAST, "Dreadlord Mendacius - below 40 % - Summon Grimguard", ep=(0, 40, 0, 0), ap=(202728, TRIGGERED), tgt=ME,
                         flags=1)]
    F[(102566, 0)] = [cast(0, 202606, (5000, 7000), (12000, 15000), "Grimhorn the Enslaver - Anguished Souls", FAR),
                      cast(1, 202615, (9000, 11000), (20000, 22000), "Grimhorn the Enslaver - Torment", FAR)]
    F[(102583, 0)] = [cast(0, 202661, (3000, 6000), (9000, 11000), "Fel Scorcher - Inferno Blast", ME),
                      dying(1, 202663, "Fel Scorcher - on death - Detonate")]
    F[(102584, 0)] = [cast(0, 202658, (4000, 9000), (24000, 26000), "Malignant Defiler - Drain", ME)]
    # Tormentorum's prisoners
    F[(99704, 0)] = [cry(0, 0, "Shadowmoon Warlock - on aggro - a cry"),
                     cast(1, 196206, (500, 1000), (3500, 4500), "Shadowmoon Warlock - Shadow Bolt", flags=RANGED),
                     cast(2, 196207, (3000, 5000), (14000, 16000), "Shadowmoon Warlock - Corruption", FAR),
                     cast(3, 13338, (6000, 8000), (14000, 16000), "Shadowmoon Warlock - Curse of Tongues", FAR),
                     cast(4, 196208, (9000, 11000), (20000, 24000), "Shadowmoon Warlock - Seed of Corruption", FAR)]
    F[(99644, 0)] = [cast(0, 58743, (2000, 4000), (8000, 10000), "Felguard Annihilator - Intercept", FAR),
                     cast(1, 18072, (6000, 8000), (14000, 16000), "Felguard Annihilator - Uppercut"),
                     cast(2, 15615, (10000, 12000), (20000, 24000), "Felguard Annihilator - Pummel")]
    F[(99645, 0)] = [cry(0, 0, "Shadowmoon Technician - on aggro - a cry"),
                     cast(1, 196157, (1000, 2000), (4000, 6000), "Shadowmoon Technician - Throw Dynamite", FAR),
                     cast(2, 196156, (5000, 7000), (20000, 24000), "Shadowmoon Technician - Throw Proximity Bomb"),
                     cast(3, 6726, (9000, 11000), (24000, 26000), "Shadowmoon Technician - Silence", FAR)]
    F[(99675, 0)] = [aggro(0, 210137, "Enormous Stone Quilen - on aggro - Petrification"),
                     cast(1, 125096, (4000, 6000), (10000, 11000), "Enormous Stone Quilen - Monstrous Bite")]
    F[(99676, 0)] = [cry(0, 0, "Mogu'shan Secret-Keeper - on aggro - a cry"),
                     aggro(1, 123585, "Mogu'shan Secret-Keeper - on aggro - Spirit Particles"),
                     cast(2, 204905, (2000, 4000), (5000, 7000), "Mogu'shan Secret-Keeper - Stone Block", FAR),
                     cast(3, 203685, (7000, 9000), (12000, 14000), "Mogu'shan Secret-Keeper - Flesh to Stone", ME)]
    F[(99655, 0)] = [cast(0, 201488, (6000, 8000), (20000, 22000), "Void-Touched Juggernaut - Frightening Shout", ME)]
    F[(99657, 0)] = [cry(0, 0, "Deranged Mindflayer - on aggro - a cry"),
                     cast(1, 196159, (1000, 2000), (8000, 10000), "Deranged Mindflayer - Mind Blast", FAR),
                     cast(2, 196508, (4000, 6000), (12000, 15000), "Deranged Mindflayer - Mind Flay", FAR)]
    F[(99651, 0)] = [cry(0, 2, "Faceless Voidcaster - on aggro - a cry"),
                     cast(1, 214771, (500, 1000), (4000, 5000), "Faceless Voidcaster - Voidbolt", flags=RANGED),
                     cast(2, 199915, (5000, 7000), (12000, 15000), "Faceless Voidcaster - Shadow Crash", FAR)]
    F[(99678, 0)] = [dying(0, 206019, "Lingering Corruption - on death - Corrupted Touch")]
    return {}
