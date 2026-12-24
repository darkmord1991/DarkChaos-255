#!/usr/bin/env python3
"""Broken Isles five-mans: the zone tools (legion_*.py, run_zone.py, sim_stage.py ...) pointed at ONE instance. Writes nothing.

    import d_setup as D;  D.activate(1456)      first, before any legion_* module
    python d_run.py 1456 <tool.py> [args]       any zone tool with this in place

An instance is treated as a zone of its own: its AreaTable zone id is the zone, its map is LC.MAP, it has its own stage folder
K:/tmp/legion_step3/dungeons/<Folder> and one file of hand-made data, tools/dungeons/<map>.py (names in DATA_NAMES).
Nothing of the zone tools is edited. Their constants are changed here at run time; legion_setup.py is loaded with a few
replaced lines (SETUP_SWAP), each of which must be found exactly once.

What the zones bring counts as applied: the staged SQL of the zones in RELEASED and of the instances before this one answers
together with the live database (legion_applied.py), and their staged spells, items, looks and so on count as present.

Numbers of instance i (order of INSTANCES in legion_common.py):
  guids          5,900,000 + 10,000 i: +1..+899 by hand, +900 + own number imported, +9,000..+9,999 extra
  paths          guid x 10
  pools          93,001 + 100 i
  clones         5,750,000 + 150,000 i + entry
  displays       885,001 + 300 i up, only for looks whose number we use for another model
"""
import json
import os
import re
import runpy
import sqlite3
import sys
import types

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
DIR = os.path.join(HERE, "dungeons")
ROOT = "K:/tmp/legion_step3/dungeons"
JOINT = "K:/tmp/legion_step1"            # the zones' stage: read only
RELEASED = (7334,)                       # zones that go live before the first instance
ORDER = (1456, 1493, 1466, 1501, 1544, 1458, 1477, 1492, 1571, 1516, 1651, 1677, 1753,
         1520, 1648, 1530, 1676, 1712)          # the raids, in release order; new instances only at the end
RAIDS = (1520, 1648, 1530, 1676, 1712)
# map -> (stage and SQL folder, AreaTable zone id, lowest and highest level on normal)
INFO = {1456: ("EyeOfAzshara", 8040, 230, 234), 1493: ("VaultOfTheWardens", 7787, 230, 234),
        1466: ("DarkheartThicket", 7673, 234, 238), 1501: ("BlackRookHold", 7805, 234, 238),
        1544: ("VioletHoldLegion", 7996, 234, 238), 1458: ("NeltharionsLair", 7546, 238, 244),
        1477: ("HallsOfValor", 7672, 244, 248), 1492: ("MawOfSouls", 7812, 244, 248),
        1571: ("CourtOfStars", 8079, 248, 255), 1516: ("TheArcway", 7855, 248, 255),
        1651: ("ReturnToKarazhan", 8443, 255, 255), 1677: ("CathedralOfEternalNight", 8527, 255, 255),
        1753: ("SeatOfTheTriumvirate", 8910, 255, 255),
        1520: ("EmeraldNightmare", 8026, 255, 255), 1648: ("TrialOfValor", 8440, 255, 255),
        1530: ("TheNighthold", 8025, 255, 255), 1676: ("TombOfSargeras", 8524, 255, 255),
        1712: ("Antorus", 8638, 255, 255)}
SETUP_SWAP = [
    ("PC.ZONE_ALIAS = {7578: 7334, 7731: 7503, 7846: 7558}", "PC.ZONE_ALIAS = {}"),
    ("PC.GUID_LO, PC.GUID_HI = 5716000, 5899999", "PC.GUID_LO, PC.GUID_HI = D_NUM['guid'], D_NUM['guid'] + 9999"),
    ("PC.HAND_GUID_LO, PC.HAND_GUID_HI = 5716000, 5719999", "PC.HAND_GUID_LO, PC.HAND_GUID_HI = D_NUM['guid'], D_NUM['guid'] + 899"),
    ("PC.HEALER_GUID_LO, PC.HEALER_GUID_HI = 5716000, 5716199", "PC.HEALER_GUID_LO, PC.HEALER_GUID_HI = 0, 0"),
    ("PC.GUID_OFF, PC.EXTRA_GUID_LO, PC.EXTRA_GUID_HI = 5720000, 5830001, 5899999",
     "PC.GUID_OFF, PC.EXTRA_GUID_LO, PC.EXTRA_GUID_HI = (D_NUM['guid'] + x for x in (900, 9000, 9999))"),
    ("PC.POOL_LO, PC.POOL_HI, PC.POOL_PER_ZONE = 90001, 93000, 600",
     "PC.POOL_LO, PC.POOL_HI, PC.POOL_PER_ZONE = D_NUM['pool'], D_NUM['pool'] + 99, 100"),
    ("PC.CLONE_LO, PC.CLONE_STEP = 5000000, 150000", "PC.CLONE_LO, PC.CLONE_STEP = D_NUM['clone'], 150000"),
    ("WMA_IDS = {1007: 1225,", "WMA_IDS = {} if D_NUM else {1007: 1225,"),
]
BASE = {"bfa": 0, "reforged": 2700, "argus": 5400}         # own numbers of the sources' spawns, below 8,100


class State:
    """What activate() has set: map, zone, name, folder, stage, index, num, data (the hand-made file's names)."""


S = State()


def stage_of(map_id):
    return "%s/%s" % (ROOT, INFO[map_id][0])


def data_file(map_id):
    return os.path.join(DIR, "%d.py" % map_id)


def before(map_id):
    """The instances that go live before this one and are staged."""
    return [m for m in ORDER[:ORDER.index(map_id)] if os.path.isdir(stage_of(m) + "/sql/" + INFO[m][0])]


def _load(path, default):
    if os.path.exists(path):
        with open(path, encoding="utf-8") as fh:
            return json.load(fh)
    return default


def activate(map_id):
    """Point the zone tools at one instance. To be called once in a process, before a legion_* module is imported."""
    assert not any(m.startswith(("legion_", "pandaria_", "gen_pandaria")) for m in sys.modules), "activate() has to come first"
    folder, zone, lo, hi = INFO[map_id]
    n = ORDER.index(map_id)
    S.map, S.zone, S.folder, S.lo, S.hi, S.index = map_id, zone, folder, lo, hi, n
    S.stage = stage_of(map_id)
    S.num = {"guid": 5900000 + 10000 * n, "pool": 93001 + 100 * n, "clone": 5750000 + 150000 * n, "look": 885001 + 300 * n}
    os.environ["LEGION_STAGE"] = S.stage
    for d in ("out", "sql/" + folder, "db", "sim", "cpp", "looks", "sounds", "visuals", "spells", "map_rows"):
        os.makedirs("%s/%s" % (S.stage, d), exist_ok=True)

    import legion_common as LC
    import legion_zones as LZ
    S.name = LC.INSTANCES[map_id][0]
    LC.MAP, LC.ZONES, LC.HUB = map_id, {zone: (S.name, lo, hi)}, 0
    LC.OUT = S.stage + "/out/p0"
    LZ.DIR, LZ.ORDER, LZ.FOLDER = DIR, (zone,), {zone: folder}
    LZ.HAND_GUID = {zone: (S.num["guid"] + 1, S.num["guid"] + 899)}
    LZ.VARIANT = {zone: (450000 + 100 * n, 450099 + 100 * n)}      # used by d_loot.py only for its item versions
    S.data = runpy.run_path(data_file(map_id), init_globals={"D": S})
    assert S.data["MAP"] == map_id
    text = {"tiers": lambda: {"AREA_TIER": S.data.get("AREA_TIER", {})}, "source": lambda: S.data,
            "fixes": lambda: S.data["fixes"]() if "fixes" in S.data else {}}
    names = {"floor": "FLOOR", "goals": "GOALS", "scripts": "SCRIPTS", "weapons": "WEAPONS"}
    LZ.files = lambda kind, ext: [(zone, data_file(map_id))] if kind in text else []
    LZ.module = lambda kind, z: text[kind]()
    jsons = LZ.jsons

    floor = S.stage + "/servermaps/floor.json"            # d_map.py's own findings, when the data file says nothing
    if "FLOOR" not in S.data and os.path.exists(floor):
        S.data["FLOOR"] = {**EMPTY["floor"], **_load(floor, {})}

    def data_jsons(kind):
        return {zone: S.data.get(names[kind], EMPTY.get(kind, {}))} if kind in names else jsons(kind)

    LZ.jsons = data_jsons
    _applied(LC, LZ, map_id, folder)
    _setup(LC)
    return S


EMPTY = {"floor": {"inhabit": {}, "spawns": []},
         "scripts": {"scripts": {}, "stock_bindings": {}, "arrival": {}, "spell_script_names": [], "template_fixes": {},
                     "needs": {"tracking_quests": {"ids": []}}, "smart_scripts_ac": {}, "spellclick_ac": {}, "new_spawns": {},
                     "loot": {}, "import_items": {"items": []}, "import_creatures": {"items": []}}}


def _applied(LC, LZ, map_id, folder):
    """legion_applied.files(): the ladder, the released zones, the staged instances before this one."""
    import legion_applied as LA

    def files(_zone):
        # ZONES_BEFORE in the data file: the zones that go live before THIS instance, when they are more than RELEASED
        zones, spells = S.data.get("ZONES_BEFORE", RELEASED), (JOINT + "/sql/05_spell_dbc.sql",) * ("ZONES_BEFORE" in S.data)
        out = [p for p in (JOINT + "/sql/04_band_ladder.sql", JOINT + "/sql/03_creature_model_info.sql") + spells if os.path.exists(p)]
        dirs = ["%s/sql/%s" % (JOINT, {7334: "Azsuna", 7558: "Valsharah", 7503: "Highmountain", 7541: "Stormheim",
                                       7637: "Suramar"}[z]) for z in zones]
        for m in before(map_id):
            dirs.append("%s/sql/%s" % (stage_of(m), INFO[m][0]))
        for d in dirs:
            out += [d + "/" + f for f in sorted(os.listdir(d)) if re.match(r"\d\d_.*(?<!_revert)\.sql$", f)]
        return out

    LA.files = files
    # MINE in the data file: creatures an earlier zone brings only because its quest asks for them (the last boss). The instance writes
    # them itself: what the zone says about them does not count as applied, its spawns do.
    mine = ", ".join(str(int(e)) for e in sorted(S.data.get("MINE", ())))
    if not mine:
        return

    class Applied(LA.Applied):
        def __init__(self, zone, columns):
            super().__init__(zone, columns)
            for t in self.tables if self.con else ():
                if t.startswith(("creature_template", "creature_equip_template", "creature_text", "creature_questitem",
                                 "creature_loot_template", "creature_onkill_reputation")):
                    self.con.execute("DELETE FROM `%s` WHERE `%s` IN (%s)" % (t, columns(t)[0], mine))
                elif t == "smart_scripts":
                    self.con.execute("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid IN (%s)" % mine)
            self.con.commit()
            self.key += " without " + mine

    LA.Applied = Applied


def staged_before(map_id):
    """{key of staged_ids.json: ids} of the zones' stage and of the instances before this one."""
    out = {}
    for path in [JOINT + "/out/staged_ids.json"] + [stage_of(m) + "/out/staged_ids.json" for m in before(map_id)]:
        for k, ids in _load(path, {}).items():
            out.setdefault(k, set()).update(ids)
    return out


def _setup(LC):
    """legion_setup.py with this instance's numbers, as the module legion_setup."""
    import build_legion548 as B
    B.BASE = dict(BASE)
    with open(os.path.join(HERE, "legion_setup.py"), encoding="utf-8") as fh:
        text = fh.read()
    for a, b in SETUP_SWAP:
        assert text.count(a) == 1, ("d_setup.SETUP_SWAP: legion_setup.py changed", text.count(a), a)
        text = text.replace(a, b)
    if not os.path.exists(S.stage + "/db/legion548.sqlite"):
        S.LS = None                          # d_build.py makes it
        return
    m = types.ModuleType("legion_setup")
    m.__file__ = os.path.join(HERE, "legion_setup.py")
    m.D_NUM = S.num
    m.D_GROUND = S.data.get("GROUND", {})      # legion_spells.py: spell -> (yards, the spell whose auras go in)
    if "PLAYER_HP_735" in S.data:              # what health Legion's final amounts were made for (raids)
        m.D_PLAYER_HP = S.data["PLAYER_HP_735"]
    import d_spell_fix as SF
    SF.fresh_tables(S.stage + "/spells/t735", S.data)
    m.D_AFTER_CONVERT = [lambda folder: SF.fix(folder, S.data)]
    m.D_BANDS = 560000 + 200 * S.index         # legion_spells.py: SpellIcon ids; cast times, durations: 2100 + 20 i
    LC.D_BLOCK = range(110000 + 500 * S.index, 110500 + 500 * S.index)
    LC.D_VISUALS = lambda L, C, DC, att, table: SF.visuals(L, C, DC, att, table, S.data, [JOINT] + [
        stage_of(x) for x in before(S.map) if os.path.exists(stage_of(x) + "/looks/dbc_rows/CreatureDisplayInfo.csv")])      # as d_base.sources()
    if S.map in RAIDS:                         # legion_spells.py: rows of Normal and Heroic, the raid's scale (d_raid.py)
        import d_raid
        d_raid.spells(S, m)
    sys.modules["legion_setup"] = m
    exec(compile(text, m.__file__, "exec"), m.__dict__)
    S.LS = m
    for name, table, val in (("SUMMONED", m.PC.EXTRA_TEMPLATES, lambda w: w), ("SUMMONED_GO", m.PC.EXTRA_GO_TEMPLATES, lambda w: ("legion", w))):
        for e in S.data.get(name, ()):         # what only the C++ summons: its template is written like that of a spawn
            table.setdefault(S.zone, {}).setdefault(e, val("summoned by a script of map %d" % S.map))
    m.G.LADDER_FILE = JOINT + "/sql/04_band_ladder.sql"      # the ladder is the zones'
    m.PS.spawn_mask = lambda _map, _mask: 15 if S.map in RAIDS else 7      # all difficulties hold the same spawns
    m.PC.MOP_LEVELS = {S.zone: (98, 110)}
    have, sets = staged_before(S.map), m.IC.dbc_sets

    def dbc_sets(dbc_dir=None, names=None, report=None):
        out = sets(dbc_dir, names, report)
        for k, ids in have.items():
            if k in out:
                out[k] |= ids
        return out

    m.IC.dbc_sets = dbc_sets
    import legion_looks
    legion_looks.FRESH = S.num["look"]
    _looks_map(legion_looks)
    _summoned_looks(S, legion_looks)
    import d_rules
    d_rules.apply(S, m)
    if S.map in RAIDS:
        d_raid.apply(S, m)


def _summoned_looks(S, LL):
    """Objects that only the C++ summons (SUMMONED_GO) are in no pull: their looks get an id here, or the importer leaves their template out."""
    if not S.data.get("SUMMONED_GO"):
        return
    pulled = LL.wanted

    def wanted(pull):
        c, g = pulled(pull)
        con = sqlite3.connect("file:%s/db/legion548.sqlite?mode=ro" % S.stage, uri=True)
        for e in S.data["SUMMONED_GO"]:
            for (d,) in con.execute("SELECT displayId FROM gameobject_template WHERE entry = ? AND displayId > 0", (e,)):
                g[d].add(e)
        con.close()
        return c, g

    LL.wanted = wanted


def _looks_map(LL):
    """Fresh display ids the zones (and earlier instances) have given are kept: the same look has one id everywhere."""
    if os.path.exists(LL.MAP_FILE):
        return
    got = {"creature_display": {}, "gameobject_display": {}}
    for path in [JOINT + "/out/p2_looks_map.json"] + [stage_of(m) + "/out/p2_looks_map.json" for m in before(S.map)]:
        for k, v in _load(path, {}).items():
            got[k].update(v)
    with open(LL.MAP_FILE, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(got, fh, indent=0, sort_keys=True)
