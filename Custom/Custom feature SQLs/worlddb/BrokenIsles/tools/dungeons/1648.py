"""Trial of Valor (map 1648): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py, d_import.py,
d_rules.py and d_setup.py; the method and the state stand in BrokenIsles/TrialOfValor/00_SOURCES_AND_ASSETS.md."""
import glob
import re
import sqlite3

MAP = 1648
ZONES_BEFORE = (7334, 7558, 7503, 7541, 7637)          # Stormheim holds the entrance; the instances before it need Suramar
CPP = "K:/tmp/legion_step3/dungeons/TrialOfValor/cpp/BrokenIsles/TrialOfValor"
PLAYER_HP_735 = 3300000                   # health of a player in this raid's gear: its spell amounts are shares of that

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {44729: "Trial of Valor: Odyn's Favor", 44868: "Trial of Valor: Odyn's Judgment"}

# The dump of bfa_world is the base. ArgusCore alone has the two lieutenants of Odyn, Helya's 26 guards and the flags of the
# spectators; the entries below take all their spawns from it.
_ARGUS = (114360, 114361,                                                   # Hyrja, Hymdall
          114547, 114539, 114548, 114811, 114813, 114922, 114932,           # trash, and with it the guards around Helya
          95834, 95842, 96574, 97087,                                       # the spectators on the tiers of Odyn's hall
          116404)                                                           # Guarm's Chew Toy
FROM = {("creature", e): "argus" for e in _ARGUS}
LEFT_OUT = {("gameobject", 242454): "a piece of Hellfire Citadel below the water in the dump",
            ("gameobject", 265596): "Ritual Stone: a click for warlocks of retail, no use here",
            ("gameobject", 253130): "retail's portal out; the areatrigger of the entrance does it",
            ("gameobject", 260526): "Odyn's chest: one per difficulty, spawned by sql/TrialOfValor/25_chest_spawns.sql"}
DOORS = {246145: (0, "door of Odyn's hall: shut while he fights"), 266532: (0, "Guarm's door, front: shut while he fights"),
         266533: (1, "Guarm's door, back: open once he is dead")}

# ---- scripts, spells: read out of the C++ itself, so that the lists cannot part from it ------------------------------
SCRIPT_NAMES, GO_SCRIPT_NAMES, SPELLS = {}, {}, {}
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")) or ["K:/tmp/legion_step3/dungeons/TrialOfValor/work/plan.h"]:
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    for _name, _id in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", _t):
        SPELLS[int(_id)] = _name
    for _name, _kind, _ids in re.findall(r"^ \*   (\w+)\s+(creature|object) (\d[\d, ]*)$", _t, re.M):
        _ids = tuple(int(x) for x in _ids.split(","))
        if _kind == "creature":
            SCRIPT_NAMES[_name] = _ids
        else:
            GO_SCRIPT_NAMES.update({x: _name for x in _ids})

# ---- templates -------------------------------------------------------------------------------------------------------
SUMMONED = (114996, 114467, 114560, 114485,                                 # Odyn: runebearer, spear, blade, tempest
            116270, 116268, 116269, 116271,                                 # who comes to Odyn's victory
            114553, 114523, 114566, 114881, 114900, 114901, 114905,         # Helya: slime, orbs, tentacles
            114709, 114809, 114568, 115941,                                 # Helya: the crews of the longboats
            116760, 116761, 116762, 116818, 116830, 116763)                 # who comes to Helya's end
SUMMONED_GO = (260526,)

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
BOSSES = {114263: "Odyn", 114360: "Hyrja", 114361: "Hymdall", 114323: "Guarm", 114537: "Helya"}
FIGHTS = {114996, 114553, 114900, 114709, 114809, 114568}
LEVELLED = {114467, 114560, 114485, 114523, 114566, 114881}

# ---- wrong or missing rows of the sources ----------------------------------------------------------------------------
def _intro():
    """Odyn's three lines when a raid enters his hall: only ArgusCore has them (its groups 6-8). They become 20-22."""
    con = sqlite3.connect("file:K:/tmp/legion_step0/db/argus.sqlite?mode=ro", uri=True)
    rows = con.execute("SELECT GroupID, Text, Type, Sound FROM creature_text WHERE CreatureID = 114263 AND GroupID IN (6, 7, 8) "
                       "ORDER BY GroupID").fetchall()
    con.close()
    assert len(rows) == 3, rows
    return [("INSERT INTO creature_text (entry, text_group, id, text, text_female, text_range, type, language, probability, emote, "
             "duration, sound, comment) VALUES (114263, %d, 0, '%s', '', 0, %d, 0, 100, 0, 0, %d, '')" % (
                 g + 14, x.replace("'", "''"), y, s), "Odyn's greeting, line %d" % (g - 5)) for g, x, y, s in rows]


SOURCE_SLIPS = [
    ("UPDATE quest_objective SET type = 0, objectId = 114263 WHERE questId = 44729", "a criterion of retail -> Odyn's credit"),
    ("UPDATE quest_objective SET type = 0, objectId = 114537 WHERE questId = 44868", "a criterion of retail -> Helya's death"),
    ("DELETE FROM creature_queststarter WHERE quest IN (44729, 44868)", "no source has them"),
    ("DELETE FROM creature_questender WHERE quest IN (44729, 44868)", "no source has them"),
    ("INSERT INTO creature_queststarter (id, quest) VALUES (114263, 44868)", "Odyn, once he has yielded"),
    ("INSERT INTO creature_questender (id, quest) VALUES (114263, 44729), (116760, 44868)", "Odyn in his hall, Odyn at Helya's end"),
    ("UPDATE gameobject_template SET data1 = 260526, data3 = 1 WHERE entry = 260526", "Odyn's chest: no source names its loot"),
    ("DELETE FROM npc_spellclick_spells WHERE npc_entry IN (114323, 115941, 116404)",
     "Guarm, the longboat, the chew toy: a player's click would seat the player on the boss"),
    ("DELETE FROM vehicle_template_accessory WHERE entry = 114323", "Guarm's heads as unseen riders: the script knows where each head is"),
    ("UPDATE creature_template SET VehicleId = 0, npcflag = npcflag & ~16777216 WHERE entry IN (114323, 114537, 114900, 115941, 116404)",
     "as above: no script seats anybody on Guarm, Helya, a tentacle, a boat or the toy"),
    ("DELETE FROM smart_scripts WHERE entryorguid = 114534 AND source_type = 0 AND action_type = 11 AND action_param1 = 115905",
     "Helhound: a spell to take AreaTriggers away; 3.3.5 has none")]
SOURCE_SLIPS += _intro()

# ---- d_raid.py -------------------------------------------------------------------------------------------------------
INSTANCE_SCRIPT = "instance_trial_of_valor"
TITLE = "Trial of Valor"
CREDIT = [(1958, 114263, "Odyn"), (1962, 114323, "Guarm"), (2008, 114537, "Helya")]
# How long each lasts against all of a raid of ten. Odyn: the lieutenants fight at once and kneel at 25 percent (two minutes
# for both), then he himself down to 10 percent; with the ways and runebearers about six minutes. Helya: her tentacles take
# 18 percent of her, they and the crews cost the raid about three minutes more: about eight.
SECONDS = {114263: (250, "after his two lieutenants"), 114360: (80, "at the same time as Hymdall, to 25 percent"),
           114361: (80, "at the same time as Hyrja, to 25 percent"), 114323: (290, "one big fight, berserk after six minutes"),
           114537: (330, "last boss; tentacles and crews come on top")}
UNCAPPED = {228730: "Tentacle Strike: those under it share it", 228162: "Shield of Light: those in its line share it"}
GRAVEYARD = (5779, "Stormheim - Trial of Valor, entrance", (1220, 2370.78, 895.832, 252.924))

# ---- d_journal.py, d_raid_loot.py ------------------------------------------------------------------------------------
JOURNAL = {1819: ("gameobject", 260526), 1830: 114323, 1829: 114537}
# weapons instead of relics: look, primary stat (3 agility, 4 strength, 5 intellect), 31 hit / 32 crit / 36 haste / 37 expertise
WEAPONS = {260526: [(45458, 4, (32, 36), "Warcleaver of the Valarjar"), (45570, 3, (32, 31), "Stormforged Arbalest"),
                    (45612, 5, (36, 32), "Gavel of the Runebearer")],
           114323: [(45448, 3, (36, 32), "Fang of the Three-Headed Hound"), (39758, 4, (32, 37), "Jawbone of the Helhound")],
           114537: [(167864, 3, (32, 36), "Trident of the Drowned"), (155788, 4, (31, 37), "Anchor of the Naglfar"),
                    (155684, 4, (32, 36), "Greatblade of the Helarjar"), (167863, 5, (36, 32), "Staff of the Helmouth")]}

# ---- d_spell_fix.py --------------------------------------------------------------------------------------------------
WORN = {227448: "Odyn: a third of the hall in flames", 227455: "as 227448", 227456: "as 227448",
        227782: "Odyn: the fragment flies through the hall", 227804: "Odyn: the tempest on the floor",
        228006: "Hymdall: the whirling blade", 227992: "Helya: the pool of a slime (effect 1)",
        228027: "Helya: the wall of water, the script moves it", 228121: "Helya: the pool of Decay"}

NOBODY = 103                              # TARGET_UNIT_PASSENGER_7: no unit, and unlike TARGET_UNIT_PET no reason for a spell to fail
SELF, TARGET, PLACE = 1, 25, 87


def _show(why, where, effect, amounts=(), drop=()):
    """The script casts the spell for its picture and deals the damage itself (StrikeWith). So its numbers stay in the row but reach
    nobody, and a dummy effect gives the cast a target. where: SELF, TARGET, PLACE; effect: index of the dummy."""
    fx = {i: {"ImplicitTarget_0": NOBODY, "ImplicitTarget_1": 0} for i in amounts}
    fx.update({i: None for i in drop})
    fx[effect] = {"Effect": 3, "EffectAura": 0, "EffectBasePoints": 0, "EffectTriggerSpell": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0,
                  "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0, "ImplicitTarget_0": where, "ImplicitTarget_1": 0}
    return {"why": why, "effects": fx, "all_difficulties": True}


def _fix(why, **effects):
    return {"why": why, "effects": {int(k[1:]): v for k, v in effects.items()}, "all_difficulties": True}


_PLAIN = {"EffectAura": 4, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectBasePoints": 0}
_HIT = "the script chooses who is hit and spares bots"
SPELL_FIX = {
    # Odyn
    227629: _show("the script sends a missile to every player", SELF, 0, drop=(1,)),
    228914: _show("the script's SpellHitTarget does the hit, by distance", 6, 0, drop=(1,)),
    228932: _fix("a mark with stacks: 3.3.5 has no mechanic 34; the script sees the stack", e1=_PLAIN, e2=None),
    228915: _show(_HIT, TARGET, 1, (0,)),
    227807: _fix("four players of the script's choice carry it, not all", e0=_PLAIN, e1=None, e2=None),
    227808: _show(_HIT, TARGET, 1, (0,)),
    227811: _show(_HIT, SELF, 1, (0,)),
    228686: _fix("a mark with stacks: 3.3.5 has no mechanic 35; the script sees the stack", e0=_PLAIN),
    228012: _show(_HIT, SELF, 1, (0,)),
    228874: _show(_HIT, TARGET, 1, (0,)),
    228162: _show(_HIT, SELF, 2, (1,), drop=(0,)),
    228030: _show(_HIT, TARGET, 1, (0,)),
    # Guarm
    227514: _show(_HIT, SELF, 1, (0,)),
    227883: _show("the script pushes: bots less", SELF, 0),
    227902: _show(_HIT, SELF, 1, (0,)),
    228227: _show("the script's SpellHitTarget does the lick", 6, 0),
    228247: _show("the script's SpellHitTarget does the lick", 6, 0),
    228251: _show("the script's SpellHitTarget does the lick", 6, 0),
    228253: _fix("absorbed healing: the tools do not scale aura 301. 1.5 million at the raid's scale", e0={"EffectBasePoints": 46936}),
    # Helya
    227967: _show("the script finds who stands in the cone", SELF, 0, drop=(1,)),
    230229: _fix(_HIT, e0={"ImplicitTarget_0": NOBODY}),
    227930: _show(_HIT, SELF, 1, (0,)),
    228063: _show(_HIT, SELF, 1, (0,)),
    227992: _show(_HIT, SELF, 2, (0,)),
    228032: _show("the wave is the script's", SELF, 0, drop=(1, 2)),
    228051: _show(_HIT, PLACE, 1, (0,)),
    228052: _show("only the warning; the script blows it up", PLACE, 0),
    228390: _show(_HIT, SELF, 1, (0,)),
    228397: _show(_HIT, TARGET, 1, (0,)),
    228514: _fix("the script counts how much stronger it gets", e1=None),
    228519: _fix(_HIT, e1={"ImplicitTarget_0": NOBODY, "ImplicitTarget_1": 0}, e2={"ImplicitTarget_0": NOBODY, "ImplicitTarget_1": 0}, e3=None),
    228565: _show("the script finds who stands in the cone", SELF, 0, drop=(1,)),
    228566: _fix(_HIT, e0={"ImplicitTarget_0": NOBODY}),
    228619: _fix("the script counts the pulses and their growth", e0={"EffectAura": 226, "EffectTriggerSpell": 0}),
    228631: _show(_HIT, PLACE, 1, (0,)),
    228633: _show("the script chooses the places", SELF, 0),
    228730: _show("those under the tentacle share it", SELF, 1, (0,)),
    228731: _show(_HIT, SELF, 1, (0,)),
    228847: _fix("its second effect calls a helper of retail", e1=None),
    228872: _fix("its second effect looks for melee fighters; the script does", e1=None),
    232418: _show("whoever stands under it takes it: the script looks", PLACE, 0, drop=(1,)),
    232450: _fix("absorbed healing: as 228253. 356,249 at the raid's scale", e1={"EffectBasePoints": 11147, "EffectDieSides": 0}),
    228883: _fix("a guard's absorbed healing: as 228253. 600,000 at the raid's scale", e1={"EffectBasePoints": 18774, "EffectDieSides": 0}),
    232488: _fix("aura 422 is unknown to 3.3.5", e1=None)}
for _i in (227490, 227491, 227498, 227499, 227500):
    SPELL_FIX[_i] = _fix("in 3.3.5 aura 128 makes a pet out of the target; the colour of the screen is unknown too", e0=_PLAIN, e1=None)
for _i in (232777, 232798, 232800):       # the data holds 0: a third of a player's health (d_rules: 103,259) for each of a third of the raid
    SPELL_FIX[_i] = _show("Guarm's breath: no source has its number, see 00_SOURCES", TARGET, 1, (0,))
    SPELL_FIX[_i]["effects"][0]["EffectBasePoints"] = 1100000
