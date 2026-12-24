"""Tomb of Sargeras (map 1676, raid): everything the tools d_*.py cannot know by themselves. Names are explained in d_build.py,
d_import.py, d_rules.py and d_raid.py; the method and the state stand in BrokenIsles/TombOfSargeras/."""
import glob
import re
import sqlite3

MAP = 1676
CPP = "K:/tmp/legion_step3/dungeons/TombOfSargeras/cpp/BrokenIsles/TombOfSargeras"

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
# The nine "Tomb of Sargeras: ..." quests of zone 8524 are hidden counters of retail (artifact power, order hall): nobody gives them.
QUESTS = {}
_AZSUNA = "stands in Azsuna, where retail played the last scene on this map; ours has no Azsuna"
_ARTIFACT = "belongs to an artifact weapon"
_CAUGHT = "a script summons it; the dump caught it in the middle of a fight"
_SCENE = "belongs to a scene after a victory (3.3.5 has none); the scripts bring who is needed"
_BATTLE = "belongs to the battle in Goroth's hall that only shows until the raid arrives"
_HELPER = "an invisible helper of the source's script; ours holds the places itself"
LEFT_OUT = {("creature", e): _AZSUNA for e in (
    55370, 62050, 64782, 88086, 88087, 89024, 89025, 89634, 89802, 89811, 89891, 91459, 91756, 92879, 93714, 93725, 105838, 107447,
    109349, 109351, 120265, 122799, 122800)}
LEFT_OUT.update({("creature", e): _ARTIFACT for e in (94365, 111722, 121712, 121717, 121718, 121719, 121720, 121728, 125542)})
LEFT_OUT.update({("creature", e): _CAUGHT for e in (
    115892, 116569, 116841, 116843, 116881, 117596, 117931, 117957, 118022, 118286, 118640, 118643, 118715, 118728, 118729,
    118730, 119158, 120270, 120390, 120839, 121193, 121227, 118699)})
LEFT_OUT.update({("creature", e): _SCENE for e in (117974, 118052, 121169, 121170, 121171, 121788, 121789)})
LEFT_OUT.update({("creature", e): _BATTLE for e in (119742, 121005, 121021)})
LEFT_OUT.update({("creature", e): _HELPER for e in (117679, 118182, 118727, 118773, 118894, 119054, 119846, 120368, 120705, 121605)})
LEFT_OUT.update({
    ("creature", 120131): "the light above the Maiden's shaft: 39 creatures of one spell, too many for what they show",
    ("creature", 120132): "the fel above the Maiden's shaft: 34 creatures of one spell, too many for what they show",
    ("gameobject", 249468): _AZSUNA, ("gameobject", 268969): _AZSUNA,
    ("gameobject", 268574): "the lift under the Maiden's room: bots cannot use one, the instance script sets everybody down",
    ("gameobject", 270027): "a floor for tests at the edge of the map"})
_FLOOR = "a piece of the Avatar's floors: buildings of the map here (SOLID in map_1676.py), bots have no way over objects"
LEFT_OUT.update({("gameobject", e): _FLOOR for e in (267934, *range(267700, 267725))})
LEFT_OUT.update({("gameobject", e): _ARTIFACT for e in range(269256, 269261)})
LEFT_OUT[("creature", 121071)] = "Elder Murk-Eye comes in Legion only for an achievement"
LEFT_OUT[("gameobject", 271099)] = "Kil'jaeden's chest stood in Azsuna; the instance script sets the one of the running difficulty on the deck"
SUMMONED_GO = (271099,)

# What hangs in the air on purpose, and four spawns that stand some yards above the floor (d_map.py 1676 floor, by hand).
_AIR = "hangs in the air"
FLOOR = {"inhabit": {"120196": [5, "Drifting Soul: floats through the Halls of Souls"], "120516": [5, "Razorjaw Swiftfin: swims above the floor"],
                     "120851": [4, "Hippogryph Lord Varah: " + _AIR], "121105": [4, "the Tidestone: " + _AIR],
                     "121111": [4, "the Hammer: " + _AIR], "121496": [4, "the Tidestone: " + _AIR], "121630": [4, "the Aegis: " + _AIR],
                     "116939": [5, "the Fallen Avatar stands over the hole of the upper floor"]},
         "spawns": [{"table": "creature", "entry": e, "x": x, "y": y, "z": z, "why": "above the floor"} for e, x, y, z in (
             (120463, 5875.8, -1160.7, 2829.24), (120463, 5867.6, -1155.2, 2828.37), (120477, 5707.3, -1168.5, 2820.95),
             (121047, 5979.0, -858.0, 2902.09))]}

# bfa_world has six creatures of the wings only as empty shells and nowhere on the map; the bridges to Kil'jaeden as one of two.
_REFORGED = {120021: "Kelpfist", 120719: "Lunar Priestess", 121003: "Rez the Tombwatcher", 121047: "Deeploc"}
FROM = {("creature", e): "reforged" for e in _REFORGED}
FROM.update({("gameobject", 271126): "reforged", ("gameobject", 271127): "reforged"})

# Khadgar and the others stand twice or three times in the dump: in the battle (phase 180) and before the altar. One each stays.
DROP_NEAR = [("creature", 119726, 6102.06, -803.91, _BATTLE), ("creature", 119728, 6099.27, -795.87, _BATTLE),
             ("creature", 119729, 6075.90, -767.02, _BATTLE), ("creature", 119730, 6099.86, -823.75, _BATTLE),
             ("creature", 119730, 6102.06, -827.03, _BATTLE), ("creature", 119777, 6035.71, -796.46, _BATTLE),
             ("creature", 120867, 6716.23, -782.22, _SCENE)]
_DECOR = "stands shut in both sources: nothing lies behind it"
_WAY = "shut in one source, open in the other: a way between the wings, stays open"
DOORS = {269973: (0, "Goroth's hall, south: shut while he fights"), 269974: (0, "Goroth's hall, west: the same"),
         269975: (0, "Goroth's hall, east: the same"), 268514: (1, "to the wings in the south: Goroth"),
         268580: (1, "to the Inquisition: Goroth"), 272802: (1, "the pillar that has come down in the north of Goroth's hall"),
         269164: (1, "the altar, down to the Maiden: the first six bosses"), 268579: (0, "Demonic Inquisition: shut while they fight"),
         269192: (0, "Harjatan: shut while he fights"), 269120: (1, "to Mistress Sassz'ine: Harjatan"),
         269976: (0, "Mistress Sassz'ine: shut while she fights"), 269045: (0, "Sisters of the Moon: shut while they fight"),
         268749: (0, "Desolate Host: shut while it fights"), 269781: (0, "Desolate Host: shut while it fights"),
         269988: (0, "Maiden of Vigilance: shut while she fights"), 269262: (0, "Fallen Avatar: shut while it fights"),
         269261: (0, "at the foot of the shaft: " + _WAY), 269987: (1, "the fel storm behind the Avatar: its death"),
         268751: (0, _WAY), 270940: (0, _WAY), 268366: (0, "open in both sources"), 268748: (0, "open in both sources"),
         268364: (1, _DECOR), 268365: (1, _DECOR), 268750: (1, _DECOR), 268752: (1, _DECOR), 268819: (1, _DECOR),
         # what the invaders have broken: the pictures of the damage, not a way
         269838: (0, "a pillar of Goroth's hall: broken"), 269839: (0, "the trench in Goroth's hall"),
         269842: (0, "the window above Goroth's hall: broken")}

# ---- wrong rows of the sources ---------------------------------------------------------------------------------------
# Creatures only the C++ summons (their templates are written all the same)
SUMMONED = (
    116976,                                             # Goroth: Infernal Spike
    116569, 117596,                                     # Harjatan: murlocs
    119205, 120777,                                     # Sisters of the Moon: Moontalon; the Guardian Sentry
    115795, 115896, 115902,                             # Mistress Sassz'ine
    119072, 118715, 118728, 118729, 118730,             # The Desolate Host
    118640, 118643,                                     # Maiden of Vigilance: the fragments
    117264, 119158,                                     # Fallen Avatar
    119206, 119107, 121193, 121227, 120270)             # Kil'jaeden
_DB = "K:/tmp/legion_step0/db/%s.sqlite"


def _templates():
    """bfa_world has only empty shells of some creatures; Reforged has them out of the 7.3.5 client's own cache."""
    con = {}
    for name in ("bfa", "reforged"):
        con[name] = sqlite3.connect("file:" + _DB % name + "?mode=ro", uri=True)
        con[name].row_factory = sqlite3.Row
    ref, out = con["reforged"], []
    here = {r[0] for r in con["bfa"].execute("SELECT DISTINCT id FROM creature WHERE map = ?", (MAP,))} | set(SUMMONED) | set(_REFORGED)
    empty = [r[0] for r in con["bfa"].execute("SELECT entry FROM creature_template WHERE type = 0 AND `rank` = 0 AND entry IN (%s)" %
                                              ",".join(map(str, sorted(here))))]
    for e in sorted(empty):
        w = ref.execute("SELECT * FROM creature_template_wdb WHERE Entry = ?", (e,)).fetchone()
        t = ref.execute("SELECT * FROM creature_template WHERE entry = ?", (e,)).fetchone()
        rank = 1 if w["Classification"] == 3 else w["Classification"]
        new = {"type": w["Type"], "rank": 0 if rank > 4 else rank, "Health_mod": w["HpMulti"], "Mana_mod": w["PowerMulti"],
               "family": w["Family"], "type_flags": w["TypeFlags"] & 0x7FFFFFFF, "faction": t["faction"],
               "minlevel": t["minlevel"], "maxlevel": t["maxlevel"], "unit_class": t["unit_class"],
               "unit_flags": t["unit_flags"] & 0x7FFFFFFF, "unit_flags2": t["unit_flags2"], "npcflag": t["npcflag"],
               "flags_extra": t["flags_extra"], "speed_walk": t["speed_walk"], "speed_run": t["speed_run"],
               "baseattacktime": t["baseattacktime"] or 2000, "rangeattacktime": t["rangeattacktime"] or 2000,
               "lootid": t["lootid"], "mingold": t["mingold"], "maxgold": t["maxgold"], "HoverHeight": t["HoverHeight"]}
        out.append(("UPDATE creature_template SET %s WHERE entry = %d" % (
            ", ".join("`%s` = %r" % kv for kv in new.items()), e), "template %d %s from Reforged" % (e, w["Name1"])))
    return out


def _reach():
    """bfa_world has 0 as the reach of most looks of 7.2, and the core makes 1.5 yards of it: nobody could strike the Avatar over the
    hole he stands in. ArgusCore and Reforged have what the client was told. (Method: 1712.py)"""
    con = {n: sqlite3.connect("file:" + _DB % n + "?mode=ro", uri=True) for n in ("bfa", "reforged", "argus")}
    here = {r[0] for r in con["bfa"].execute("SELECT DISTINCT id FROM creature WHERE map = ?", (MAP,))} | set(SUMMONED) | set(_REFORGED)
    here = ",".join(map(str, sorted(here)))
    shown = {r[0] for r in con["bfa"].execute("SELECT CreatureDisplayID FROM creature_template_model WHERE CreatureID IN (%s)" % here)}
    for r in con["reforged"].execute("SELECT Displayid1, Displayid2, Displayid3, Displayid4 FROM creature_template_wdb WHERE Entry IN (%s)" % here):
        shown |= {d for d in r if d}
    shown, out = ",".join(map(str, sorted(shown))), {}
    empty = {r[0] for r in con["bfa"].execute("SELECT DisplayID FROM creature_model_info WHERE CombatReach < 0.1 AND DisplayID IN (%s)" % shown)}
    for name in ("reforged", "argus"):
        for d, radius, reach in con[name].execute(
                "SELECT DisplayID, BoundingRadius, CombatReach FROM creature_model_info WHERE CombatReach > 0.1 AND DisplayID IN (%s)" % shown):
            if d in empty:
                out[d] = (radius, reach)
    return [("UPDATE creature_model_info SET bounding_radius = %r, combat_reach = %r WHERE modelid = %d" % (*v, d), "reach of look %d" % d)
            for d, v in sorted(out.items())]


SOURCE_SLIPS = _templates() + _reach() + [
    ("UPDATE creature SET position_x = 4500.39, position_y = -1535.0, position_z = 5385.65, orientation = 1.57 WHERE id = 117269",
     "Kil'jaeden: the dump has him in the air behind the ship, where he waits for the film; here he stands on the deck, facing the bridge"),
    ("DELETE FROM creature WHERE id = 119768 AND position_x > 5900", "soldiers of the battle in Goroth's hall (see _BATTLE)"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (121105, 121110, 121111)",
     "the relics: only the glimmer of a quest object, a spell that is not on this server"),
    ("UPDATE creature_template SET AIName = '' WHERE entry IN (121105, 121110, 121111)", "as above"),
    ("UPDATE creature SET spawntimesecs = 604800 WHERE map = 1676", "an hour in the source: nothing comes back before the weekly reset"),
    ("UPDATE gameobject SET spawntimesecs = 604800 WHERE map = 1676", "the same for the objects"),
]
# The dump holds the auras of one moment as if they were for ever. These the scripts give, or they would turn a boss into something else.
for _e, _old, _new, _why in ((116407, "233071", "", "Harjatan: the script gives the Jagged Abrasion"),
                             (116939, "239847", "", "Fallen Avatar: the scene before the fight changes its body"),
                             (118462, "235620 240851", "235620", "Soul Queen: a moment of Soul Transfer"),
                             (118701, "241577 235620 240851", "241577", "Spiritual Font: a moment of Soul Transfer"),
                             (120188, "188236 244081", "244081", "Wailing Soul: an aura for a larger size that is not on this server"),
                             *((e, "144373", "", "a relic: the glimmer of a quest object, not on this server") for e in (121105, 121110, 121111))):
    SOURCE_SLIPS += [("UPDATE creature_template_addon SET auras = '%s' WHERE entry = %d AND auras = '%s'" % (_new, _e, _old), _why),
                     ("UPDATE creature_addon SET auras = '%s' WHERE auras = '%s' AND guid IN (SELECT guid FROM creature WHERE id = %d AND map = 1676)" % (
                         _new, _old, _e), _why)]

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
PLAYER_HP_735 = 4000000             # a raid player's health when this raid was new: the spells' numbers are made for it
BOSSES = {115844: "Goroth", 116689: "Atrigan", 116691: "Belac", 116407: "Harjatan", 118518: "Priestess Lunaspyre",
          118523: "Huntress Kasparian", 118374: "Captain Yathae Moonstrike", 115767: "Mistress Sassz'ine", 118460: "Engine of Souls",
          118462: "Soul Queen Dejahna", 119072: "The Desolate Host", 118289: "Maiden of Vigilance", 116939: "Fallen Avatar",
          117264: "Maiden of Valor", 117269: "Kil'jaeden"}
# Legion's trash of a raid is fought by up to thirty: of what it has above 15 only a fifth counts, or one pack would last some minutes.
_TRASH = "ten players, not thirty: 15 and a fifth of the rest"


def _trash():
    con = sqlite3.connect("file:" + _DB % "bfa" + "?mode=ro", uri=True)
    ref = sqlite3.connect("file:" + _DB % "reforged" + "?mode=ro", uri=True)
    here = {r[0] for r in con.execute("SELECT DISTINCT id FROM creature WHERE map = ?", (MAP,))} | set(SUMMONED) | set(_REFORGED)
    rows = ref.execute("SELECT Entry, HpMulti FROM creature_template_wdb WHERE Entry IN (%s)" % ",".join(map(str, sorted(here))))
    return {e: (round(15 + (hp - 15) / 5, 2), _TRASH) for e, hp in rows if hp > 15 and e not in BOSSES}


HEALTH = _trash()
LEVELLED = set()

# ---- d_spell_fix.py: Legion's spell rows changed by hand ---------------------------------------------------------------
_DUMMY = {"Effect": 3, "EffectTriggerSpell": 0}
_COUNTER = {"EffectAura": 4, "EffectTriggerSpell": 0}
# pools that lie still: spell -> (yards, the spell whose auras hurt in it)
GROUND = {233894: (10, 233901),                         # Belac: Suffocating Dark
          231754: (6, 231768), 233530: (6, 231768),     # Harjatan: Aqueous Burst and Drenching Slough leave the same water
          236442: (8, 236516), 236726: (8, 237351),     # Sisters: Twilight Volley, Lunar Barrage
          230950: (7.5, 230959),                        # Sassz'ine: Concealing Murk
          235890: (6, 235907),                          # Desolate Host: Collapsing Fissure
          236604: (7, 239212),                          # Fallen Avatar: Lingering Darkness
          239267: (10, 240262)}                         # Kil'jaeden's Flaming Detonation; the Avatar's broken ground too
# damage a raid shares: may be more than one player has
UNCAPPED = {236306: "Incorporeal Shot: shared by all who stand in the line",
            236563: "Sundering Doom: shared by all near the Host", 236567: "Doomed Sundering: shared by all near the Host",
            236564: "Sundering Doom, the other realm: less for every yard", 236568: "Doomed Sundering, the other realm: the same",
            235569: "Hammer of Creation: shared by all in front of her", 235573: "Hammer of Obliteration: the same",
            239058: "Touch of Sargeras: shared by all in the fissure", 239742: "Dark Mark: shared by all around the marked one",
            233856: "Cleansing Protocol: kills a raid that has not broken the shield"}
_60_SECONDS = {"DurationIndex": 3}
# Targets "by entry" (7, 8) had a condition row in Legion that said who is meant, and 31 is "allies": without one, and cast by the helper
# that shows a blow (ShowBlast in the C++, everybody's friend), they strike the whole raid. All look for enemies here.
_WHO = "whom it hits stood in a condition: enemies"
_DEST, _SRC, _SELF = {"ImplicitTarget_1": 16}, {"ImplicitTarget_1": 15}, {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
SPELL_FIX = {
    231395: {"why": "Burning Eruption: looks for allies of the tank; enemies here, and the script gives the Melted Armor", "all_difficulties": True,
             "effects": {0: _DEST, 1: None}},
    233021: {"why": "Infernal Spike: " + _WHO, "all_difficulties": True, "effects": {0: _DEST, 1: _DEST}},
    231754: {"why": "Aqueous Burst: " + _WHO, "all_difficulties": True, "effects": {0: _DEST}},
    235138: {"why": "Unstable Soul: " + _WHO, "all_difficulties": True, "effects": {0: _DEST}},
    239006: {"why": "Dissonance: " + _WHO, "all_difficulties": True, "effects": {0: _DEST}},
    239007: {"why": "Dissonance: " + _WHO, "all_difficulties": True, "effects": {0: _DEST}},
    234180: {"why": "Sear: " + _WHO, "all_difficulties": True, "effects": {0: _SRC}},
    230214: {"why": "Burden of Pain: " + _WHO, "all_difficulties": True, "effects": {0: _SRC}},
    # the trash
    241009: {"why": "Power Drain: would make everybody near stronger, not the sentry", "all_difficulties": True, "effects": {2: None}},
    240604: {"why": "Embrace of the Tides: hurts the one who carries it, pulls nobody", "all_difficulties": True, "effects": {0: _SELF, 1: None}},
    239745: {"why": "Anguish: hurts the one who carries it, pushes nobody", "all_difficulties": True, "effects": {0: _SELF, 1: None, 2: _SELF}},
    230201: {"why": "Burden of Pain: the second effect would take every blow off the tank", "all_difficulties": True,
             "effects": {1: None}},
    230362: {"why": "Thundering Shock: the script takes the murloc off", "all_difficulties": True, "effects": {2: None}},
    230384: {"why": "Consuming Hunger: made the player a vehicle", "effects": {1: None}},
    230920: {"why": "Consuming Hunger: the murloc rides nobody here, it only hurts", "all_difficulties": True, "effects": {0: None, 2: None}},
    230950: {"why": "Concealing Murk: cast at the place of the dead stalker", "effects": {0: {"ImplicitTarget_0": 87}}},
    231854: {"why": "Unchecked Rage: the script shares its damage between those it hits", "all_difficulties": True,
             "effects": {0: _DUMMY, 1: None}},
    233429: {"why": "Frigid Blows: the script counts the swings, a proc would use up the aura with the first",
             "effects": {0: _COUNTER, 1: None}, "SpellAuraOptions": {"ProcCharges": 0, "ProcTypeMask_0": 0}},
    233526: {"why": "Drenching Slough on its way: only the picture, the script lets it land", "effects": {
        0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    234016: {"why": "Driven Assault: an icon on the one who is chased; the script does the chase", "effects": {0: _COUNTER}},
    236115: {"why": "Incorporeal Teleport: only the look, the script sets her down", "effects": {
        0: {"Effect": 3, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0}}},
    236596: {"why": "Rapid Shot, the mark: the script lets her cast the channel herself", "effects": {1: None}},
    236694: {"why": "Call Moontalon: the script summons it, so that it belongs to the fight", "effects": {
        0: {"Effect": 3, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0}}},
    236726: {"why": "Lunar Barrage: lies for the whole fight in Legion; bots would run out of floor", "SpellMisc": _60_SECONDS},
    234129: {"why": "Splashy Cleave: the script gives the water (Drenched)", "effects": {1: None}},
    233371: {"why": "Watery Splash: the script gives the water (Drenched)", "effects": {1: None}},
    # the Desolate Host
    235732: {"why": "Spirit Realm: the script gives the phase; the number of a Legion phase would be a mask here", "all_difficulties": True,
             "effects": {0: _COUNTER, 1: None}},
    240851: {"why": "Soul Transfer: an icon, the screen effect is not in 3.3.5", "effects": {0: _COUNTER}},
    242898: {"why": "Swirling Souls: the look on the raid", "effects": {0: {"ImplicitTarget_1": 15}}},
    235889: {"why": "Collapsing Fissure on its way: only the mark, the script opens it", "effects": {
        0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    238570: {"why": "Tormented Cries: the script marks the players", "effects": {0: _COUNTER}},
    235924: {"why": "Spear of Anguish, the mark: the script throws the spear", "effects": {0: _COUNTER}},
    235933: {"why": "Spear of Anguish: the script moves whoever is struck", "all_difficulties": True, "effects": {
        0: {"ImplicitTarget_1": 15}, 1: None, 2: None, 3: None}},
    236449: {"why": "Soulbind: the script picks the two", "effects": {0: _DUMMY, 1: None}},
    236459: {"why": "Soulbind: the script pulls at it", "effects": {0: _COUNTER}},
    236464: {"why": "Soulbind: only its look and its number are used", "all_difficulties": True, "effects": {
        0: {"ImplicitTarget_1": 15}, 1: None}},
    245611: {"why": "Soulbind: the beam from one to the other", "effects": {0: {"ImplicitTarget_0": 21, "ImplicitTarget_1": 0}}},
    236131: {"why": "Wither: no such mechanic for the second effect", "effects": {1: None}},
    236772: {"why": "Shattering Scream: only its look and its number are used", "all_difficulties": True, "effects": {
        0: None, 1: None, 2: {"ImplicitTarget_1": 15}}},
    238459: {"why": "Soul Residue: an icon on the one it follows (would let him steer it)", "effects": {0: _COUNTER}},
    # the Maiden of Vigilance
    235213: {"why": "Light Infusion: the script burns and looks who touches whom", "effects": {0: _COUNTER, 1: None}},
    235240: {"why": "Fel Infusion: the same", "effects": {0: _COUNTER, 1: None}},
    235117: {"why": "Unstable Soul: neither the missile at the end nor a screen effect in 3.3.5", "effects": {2: None, 3: None}},
    235630: {"why": "Translocate: the script sets her down", "effects": {0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_1": 0}}},
    234891: {"why": "Wrath of the Creators: the script sends the waves", "effects": {0: {"EffectAura": 4, "EffectTriggerSpell": 0, "ImplicitTarget_1": 0}}},
    234917: {"why": "Wrath of the Creators, light: only its look", "effects": {1: None}},
    236433: {"why": "Wrath of the Creators, fel: only its look", "effects": {1: None}},
    237994: {"why": "Light Remanence: only its look", "effects": {1: None}},
    238316: {"why": "Fel Remanence: only its look", "effects": {1: None}},
    248812: {"why": "Blowback: the script takes the rest away", "effects": {1: None, 2: None}},
    # the Fallen Avatar
    233556: {"why": "Corrupted Matrix: the script feeds whoever stands in the beam", "effects": {0: _COUNTER}},
    234059: {"why": "Unbound Chaos, the mark: the script drops the trail; no screen effect in 3.3.5", "all_difficulties": True,
             "effects": {0: _COUNTER, 1: None}},
    239482: {"why": "Unbound Chaos on its way: only the mark, the script lets it burst", "effects": {0: _DUMMY}},
    234062: {"why": "Unbound Chaos: enemies around the place", "all_difficulties": True, "effects": {0: {"ImplicitTarget_1": 16}}},
    236604: {"why": "Shadowy Blades: only the pool, the script deals the blow", "all_difficulties": True, "effects": {1: None, 2: None}},
    239132: {"why": "Rupture Realities: less for every yard, the script deals it", "all_difficulties": True, "effects": {0: _DUMMY, 1: None}},
    235572: {"why": "Rupture Realities, lower hall: the same", "all_difficulties": True, "effects": {0: _DUMMY, 1: None}},
    239207: {"why": "Touch of Sargeras: the script opens the fissures", "effects": {0: _DUMMY, 1: None, 2: None}},
    239058: {"why": "Touch of Sargeras: enemies around the place", "all_difficulties": True, "effects": {0: {"ImplicitTarget_1": 16}}},
    239287: {"why": "Touch of Sargeras, missed: the same", "all_difficulties": True, "effects": {0: {"ImplicitTarget_1": 16}}},
    240594: {"why": "Consume: aimed at the Maiden by the script", "effects": {0: {"ImplicitTarget_0": 25}}},
    235597: {"why": "Annihilation: only the cast, the script lets everybody fall", "effects": {0: _DUMMY, 1: None, 2: None, 3: None}},
    234179: {"why": "Sear: an icon on him, the script burns the raid", "effects": {0: _COUNTER, 1: None}},
    236684: {"why": "Fel Infusion: a number on him, the script uses it", "effects": {0: _COUNTER}},
    239742: {"why": "Dark Mark: enemies around the marked one", "all_difficulties": True, "effects": {0: {"ImplicitTarget_1": 16}}},
    239267: {"why": "Flaming Detonation: only the pool, the script deals the blow", "effects": {1: None}},
    # Kil'jaeden
    239932: {"why": "Felclaws: a mark, the script strikes harder and gives the wound", "effects": {0: _COUNTER}},
    245509: {"why": "Felclaws, the wound: the script doubles the blow itself", "all_difficulties": True, "effects": {1: None}},
    235059: {"why": "Rupturing Singularity on its way: only the mark, the script lets it burst", "effects": {0: _DUMMY}},
    235058: {"why": "Rupturing Singularity: the script pushes, and only players", "all_difficulties": True, "effects": {2: None}},
    234295: {"why": "Armageddon Rain, the mark: the script lets the meteor fall", "effects": {1: None}},
    240911: {"why": "Armageddon Hail, the mark: the same", "effects": {1: None}},
    238430: {"why": "Bursting Dreadflame on its way: only the picture", "effects": {0: _DUMMY}},
    238455: {"why": "Bursting Dreadflame: enemies around the place", "all_difficulties": True, "effects": {
        0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}}},
    238505: {"why": "Focused Dreadflame, the mark: would make the player grow", "effects": {0: _COUNTER}},
    238502: {"why": "Focused Dreadflame: a line, which 3.3.5 does not know; the script shares the blow", "all_difficulties": True,
             "effects": {0: dict(_DUMMY, ImplicitTarget_0=6, ImplicitTarget_1=0), 1: None}},
    236710: {"why": "Shadow Reflection, Erupting: a mark, would make the player grow", "effects": {0: _COUNTER}},
    236378: {"why": "Shadow Reflection, Wailing: the same", "effects": {0: _COUNTER}},
    236711: {"why": "Erupting Reflection: the look of the player, larger; no screen effects", "effects": {2: None, 3: None}},
    241564: {"why": "Sorrowful Wail: only the channel, the script strikes", "effects": {0: None}},
    236381: {"why": "Sorrowful Wail: the script counts how often", "all_difficulties": True, "effects": {1: None}},
    241983: {"why": "Deceiver's Veil: only the cast, the script brings the darkness", "effects": {0: _COUNTER, 1: None}},
    236555: {"why": "Deceiver's Veil on a player: no blow, no spell and no heal succeeds; 3.3.5 has three effects", "effects": {
        0: {"EffectAura": 54, "EffectBasePoints": -100, "EffectMiscValue_0": 0},
        1: {"EffectAura": 55, "EffectBasePoints": -100, "EffectAuraPeriod": 0},
        2: {"EffectAura": 136, "EffectBasePoints": -100, "EffectMiscValue_0": 127}, 3: None, 4: None}},
    241721: {"why": "Illidan's Sightless Gaze: no screen effect in 3.3.5", "all_difficulties": True, "effects": {0: None, 2: None}},
    238999: {"why": "Darkness of a Thousand Souls: only the cast, the script sends the bolts", "effects": {
        0: {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}}},
    239112: {"why": "Darkness of a Thousand Souls, the bolt: only the picture", "effects": {0: _DUMMY}},
    239852: {"why": "Demonic Obelisk: a line, which 3.3.5 does not know; the script strikes", "all_difficulties": True, "effects": {
        0: {"ImplicitTarget_0": 87, "ImplicitTarget_1": 16}, 1: None}}}

# ---- d_import.py -----------------------------------------------------------------------------------------------------
TEMPLATE = {118701: {"flags_extra": (0, "Spiritual Font: a trigger's flag would hide it from players"),
                     "npcflag": (0, "whoever steps in changes the realm, nobody clicks it")},
            121193: {"unit_flags": (32768, "Shadowsoul: hidden in Legion until somebody sees through the veil; bots never could")}}
TEMPLATE.update({e: {"faction": (16, "neutral in the source, which makes it hostile when it summons it")} for e in (
    115795, 115896, 115902, 119205, 119206)})
TEMPLATE.update({e: {"npcflag": (0, "the relics are looked at, not clicked")} for e in (121105, 121110, 121111)})
TEMPLATE.update({e: {"unit_flags": (0x302, "a figure of a scene, not to be fought here")} for e in (120867, 120996, 121184, 121190)})

TEMPLATE.update({
    116939: {"unit_flags": (0x4000, "Fallen Avatar: the source's 0x100 (immune to players) comes off in a talk of Legion's; nobody could hit him")},
    117264: {"unit_flags": (0x8000, "Maiden of Valor: the same 0x100")},
    # -361, the set every boss gets, holds the mechanic "interrupt": their casts could never be stopped. -286 is the same without it
    116691: {"CreatureImmunitiesId": (-286, "Belac: Pangs of Guilt has to be interrupted")},
    118289: {"CreatureImmunitiesId": (-286, "Maiden of Vigilance: Wrath of the Creators has to be interrupted")},
})
# 0x200 (NO_MOVE_FLAGS_UPDATE): the core takes a creature without a flight of its own down again at its next step (Creature::UpdateMovementFlags)
_FLIES = "the script says when it flies"
TEMPLATE[117269] = {"flags_extra": (0x201, "Kil'jaeden: his death locks the raid for the week; in the flight stage " + _FLIES)}
TEMPLATE.update({e: {"flags_extra": (0x200, "a fragment that circles round the Maiden's shaft: " + _FLIES)} for e in (118640, 118643)})
# "Feign Death for ever" (35356) stays on 121023 and 121024, 50 fallen of the battle in Goroth's hall: not selectable, no AI, and the spell's
# script makes them passive. Scenery, nobody has to fight them.

# ---- d_raid.py: the raid ---------------------------------------------------------------------------------------------
INSTANCE_SCRIPT = "instance_tomb_of_sargeras_dc"
TITLE = "Tomb of Sargeras"
# How long each lasts against ten in the gear of the raid before (the reckoning stands in the page)
_SHARED = "shared with the others of the fight"
SECONDS = {115844: (300, "one big fight"), 116689: (320, _SHARED), 116691: (320, _SHARED), 116407: (280, "murlocs come on top"),
           118518: (330, _SHARED), 118523: (330, _SHARED), 118374: (330, _SHARED), 115767: (300, "stalkers and murlocs come on top"),
           118460: (200, "shared; the servants take more than a third of the raid"), 118462: (200, "shared; the same"),
           119072: (200, "shared; the script gives it the Engine's health"), 118289: (290, "her shield comes on top, once every 100 seconds"),
           116939: (240, "the Maiden of Valor comes on top"), 117264: (80, "at the same time as the Avatar"),
           117269: (330, "last boss; flight and darkness come on top"),
           # who helps them
           117596: (5, "a pack at a time"), 116569: (4, "a pack at a time"),
           119205: (15, "beside the huntress"), 115795: (5, "three at a time"), 115902: (4, "one on each victim"),
           118715: (10, "one every minute"), 118728: (6, "one or two every minute"), 118729: (10, "one or two every minute"),
           118730: (2, "two or four every minute"), 119206: (11, "two or three, and they burn the raid until they are dead"),
           119107: (16, "one, on heroic"), 121193: (8, "five in the darkness")}
_TWICE = ((1.0, 1.6, 1.25, 2.0), "twice as many come for 25 players")
HP4 = {118728: _TWICE, 118729: _TWICE, 118730: _TWICE}
CREDIT = [(2032, 115844, "Goroth"), (2048, 116689, "Demonic Inquisition"), (2036, 116407, "Harjatan"),
          (2050, 118523, "Sisters of the Moon"), (2037, 115767, "Mistress Sassz'ine"), (2054, 119072, "The Desolate Host"),
          (2052, 118289, "Maiden of Vigilance"), (2038, 116939, "Fallen Avatar"), (2051, 117269, "Kil'jaeden")]
JOURNAL = {1862: 115844, 1867: 116689, 1856: 116407, 1903: 118523, 1861: 115767, 1896: 119072, 1897: 118289, 1873: 116939,
           1898: ("gameobject", 271099)}
CHESTS = {271099: "Kil'jaeden's chest"}
LOOT_KEEP = {143643: "Abyss Worm, the mount of Mistress Sassz'ine"}
# weapons instead of relics: look, primary stat (3 agility, 4 strength, 5 intellect), 31 hit / 32 crit / 36 haste / 37 expertise
WEAPONS = {
    115844: [(124375, 4, (32, 37), "Maul of the Infernal Trench"), (124383, 5, (36, 32), "Goroth's Burning Brand")],
    116689: [(124358, 4, (31, 32), "Atrigan's Bone Saw"), (124367, 3, (36, 32), "Belac's Lancet of Torment")],
    116407: [(156054, 3, (32, 31), "Murkwater Longbow"), (124373, 4, (32, 37), "Harjatan's Commanding Fist")],
    118523: [(124378, 3, (32, 36), "Glaive of the Silent Huntress"), (124390, 5, (36, 32), "Wand of the Waning Moon")],
    115767: [(150437, 3, (32, 37), "Tidecaller's Hooked Axe"), (124380, 5, (32, 36), "Spire of the Hungering Deep")],
    119072: [(155880, 4, (32, 36), "Reaper of the Split Realms"), (156238, 5, (32, 36), "Quill of the Soul Queen")],
    118289: [(156012, 4, (31, 32), "Hammer of Lost Vigilance"), (150460, 5, (36, 32), "Sceptre of the Titan Matrix")],
    116939: [(124389, 4, (32, 36), "Edge of the Desolate Avatar"), (124368, 3, (32, 31), "Claw of the Fallen Titan")],
    271099: [(128201, 4, (32, 37), "Doom of a Thousand Souls"), (124382, 5, (36, 32), "The Deceiver's Last Argument"),
             (124385, 3, (32, 36), "Felclaw of the Betrayer's Brother"), (150451, 3, (36, 31), "Crossbow of the Burning Fleet")]}
GRAVEYARD = (5890, "Broken Shore - Tomb of Sargeras, entrance", (1220, -557.716, 2459.14, 103.04))

SCRIPT_NAMES = {}
GO_SCRIPT_NAMES = {}
SPELL_SCRIPT_NAMES = {}
# spells and script names out of the C++ itself, so that the lists cannot part from it. LOOK_...: AreaTriggers an invisible
# helper wears (d_spell_fix.py)
SPELLS, WORN = {}, {}
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")):
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    for _name, _id in re.findall(r"\b((?:SPELL|LOOK)_\w+)\s*=\s*(\d{4,6})\b", _t):
        SPELLS[int(_id)] = _name
        if _name.startswith("LOOK_"):
            WORN[int(_id)] = _name
    for _name, _kind, _ids in re.findall(r"^ \*   (\w+)\s+(creature|object|spell) (\d[\d, ]*)$", _t, re.M):
        _ids = tuple(int(x) for x in _ids.split(","))
        if _kind == "creature":
            SCRIPT_NAMES[_name] = _ids
        elif _kind == "object":
            GO_SCRIPT_NAMES.update({x: _name for x in _ids})
        else:
            SPELL_SCRIPT_NAMES[_name] = _ids
