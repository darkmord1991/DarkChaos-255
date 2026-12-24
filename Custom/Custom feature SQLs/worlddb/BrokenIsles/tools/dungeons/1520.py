"""The Emerald Nightmare (map 1520, raid): everything the tools d_*.py cannot know by themselves. Names are explained in
d_build.py, d_import.py, d_rules.py and d_raid.py; the method and the state stand in BrokenIsles/EmeraldNightmare/."""
MAP = 1520
ZONES_BEFORE = (7334, 7558, 7503, 7541, 7637)          # Val'sharah holds the entrance; the instances before it need Suramar

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {}
_CAUGHT = "a script summons it; the dump caught it in the middle of a fight"
LEFT_OUT = {("creature", 105304): _CAUGHT, ("creature", 105322): _CAUGHT, ("creature", 105383): _CAUGHT, ("creature", 105591): _CAUGHT,
            ("creature", 111004): _CAUGHT, ("creature", 102930): "an invisible helper of the breath; the script aims it itself",
            ("creature", 73400): "an invisible helper of a healing spell of players", ("creature", 113604): _CAUGHT,
            ("creature", 113609): _CAUGHT, ("creature", 102681): "Taerar: the script summons the two dragons of this week",
            ("creature", 102682): "Lethon: the script summons the two dragons of this week",
            ("creature", 111439): "the script lays the shadows on the bridges", ("creature", 111975): "the script of the way brings it",
            ("creature", 111980): "the script of the way brings it",
            ("creature", 102998): "Nythendra's insects: the script calls them for the swarm",
            ("gameobject", 254168): "Cenarius' chest: the script puts it there when he is defeated"}
_REF = "only Reforged has it"            # Moonglade (Cenarius), the Rift of Aln (Xavius), Nythendra's vermin
FROM = {("creature", e): "reforged" for e in (721, 883, 11822, 11956, 11957, 49735, 49844, 109249, 112201, 112260, 112261, 112263,
                                              112320, 113048, 113049, 113050, 104636, 103769, 104548, 109847)}
FROM.update({("gameobject", e): "reforged" for e in (177280, 252003)})
DOORS = {251533: (1, "Nythendra, way on, left: her death"), 251534: (1, "Nythendra, way on, right: her death"),
         251535: (0, "Nythendra, way in, left: shut while she fights"), 251536: (0, "Nythendra, way in, right: shut while she fights"),
         260550: (1, "root wall at the nexus: Nythendra's death"), 260551: (1, "root wall at the nexus: Nythendra's death"),
         260552: (1, "root wall at the nexus: Nythendra's death"),
         248848: (0, "Il'gynoth, way in: shut while he fights"), 248849: (0, "Il'gynoth, way in: shut while he fights"),
         248850: (0, "Il'gynoth, way in: shut while he fights"), 251555: (1, "the membrane before the heart of Il'gynoth"),
         255000: (0, "Elerethe Renferal, way in: shut while she fights"), 252042: (0, "Ursoc, way in: shut while he fights"),
         252043: (0, "Ursoc, way in: shut while he fights")}

# ---- d_setup.py: what only the C++ summons ---------------------------------------------------------------------------
SUMMONED = (111004, 111005, 105304, 105322, 105383, 105591, 105721, 102681, 102682, 102683, 102804, 103691, 103145, 103697, 103100,
            103044, 103095, 103096, 103097, 100576, 106350, 111439, 107459, 109519, 106427, 106895, 106898, 106899, 105468, 106667,
            106304, 106659, 105494, 106809, 105495, 106831, 106562, 106167, 108040, 104096, 105343, 103694, 103695, 104422, 105611,
            104592, 105245, 113534, 111370, 111398, 111405, 111413, 111350, 111975, 111980, 102998, 105604, 106311, 103080)

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
BOSSES = {102672: "Nythendra", 105393: "Il'gynoth", 105906: "Eye of Il'gynoth", 106087: "Elerethe Renferal", 100497: "Ursoc",
          102679: "Ysondre", 102681: "Taerar", 102682: "Lethon", 102683: "Emeriss", 104636: "Cenarius", 103769: "Xavius"}

# ---- d_raid.py -------------------------------------------------------------------------------------------------------
INSTANCE_SCRIPT = "instance_the_emerald_nightmare"
TITLE = "The Emerald Nightmare"
PLAYER_HP_735 = 3000000
SECONDS = {102672: (330, "one big fight"), 106087: (300, "two forms"), 100497: (260, "one big fight; his rage comes after six minutes"), 102679: (320, "the dragons share their health"),
           102681: (320, "shared"), 102682: (320, "shared"), 102683: (320, "shared"),
           105906: (150, "tentacles and bloods take half of the raid; each burst blood costs the Eye a share"), 105393: (90, "two or three times 50 seconds of open heart"),
           104636: (300, "Legion's number is small because his allies count"), 103769: (420, "last boss"), 106482: (90, "Malfurion: what the roots take off him in 30 seconds must not kill him"),
           113520: (60, "scenery")}
CREDIT = [(1853, 102672, "Nythendra"), (1876, 106087, "Elerethe Renferal"), (1873, 105393, "Il'gynoth, Heart of Corruption"), (1841, 100497, "Ursoc"),
          (1854, 102679, "Dragons of Nightmare"), (1877, 104636, "Cenarius"), (1864, 103769, "Xavius")]
# d_journal.py, d_raid_loot.py: who holds the loot of a journal encounter
JOURNAL = {1703: 102672, 1738: 105393, 1744: 106087, 1667: 100497, 1704: 102679, 1750: ("gameobject", 254168), 1726: 103769}
LOOT_OUT = {138827: "Illusion: Nightmare, a look for weapons"}
LOOT_KEEP = {136903: "Nightmare Whelpling, the pet of the Dragons"}
# weapons instead of relics (d_raid_loot.py): look, primary stat (3 agility, 4 strength, 5 intellect), 31 hit / 32 crit / 36 haste / 37 expertise
WEAPONS = {102672: [(150429, 3, (32, 36), "Fang of the Fallen Broodmother"), (150408, 5, (36, 32), "Rotwood Staff")],
           105393: [(138725, 4, (32, 37), "Arm of the Malignant Heart"), (150409, 5, (32, 36), "Bottled Whispers of Il'gynoth")],
           106087: [(144148, 3, (36, 32), "Talon of the Winged Horror"), (150403, 3, (32, 31), "Webspinner's Arbalest")],
           100497: [(150412, 4, (31, 37), "Cudgel of the Cursed Bear"), (128099, 4, (32, 36), "Gnarled Den-Breaker")],
           102679: [(150447, 3, (32, 31), "Glaive of the Four Dreams"), (150423, 5, (36, 32), "Ysondre's Broken Fang")],
           254168: [(150514, 4, (31, 32), "Thorn of the Forest Lord"), (150525, 5, (32, 36), "Sceptre of the Withered Grove"),
                    (144140, 4, (31, 37), "Carapace of the Nightmare Forces")],
           103769: [(150393, 3, (32, 37), "Blade of Waking Dread"), (150500, 4, (32, 36), "Xavius' Final Verdict"),
                    (150488, 3, (36, 32), "Bow of the Satyr Lord"), (150466, 5, (32, 36), "Kris of the Nightmare Lord")]}
SUMMONED_GO = (254168, 251997, 251995)
SOURCE_SLIPS = [
    ("UPDATE gameobject_template SET type = 3, displayId = 36470, size = 1.5, data0 = 1634, data1 = 254168, data3 = 1 WHERE entry = 254168",
     "bfa_world holds an empty shell of Cenarius' chest; Reforged and Argus have the row"),
    ("UPDATE gameobject_template SET type = 10, displayId = 35705 WHERE entry = 252003", "an empty shell of Moonglade's portal, as above"),
    ("UPDATE creature_template SET InhabitType = 7 WHERE entry IN (102679, 102681, 102682, 102683, 105245, 106087, 106809, 111852, "
     "111567, 112201, 112303, 113040, 113103)",
     "dragons and birds: the sources know no flight, and without it the core takes a flying creature down"),
    ("UPDATE creature_template SET VehicleId = 0 WHERE entry = 103769", "Xavius: nobody rides him in our script"),
    ("UPDATE creature SET position_x = -3019.56, position_y = -5060.41, position_z = 147.7 WHERE map = 1520 AND id = 103769",
     "Xavius: the dump holds his way in; LegionCore's script lets him walk to this place before the fight")]
SOURCE_SLIPS += [("UPDATE creature_model_info SET bounding_radius = %s, combat_reach = %s WHERE modelid = %d" % (b, r, d), "%s: no size in the sources; without one it hits and is hit like a rat" % n)
                 for d, b, r, n in ((70108, 3, 7.5, "Nightmare Ancient"), (70085, 2, 8, "Rotten Drake"), (69680, 1, 3, "Twisted Sister"), (70958, 3.7, 7.5, "Nightmare Horror"),
                                    (70393, 1, 3, "Entangling Roots"), (49124, 1, 2, "Essence of Corruption"))]
SOURCE_SLIPS += [("UPDATE npc_spellclick_spells SET cast_flags = 1 WHERE npc_entry = 111263", "Tur Ragepaw: the player frees him, not he himself")]
GRAVEYARD = (5687, "Val'sharah - The Emerald Nightmare, entrance", (1220, 3588.27, 6483.4, 177.97))

# ---- scripts, spells: read out of the C++ itself, so that the lists cannot part from it ------------------------------
SCRIPT_NAMES, GO_SCRIPT_NAMES, SPELLS, SPELL_SCRIPTS = {}, {}, {}, {}


def fixes():
    """Tur Ragepaw sits bound in Ursoc's dream. The sources hold the click (Freeing, 222693), the bonds and his words, but nothing that joins them."""
    import gen_pandaria_import as G
    steps = ((28, 222687, "the bonds go"), (28, 222696, "his dream goes"), (83, 0x1000000, "no second click"), (91, 1, "stands up"), (1, 1, "thanks"))
    rows = [G._sr(n, 61 if n else 8, act, "Tur Ragepaw - freed - " + what, ep=() if n else (222693,), ap=(v,))
            for n, (act, v, what) in enumerate(steps)]           # the importer numbers and links them
    G.SMART_MORE.setdefault((111263, 0), []).append((None, rows))


def _read_cpp():
    import glob
    import re
    for p in sorted(glob.glob("K:/tmp/legion_step3/dungeons/EmeraldNightmare/cpp/BrokenIsles/EmeraldNightmare/*.*")):
        with open(p, encoding="utf-8") as fh:
            t = fh.read()
        SPELLS.update({int(i): n for n, i in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", t)})
        for name, kind, ids in re.findall(r"^ \*   (\w+)\s+(creature|object|spell) (\d[\d, ]*)$", t, re.M):
            ids = tuple(int(x) for x in ids.split(","))
            if kind == "object":
                GO_SCRIPT_NAMES.update({x: name for x in ids})
            else:
                (SCRIPT_NAMES if kind == "creature" else SPELL_SCRIPTS)[name] = ids


_read_cpp()

# ---- templates -------------------------------------------------------------------------------------------------------
_FOE = {"faction": (16, "an enemy: the dump holds the faction of a creature nobody fights yet")}
TEMPLATE = {e: _FOE for e in (100576, 102683, 103044, 103100, 103145, 103691, 103694, 103695, 104592, 105611, 105721, 108040, 112260, 112320, 112143)}
_FIGHTS = "Legion's row is that of a helper; here players fight it"
TEMPLATE.update({
    102998: {"faction": (16, _FIGHTS), "minlevel": (255, _FIGHTS), "maxlevel": (255, _FIGHTS), "unit_flags": (0, _FIGHTS)},
    111005: {"faction": (16, _FIGHTS), "minlevel": (255, _FIGHTS), "maxlevel": (255, _FIGHTS)},
    105591: {"unit_flags": (0, "the horror of Il'gynoth fights; Reforged's script takes the flags off")},
    106311: {"faction": (16, _FIGHTS), "minlevel": (255, _FIGHTS), "maxlevel": (255, _FIGHTS)},
})

# ---- d_spell_fix.py --------------------------------------------------------------------------------------------------
# All raid spells have rows of their own for Legion's Normal and Heroic: a change counts for every one of them.
WORN = {203044: "Infested Ground: the zones of the boss script", 197960: "the miasma of Ursoc's image", 213123: "Venomous Pool",
        210792: "Twisting Shadows", 211124: "the eye of the storm", 208931: "Nightmare Corruption", 203687: "Nightmare Bloom",
        205337: "Seeping Fog", 212639: "Cleansed Ground", 210331: "Bramble Swarm", 210311: "Nightmare Brambles",
        208363: "Tainted Discharge", 222115: "Nightmare Fog", 211619: "Replenishing Roots"}
GROUND = {222925: (5, 213124), 223944: (12, 223946), 223590: (12, 223596)}
UNCAPPED = {197969: "divided among all it hits", 197980: "divided among all it hits", 222760: "divided among all it hits", 223650: "divided among all it hits",
            211073: "divided among all it hits", 206369: "divided among all it hits", 214529: "the tank's hit: he has to be healthy and must not take two"}

_ON = {"ImplicitTarget_1": 0}
_SELF = {"Effect": 3, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectTriggerSpell": 0, "EffectAura": 0}      # keeps its amount for the script
_AT = {"Effect": 3, "ImplicitTarget_0": 25, "ImplicitTarget_1": 0, "EffectTriggerSpell": 0, "EffectAura": 0}
_LOOK = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0}      # an aura without an effect of its own
_LOOK_SELF = dict(_LOOK, ImplicitTarget_0=1, ImplicitTarget_1=0)
_LOOK_AT = dict(_LOOK, ImplicitTarget_0=6, ImplicitTarget_1=0)


def _fix(why, *effects, **tables):
    return {"why": why, "all_difficulties": True, "effects": dict(enumerate(effects)), **tables}


_KEEP = {}
_SCRIPT = "the script does what the effect triggers"
_TARGETS = "the script picks who is hit"
SPELL_FIX = {
    # Nythendra
    203096: _fix(_SCRIPT, _LOOK), 204463: _fix(_SCRIPT, _LOOK, _LOOK), 202977: _fix(_SCRIPT, _LOOK_SELF), 221033: _fix(_SCRIPT, _LOOK_SELF),
    204504: _fix("Legion ticks through a script; here it is a plain damage over time", {"EffectAura": 3, "EffectAuraPeriod": 2000, "EffectBasePoints": 7000}),
    203646: _fix("Legion's target list 8 needs rows here", {"ImplicitTarget_1": 16}, {"ImplicitTarget_1": 16}),
    221036: _fix("Legion's target list 8 needs rows here", {"ImplicitTarget_1": 16}),
    # Ursoc
    198006: _fix(_SCRIPT, _LOOK, None), 197980: _fix("aura 407 is Legion's fear", {"ImplicitTarget_1": 15}, {"ImplicitTarget_1": 15, "EffectAura": 7}),
    198109: _fix("the script takes the momentum off", _KEEP, None),
    # Elerethe
    215449: _fix(_SCRIPT, _LOOK), 215460: _fix("the damage lies in a second spell", {"EffectAura": 3, "EffectTriggerSpell": 0, "EffectBasePoints": 142499, "ImplicitTarget_0": 6}, None, None),
    215300: _fix(_SCRIPT, dict(_LOOK, EffectBasePoints=0), None), 215307: _fix(_SCRIPT, dict(_LOOK, EffectBasePoints=0), None),
    210863: _fix(_SCRIPT, _LOOK, None), 210850: _fix("nobody rides a storm here", None, {"ImplicitTarget_0": 6}, {"ImplicitTarget_0": 6}), 212707: _fix(_SCRIPT, _LOOK_SELF, None, None),
    222999: _fix(_SCRIPT, _LOOK_SELF, None, None), 210547: _fix(_TARGETS, _SELF), 223057: _fix(_TARGETS, _SELF),
    # Il'gynoth
    208697: _fix("Legion interrupts a channel by the flags of its cast, 3.3.5 by those of the channel", SpellInterrupts={"ChannelInterruptFlags_0": 8}),
    210781: _fix("the script kills who has stayed inside", _SELF), 223121: _fix("the script kills who has stayed inside", _SELF),
    215128: _fix(_TARGETS, {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}, {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}),
    215143: _fix(_TARGETS, _SELF), 212942: _fix("the look of a creature we do not have", None), 208689: _fix(_TARGETS, {"ImplicitTarget_0": 1}, _SELF, None),
    210984: _fix(_TARGETS, {"Effect": 3, "ImplicitTarget_0": 6}, {"EffectAura": 4, "ImplicitTarget_0": 6}), 210099: _fix("aura 128 takes over a pet here", _LOOK_AT),
    209471: _fix("only Mythic has the second effect", _KEEP, None), 212886: _fix("a screen effect of Legion", None),
    # Dragons
    203028: _fix(_TARGETS, _SELF), 204767: _fix(_TARGETS, _SELF), 203110: _fix("the script takes the marks off", _KEEP, None, None, None, None, None),
    203151: _fix(_SCRIPT, _AT), 203768: _fix(_SCRIPT, None, _KEEP, None, None), 203770: _fix(_TARGETS, {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}),
    203771: _fix(_TARGETS, _SELF), 204100: _fix(_SCRIPT, _SELF, None, None), 204078: _fix("Legion's target list 7 needs rows here", {"ImplicitTarget_1": 15}, {"ImplicitTarget_1": 15}),
    203897: _fix(_TARGETS, _SELF), 203787: _fix(_SCRIPT, _LOOK_AT, None), 203817: _fix(_TARGETS, _SELF), 203827: _fix(_TARGETS, _SELF),
    203828: _fix(_TARGETS, _SELF), 204731: _fix("aura 429 is for Legion's pets", _KEEP, None),
    # Cenarius
    210279: _fix("mechanic 22 is another one here", _KEEP, {"EffectAura": 4}), 210290: _fix(_SCRIPT, _AT), 210340: _fix(_SCRIPT, _LOOK, None),
    217368: _fix("only the look", _LOOK_SELF), 214529: _fix("the script hurts with the amount and counts the stacks", {"Effect": 3}, {"EffectAura": 4}),
    212639: _fix("the script takes the nightmares off", _KEEP, None), 210861: _fix("only the look", _LOOK_SELF), 212630: _fix(_SCRIPT, _SELF),
    214249: _fix(_SCRIPT, _SELF), 211878: _fix(_SCRIPT, _SELF, None, None), 215099: _fix("only the look", _AT), 216510: _fix("only the look", _AT),
    215106: _fix("only the look", _AT), 214713: _fix("only the look", _AT), 211073: _fix("the script divides the amount", _SELF, _SELF),
    211192: _fix(_SCRIPT, _LOOK_SELF), 211498: _fix(_SCRIPT, _AT), 211368: _fix("the script heals by percent", _KEEP, {"EffectAura": 4}),
    210617: _fix("aura 361 is unknown here", _LOOK_SELF), 214505: _fix("the script takes his health", {"EffectAura": 4}, _KEEP), 212726: _fix(_SCRIPT, _SELF),
    # Xavius
    189960: _fix("the number on the icon is the Corruption", dict(_LOOK_SELF, EffectBasePoints=0), None, None, None, None), 210203: _fix("only an icon", _LOOK_SELF, None),
    208431: _fix("healing instead of an aura for Legion's pets", _KEEP, _KEEP, {"EffectAura": 136, "EffectMiscValue_0": 127}, None),
    207409: _fix("the charm is a stock spell; only the health stays", {"EffectAura": 133, "EffectBasePoints": 150, "EffectMiscValue_0": 0}, None, None, None, None, None, None, None, None),
    206005: _fix("a screen effect of Legion", _KEEP, None), 206002: _fix("only the appearance", _KEEP, None, None, None, None), 206109: _fix(_SCRIPT, _KEEP, None),
    208322: _fix(_TARGETS, _SELF), 205741: _fix(_TARGETS, None, _SELF), 210264: _fix(_TARGETS, None, _SELF), 206656: _fix(_TARGETS, _SELF, None),
    209443: _fix(_SCRIPT, _LOOK_SELF), 208385: _fix("Corruption is a matter of the script", _KEEP, None), 206308: _fix(_TARGETS, _SELF, None),
    206369: _fix("the script divides the amount", _SELF, None), 209034: _fix(_SCRIPT, _KEEP, None, None), 226194: _fix(_SCRIPT, _SELF, None, None, None),
    208748: _fix(_SCRIPT, _SELF), 208860: _fix(_TARGETS, _SELF, None), 206879: _fix(_TARGETS, _SELF, None), 205771: _fix("aura 128 takes over a pet here", _LOOK_AT),
    224649: _fix(_SCRIPT, _SELF, None, None), 207830: _fix("Corruption is a matter of the script", _KEEP, None), 209288: _fix("he is the target the script names", dict(_LOOK, ImplicitTarget_0=25)),
    206920: _fix("Corruption is a matter of the script", _KEEP, None),
    # between the bosses
    223423: _fix("an area that goes with the flower: hurts foes, heals friends", {"Effect": 129, "EffectAura": 3, "EffectAuraPeriod": 1000, "EffectBasePoints": 179000, "EffectRadiusIndex_0": 13},
                 {"Effect": 128, "EffectAura": 20, "EffectAuraPeriod": 1000, "EffectBasePoints": 2, "EffectRadiusIndex_0": 13}),
    225230: _fix("the way 3.3.5's own Shadowstep does it", {"Effect": 5, "ImplicitTarget_0": 1, "ImplicitTarget_1": 65}), 224933: _fix("aura 317 is unknown here", _KEEP, None, _KEEP),
    222771: _fix("no script takes it off", _KEEP, _KEEP, None), 223650: _fix("a spell of Legion that nobody has", _KEEP, None), 223419: _fix("the impact hurts", _KEEP, None),
    222082: _fix(_SCRIPT, {"EffectTriggerSpell": 0}),
}
