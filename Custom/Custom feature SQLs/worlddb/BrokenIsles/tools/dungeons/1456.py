"""Eye of Azshara (map 1456): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py, d_rules.py and d_spell_fix.py; the method and the state stand in BrokenIsles/EyeOfAzshara/."""
import glob
import re

MAP = 1456
ZONE = 8040
CPP = "K:/tmp/legion_step3/dungeons/EyeOfAzshara/cpp/BrokenIsles/EyeOfAzshara"

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {38286: "Eye of Azshara: Wrath of Azshara"}
_ARTIFACT = "belongs to an artifact weapon"
LEFT_OUT = {("creature", 111639): _ARTIFACT, ("creature", 111221): _ARTIFACT, ("creature", 111374): _ARTIFACT,
            ("creature", 111936): _ARTIFACT, ("gameobject", 246779): "the keystone's Font of Power",
            ("gameobject", 253992): "a box for retail's archaeology event",
            ("creature", 97844): "King Deepbeard's Call the Seas, caught in the middle of a fight; his script summons them",
            ("creature", 97853): "Lady Hatecoil's sand dunes, caught in the middle of a fight; they are objects",
            ("creature", 97713): "the lightning of the weather, which Legion itself had switched off",
            ("creature", 39375): "an invisible helper without a script"}
FROM = {("gameobject", 246982): "argus", ("gameobject", 246983): "argus"}        # bfa's dump has no doors of water
DOORS = {246982: (0, "King Deepbeard: the water that closes his hall while he fights"),
         246983: (0, "King Deepbeard: the water that closes his hall while he fights")}
GO_TEMPLATE = {244690: {"type": (5, "a dune of sand, nothing to loot")}, 240788: {"type": (5, "a picture, nothing to click")}}

# ---- d_rules.py, d_import.py: creatures ------------------------------------------------------------------------------
BOSSES = {91784: "Warlord Parjesh", 91789: "Lady Hatecoil", 91797: "King Deepbeard", 91808: "Serpentrix", 96028: "Wrath of Azshara"}
SUMMONED = {97264: "Parjesh: a Shellbreaker", 97269: "Parjesh: a Crestrider", 98293: "Lady Hatecoil: a globule",
            99852: "Lady Hatecoil: a Monsoon", 97916: "King Deepbeard: where the Quake strikes again",
            97844: "King Deepbeard: Call the Seas", 97259: "Serpentrix: a Blazing Hydra Spawn", 97260: "Serpentrix: an Arcane Hydra Spawn",
            97673: "Wrath of Azshara: a tornado", 97691: "Wrath of Azshara: an Arcane Bomb", 97739: "Wrath of Azshara: a Tidal Wave"}
FIGHTS = {98173, 100248, 100249, 100250, 97264, 97269, 98293, 97259, 97260}
LEVELLED = {97691}
HEALTH = {98293: (1.5, "there are five of them at once, and a bot does not aim the curse that bursts them")}
_NOBODY = 0x2000000                          # cannot be selected
_HELPER = {"faction": (16, "a helper that hurts players"),
           "unit_flags": (_NOBODY | 0x2, "nobody can fight it; who is immune to players could not hurt them either"),
           "flags_extra": (0, "with the trigger flag players do not see it, nor what it wears"), "rank": (0, "a helper"),
           "type": (10, "no kind of creature")}
TEMPLATE = {e: dict(_HELPER) for e in (99852, 97916, 97844, 97673, 97691, 97739)}
TEMPLATE[91789] = {"flags_extra": (0x1 | 0x200, "she floats over the water behind her shields: the core must not bring her down by itself")}
TEMPLATE[91808] = {"CreatureImmunitiesId": (-286, "as -361, but his Rampage can be interrupted")}
TEMPLATE[99300] = {"faction": (16, "called by a Wavebinder to fight; the source saw it with a friend's faction")}
TEMPLATE[106780] = {"unit_flags": (0x300, "nobody can fight it, but it has to be clicked: the quest ends here")}


# ---- corrections of the source ---------------------------------------------------------------------------------------
SOURCE_SLIPS = [("UPDATE creature SET spawntimesecs = 86400 WHERE map = 1456", "nothing comes back while a group is inside"),
                ("UPDATE creature SET position_x = -3652.25, position_y = 4623.6, position_z = 15.37, orientation = 3.55 WHERE map = 1456 "
                 "AND id = 97171 AND position_x < -3700", "LegionCore's place: here nobody could reach this Arcanist"),
                ("UPDATE creature_template SET modelid1 = 11686, modelid2 = 0 WHERE entry IN (97916, 97844)",
                 "invisible; the other look is a test cube"),
                ("UPDATE creature_template SET modelid1 = 31379, modelid2 = 0 WHERE entry IN (97691, 97739)",
                 "invisible: the look comes from the spell it wears; the other looks are fillers"),
                ("UPDATE creature_template SET InhabitType = 4 WHERE entry IN (97691, 97739)",
                 "a bomb in the air and a wave above the ground: on foot the core would take the levitation off")]
SOURCE_SLIPS += [("UPDATE creature_template_addon SET auras = '%s' WHERE entry IN (%s)" % (a, ", ".join(str(e) for e in es)), why)
                 for a, es, why in (
    ("", (91784, 96028, 98173, 100248, 100249, 100250), "the script says when it wears them"),
    ("", (91790, 95940, 99629, 99630), "Violent Winds: 3.3.5 has no wind that pushes"),
    ("", (91794,), "Mrrglrr! comes from a Skulker near by, not from birth"))]
SOURCE_SLIPS += [("INSERT INTO creature_template_addon (entry, path_id, mount, bytes1, bytes2, emote, auras) VALUES (97171, 0, 0, 0, 1, 0, '197115')",
                  "the Arcanists wear the look of the shield they give")]
_WARN = "raid warnings: our client has neither the picture nor the link in them"
SOURCE_SLIPS += [("UPDATE creature_text SET text = '%s' WHERE entry = %d AND text_group = %d" % (t.replace("'", "''"), e, g), _WARN)
                 for e, g, t in (
    (91784, 5, "%s targets you with an |cFFFF0000Impaling Spear|r! Get behind someone!"),
    (91784, 7, "%s |cFFFF0000Enrages|r!"),
    (91789, 2, "%s starts to invoke a |cFFFF0000Static Nova|r. Get out of the water!"),
    (91789, 3, "%s begins to cast |cFFFF0000Beckon Storm|r!"),
    (91797, 1, "%s begins to cast |cFFFF0000Call the Seas|r!"),
    (91808, 0, "%s begins to |cFFFF0000Submerge|r!"),
    (91808, 1, "You are afflicted with |cFFFF0000Toxic Wound|r!"),
    (96028, 4, "%s targets |cFFFF0000$n|r with a massive |cFFFF0000Arcane Bomb|r!"),
    (96028, 6, "%s begins to emit a |cFFFF0000Cry of Wrath|r!"),
    (96028, 8, "|cFFFF0000Raging Storms|r begin while no enemies are in melee range!"))]

# ---- spells ------------------------------------------------------------------------------------------------------------
_AIM = {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_ANY = {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_ROUND = {"ImplicitTarget_0": 22, "ImplicitTarget_1": 15}
_SHOW = {"Effect": 3, "EffectAura": 0, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0,
         "EffectBasePoints": 0, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_WEAR = dict(_SHOW, Effect=6, EffectAura=4)

GROUND = {192041: (4, 192053), 191856: (3, 191858), 195046: (5, 195060)}
WORN = {193054: "Call the Seas: a patch of water wanders", 196609: "a Monsoon follows somebody", 192632: "the pool round the Wrath",
        192673: "a tornado wanders", 192753: "a wave rolls", 196144: "a sandstorm round a player",
        196107: "a Skulker makes the murlocs near it stronger"}
CONES = {195094: 60, 195473: 45, 196129: 30}


def _fix(why, effects, **tables):
    return dict({"why": why, "effects": effects, "all_difficulties": True}, **tables)


_BY_SCRIPT = "the script says whom it strikes"
_SCRIPT_DOES = "only the picture, the script does it"
_NONE = {n: None for n in range(1, 8)}
SPELL_FIX = {
    # Parjesh
    192072: _fix(_SCRIPT_DOES, {0: _SHOW, **_NONE}),
    192073: _fix(_SCRIPT_DOES, {0: _SHOW, **_NONE}), 196563: _fix(_SCRIPT_DOES, {0: _SHOW, **_NONE}),
    191900: _fix(_SCRIPT_DOES, {0: _SHOW, **_NONE}),
    192041: _fix("where the script says; half a minute, or the terrace fills up",
                 {0: {"ImplicitTarget_0": 87}, 1: None}, SpellMisc={"DurationIndex": 9}),
    191946: _fix(_BY_SCRIPT, {0: _AIM}),
    197504: _fix("its targets are named by entry, and without the list players would be healed too: the healer's side",
                 {0: {"ImplicitTarget_0": 22, "ImplicitTarget_1": 30}, 1: None}),
    # Lady Hatecoil
    193611: _fix("the script lets the lightning jump on", _NONE), 193624: _fix(_BY_SCRIPT, {0: _AIM}),
    193700: _fix(_SCRIPT_DOES, {0: _SHOW}), 197326: _fix("more damage of this one spell alone does not exist here", {1: None}),
    # King Deepbeard
    193093: _fix(_SCRIPT_DOES, {0: _SHOW}), 193047: _fix(_BY_SCRIPT, {0: _AIM}),
    193152: _fix(_SCRIPT_DOES, {0: _SHOW, 1: None}), 193159: _fix(_BY_SCRIPT, {0: _AIM}), 193171: _fix(_BY_SCRIPT, {0: _AIM}),
    193167: _fix("the script strikes at its end", {0: _WEAR}), 193051: _fix(_SCRIPT_DOES, {0: _WEAR}),
    # Serpentrix
    191855: _fix("the script lays the puddles", {0: {"EffectAura": 4, "EffectAuraPeriod": 0, "EffectTriggerSpell": 0}, 1: None}),
    191856: _fix("half a minute; its second spell hits at once, here it ticks",
                 {0: {"ImplicitTarget_0": 87, "EffectAura": 3, "EffectAuraPeriod": 1000, "EffectBasePoints": 43874}}, SpellMisc={"DurationIndex": 9}),
    191873: _fix(_SCRIPT_DOES, {0: _SHOW, 1: None}),
    191848: _fix("an interrupt stops the channel", {}, SpellInterrupts={"ChannelInterruptFlags_0": 8}),
    202680: _fix("he casts it on each head", {0: _ANY}),
    # Wrath of Azshara
    192617: _fix(_SCRIPT_DOES, {0: _SHOW}),
    192706: _fix("a mark that can be dispelled; the vehicle of the bomb is not needed", {0: dict(_AIM, EffectAura=4, EffectMiscValue_0=0)}),
    197365: _fix("spell_eoa_crushing_depths shares it", {0: {"Effect": 2, "EffectBasePoints": 1}}),
    192796: _fix("where the script says", {0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 0, "EffectRadiusIndex_1": 0}, 1: None}),
    192794: _fix("the second blow is for things in the field of retail", {1: None, 2: None}),
    193491: _fix(_SCRIPT_DOES, {0: _WEAR, 1: None, 2: None}), 193196: _fix("the script names the Wrath", {0: _ANY}),
    197105: _fix("three effects are enough: a fish that lies there", {1: {"EffectAura": 56, "EffectBasePoints": 0, "EffectMiscValue_0": 60367},
                                                                     2: None, 3: None, 4: None}),
    # what stands on the way
    196296: _fix(_SCRIPT_DOES, {0: _WEAR, 1: None, 2: None}), 196290: _fix(_SCRIPT_DOES, {0: _WEAR, 1: None}),
    196287: _fix("thrown off", {1: {"Effect": 98, "EffectBasePoints": 60, "EffectMiscValue_0": 100}}),
    202314: _fix("a chance on every blow", {0: {"EffectAura": 42, "EffectTriggerSpell": 202315}}),
    196144: _fix("the chance to hit of whom it hangs on", {0: {"EffectAura": 54, "EffectBasePoints": -33, "ImplicitTarget_0": 6}}),
    196107: _fix("the friends of the Skulker near it", {0: {"Effect": 128, "EffectAura": 79, "EffectBasePoints": 75, "EffectMiscValue_0": 127,
                                                            "EffectRadiusIndex_0": 13}}),
    195046: _fix("a pool that heals the caster's side", {0: {"EffectAura": 8, "EffectAuraPeriod": 1500, "EffectBasePoints": 152046,
                                                             "ImplicitTarget_0": 18, "ImplicitTarget_1": 29}}),
    195528: _fix("a spout strikes one of them", {0: dict(_AIM, Effect=64, EffectTriggerSpell=195541)}),
    195801: _fix("its waves, one every 2.5 seconds", {0: {"EffectTriggerSpell": 195832, "EffectAuraPeriod": 2500}}),
    195832: _fix("nobody can step out of a wave here: each hits everybody, with two fifths",
                 {0: dict(_ROUND, EffectBasePoints=114000, EffectRadiusIndex_1=48), 1: None}),
    195284: _fix("the current that pulls does not exist", {1: None}),
    196203: _fix("shared by about three", {0: {"EffectBasePoints": 88825}}),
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

# ---- d_instance.py ---------------------------------------------------------------------------------------------------
INSTANCE = {"script": "instance_eye_of_azshara", "short": "EOA", "timer": 2100}


def fixes():
    """The enemies' own spells: the lists of the source, with first casts early enough for a fight of fifteen seconds."""
    import gen_pandaria_import as G
    _sr = G._sr
    F = G.SMART_FIXES
    CAST, ATTACK, VICTIM, ME, FAR, RANGED, TRIGGERED, HARD = 11, 49, 2, 1, 5, 64, 2, 4 | 8

    def cast(n, spell, first, again, what, tgt=VICTIM, flags=0, event=0):
        return _sr(n, 0, CAST, what, ep=first + again, ap=(spell, flags), tgt=tgt, flags=event)

    def dying(n, spell, what):
        return _sr(n, 6, CAST, what, ap=(spell, TRIGGERED), tgt=ME)

    def low(n, spell, percent, what):
        return _sr(n, 2, CAST, what, ep=(0, percent, 0, 0), ap=(spell, 0), tgt=ME, flags=1)

    # Parjesh's reinforcements, Lady Hatecoil's globules and Arcanists
    F[(97264, 0)] = [cast(0, 192135, (5000, 6000), (15000, 16000), "Hatecoil Shellbreaker - Bellowing Roar", ME)]
    F[(97269, 0)] = [cast(0, 192138, (1000, 2000), (5000, 6000), "Hatecoil Crestrider - Lightning Strike", FAR),
                     cast(1, 197502, (10000, 11000), (25000, 26000), "Hatecoil Crestrider - Restoration", ME, event=HARD)]
    F[(98293, 0)] = [dying(0, 193636, "Saltsea Globule - on death - Watery Splash")]
    F[(97171, 0)] = [cast(0, 196028, (500, 1000), (4000, 5000), "Hatecoil Arcanist - Arcane Rebound", flags=RANGED),
                     cast(1, 197105, (4000, 6000), (17000, 19000), "Hatecoil Arcanist - Polymorph: Fish", FAR),
                     cast(2, 196027, (8000, 10000), (18000, 20000), "Hatecoil Arcanist - Aqua Spout", ME),
                     _sr(3, 31, CAST, "Hatecoil Arcanist - Aqua Spout strikes there", ep=(196027,), ap=(195217, TRIGGERED), tgt=7)]
    # the naga
    F[(91781, 0)] = [cast(0, 195094, (3000, 5000), (12000, 14000), "Hatecoil Warrior - Coral Slash"),
                     low(1, 176048, 35, "Hatecoil Warrior - below 35 % - Enrage")]
    F[(91782, 0)] = [cast(0, 195172, (4000, 6000), (14000, 16000), "Hatecoil Crusher - Mighty Slam"),
                     cast(1, 195129, (9000, 11000), (18000, 19000), "Hatecoil Crusher - Thundering Stomp", ME)]
    F[(91783, 0)] = [cast(0, 195108, (500, 1000), (3500, 4500), "Hatecoil Stormweaver - Lightning Blast", flags=RANGED),
                     cast(1, 196870, (5000, 7000), (28000, 29000), "Hatecoil Stormweaver - Storm", ME),
                     cast(2, 195109, (18000, 20000), (20000, 22000), "Hatecoil Stormweaver - Arc Lightning")]
    F[(95861, 0)] = [cast(0, 195037, (500, 1500), (4000, 5000), "Hatecoil Oracle - Arcane Bolt", flags=RANGED),
                     cast(1, 195046, (6000, 8000), (16000, 18000), "Hatecoil Oracle - Rejuvenating Waters", ME)]
    F[(97170, 0)] = [cast(0, 195232, (500, 1000), (3500, 4500), "Hatecoil Wavebinder - Water Bolt", flags=RANGED),
                     cast(1, 195234, (5000, 7000), (25000, 26000), "Hatecoil Wavebinder - Call Waters", ME),
                     cast(2, 196031, (9000, 11000), (25000, 26000), "Hatecoil Wavebinder - Bubble Shield", ME)]
    F[(99300, 0)] = [_sr(0, 54, 38, "Water Elemental - called by a Wavebinder - fights the group", tgt=ME),
                     cast(1, 195595, (500, 1000), (2000, 2500), "Water Elemental - Water Bolt", flags=RANGED)]
    F[(100216, 0)] = [cast(0, 197137, (1000, 2000), (5000, 6000), "Hatecoil Wrangler - Throw Spear", FAR),
                      cast(1, 197141, (6000, 8000), (20000, 22000), "Hatecoil Wrangler - Lightning Prod", ME),
                      cast(2, 197144, (11000, 13000), (16000, 18000), "Hatecoil Wrangler - Hooked Net", FAR)]
    # sea folk, elementals and beasts
    F[(91785, 0)] = [cast(0, 195105, (3000, 5000), (12000, 15000), "Wandering Shellback - Crunching Bite"),
                     cast(1, 195103, (8000, 10000), (20000, 24000), "Wandering Shellback - Spiked Carapace", ME),
                     _sr(2, 8, CAST, "Wandering Shellback - hit by Lightning Prod - Enrage", ep=(197141,), ap=(15716, TRIGGERED), tgt=ME, link=3),
                     _sr(3, 61, ATTACK, "Wandering Shellback - hit by Lightning Prod - attack", tgt=21, tp=(40,)),
                     low(4, 15716, 30, "Wandering Shellback - below 30 % - Enrage")]
    F[(91786, 0)] = [cast(0, 195473, (4000, 6000), (10000, 12000), "Gritslime Snail - Abrasive Slime")]
    F[(91787, 0)] = [cast(0, 195561, (3000, 5000), (12000, 15000), "Cove Seagull - Blinding Peck")]
    F[(91788, 0)] = [cast(0, 195473, (5000, 7000), (14000, 16000), "Shellmaw - Abrasive Slime")]
    F[(91790, 0)] = [cast(0, 196127, (4000, 6000), (16000, 18000), "Mak'rana Siltwalker - Spray Sand", ME),
                     cast(1, 196144, (9000, 11000), (24000, 26000), "Mak'rana Siltwalker - Sandstorm", FAR)]
    F[(91796, 0)] = [cast(0, 195944, (5000, 7000), (16000, 17000), "Skrog Wavecrasher - Rising Fury", ME)]
    F[(95920, 0)] = [cast(0, 195528, (3000, 5000), (8000, 9000), "Animated Storm - Water Spout", FAR)]
    F[(95939, 0)] = [cast(0, 195801, (5000, 7000), (21000, 22000), "Skrog Tidestomper - Massive Quake", ME)]
    F[(95947, 0)] = [cast(0, 196175, (5000, 7000), (18000, 20000), "Mak'rana Hardshell - Armorshell", ME)]
    F[(97173, 0)] = [cast(0, 195253, (5000, 7000), (20000, 22000), "Restless Tides - Imprisoning Bubble", FAR),
                     cast(1, 195284, (10000, 12000), (23000, 25000), "Restless Tides - Undertow", ME)]
    return {}
