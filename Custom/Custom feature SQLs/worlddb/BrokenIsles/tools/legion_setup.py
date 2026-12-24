#!/usr/bin/env python3
"""Broken Isles port: Pandaria's import tools, pointed at the Legion data. Import this module FIRST; it writes nothing.

    import legion_setup as LS       # then LS.PC, LS.IC, LS.PS, LS.PB, LS.G are the patched Pandaria modules

Why. Pandaria's importer (worlddb/Pandaria/tools: import_common, pandaria_sources, pandaria_band, gen_pandaria_import)
carries every rule its twenty test rounds paid for. The Legion sources are converted once into that importer's source
layout (build_legion548.py -> legion548.sqlite), so the importer itself is used as it is. Its files are NOT edited:
Pandaria is still being finished with them. What differs for Legion is set here, at run time:
  * constants: map, zones, id blocks, source name, build, output folders (they must be set before the other modules are
    imported, because those compute from them);
  * the source: every query on `legion`.table goes to the local SQLite file, every other one to the live world
    database (SELECT only);
  * dialect: Legion's SmartAI actions, event flags, dynamic flags and creature extra flags are TrinityCore 7.x ones;
  * tables of hand-made Pandaria repairs are emptied; Legion's own go into legion_fixes.py;
  * the level bands 230-255.

Id blocks (checked free in acore_world on 2026-12-23):
  creature and gameobject guids   5,716,000-5,719,999 hand-placed, 5,720,001-5,829,999 imported, 5,830,001-5,899,999 extra
  waypoint paths                  guid * 10
  pools                           90,001 + 600 per zone
  creature clones, foreign ids    5,000,000 + 150,000 per zone + entry
  world drop references           880,230-880,255 and 880,730-880,755
  creature / object displays      880,001 up (only for looks whose id we use for another model)
  world maps                      1225-1236
"""
import csv
import json
import os
import sqlite3
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
PANDARIA_TOOLS = os.path.abspath(os.path.join(HERE, "..", "..", "Pandaria", "tools"))
for p in (PANDARIA_TOOLS, HERE):
    if p not in sys.path:
        sys.path.insert(0, p)
import legion_applied as LA  # noqa: E402
import legion_common as LC  # noqa: E402
import legion_zones as LZ  # noqa: E402
import pandaria_common as PC  # noqa: E402

STAGE = LC.STAGE
SQLITE = STAGE + "/db/legion548.sqlite"
OUT = STAGE + "/out"
SQL_DIR = STAGE + "/sql"
WAGO = LC.WAGO
TOOL = "Custom/Custom feature SQLs/worlddb/BrokenIsles/tools/gen_legion_import.py"
ZONE_DIR = LZ.FOLDER

# ---- constants of pandaria_common ----------------------------------------------------------------------------------
PC.SRC, PC.MAP, PC.OUT_DIR = "legion", LC.MAP, OUT
PC.ZONES = [(z, name, z, lo, hi) for z, (name, lo, hi) in LC.ZONES.items()]
PC.ZONE_IDS = [z[0] for z in PC.ZONES]
# (only sorts the zones: a spell two zones name belongs to the first in release order, highest quest level)
PC.MOP_LEVELS = {z: (98 + n, 113 if z == 7637 else 110) for n, z in enumerate(PC.ZONE_IDS)}
# areas with their own zone id in Legion that belong to a zone's story here: the isles in front of the Eye of Azshara,
# Thunder Totem, the Dreamgrove
PC.ZONE_ALIAS = {7578: 7334, 7731: 7503, 7846: 7558}
PC.INSTANCES = {m: (v[0], v[1], v[3]) for m, v in LC.INSTANCES.items()}
PC.GUID_LO, PC.GUID_HI = 5716000, 5899999
PC.HAND_GUID_LO, PC.HAND_GUID_HI = 5716000, 5719999
PC.HEALER_GUID_LO, PC.HEALER_GUID_HI = 5716000, 5716199
PC.GUID_OFF, PC.EXTRA_GUID_LO, PC.EXTRA_GUID_HI = 5720000, 5830001, 5899999
PC.PATH_MUL = 10
PC.POOL_LO, PC.POOL_HI, PC.POOL_PER_ZONE = 90001, 93000, 600
PC.CLONE_LO, PC.CLONE_STEP = 5000000, 150000
PC.PHASE_BITS = {}
for _name in ("SKIP_SPAWN_ENTRIES", "SKIP_SPAWN_ENTRIES_ZONE", "SKIP_GO_SPAWNS", "SKIP_CREATURE_SPAWNS", "EXTRA_TEMPLATES",
              "EXTRA_GO_TEMPLATES", "SAME_THING", "FOREIGN_ENTRIES", "ARRIVAL"):
    getattr(PC, _name).clear()
PC.SKIP_SPAWN_ENTRIES[6491] = "spirit healers come with the graveyards"
if "summons" not in os.environ.get("LEGION_WITHOUT_STAGED", ""):
    for _z in PC.ZONE_IDS:                   # legion_spells.py: creatures and objects the staged spells summon
        _p = "%s/summons_%d.json" % (OUT, _z)
        if os.path.exists(_p):
            with open(_p, encoding="utf-8") as _fh:
                _got = json.load(_fh)
            PC.EXTRA_TEMPLATES[_z] = {int(e): why for e, why in _got["c"].items()}
            PC.EXTRA_GO_TEMPLATES[_z] = {int(e): ("legion", why) for e, why in _got["g"].items()}
PC.JSON_ZONE = {d: z for z, d in ZONE_DIR.items()}
PC.PORTED_JSON = LZ.scripts(OUT + "/ported_scripts.json")

import import_common as IC  # noqa: E402

# ---- queries: `legion`.* -> SQLite, all else -> the live world database ----------------------------------------------
_live_q = IC.q
_lite = sqlite3.connect("file:%s?mode=ro" % SQLITE, uri=True)
_lite.row_factory = lambda cur, row: {d[0]: v for d, v in zip(cur.description, row)}


BEFORE = {"db": None}                        # the staged SQL of the zones that go live before the one at work


def applied_before(zone, db):
    """From now on the earlier zones' staged rows answer together with acore_world; returns the key of their state."""
    cols = {}

    def columns(t):
        if t not in cols:
            cols[t] = [r["c"] for r in _live_q(db, "SELECT COLUMN_NAME c FROM information_schema.COLUMNS WHERE TABLE_SCHEMA = "
                                             "'acore_world' AND TABLE_NAME = '%s' ORDER BY ORDINAL_POSITION" % t)]
            assert cols[t], "no table acore_world.%s" % t
        return cols[t]

    BEFORE["db"] = LA.Applied(zone, columns)
    return BEFORE["db"].key


def q(db, sql, args=None):
    if "`legion`." not in sql:
        head = sql.lstrip()[:6].upper()
        assert head in ("SELECT", "SHOW C"), "only reads: %s" % sql[:80]
        live = _live_q(db, sql, args)
        if BEFORE["db"] is None or "acore_world" not in sql:
            return live
        if "spells" in NO_STAGED and "acore_world.spell_dbc" in sql:
            return live                      # the stage's one spell file holds the last run's rows of every zone, this one's too
        assert not args, sql[:120]
        return LA.join(sql, live, BEFORE["db"].ask(sql))
    assert "acore_world" not in sql, sql
    sql = sql.replace("`legion`.", "")
    if args:
        sql = sql.replace("%s", "?").replace("%%", "%")
    return _lite.execute(sql, tuple(args or ())).fetchall()


IC.q = q
IC.GUID_CAP = 16777215

import pandaria_sources as PS  # noqa: E402

# ---- source dialect -------------------------------------------------------------------------------------------------
PS.TAG, PS.VB = "735", 26972
PS.SCHEMA_VERSION = "legion-%d" % int(os.path.getmtime(SQLITE))
PS.GOSSIP_TYPE.clear()                       # 16-19 are TrinityCore's, the same as here; 20 = transmogrifier
PS.GOSSIP_TYPE_DROP.clear()
PS.GOSSIP_TYPE_DROP.update({20: "TRANSMOGRIFIER", 21: "TRANSMOG"})


def event_flags(f):
    """TrinityCore's event flags are AzerothCore's: once 0x1, difficulties 0x2-0x10, debug 0x80, keep 0x100, charmed 0x200."""
    f = IC.I(f)
    return f & 0x39F, False, f & ~0x39F


def dynamic_flags(v):
    """UNIT_DYNFLAG of 7.x -> 3.3.5: lootable, track and tapped moved up two bits, special info and dead one."""
    v = IC.I(v)
    return (v >> 2) & 0x7 | (v >> 1) & 0x30


def flags_extra(v):
    """Only bits both cores share; map 1220 uses civilian 0x2 and trigger 0x80."""
    return IC.I(v) & (0x1 | 0x2 | 0x4 | 0x8 | 0x10 | 0x20 | 0x40 | 0x80 | 0x100)


def model_weights(db, displays):
    """{(entry, display): weight} where it is not 1, from the source's own creature_template_model (table model_weight)."""
    out = {}
    many = {int(e): [int(d) for d in ds] for e, ds in displays.items() if len(set(ds)) > 1}
    got = {(r["entry"], r["display"]): r["probability"] for r in IC.rows_in(db, "legion", "model_weight", "entry", many)}
    for e, ds in many.items():
        w = {d: float(got.get((e, d), 1.0)) for d in ds}
        if sum(w.values()) > 0 and len(set(w.values())) > 1:
            out.update({(e, d): int(v) if v == int(v) else v for d, v in w.items() if v != 1})
    return out


PS.event_flags, PS.dynamic_flags, PS.flags_extra, PS.model_weights = event_flags, dynamic_flags, flags_extra, model_weights
PS.area_retag = lambda: {}                   # no area id of map 1220 is taken by one of ours (checked 2026-12-23)
PS.phase_data = lambda db, zones, report=None, stats=None: {"phase_definitions": [], "phase_conditions": [], "spell_phase": []}

NOT_HERE = "no such action on 3.3.5"
PS.ACT_DROP.clear()                          # 200 and up are Reforged's numbers in both databases (legion_merge.py)
PS.ACT_DROP.update({
    16: "action 16 cast by quest: not supported here", 27: "action 27 PLAY_SPELL_VISUAL_KIT: " + NOT_HERE,
    44: "action 44 SET_INGAME_PHASE_ID: phase ids (the phase layer does it)",
    119: "action 119 SET_CAN_FLY: not supported here", 120: "action 120 REMOVE_AURAS_BY_TYPE: not supported here",
    128: "action 128 PLAY_ANIMKIT: no anim kits", 129: "action 129 SCENE_PLAY: no scenes", 130: "action 130 SCENE_CANCEL: no scenes",
    131: "action 131 SPAWN_SPAWNGROUP: not used here", 132: "action 132 DESPAWN_SPAWNGROUP: not used here",
    137: "action 137 PLAY_SPELL_VISUAL_KIT: " + NOT_HERE, 138: "action 138 FORCE_COMPLETE_QUEST: " + NOT_HERE,
    139: "action 139 SAY by broadcast text: " + NOT_HERE, 140: "scenario action", 141: "scenario action",
    1063: "action 63 STORE_VARIABLE_DECIMAL: " + NOT_HERE, 1142: "scenario action",
    201: "action 201 boss announce: " + NOT_HERE, 202: "action 202 MOVE_Z: " + NOT_HERE,
    203: "action 203 set instance lock: " + NOT_HERE, 204: "action 204 SET_SCENARIO_ID: no scenarios",
    205: "action 205 UPDATE_ACHIEVEMENT_CRITERIA: " + NOT_HERE,
    206: "action 206 conversation: no speaker near its script (see build548.txt)",
    207: "action 207 personal visibility: everybody sees the summon here", 208: "action 208 SUMMON_AREATRIGGER: " + NOT_HERE,
    209: "action 209 JOIN_LFG: " + NOT_HERE, 210: "action 210 CAST_CUSTOM: " + NOT_HERE,
    211: "action 211 CLEAR_QUEST: " + NOT_HERE, 212: "action 212 SUMMON_SCENE: no scenes",
    213: "action 213 UNLEARN_SPELL: " + NOT_HERE, 214: "action 214 LEARN_SPELL: " + NOT_HERE,
    215: "action 215 MOD_CURRENCY: " + NOT_HERE, 216: "action 216 CIRCLE_PATH: " + NOT_HERE,
    217: "action 217 SET_OVERRIDE_ZONE_LIGHT: " + NOT_HERE, 219: "action 219 IGNORE_PATHFINDING: " + NOT_HERE,
    221: "action 221 START_TIMED_ACHIEVEMENT: " + NOT_HERE, 222: "action 222 SEND_GO_VISUAL_ID: " + NOT_HERE,
    1005: "action 1005 ENTER_LFG_QUEUE: " + NOT_HERE})
PS.ACT_SAME = (PS.ACT_SAME | {46, 63, 114, 118, 121, 123, 124, 126, 136, 142}) - set(PS.ACT_DROP)
SCENE_EVENTS = {78: "SCENE_START", 79: "SCENE_TRIGGER", 80: "SCENE_CANCEL", 81: "SCENE_COMPLETE"}


class LegionSmart(PS.SmartConverter):
    """The converted smart_scripts rows -> ours: what differs from the 5.4.8 dialect, then Pandaria's converter."""

    def add(self, s):
        ev = IC.I(s["event_type"])
        if ev in SCENE_EVENTS:               # Pandaria's converter reads 78 as another event
            self.stats["read"] += 1
            self.stats["dropped"]["event %d %s: no scenes" % (ev, SCENE_EVENTS[ev])] += 1
            self.dropped[(IC.I(s["entryorguid"]), IC.I(s["source_type"]), IC.I(s["id"]))] = None
            return None
        return super().add(s)


PS.SmartConverter = LegionSmart

import pandaria_band as PB  # noqa: E402
import legion_band  # noqa: E402

legion_band.apply(PB)

import gen_pandaria_import as G  # noqa: E402

# ---- gen_pandaria_import: folders, empty repair tables, nodes ---------------------------------------------------------
G.TOOL, G.ZONE_DIR, G.PANDARIA_DIR = TOOL, ZONE_DIR, SQL_DIR
G.LADDER_FILE = os.path.join(SQL_DIR, "04_band_ladder.sql")
G.PORTED_SCRIPTS = PC.PORTED_JSON
G.PORTED_CPP_DIR = os.path.join(STAGE, "cpp", "BrokenIsles")
os.makedirs(G.PORTED_CPP_DIR, exist_ok=True)
G.TERRAIN_STAGE_MAPS = "K:/tmp/legion_step1/terrain/server/maps"     # one terrain for all stages
G.MOP_FACTION_TEMPLATE = WAGO + "/FactionTemplate.csv"
for _name in ("ARRIVAL_TEXT", "ARRIVAL_GATED_EVENTS", "SCRIPT_SPAWN_RULE", "DC_MOUNTS", "TEMPLATE_FIXES", "INTERACT_EXTRA",
              "SMART_EXTRA", "QUEST_ENDERS_EXTRA", "QUEST_STARTERS_EXTRA", "QUEST_SPELL_DROP", "QUEST_REL_DROP",
              "QUEST_ADDON_FIX", "SPAWN_ENTRY_SWAP", "GOSSIP_MENU_FIX", "GOSSIP_TEXT_FIX", "DISPLAY_STANDIN", "SMART_FIXES",
              "MENU_NEW", "SMART_ADD", "LINK_EXTRA", "COND_EXTRA", "BREADCRUMBS", "CHAIN_FIXES", "QUEST_HOLD",
              "ARRIVAL_FALLBACK_SMART", "PHASE_RULES", "PHASE_BIT_MAP", "GO_TEMPLATE_FIXES", "GOSSIP_OPTIONS_EXTRA",
              "SMART_MORE", "HAND_SPAWNS", "HAND_GO_SPAWNS", "PHASE_ONE_ENTRIES", "HEALTH_FIXES", "LOOT_EXTRA", "MOP_NODE",
              "GROUP_PRIORITY", "POI_WMA"):
    getattr(G, _name).clear()
G.COND_BY_ENTRY = tuple(sorted(set(G.COND_BY_ENTRY) | {30}))     # 30 object visibility: the owner is SourceEntry
G.QUESTIE_ORDER_ZONES = set()
G.QUESTIE_CRUMBS = ""
G.WORLD_DROP_GEAR = ()
G.SKIP_TYPES[14] = "wild battle pet (pet battles are not planned)"
# Legion's nodes, by entry; each point holds one node of our phase 8 set (rich Kul Tiran ore, the zone's herb)
G.MOP_NODE.update(LC.NODES)
G.GROUP_PRIORITY.update({"ore": ["felslate", "leystone"],
                         "herb": ["felwort", "starlight", "fjarnskaggl", "foxflower", "dreamleaf", "aethril"]})
G.CYCLES.update({
    ("kultiran", "leystone"): {"rich_monelite": 9, "rich_storm_silver": 8, "rich_platinum": 3},
    ("kultiran", "felslate"): {"rich_platinum": 14, "rich_storm_silver": 6},
    ("kultiran", "aethril"): {"riverbud": 14, "star_moss": 6}, ("kultiran", "dreamleaf"): {"star_moss": 14, "sea_stalks": 6},
    ("kultiran", "foxflower"): {"winters_kiss": 14, "akundas_bite": 6},
    ("kultiran", "fjarnskaggl"): {"sirens_sting": 14, "winters_kiss": 6},
    ("kultiran", "starlight"): {"akundas_bite": 12, "riverbud": 8}, ("kultiran", "felwort"): {"anchor_weed": 8, "sirens_sting": 12}})

# ---- world maps: Legion's ids 1007-1033 are ours for other maps, so the rows get fresh ids -----------------------------
WMA_IDS = {1007: 1225, 1014: 1226, 1015: 1227, 1017: 1228, 1018: 1229, 1021: 1230, 1024: 1231, 1033: 1232, 1096: 1236}
G.POI_WMA.update(WMA_IDS)
if WMA_IDS:                                     # Legion's maps of a part of a zone: the client never opens such a map by itself,
    G.POI_WMA.update({1072: 1231, 1080: 1231, 1077: 1229})       # so their quest areas go to the zone's map


def wma_rows():
    """{our id: Legion's WorldMapArea row} of the maps the port brings."""
    return {WMA_IDS[int(r["ID"])]: r for r in LC.wago("WorldMapArea") if int(r["ID"]) in WMA_IDS}


_wma = G.world_map_areas


def world_map_areas(dbc_dir=None):
    out = _wma(dbc_dir)
    for i, r in wma_rows().items():
        assert i not in out or out[i][0] == PC.MAP, "world map id %d is taken: %s" % (i, out[i])
        out[i] = (PC.MAP, int(r["AreaID"]), *(float(r[c]) for c in ("LocLeft", "LocRight", "LocTop", "LocBottom")))
    return out


G.world_map_areas = world_map_areas

# ---- spell effects: wago's column name -> the name the importer reads --------------------------------------------------
_eff = OUT + "/SpellEffect_735.csv"
if not os.path.exists(_eff):
    with open(WAGO + "/SpellEffect.csv", encoding="utf-8-sig", newline="") as src, \
            open(_eff + ".tmp", "w", encoding="utf-8", newline="") as dst:
        w = csv.writer(dst)
        w.writerow(["SpellID", "DifficultyID", "Effect", "EffectMiscValue[0]", "EffectTriggerSpell"])
        for r in csv.DictReader(src):
            w.writerow([r["SpellID"], r["DifficultyID"], r["Effect"], r["EffectMiscValue_0"], r["EffectTriggerSpell"]])
    os.replace(_eff + ".tmp", _eff)
G.MOP_SPELL_EFFECT = _eff

# ---- rows this port will add to the client tables: the importer may use them before they are in the server's files -------
STAGED = OUT + "/staged_ids.json"            # {dbc key of import_common.DBC_NAMES: [ids]}, written by the later steps
NO_STAGED = set(os.environ.get("LEGION_WITHOUT_STAGED", "").split(","))     # "spells": list every need again
_dbc_sets = IC.dbc_sets
# Rows of ours that legion_client_release.py has already put into the shared tables: {table: ids}. A run that lists every need again must
# not take them for old ones, or nobody ports what they summon (12-24: 260 summoned creatures were lost that way).
OWN_TABLES = {"spells": "Spell", "items": "Item", "locks": "Lock", "spell_focus": "SpellFocusObject", "vehicles": "Vehicle",
              "faction_templates": "FactionTemplate", "factions": "Faction"}
OWN = {n: set() for n in OWN_TABLES.values()}
OWN_BOSSES = set()                               # the world bosses' spells (their stage is a world of its own, number 122000)
_rel = os.path.join(os.path.dirname(os.path.abspath(__file__)), "client_released.json")
if PC.MAP == 1220 and os.path.exists(_rel):
    with open(_rel, encoding="utf-8") as _fh:
        for _zone, _tables in json.load(_fh).items():
            for _name in OWN:
                OWN[_name] |= set(map(int, _tables.get(_name, ())))
            if _zone == "122000":
                OWN_BOSSES |= set(map(int, _tables.get("Spell", ())))


def stage_ids(key, ids):
    """Put the ids one step has staged under its key (the old ones of that key go)."""
    have = {}
    if os.path.exists(STAGED):
        with open(STAGED, encoding="utf-8") as fh:
            have = json.load(fh)
    have[key] = sorted(ids)
    with open(STAGED + ".tmp", "w", encoding="utf-8", newline="\n") as fh:
        json.dump(have, fh, indent=0, sort_keys=True)
    os.replace(STAGED + ".tmp", STAGED)


def dbc_sets(dbc_dir=None, names=None, report=None):
    out = _dbc_sets(dbc_dir, names, report)
    if dbc_dir is None and "spells" in out:     # merged into the repo's tables for a release, not yet in the server's folder
        out["spells"] |= IC.dbc_ids("Spell.dbc", LC.REPO + "/Custom/DBCs") or set()
        if os.environ.get("LEGION_OWN_OUT"):    # run_zone.py: ours count only when this stage has written them (staged_ids.json below)
            out["spells"] -= OWN["Spell"]
    if os.path.exists(STAGED):
        with open(STAGED, encoding="utf-8") as fh:
            for k, ids in json.load(fh).items():
                if k in out and k not in NO_STAGED:
                    out[k] |= set(ids)
    for k, name in OWN_TABLES.items():
        if k in out and k in NO_STAGED:
            out[k] = set(out[k]) - OWN[name]
    if "world_map_areas" in out:
        out["world_map_areas"] |= set(WMA_IDS.values())
    if "areas" in out:
        out["areas"] |= {int(r["ID"]) for r in LC.wago("AreaTable") if int(r["ContinentID"]) == PC.MAP}
    return out


IC.dbc_sets = dbc_sets

_objects = G.Import.gameobject_spawns


def gameobject_spawns(self):
    """A hand-placed object may also be one of the server's own templates (the runes of 37729)."""
    self.HAVE_G |= set(self.acore("gameobject_template", "entry", {x["id"] for x in G.HAND_GO_SPAWNS.get(self.zone, [])}))
    return _objects(self)


G.Import.gameobject_spawns = gameobject_spawns

try:
    import legion_fixes  # noqa: E402,F401  (fills the repair tables; may be absent)
except ModuleNotFoundError as exc:
    if exc.name != "legion_fixes":
        raise
