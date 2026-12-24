"""Antorus, the Burning Throne (map 1712, raid): everything the tools d_*.py cannot know by themselves. Names are explained in
d_build.py, d_import.py, d_rules.py, d_raid.py and d_spell_fix.py; the method and the state stand in BrokenIsles/Antorus/."""
import csv
import glob
import os
import re
import sqlite3

MAP = 1712
CPP = "K:/tmp/legion_step3/dungeons/Antorus/cpp/BrokenIsles/Antorus"
_STAGE = "K:/tmp/legion_step3/dungeons/Antorus"
_DB = "K:/tmp/legion_step0/db/%s.sqlite"


def _con(name):
    con = sqlite3.connect("file:" + _DB % name + "?mode=ro", uri=True)
    con.row_factory = sqlite3.Row
    return con


_REF, _BFA = _con("reforged"), _con("bfa")

# ---- out of the C++ itself, so that the lists cannot part from it ----------------------------------------------------
SPELLS, SCRIPT_NAMES, GO_SCRIPT_NAMES, SPELL_SCRIPTS, _NPC, _LOOKS = {}, {}, {}, {}, set(), set()
for _p in sorted(glob.glob(CPP + "/*.h") + glob.glob(CPP + "/*.cpp")):
    with open(_p, encoding="utf-8") as _fh:
        _t = _fh.read()
    for _name, _id in re.findall(r"\b(SPELL_\w+)\s*=\s*(\d{4,6})\b", _t):
        SPELLS[int(_id)] = _name
    _LOOKS |= {int(_id) for _id in re.findall(r"\bSPELL_\w+\s*=\s*(\d{4,6}),?[ ]*// looks?\b", _t)}
    _NPC |= {int(_id) for _id in re.findall(r"\bNPC_\w+\s*=\s*(\d{5,6})\b", _t)}
    for _name, _kind, _ids in re.findall(r"^ \*   (\w+)\s+(creature|object|spell) (\d[\d, ]*(?:,\n \* +\d[\d, ]*)*)", _t, re.M):
        _ids = tuple(int(x) for x in re.findall(r"\d+", _ids))
        if _kind == "creature":
            SCRIPT_NAMES[_name] = SCRIPT_NAMES.get(_name, ()) + _ids
        elif _kind == "object":
            GO_SCRIPT_NAMES.update({x: _name for x in _ids})
        else:
            SPELL_SCRIPTS[_name] = tuple(sorted(set(SPELL_SCRIPTS.get(_name, ()) + _ids)))

# ---- d_build.py: quests and spawns -----------------------------------------------------------------------------------
QUESTS = {}
_VOICE = "the voice of a player's artifact weapon"
_HELPER = "an invisible helper without a script"
_AIR = "flies in the battle in the sky: far away, never fought, a hundred of them cost more than they give"
_LOW = "vermin far below the platforms: nobody sees it"
_DOUBLE = "stands where the ship was at the start of the dump, below the world"
LEFT_OUT = {("creature", e): _VOICE for e in (127453, 127454, 127455, 127456, 127468, 127469, 127470, 128462, 128463, 128464, 128465)}
LEFT_OUT.update({("creature", e): _HELPER for e in (114590, 122944, 125603, 126937, 126980, 127694, 130210, 130240, 129793, 122781,
                                                    122809, 122814, 126084, 128154, 125819, 68553)})
LEFT_OUT.update({("creature", e): _AIR for e in (121967, 125771)})
LEFT_OUT.update({("creature", e): _LOW for e in (117502, 124046, 124051)})
LEFT_OUT.update({("creature", 125584): _DOUBLE, ("gameobject", 277365): "an invisible wall in the rocks that fall: the rocks are enough"})
LEFT_OUT.update({("gameobject", e): "the instance script puts it there when the boss is dead" for e in (276503, 277355)})
DROP_NEAR = [("creature", r["id"], r["position_x"], r["position_y"], _DOUBLE) for r in _BFA.execute(
    "SELECT id, position_x, position_y FROM creature WHERE map = 1712 AND position_z < -140 AND position_y < 0")]

# Two thirds of the objects are only in Reforged, spawns and templates.
_OBJECTS = [r[0] for r in _REF.execute("SELECT DISTINCT id FROM gameobject WHERE map = 1712 AND id NOT IN (SELECT 0) ORDER BY id")]
_HAVE = {r[0] for r in _BFA.execute("SELECT DISTINCT id FROM gameobject WHERE map = 1712")}
FROM = {("gameobject", e): "reforged" for e in _OBJECTS if e not in _HAVE or e == 277477}
_NAMES = {272683: "The Paraxis", 272759: "Door", 273016: "Door", 273017: "Door", 273687: "Door", 273688: "Door", 273911: "Reinforced Door",
          276474: "Conductor", 276475: "Conductor", 276476: "Conductor", 276477: "Conductor", 276503: "Gift of the Lifebinder",
          277355: "The Pantheon's Bounty", 276917: "Nexus Portal", 277132: "Portal", 277133: "Portal", 277381: "Portal", 277474: "Portal to Elunaria", 277475: "Portal"}

_ROOM = "shut while the fight in the room runs"
DOORS = {278488: (1, "rocks behind the Garothi Worldbreaker: gone once it is dead"),
         277660: (0, "Antoran High Command: " + _ROOM), 277521: (0, "Hasabel: " + _ROOM), 273688: (0, "Eonar: " + _ROOM),
         273687: (0, "Eonar, the second door: " + _ROOM), 249386: (1, "Arcane Barrier behind Imonar: gone once he is dead"),
         273911: (1, "the door behind Imonar: open once he is dead"),
         277531: (0, "Kin'garoth: " + _ROOM), 277179: (0, "Varimathras: " + _ROOM), 277180: (1, "behind Varimathras: open once he is dead"),
         272868: (1, "to the Coven: open once Varimathras is dead, shut while they fight"),
         277476: (1, "the same on the other side"), 273686: (0, "Aggramar: " + _ROOM),
         272485: (0, "stands open: nobody would open it again"), 272486: (0, "stands open: nobody would open it again")}

# ---- templates the sources lack --------------------------------------------------------------------------------------
_SPAWNED = {r[0] for r in _BFA.execute("SELECT DISTINCT id FROM creature WHERE map = 1712")} - {e for k, e in LEFT_OUT if k == "creature"}
SUMMONED = tuple(sorted(e for e in _NPC if e not in _SPAWNED and e > 100000))
SUMMONED_GO = (276503, 277355)
CHESTS = {276503: "Gift of the Lifebinder", 277355: "The Pantheon's Bounty"}


def _templates():
    """bfa_world has only empty shells of the raid's creatures; Reforged has them out of the 7.3.5 client's own cache."""
    out = []
    here = _SPAWNED | set(SUMMONED)
    empty = [r[0] for r in _BFA.execute("SELECT entry FROM creature_template WHERE type = 0 AND `rank` = 0 AND entry IN (%s)" %
                                        ",".join(map(str, sorted(here))))]
    for e in sorted(empty):
        w = _REF.execute("SELECT * FROM creature_template_wdb WHERE Entry = ?", (e,)).fetchone()
        t = _REF.execute("SELECT * FROM creature_template WHERE entry = ?", (e,)).fetchone()
        if not w:
            continue
        rank = 1 if w["Classification"] == 3 else w["Classification"]
        new = {"type": w["Type"], "rank": 0 if rank > 4 else rank, "Health_mod": w["HpMulti"], "Mana_mod": w["PowerMulti"],
               "family": w["Family"], "type_flags": w["TypeFlags"] & 0x7FFFFFFF}
        if t:
            new.update({"faction": t["faction"], "minlevel": t["minlevel"], "maxlevel": t["maxlevel"], "unit_class": t["unit_class"],
                        "unit_flags": t["unit_flags"] & 0x7FFFFFFF, "unit_flags2": t["unit_flags2"], "npcflag": t["npcflag"],
                        "flags_extra": t["flags_extra"], "speed_walk": t["speed_walk"], "speed_run": t["speed_run"],
                        "baseattacktime": t["baseattacktime"] or 2000, "rangeattacktime": t["rangeattacktime"] or 2000,
                        "HoverHeight": t["HoverHeight"]})
        out.append(("UPDATE creature_template SET %s WHERE entry = %d" % (
            ", ".join("`%s` = %r" % kv for kv in new.items()), e), "template %d %s from Reforged" % (e, w["Name1"])))
    return out


def _objects():
    """The same for the objects only Reforged has. Its names are Russian or broken."""
    out = []
    for e in sorted(e for k, e in FROM if k == "gameobject" and e not in CHESTS):
        r = _REF.execute("SELECT * FROM gameobject_template WHERE entry = ?", (e,)).fetchone()
        out += [("DELETE FROM gameobject_template WHERE entry = %d" % e, "object %d" % e),
                ("INSERT INTO gameobject_template (entry, type, displayId, name, size) VALUES (%d, %d, %d, '%s', %r)" % (
                    e, 5 if r["type"] in (10, 22, 35, 43) else r["type"], r["displayId"], _NAMES.get(e, ""), r["size"]), "object %d from Reforged" % e)]
    for e, name in CHESTS.items():
        r = _REF.execute("SELECT * FROM gameobject_template WHERE entry = ?", (e,)).fetchone()
        out += [("DELETE FROM gameobject_template WHERE entry = %d" % e, "chest %d" % e),
                ("INSERT INTO gameobject_template (entry, type, displayId, name, size, data0, data1, data3) VALUES (%d, 3, %d, '%s', %r, 1634, %d, 1)" % (
                    e, r["displayId"], name.replace("'", "''"), r["size"], e), "chest %d from Reforged, the loot under its own number" % e)]
    return out


def _reach():
    """bfa_world has 0 as the reach of most looks of 7.2 and 7.3, and the core makes 1.5 yards of it: Garothi would be a dwarf.
    ArgusCore and Reforged have what the client was told."""
    mine = ",".join(map(str, sorted(_SPAWNED | set(SUMMONED))))
    shown = {r[0] for r in _BFA.execute("SELECT CreatureDisplayID FROM creature_template_model WHERE CreatureID IN (%s)" % mine)}
    for r in _REF.execute("SELECT Displayid1, Displayid2, Displayid3, Displayid4 FROM creature_template_wdb WHERE Entry IN (%s)" % mine):
        shown |= {d for d in r if d}
    shown, out = ",".join(map(str, sorted(shown))), {}
    empty = {r[0] for r in _BFA.execute("SELECT DisplayID FROM creature_model_info WHERE CombatReach < 0.1 AND DisplayID IN (%s)" % shown)}
    for name in ("reforged", "argus"):
        for r in _con(name).execute("SELECT DisplayID, BoundingRadius, CombatReach FROM creature_model_info WHERE CombatReach > 0.1 AND DisplayID IN (%s)" % shown):
            if r[0] in empty:
                out[r[0]] = r
    return [("UPDATE creature_model_info SET bounding_radius = %r, combat_reach = %r WHERE modelid = %d" % (r[1], r[2], d), "reach of look %d" % d)
            for d, r in sorted(out.items())]


def _weapons():
    """bfa_world has no weapon for anybody of this raid: no sword for Aggramar, no scythe for Argus. Reforged has them (item and its look
    in turn). A spawned creature takes them by its spawn row, a summoned one by itself."""
    mine, out = ",".join(map(str, sorted(_SPAWNED | set(SUMMONED)))), []
    held = {r[0] for r in _BFA.execute("SELECT CreatureID FROM creature_equip_template WHERE CreatureID IN (%s)" % mine)}
    rows = [r for r in _REF.execute("SELECT CreatureID, ItemID1, ItemID3, ItemID5 FROM creature_equip_template WHERE ID = 1 AND CreatureID IN (%s)" % mine)
            if r[0] not in held and any(r[1:])]
    unseen = (150764, 118289, 124529)              # no model in Legion: the sword of Aggramar is a part of his body
    rows = [r for r in rows if not any(i in unseen for i in r[1:])]
    for r in rows:
        out.append(("INSERT INTO creature_equip_template (entry, id, itemEntry1, itemEntry2, itemEntry3) VALUES (%d, 1, %d, %d, %d)" % tuple(r), "weapon of %d" % r[0]))
    out.append(("UPDATE creature SET equipment_id = 1 WHERE map = 1712 AND id IN (%s)" % ",".join(str(r[0]) for r in rows), "and in their hands"))
    return out


SOURCE_SLIPS = _templates() + _objects() + _reach() + _weapons() + [
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid = 122643", "the shadows of Varimathras are pictures the boss script shows"),
    ("UPDATE creature_template SET AIName = '' WHERE entry = 122643", "as above"),
    ("DELETE FROM gameobject WHERE map = 1712 AND id IN (276503, 277355)", "the chests come with the victory, one per difficulty"),
    ("UPDATE creature_template SET InhabitType = 4 WHERE entry IN (126989, 127213, 127763)", "birds, wasps and drakes above Eonar's garden"),
    ("DELETE FROM creature WHERE map = 1712 AND id IN (125717, 125930, 126426)", "unseen helpers of scripts we do not have, in the void")] + [
    ("DELETE FROM %s WHERE map = 1712 AND position_x > 2990 AND position_y < -9000" % t, "the ship Vindicaar, a place of its own on this map: no way leads there, and its traders sell for currencies of Argus") for t in ("creature", "gameobject")]
NO_CLICK = {122450: "nobody rides the Worldbreaker", 128289: "the beacon opens a list"}

# ---- d_rules.py ------------------------------------------------------------------------------------------------------
BOSSES = {122450: "Garothi Worldbreaker", 122477: "F'harg", 122135: "Shatug", 122367: "Admiral Svirax", 122369: "Chief Engineer Ishkar",
          122333: "General Erodus", 122104: "Portal Keeper Hasabel", 124158: "Imonar the Soulhunter", 122578: "Kin'garoth",
          122366: "Varimathras", 122467: "Asara, Mother of Night", 122468: "Noura, Mother of Flames", 122469: "Diima, Mother of Gloom",
          121975: "Aggramar", 124828: "Argus the Unmaker"}
# Legion's trash of a raid has 70 to 225 times a player's health and is fought by up to 30: a fifth of it is a fight of ten to
# thirty seconds for ten.
_TRASH = "a fifth of Legion's number: ten players, not thirty"
HEALTH = {}
for _r in _REF.execute("SELECT Entry, Name1, HpMulti, Classification FROM creature_template_wdb WHERE Entry IN (%s)" % ",".join(
        map(str, sorted(_SPAWNED | set(SUMMONED))))):
    if _r["Entry"] not in BOSSES and _r["HpMulti"] >= 20:
        HEALTH[_r["Entry"]] = (round(_r["HpMulti"] / 5, 2), _TRASH)
_TITANS = (125885, 125886, 125893, 126266, 126267, 126268)
HEALTH.update({e: (100, "a friend nobody fights") for e in _TITANS + (128169, 125682, 125683)})
LEVELLED = set()
JOURNAL = {1987: 122477, 1997: 122367, 2025: ("gameobject", 276503), 1986: 122467, 2031: ("gameobject", 277355)}
# Legion has no weapons in raids. (look, primary stat 3 agility / 4 strength / 5 intellect, (hit 31, critical 32, haste 36, expertise 37), name)
WEAPONS = {
    122450: [(141603, 4, (31, 32), "Piston of the Worldbreaker"), (124361, 3, (36, 32), "Demolisher's Longbow")],
    122477: [(141600, 3, (32, 36), "Fang of F'harg"), (128202, 3, (32, 37), "Shatug's Claw")],
    122367: [(139162, 4, (36, 32), "The Admiral's Command"), (139160, 5, (32, 36), "Ishkar's Field Staff")],
    122104: [(141602, 4, (32, 37), "Rift-Cleaver"), (152427, 5, (36, 32), "Kris of the Nexus")],
    276503: [(154500, 5, (36, 31), "Bough of the Life-Binder"), (128194, 3, (32, 36), "Bow of the Elunaria Watch")],
    124158: [(153506, 3, (32, 36), "The Soulhunter's Repeater"), (141599, 3, (36, 32), "Empowered Shock Lance")],
    122578: [(151524, 4, (31, 32), "Forging Hammer of Kin'garoth"), (124372, 5, (32, 36), "Reaver Ignition Rod")],
    122366: [(128095, 4, (32, 37), "Blade of Endless Torment"), (124364, 5, (36, 32), "Whisper of the Dreadlord")],
    122467: [(141595, 3, (32, 36), "Shivan Whirling Saber"), (128191, 5, (36, 32), "Diima's Edge of Frost")],
    121975: [(152094, 4, (36, 32), "Shard of Taeshalach"), (133471, 5, (32, 36), "Emberstaff of the Pantheon")],
    277355: [(153115, 3, (32, 36), "Scythe of the Unmaker"), (152341, 4, (32, 37), "Edge of Obliteration"),
             (152343, 5, (36, 32), "Staff of the Constellations"), (152338, 3, (36, 31), "Blade of the Constellar")]}

# ---- d_raid.py -------------------------------------------------------------------------------------------------------
INSTANCE_SCRIPT = "instance_antorus"
LOOT_OUT = {154172: "Aman'Thul's Vision, a legendary", 151968: "Shadow-Singed Fang: no stats at all in Legion, only an effect we do not have"}
TITLE = "Antorus, the Burning Throne"
PLAYER_HP_735 = 6000000
CREDIT = [(2076, 122450, "Garothi Worldbreaker"), (2074, 122477, "Felhounds of Sargeras"), (2070, 122367, "Antoran High Command"),
          (2064, 122104, "Portal Keeper Hasabel"), (2075, 122500, "The Defense of Eonar"), (2082, 124158, "Imonar the Soulhunter"),
          (2088, 122578, "Kin'garoth"), (2069, 122366, "Varimathras"), (2073, 122467, "The Coven of Shivarra"), (2063, 121975, "Aggramar"),
          (2092, 124828, "Argus the Unmaker")]
_POOL = "one pool of health for all of them"
SECONDS = {122450: (300, "first boss"), 122477: (320, _POOL), 122135: (320, _POOL), 122367: (330, _POOL), 122369: (330, _POOL),
           122333: (330, _POOL), 122104: (300, "three guards and the demons come on top"), 124158: (300, "two bridges come on top"),
           122578: (300, "he cannot be hurt while he builds"), 122366: (290, "no adds, and nobody stands far from him"), 122467: (330, _POOL), 122468: (330, _POOL),
           122469: (330, _POOL), 121975: (360, "two breaks with adds come on top"), 124828: (340, "seven Constellars and a minute of scenes come on top")}
_ADDS = {122773: (9, "the raid has 20 seconds to destroy one of the two"), 122778: (9, "as 122773"), 123398: (30, "the machine before the first boss"),
         122211: (22, "a guard of a gateway"), 122212: (22, "as 122211"), 122213: (22, "as 122211"), 122783: (1, "five to eight at a time"),
         123223: (5, "one of the five"), 123702: (3, "one of the five"), 122897: (2, "it holds one player"), 122890: (8, "two every time"),
         122718: (8, "two every time"), 123191: (1.5, "Eonar's waves"), 123451: (2, "Eonar's waves"), 123452: (5, "Eonar's waves"),
         123760: (7, "Eonar's waves"), 124207: (5, "Eonar's waves"), 123726: (6, "Eonar's waves"), 124227: (2, "Eonar's waves"),
         123906: (16, "one to three at a time"), 123921: (16, "as 123906"), 123929: (16, "as 123906"), 124164: (3, "one of four"),
         124166: (1.5, "one of eight"), 125837: (3.5, "one of four, within 25 seconds"), 123503: (0.3, "one of twenty"),
         123402: (30, "the strongest of the trash"), 122532: (2.3, "up to ten of them walk to him"), 121985: (12, "one of two, his breaks"), 127192: (12, "one of seven"), 127809: (3, "one of a few")}
SECONDS.update(_ADDS)
GRAVEYARD = (6161, "Antorus, the Burning Throne, arrival", (1712, -3412.46, 9527.83, 7.556))
UNCAPPED = {244583: "the raid shares it", 246706: "the raid shares it", 244033: "the raid shares it: Flame Rend", 244291: "a tank hit that asks for a swap",
            251571: "the raid has to leave the one who carries it"}

# ---- d_import.py -----------------------------------------------------------------------------------------------------
_OWN = 0x100 | 0x200                      # nobody's fight: neither players nor creatures
TEMPLATE = {e: {"unit_flags": (_OWN, "the army of the Light stands at its post and does not take part")} for e in (
    124777, 124778, 124782, 124785, 125476, 125478, 125480, 127256, 127856, 127963, 128589, 129617, 129896, 129897, 126575)}
_TALK = "a click opens the list of the places that are reached"
TEMPLATE.update({e: {"npcflag": (1, _TALK)} for e in (125720, 128303, 128304, 128289)})
TEMPLATE.update({e: {"faction": (35, "the Titans help; the dump has a faction of Legion's war")} for e in _TITANS})
TEMPLATE.update({e: {"flags_extra": (21 if e == 122450 else 1, "its death locks the raid for the week")} for e in BOSSES})
# 0x200 (NO_MOVE_FLAGS_UPDATE): the core takes a creature without a flight of its own down again at its next step (Creature::UpdateMovementFlags)
TEMPLATE[124158] = {"flags_extra": (0x201, "Imonar: his death locks the raid for the week; between the platforms the script says when he flies")}
TEMPLATE[124227] = {"flags_extra": (0x200, "Volant Kerapteron: the only invader on the way through the air (LANE_AIR), its script lets it fly")}
TEMPLATE[122450]["npcflag"] = (0, "nobody rides it")
GO_TEMPLATE = {}

# ---- legion_visuals.py: {spell: (Legion's visual, why)} where its own is nothing 3.3.5 can show (the way of 1492.py) ----------
LOOK_OF = {
    257197: (67618, "Charged Blasts: the aim over the head that Garothi's Decimation has; else nobody sees whom the ship aims at"),
    244742: (67280, "Acid Cloud: Legion's area takes the look of 244838, the pool of slime"),
    248048: (44696, "Purging Protocol: a coloured screen in Legion; here burning fel ground as wide as the chamber"),
    248290: (66981, "Death Fog: painted ground (a decal) in Legion; here the dark ground of Varimathras' fissure, five yards"),
    248365: (42234, "Fel Wake: painted ground in Legion; here burning fel ground, four yards"),
    249970: (69906, "Surging Fel: the look of 246655, which Legion's own area has; its beam cannot be shown"),
    256457: (71026, "Cone of Death: the look of its cast, 248165"),
    257296: (72086, "Tortured Rage: the last of its five rows is empty")}
# {spell: ({moment without a column here: the one it goes to}, {moment: [(model, attachment, scale)] added}, why)}. All kits that share a
# moment become one: 3.3.5 has room for a single kit there and the tool keeps the first one.
_CAST, _STATE, _LAND = (3, 13, 1), (7, 8, 2), (5, 13, 3)
JOIN = {
    248789: ({}, {_STATE: [("spells/7fx_eonar_spearofdoom_state.m2", 19, 1.0)]}, "Spear of Doom: the column of light instead of the beam from the sky"),
    244825: ({(1, 13, 1): _CAST}, {}, "Desolate Path: the fire in the maw"),
    244899: ({(1, 13, 1): _CAST}, {}, "Fiery Strike"),
    245040: ({(3, 13, 3): _LAND}, {}, "Corrupt: the burst where it lands"),
    # Not taken: 256542 Reap Soul (the pull before it) and 257619 (Eonar's light): scenery of more than 50,000 points over the whole room.
    256894: ({}, {_STATE: [("spells/7fx_deathtitan_constellar_cosmicray_precast.m2", 19, 1.0)]}, "Cosmic Ray: the ray before it burns, which 252729 draws on its caster"),
    244094: ({(8, 8, 2): (8, 13, 2)}, {}, "Necrotic Embrace: the burst at the end"),
    257921: ({(11, 12, 1): (11, 12, 2)}, {}, "Fel Torch"),
    **{s: ({}, {}, "two kits at one moment") for s in (243984, 244607, 244689, 244709, 244849, 246634, 247923, 249224, 249252, 249793, 250333, 250334, 250335)}}
_WAGO = "K:/tmp/legion_step0/wago_735/"


def _look_of():
    folder, key = _STAGE + "/visuals/wago_735", repr((sorted(LOOK_OF.items()), sorted((s, str(j)) for s, j in JOIN.items())))
    if not os.path.isdir(folder) or (os.path.exists(folder + "/look_of.key") and open(folder + "/look_of.key").read() == key):
        return

    def read(t):
        with open(_WAGO + t + ".csv", encoding="utf-8-sig", newline="") as fh:
            rows = list(csv.reader(fh))
        return rows, {n: i for i, n in enumerate(rows[0])}

    def write(t, rows):
        with open("%s/%s.csv" % (folder, t), "w", encoding="utf-8", newline="") as fh:
            csv.writer(fh, lineterminator="\n").writerows(rows)

    def made(c, **v):
        return [str(v.get(n, 0)) for n in c]

    xs, x = read("SpellXSpellVisual")
    vs, v = read("SpellVisual")
    es, e = read("SpellVisualEvent")
    ks, k = read("SpellVisualKit")
    fs, f = read("SpellVisualKitEffect")
    ats, a = read("SpellVisualKitModelAttach")
    ns, n = read("SpellVisualEffectName")
    own = iter(range(118900, 119000))                      # the end of this raid's number block (d_setup.py D_BLOCK)
    high = iter(range(90000000, 99999999))                 # rows nobody but the converter sees
    assert not {str(i) for i in range(118900, 119000)} & ({r[v["ID"]] for r in vs} | {r[k["ID"]] for r in ks} | {r[a["ID"]] for r in ats})
    first = {}
    for r in xs[1:]:
        if r[x["SpellVisualID"]] != "0":
            first.setdefault(int(r[x["SpellID"]]), r[x["SpellVisualID"]])
    goes = {s: str(w) for s, (w, _w) in LOOK_OF.items()}
    slot = {(7, 8, 1): _STATE, (7, 8, 4): _STATE, (6, 13, 4): (6, 13, 2)}                                  # one column each here
    for s, (move, add, _w) in sorted(JOIN.items()):
        old, new = goes.get(s) or first.get(s, "0"), str(next(own))
        goes[s] = new
        row = list(next((r for r in vs if r[v["ID"]] == old), None) or made(v, MissileAttachment=-1, MissileDestinationAttachment=-1))
        row[v["ID"]] = new
        vs.append(row)
        at = {}
        for r in es[1:]:
            if r[e["SpellVisualID"]] == old:
                m = tuple(int(r[e[c]]) for c in ("StartEvent", "EndEvent", "TargetType"))
                m = move.get(m, m)
                at.setdefault(slot.get(m, m), []).append(r[e["SpellVisualKitID"]])
        for m in add:
            at.setdefault(m, [])
        for m, kits in sorted(at.items()):
            kits = list(dict.fromkeys(kits))
            if len(kits) == 1 and m not in add:
                kit = kits[0]
            else:
                kit = str(next(own))
                base = next((r for r in ks if kits and r[k["ID"]] == kits[0]), None)
                ks.append([kit] + base[1:] if base else made(k, ID=kit))
                for r in [r for r in fs if r[f["ParentSpellVisualKitID"]] in kits]:
                    fs.append(made(f, ID=next(high), EffectType=r[f["EffectType"]], Effect=r[f["Effect"]], ParentSpellVisualKitID=kit))
                for model, place, size in add.get(m, ()):
                    i, file = str(next(own)), _file_id(model)
                    name = next(r[n["ID"]] for r in ns if r[n["ModelFileDataID"]] == file and float(r[n["Scale"]]) == 1.0)
                    ats.append(made(a, ID=i, SpellVisualEffectNameID=name, AttachmentID=place, Scale=size, StartAnimID=-1, AnimID=-1, EndAnimID=-1,
                                    ParentSpellVisualKitID=kit))
                    fs.append(made(f, ID=next(high), EffectType=2, Effect=i, ParentSpellVisualKitID=kit))
            es.append(made(e, ID=next(high), StartEvent=m[0], EndEvent=m[1], TargetType=m[2], SpellVisualKitID=kit, SpellVisualID=new))
    have = set()
    for r in xs[1:]:
        s = int(r[x["SpellID"]])
        if s in goes:
            r[x["SpellVisualID"]] = goes[s]
            have.add(s)
    for s in sorted(set(goes) - have):
        xs.append(made(x, SpellVisualID=goes[s], ID=next(high), Probability=1, SpellID=s))
    for t, rows in (("SpellXSpellVisual", xs), ("SpellVisual", vs), ("SpellVisualEvent", es), ("SpellVisualKit", ks), ("SpellVisualKitEffect", fs),
                    ("SpellVisualKitModelAttach", ats)):
        write(t, rows)
    with open(folder + "/look_of.key", "w") as fh:
        fh.write(key)


def _file_id(model):
    with open("K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv", encoding="utf-8") as fh:
        return next(line.split(";", 1)[0] for line in fh if line.rstrip("\n").lower().endswith(";" + model))


_look_of()

# ---- d_setup.py / d_spell_fix.py: Legion's area triggers -------------------------------------------------------------
# "// look" behind a spell in the C++: only its picture is wanted, on a helper that stands there or on somebody's back.
_MARK, _FAR = "the look of a zone the boss script watches", {"Effect": 6, "EffectAura": 4, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0,
                                                            "EffectMiscValue_0": 0, "EffectMiscValue_1": 0, "EffectTriggerSpell": 0,
                                                            "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_QUIET = {"EffectAura": 4, "EffectMiscValue_0": 0}         # the same targets and points, but no more damage from one kind of blow
_THROWN = {"Effect": 3, "EffectTriggerSpell": 0}           # a missile that brings nothing: the script does what happens where it lands
# Targets "by entry" (7, 8, 38, 46) need a condition row in Legion; without one the core takes everybody, players too, or the nearest one.
_ENTRY, _OWN_SIDE = "who is meant stood in a condition we do not have", {"ImplicitTarget_0": 22, "ImplicitTarget_1": 30}
WORN, GROUND = {}, {}
_S, _SCREEN = "the script does the rest", "a coloured screen our tables do not have"
SPELL_FIX = {
    # Aggramar
    244291: (_S, {2: _QUIET}), 244894: ("three effects are enough", {3: None}), 244912: (_S, {1: _QUIET}), 245994: ("the script does the damage", {0: {"EffectAura": 4, "EffectTriggerSpell": 0}}),
    245056: ("the script calls the ember", {0: _THROWN}),
    # High Command
    254771: (_ENTRY, {0: _OWN_SIDE, 1: _OWN_SIDE, 2: _OWN_SIDE}),
    245159: ("the script lays the mine", {0: _THROWN}),
    # Argus
    255935: (_ENTRY, {0: _OWN_SIDE}), 257298: ("lands where the script says, and the script does the damage", {0: {**_THROWN, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}),
    248376: (_S, {0: _FAR}), 248396: ("the script says whom it hits", {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0, "EffectRadiusIndex_1": 0}, 1: None}),
    248499: ("spell_antorus_blow adds the percent up", {2: _QUIET}), 258039: ("as 248499", {2: _QUIET}), 250669: (_SCREEN, {1: None}),
    251570: (_SCREEN, {1: None}), 255648: ("only the cloud", {1: None}), 255199: ("without the area", {1: None}),
    253901: ("ratings of Legion are far too much here: 5 percent haste, 5 percent damage", {
        0: {"Effect": 6, "EffectAura": 193, "EffectMiscValue_0": 0, "EffectBasePoints": 5}, 1: {"EffectAura": 79, "EffectMiscValue_0": 127, "EffectBasePoints": 5}}),
    253903: ("as 253901: 5 percent critical strikes, 5 percent damage", {
        0: {"Effect": 6, "EffectAura": 290, "EffectMiscValue_0": 0, "EffectBasePoints": 5}, 1: {"EffectAura": 79, "EffectMiscValue_0": 127, "EffectBasePoints": 5}}),
    255478: ("300 percent swing damage does not exist here: twice the physical damage", {1: {"EffectAura": 79, "EffectMiscValue_0": 1, "EffectBasePoints": 100}}),
    255496: ("as 255478", {0: {"EffectAura": 79, "EffectMiscValue_0": 1, "EffectBasePoints": 100}}),
    256899: ("slower, not faster", {1: {"EffectBasePoints": -40}}),
    257215: ("15 percent more damage, speed and healing", {0: {"EffectAura": 136, "EffectMiscValue_0": 127}, 3: None, 4: None, 5: None}),
    258826: ("a soul has no hands and no voice", {0: {"EffectAura": 60, "EffectMiscValue_0": 0, "EffectBasePoints": 0}}),
    # Coven
    **{s: (_ENTRY, {0: _FAR}) for s in (249793, 250333, 250334, 250335)},
    244899: ("spell_antorus_blow adds the percent up", {0: _QUIET}), 245518: ("slower", {0: {"EffectBasePoints": -10}}), 253697: ("slower", {0: {"EffectBasePoints": -85}}),
    245629: ("the script makes the saber", {0: None}), 245671: (_S, {0: _FAR}), 250095: (_S, {0: _FAR, 1: None}), 253020: (_SCREEN, {0: None}), 253650: (_S, {1: None}),
    # Eonar
    246305: (_ENTRY, {0: {**_THROWN, "ImplicitTarget_0": 25}}),
    246748: ("only the cloak against areas and its look", {2: None}), 246951: ("only the landing", {1: None, 2: None, 4: None}), 246959: ("only the landing", {1: None, 2: None}),
    248365: (_S, {1: None}), 248789: (_S, {0: _FAR}), 248795: (_SCREEN, {1: None}), 250048: (_S, {2: None}), 254769: ("it is no shield", {0: _FAR}),
    246310: ("Eonar's health is the script's", {0: _THROWN}),
    # Felhounds
    254429: ("the look belongs on the one who is marked", {0: {"ImplicitTarget_0": 25}}),
    244056: ("the script knows their energy", {2: None, 3: None, 4: None}), 244057: ("as 244056", {2: None, 3: None, 4: None}), 244072: (_S, {3: None}), 244091: (_S, {1: None}),
    244767: (_S, {2: None}), 244768: (_S, {1: None}), 245098: (_S, {2: None}), 251445: (_S, {2: None}), 246057: (_S, {1: None}),
    # Garothi
    245237: ("it makes the machine stronger, not the raid", {1: None}),
    244449: ("it kills nobody at once", {2: None}),
    # Imonar
    247367: (_S, {1: None, 3: None}), 250255: (_S, {1: None}), 247376: (_S, {0: _FAR, 1: None}), 248068: (_S, {0: _FAR}), 247381: ("the script lays the grenade", {0: _THROWN}),
    247939: (_S, {2: None}), 248233: ("the script counts the waves", {0: _FAR}), 250135: ("as 248233", {0: _FAR}), 250006: (_S, {0: _FAR, 1: None}),
    # Kin'garoth
    248375: ("254900 comes with the same blow: both hit the whole room now (target B's radius), nobody shall be hit twice", {1: None}),
    246504: ("a spell that casts itself", {0: None}), 246516: (_S, {3: None}), 246657: (_S, {1: None}), 246692: (_S, {1: None}), 246706: (_S, {1: None}),
    246754: ("the script lays the bomb", {0: _THROWN}), 246833: (_S, {1: None}), 248048: (_S, {1: None, 2: None, 3: None}), 254919: (_S, {1: _QUIET}), 254926: (_S, {1: None}),
    258021: (_SCREEN, {1: None}),
    # Hasabel
    **{s: (_ENTRY, {0: {"ImplicitTarget_0": 25}}) for s in (257939, 257941, 257942)},
    243983: ("the script makes the world that falls", {0: _FAR, 1: None}), 244677: ("the script opens the rift", {0: _THROWN}), 244709: (_S, {1: _QUIET}),
    254176: ("trash: 83 percent of a player's health with every lash", {0: {"EffectBasePoints": 2700000}}),
    # Trash: Tarneth, the Clubfist Beastlord (his beasts only grow), a Daughter of Eonar
    249303: (_ENTRY, {0: {"ImplicitTarget_1": 16}}), 251636: (_ENTRY, {0: _OWN_SIDE, 1: None}), 253438: (_ENTRY, {0: _FAR}),
    # Varimathras
    244042: ("the script picks the prey", {0: {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0}}),
    243961: ("no healing, three times the swings; the tables hold only three effects", {
        0: {"EffectAura": 301, "EffectMiscValue_0": 127, "EffectBasePoints": 9999999}, 1: {"EffectAura": 87, "EffectMiscValue_0": 1, "EffectBasePoints": 200},
        2: None, 3: None, 4: None}), 243977: ("slower", {1: {"EffectBasePoints": -40}}), 244005: (_SCREEN, {1: None})}
SPELL_FIX = {_s: {"why": _w, "effects": _e, "all_difficulties": True} for _s, (_w, _e) in SPELL_FIX.items() if _e}


def _worn():
    """The looks that Legion shows with an area of its own (effect 179, aura 395)."""
    import csv
    area = {}
    with open("K:/tmp/legion_step0/wago_735/SpellEffect.csv", encoding="utf-8-sig", newline="") as fh:
        for r in csv.DictReader(fh):
            if r["Effect"] == "179" or r["EffectAura"] == "395":
                area[int(r["SpellID"])] = _MARK
    return {s: area[s] for s in sorted(_LOOKS | {244664, 244742, 254429}) if s in area}


WORN.update(_worn())
WORN.update({249970: _MARK, 248048: _MARK})                # the look they borrow (LOOK_OF) is one of an area
