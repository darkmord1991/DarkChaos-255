#!/usr/bin/env python3
"""Broken Isles (map 1220): the client / server table rows of the whole map as CSV files with our headers. STAGE ONLY.

    python p1_map_rows.py [--out DIR]     write the rows, then run every check (about a minute)

Writes K:/tmp/legion_step3/world/map_rows/ (or DIR)
  Map.csv, LoadingScreens.csv, AreaTable.csv, WMOAreaTable.csv, WorldMapArea.csv, WorldMapContinent.csv, DungeonMap.csv,
  DungeonMapChunk.csv                            only the new rows
  held.md            what is left out and why, areas without an exploration bit, the list for later steps
  sounds_later.csv   Legion's sound ids of the areas and buildings (the staged rows hold 0)
  check/             our CSV plus the new rows, compiled; read back and compared
It never writes to Custom/, to a DBC folder or to a client. Overlays and pictures of the map window: w_worldmap.py.

It covers the five zones, the Eye of Azshara, Dalaran with its sewers, the Broken Shore and the Ebon Hold. The area of every
terrain cell comes from terrain/census.json (all 730 tiles of the map), the buildings from the vmaps of p1_server_maps.py.

Rules (Pandaria's, worlddb/Pandaria/01_FOUNDATIONS.md 1a / 1h / 1o, and the memory notes):
  AreaTable     Legion's ids (free here), Flags 1024 (flying) plus the Legion bits that mean the same in 3.3.5; a subzone's
                parent is the zone itself (the core looks one step up only); sounds 0, because Legion's sound ids are other
                sounds here. Dalaran takes the city bits of our stock Dalaran (4395): capital, trade, sanctuary; no take-off
                inside the city except at Krasus' Landing and on the rocks around it. The zone row itself stays free for
                flying: 536 cells of the open sea under the city carry it.
  levels        zone root = floor of its band, subzone = base of its tier + 1 (legion_band.AREA_TIER), seas 0.
  exploration   BITS_LOW bits below 4096 (every client knows them): first the areas the world map's pieces are bound to, then
                the largest areas on land. The rest, interiors too, gets bits from 4096 up: the server and the native client
                know them, the old client takes such an area for explored. Seas and areas nobody can stand in get none.
  WMOAreaTable  exactly the (root, name set, group) triples the staged vmaps place; a pair another map also places gets no
                row (the table has no map column); a row naming an area without a staged row is held back; the file must be
                merged in key order (signed), the client searches it by halving.
  WorldMapArea  append at the END of the file: the client numbers its continents in file order (AreaID 0), so nothing shifts.
                The ids of legion_setup.WMA_IDS. Dalaran like our stock Dalaran (504): bounds 0 and four floors, whose
                bounds and building groups come from the retail client's UiMapAssignment.
"""
import csv
import glob
import io
import json
import os
import re
import struct
import subprocess
import sys
import types
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..", "..", "Pandaria", "tools")))
sys.path.insert(0, os.path.abspath(os.path.join(HERE, "..", "..", "Uldum", "tools")))
import legion_band as LB  # noqa: E402
import legion_common as LC  # noqa: E402
import pandaria_common as pc  # noqa: E402
import p1_area_flags as AF  # noqa: E402   (COPY_MASK)
import p1_wmo_areas as WA  # noqa: E402    (vmap readers, key helpers)
from sqlrows_lite import table_rows  # noqa: E402

MAP, FOLDER, NAME = 1220, "DCBrokenIsles", "Broken Isles"
SCREEN_ID, SCREEN = 645, "Interface\\Glues\\LoadingScreens\\loadscreenbrokenisles.blp"
STAGE = "K:/tmp/legion_step1"
WORLD = "K:/tmp/legion_step3/world"
OUT = sys.argv[sys.argv.index("--out") + 1].replace("\\", "/") if "--out" in sys.argv else WORLD + "/map_rows"
VMAPS = STAGE + "/servermaps/server/vmaps"
CENSUS = STAGE + "/terrain/census.json"
ZONE_SQL = [STAGE + "/sql", "K:/tmp/legion_step3/island/stage/sql"]       # a zone's newest file counts
RETAIL_AREAS, UI_ASSIGN = WORLD + "/retail/AreaTable.csv", WORLD + "/retail/UiMapAssignment.csv"   # w_retail_tables.sh
WIN_VMAPS = "K:/Dark-Chaos/Server/data/vmaps"
OTHERS = ["K:/tmp/pandaria_step2", "K:/tmp/pandaria_area_retag", "K:/tmp/legion_step3"]   # other stages with such tables
OWN = {"K:/tmp/legion_step3/" + d for d in ("azsuna_before", "check_azsuna", "terrain", "world", "tools_before", "joint_before")}
COPIES = re.compile(r"K:/tmp/legion_step3/[^/]+/stage$")               # a zone helper's stage starts with a copy of our own rows
SKIP_DIRS = {"bake", "casc", "world", "creature", "item", "tileset", "dungeons", "spells", "textures", "interface",
             "character", "sound", "node_modules", ".git", "vmaps", "maps", "mmaps", "buildings"}
COMPILER = "K:/Dark-Chaos/wow.export-main/tools/csv2wdbc.py"
TABLES = ("Map", "LoadingScreens", "AreaTable", "WMOAreaTable", "WorldMapArea", "WorldMapContinent", "DungeonMap", "DungeonMapChunk")
DALARAN, SEWERS, SHORE, HOLD, EYE = 7502, 8392, 7543, 7679, 7578
FULL_ZONES = (*LC.ZONES, EYE, DALARAN, SEWERS, SHORE, HOLD)       # every area of these
SEAS = (7656, 8445, 8600)                          # those of them the tiles carry
SKIP = {8562, 8563, 8564, 8565}                    # Blizzard's placeholders "Broken Valley - Area 2 [PH]" ...
ROOT_LEVEL = {**{z: v[1] for z, v in LC.ZONES.items()}, DALARAN: 230, SEWERS: 230, SHORE: 255, HOLD: 230, EYE: 234}
BITS_LOW, BIT_LIMIT, BIT_TOP = 256, 4096, 8192
FLYING, NO_TAKE_OFF = 0x400, 0x20000000
CITY = 0x8 | 0x20                                  # city and trade channel, as our stock Dalaran
CITY_ZONE = 0x100 | 0x800                          # capital (rest) and sanctuary on the zone row
OPEN_SKY = {7505, 7506, 7584, 7585, 7587, 7590, 8270, 8284}   # Krasus' Landing, sewer pipes, rocks and isles round the city
RETAIL_ONLY = {15168: 7637}                        # on our tiles, but newer than 7.3.5: Botanist's Terrace, Suramar
# the part of the continent picture (1002 x 668) the flight map shows, all isles in it. It has to be a square: the client divides an
# icon's x by the frame's height and its y by the width (TaxiMapFrame.cpp, stock), the route lines not
TAXI_CROP = (170.0, 20.0, 790.0, 640.0)
# our ids of the floors of Dalaran: floor -> (retail UiMap, Legion's picture name). Art: w_worldmap.py
FLOORS = {1: (627, "dalaran7010_"), 2: (628, "dalaran7011_"), 3: (629, "dalaran7012_"), 4: (626, "dalaran704_")}
NAMED = "16712190"
SHIPPED = WORLD + "/azsuna_client/rows"
LEAVE_OUT = False                                  # True in main() and w_common.py; d_map_rows.py sees the CSVs as they are
# acore_world.areatable_dbc, read 2026-12-23: 51 rows, maps 646 and 751; of the ids near Legion's: 8145, 8146, 9004 (646).
# map_dbc and worldmaparea_dbc hold none of the ids used here.
LIVE_AREA_IDS = {8145, 8146, 9004}


def read(path):
    """(BOM?, header, rows as lists) of one of our CSVs"""
    raw = open(path, "rb").read()
    bom = raw.startswith(b"\xef\xbb\xbf")
    rows = list(csv.reader(io.StringIO(raw.decode("utf-8-sig"), newline="")))
    return bom, rows[0], [r for r in rows[1:] if r]


def write(path, bom, header, rows):
    s = io.StringIO()
    w = csv.writer(s, quoting=csv.QUOTE_ALL, lineterminator="\n")
    w.writerow(header)
    w.writerows(rows)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as fh:
        fh.write((b"\xef\xbb\xbf" if bom else b"") + s.getvalue().encode("utf-8"))


def shipped(table):
    """{id: row} of ours that a release has already put into the shared CSVs (w_azsuna_client.py keeps them)"""
    f = "%s/%s.csv" % (SHIPPED, table)
    if not os.path.exists(f):                      # flights and area triggers went out with later packages: the joint stage has all rows
        f = "K:/tmp/legion_step1/map_rows/%s.csv" % table
    return {r[0]: r for r in read(f)[2]} if os.path.exists(f) else {}


def ours(table):
    """our CSV; for the tools that make the whole island's rows (LEAVE_OUT) without the island's rows it has already"""
    bom, header, rows = read("%s/%s.csv" % (LC.CSV_DIR, table))
    if LEAVE_OUT:
        gone = shipped(table)
        rows = [r for r in rows if gone.get(r[0]) != r]
    return bom, header, rows


def dbc_ids(path, table):
    """ids of a DBC, without the shipped ones"""
    gone = shipped(table) if LEAVE_OUT else {}
    return {r[0] for r in dbc_records(path, 1)} - {int(i) for i in gone}


def dbc_records(path, fields=4):
    """first `fields` ints of every record"""
    d = open(path, "rb").read()
    if d[:4] != b"WDBC":
        return []
    n, nf, size, _s = struct.unpack_from("<4I", d, 4)
    k = min(fields, nf, size // 4)
    return [struct.unpack_from("<%di" % k, d, 20 + i * size) for i in range(n)]


def make(header, **values):
    bad = set(values) - set(header)
    assert not bad, bad
    return [str(values.get(h, "")) if h in values else ("" if "_Lang_" in h and not h.endswith("_Mask") else "0")
            for h in header]


# ---- what the tiles and the spawns carry ------------------------------------------------------------------------------
def terrain_cells():
    """(cells per area, cells per area with ground above the sea) of all tiles, from Blizzard's files"""
    c, land = Counter(), Counter()
    for t in json.load(open(CENSUS))["tiles"].values():
        c.update(t["area"])
        land.update(a for a, top in zip(t["area"], t["top"]) if top > 0)
    return c, land


def zone_files(name):
    """{zone folder: newest copy of that SQL file}"""
    out = {}
    for base in ZONE_SQL:
        for p in glob.glob("%s/*/%s" % (base, name)):
            z = os.path.basename(os.path.dirname(p))
            if z not in out or os.path.getmtime(p) > os.path.getmtime(out[z]):
                out[z] = p
    return out


def spawn_areas():
    c = Counter()
    for p in zone_files("04_spawns.sql").values():
        text = open(p, encoding="utf-8").read()
        for t in ("creature", "gameobject"):
            for r in table_rows(text, t):
                if int(r["map"]) == MAP:
                    c[r["areaId"]] += 1
                    c[r["zoneId"]] += 0
    return c


def overlay_areas():
    """areas the pieces of the zone maps are bound to: they need a bit every client knows"""
    wma = {r["ID"] for r in LC.wago("WorldMapArea") if int(r["MapID"]) == MAP}
    return {int(r["AreaID_%d" % k]) for r in LC.wago("WorldMapOverlay") if r["MapAreaID"] in wma for k in range(4)} - {0}


# ---- the rows ---------------------------------------------------------------------------------------------------------
def legion_areas():
    leg = {int(r["ID"]): r for r in LC.wago("AreaTable")}
    if RETAIL_ONLY:
        for r in csv.DictReader(open(RETAIL_AREAS, encoding="utf-8-sig", newline="")):
            if int(r["ID"]) in RETAIL_ONLY:
                assert int(r["ID"]) not in leg and int(r["ContinentID"]) == MAP and int(r["ParentAreaID"]) == RETAIL_ONLY[int(r["ID"])]
                leg[int(r["ID"])] = {**r, "Flags_0": r["Flags[0]"], "ExplorationLevel": "0"}
    return leg


def area_ids(leg, cells):
    """({area: its zone}, the ids that get a row)"""
    def root(a):
        while int(leg[a]["ParentAreaID"]):
            a = int(leg[a]["ParentAreaID"])
        return a

    ids = [a for a, r in leg.items() if int(r["ContinentID"]) == MAP and root(a) in FULL_ZONES and a not in SKIP]
    return root, ids + [s for s in SEAS if cells[s]]


def area_rows(leg, cells, land, inside, held):
    """`inside`: areas a staged building resolves to"""
    _bom, header, have = ours("AreaTable")
    root, ids = area_ids(leg, cells)
    spp = {r[0] for r in pc.read_wdbc(os.path.join(pc.SERVER_DBC, "SoundProviderPreferences.dbc"))[0]}
    # exploration bits: free = held by no row of ours, of the server's file or of another session's staged table
    used = {int(r[3]) for r in have}
    free_csv = set(range(1, BIT_LIMIT)) - used
    used |= {r[3] for r in dbc_records(LC.SERVER_DBC + "/AreaTable.dbc") if str(r[0]) not in shipped("AreaTable")}
    used |= held["other bits"]
    low = sorted(set(range(1, BIT_LIMIT)) - used)
    high = sorted(set(range(BIT_LIMIT, BIT_TOP)) - used)
    pieces = overlay_areas()
    walk = [a for a in ids if a not in SEAS and (cells[a] or a in inside)]
    ranked = sorted(walk, key=lambda a: (a not in pieces, not land[a], -land[a], -cells[a], a))
    first = [DALARAN] + [a for a in ranked if (land[a] or a in pieces) and a != DALARAN][:min(BITS_LOW, len(low)) - 1]
    bit = dict(zip(first, low))
    bit.update(zip(sorted(set(walk) - set(first)), high))
    out, moved, no_tier = [], [], []
    for a in sorted(ids):
        r, z = leg[a], root(a)
        flags = FLYING | int(r["Flags_0"]) & AF.COPY_MASK
        if a in ROOT_LEVEL:
            level = ROOT_LEVEL[a]
        elif a in SEAS:
            level = 0
        elif z in LB.AREA_TIER or z == EYE:
            tiers, base = LB.AREA_TIER[7334 if z == EYE else z], LB.TIER_BASE[7334 if z == EYE else z]
            if a not in tiers:
                no_tier.append(a)
            level = base[tiers.get(a, 0)] + 1
        else:
            level = ROOT_LEVEL[z]
        if z in (DALARAN, SEWERS):
            flags |= CITY | (CITY_ZONE if a == DALARAN else 0) | (0 if a == z or a in OPEN_SKY else NO_TAKE_OFF)
        if int(r["ParentAreaID"]) not in (0, z):
            moved.append((a, int(r["ParentAreaID"]), z))
        pref = [int(r["SoundProviderPref"]), int(r["SoundProviderPrefUnderwater"])]
        amb = round(float(r["Ambient_multiplier"]), 4)
        out.append(make(header, ID=a, ContinentID=MAP, ParentAreaID=0 if a == z else z, AreaBit=bit.get(a, 0), Flags=flags,
                        SoundProviderPref=pref[0] if pref[0] in spp else 0,
                        SoundProviderPrefUnderwater=pref[1] if pref[1] in spp else 0,
                        ExplorationLevel=level, AreaName_Lang_enUS=r["AreaName_lang"], AreaName_Lang_Mask=NAMED,
                        FactionGroupMask=r["FactionGroupMask"], Ambient_Multiplier="%g" % amb))
    lows = [b for b in bit.values() if b < BIT_LIMIT]
    held["bits"] = {"free below 4096 in the CSV": len(free_csv), "free below 4096 everywhere": len(low), "given below 4096": len(lows),
                    "left below 4096": len(low) - len(lows), "given from 4096 up": len(bit) - len(lows),
                    "areas of map pieces without a low bit": sorted(a for a in pieces if a in bit and bit[a] >= BIT_LIMIT)}
    zones = {}
    for a, b in bit.items():
        zones.setdefault(leg[root(a)]["AreaName_lang"], [0, 0])[b >= BIT_LIMIT] += 1
    held["bits per zone (below / from 4096)"] = zones
    held["no bit"] = [(a, leg[a]["AreaName_lang"], cells[a]) for a in sorted(ids, key=lambda a: (-cells[a], a)) if a not in bit]
    held["no tier"] = [(a, leg[a]["AreaName_lang"], land[a]) for a in no_tier if land[a] or a in inside]
    held["parent moved up"] = moved
    held["area sounds"] = [("area", a, leg[a]["AreaName_lang"], leg[a]["AmbienceID"], leg[a]["ZoneMusic"],
                            leg[a]["IntroSound"], leg[a]["UwAmbience"]) for a in sorted(ids)]
    held["legion"] = leg
    held["root"] = root
    return header, out


def wmo_root(path):
    with open(path, "rb") as fh:
        d = fh.read(20)
    return struct.unpack_from("<I", d, 16)[0] if d[8:12] == b"WMOD" else None


# The 7.3.5 CSV of this one table carries wrong column names: the value columns are right, their names are shifted.
# Found by comparing the rows that share an ID with MoP Classic (27,570) and with ours (20,376).
WMO_COLUMNS = {"NameSetID": "SoundProviderPref", "SoundProviderPref": "SoundProviderPrefUnderwater",
               "SoundProviderPrefUnderwater": "Flags", "Flags": "UwZoneMusic", "UwAmbience": "NameSetID"}


def legion_wmo_rows(have):
    out = []
    for r in LC.wago("WMOAreaTable"):
        q = dict(r)
        q.update({real: r[named] for real, named in WMO_COLUMNS.items()})
        out.append(q)
    mine = {int(r[0]): (WA.s32(r[1]), WA.s32(r[2]), WA.s32(r[3])) for r in have}
    both = [(mine[int(r["ID"])], (int(r["WMOID"]), int(r["NameSetID"]), int(r["WMOGroupID"]))) for r in out
            if int(r["ID"]) in mine]
    same = sum(a == b for a, b in both)
    assert len(both) > 15000 and same > 0.95 * len(both), ("the column names of the Legion table do not fit", same, len(both))
    return out


def wmo_rows(areas, held):
    _bom, header, have = ours("WMOAreaTable")
    old = {(WA.s32(r[1]), WA.s32(r[2]), WA.s32(r[3])): r for r in have}
    old_ids = {int(r[0]) for r in have}
    spp = {r[0] for r in pc.read_wdbc(os.path.join(pc.SERVER_DBC, "SoundProviderPreferences.dbc"))[0]}
    pairs, groups, roots = set(), {}, {}
    for p in glob.glob("%s/%d_*.vmtile" % (VMAPS, MAP)):
        for flags, ns, _uid, name in WA.tile_spawns(p):
            if not flags & WA.MOD_M2:
                name = name.rstrip("\0")
                if name not in roots:
                    roots[name], g = WA.vmo_groups("%s/%s.vmo" % (VMAPS, name))
                    groups[roots[name]] = sorted(set(groups.get(roots[name], [])) | set(g))
                pairs.add((roots[name], ns))
    mine = {r for r, _n in pairs}
    other, cache = defaultdict(set), {}
    for p in glob.glob(WIN_VMAPS + "/*.vmtile") + glob.glob(WIN_VMAPS + "/*.vmtree"):
        mp = os.path.basename(p).split(".")[0].split("_")[0]
        if mp == str(MAP):
            continue
        for flags, ns, _uid, name in (WA.tile_spawns if p.endswith("tile") else WA.tree_spawns)(p):
            if flags & WA.MOD_M2:
                continue
            name = name.rstrip("\0")
            if name not in cache:
                f = "%s/%s.vmo" % (WIN_VMAPS, name)
                cache[name] = wmo_root(f) if os.path.exists(f) else None
            if cache[name] in mine:
                other[cache[name], ns].add(mp)
    leg = {(int(r["WMOID"]), int(r["NameSetID"]), int(r["WMOGroupID"])): r for r in legion_wmo_rows(have)}
    server = {WA.server_key(k) for k in old}
    out, foreign, shared, kept, none, sounds, flags = [], [], [], [], [], [], Counter()
    for root, ns in sorted(pairs):
        for key in [(root, ns, -1)] + [(root, ns, g) for g in groups[root]]:
            r = leg.get(key)
            if r is None:
                if key[2] != -1:
                    none.append(key)
                continue
            area = int(r["AreaTableID"])
            if key in old:
                kept.append(key)
            elif (root, ns) in other:
                shared.append((key, area, sorted(other[root, ns])))
            elif area and area not in areas:
                foreign.append((key, area, int(r["ID"])))
            else:
                assert int(r["ID"]) not in old_ids, ("row id taken", r["ID"], key)
                assert key[0] < 0x8000 and 0 <= key[1] < 0x80 and WA.server_key(key) not in server, ("server key", key)
                name = r["AreaName_lang"].strip()
                flags[int(r["Flags"])] += 1
                p1, p2 = int(r["SoundProviderPref"]), int(r["SoundProviderPrefUnderwater"])
                out.append((key, make(header, ID=r["ID"], WMOID=root, NameSetID=ns, WMOGroupID=key[2] & 0xFFFFFFFF,
                                      SoundProviderPref=p1 if p1 in spp else 0,
                                      SoundProviderPrefUnderwater=p2 if p2 in spp else 0, Flags=r["Flags"], AreaTableID=area,
                                      AreaName_Lang_enUS=name,
                                      AreaName_Lang_Mask=WA.MASK_NAMED if name else WA.MASK_EMPTY)))
                if any(int(r[c]) for c in ("AmbienceID", "ZoneMusic", "IntroSound")):
                    sounds.append(("building", r["ID"], name, r["AmbienceID"], r["ZoneMusic"], r["IntroSound"], r.get("UwAmbience", "")))
    out.sort(key=lambda q: q[0])
    held["wmo"] = {"files": len(roots), "pairs": len(pairs), "pairs shared with other maps": len(other), "rows": len(out),
                   "rows with an area": sum(int(r[header.index("AreaTableID")]) > 0 for _k, r in out), "Flags": dict(flags),
                   "keys we have already": len(kept), "groups without a Legion row": len(none)}
    held["wmo foreign"], held["wmo shared"], held["wmo sounds"] = foreign, shared, sounds
    return header, [r for _k, r in out]


def setup():
    """legion_setup without the zones' repair tables: this tool needs its map ids only, and those files are edited all day"""
    sys.modules.setdefault("legion_fixes", types.ModuleType("legion_fixes"))
    import legion_setup
    return legion_setup


def num(v):
    return ("%.3f" % float(v)).rstrip("0").rstrip(".")


def dalaran_floors():
    """{floor: ((min, max world y), (min, max world x), [building groups])} from the retail client's UiMapAssignment.
    DungeonMap calls the world's y "X" and its x "Y" (stock row 27)."""
    out = {}
    rows = list(csv.DictReader(open(UI_ASSIGN, encoding="utf-8-sig", newline="")))
    for floor, (ui, _art) in FLOORS.items():
        mine = [r for r in rows if int(r["UiMapID"]) == ui and int(r["MapID"]) == MAP]
        box = {tuple(float(r["Region[%d]" % k]) for k in (1, 4, 0, 3)) for r in mine}
        assert len(box) == 1, (floor, box)
        out[floor] = box.pop(), sorted({int(r["WMOGroupID"]) for r in mine} - {0})
    groups = [g for _b, gs in out.values() for g in gs]
    assert len(groups) == len(set(groups)), "a building group on two floors"
    return out


def world_map_rows(areas, held):
    """WorldMapArea, DungeonMap and DungeonMapChunk"""
    LS = setup()
    header, dh, ch = (ours(t)[1] for t in ("WorldMapArea", "DungeonMap", "DungeonMapChunk"))
    first = max(int(r[0]) for r in ours("DungeonMap")[2]) + 1
    chunk = max(int(r[0]) for r in ours("DungeonMapChunk")[2]) + 1
    out, back, maps, chunks = [], [], [], []
    home = LS.WMA_IDS[1015]                     # zooming out of the city shows the map of Azsuna
    for i, r in sorted(LS.wma_rows().items()):
        a = int(r["AreaID"])
        row = make(header, ID=i, MapID=MAP, AreaID=a, AreaName=r["AreaName"], LocLeft=num(r["LocLeft"]),
                   LocRight=num(r["LocRight"]), LocTop=num(r["LocTop"]), LocBottom=num(r["LocBottom"]), DisplayMapID=-1)
        if a == DALARAN:
            for floor, ((x0, x1, y0, y1), groups) in dalaran_floors().items():
                maps.append(make(dh, ID=first, MapID=MAP, FloorIndex=floor, MinX=num(x0), MaxX=num(x1), MinY=num(y0),
                                 MaxY=num(y1), ParentWorldMapID=home))
                for g in groups:
                    chunks.append(make(ch, ID=chunk, MapID=MAP, WmoGroupID=g, DungeonMapID=first, MinZ="-10000"))
                    chunk += 1
                first += 1
            row[header.index("DefaultDungeonFloor")] = maps[0][0]
            row[header.index("ParentWorldMapID")] = str(home)
        elif a and a not in ROOT_LEVEL:
            back.append((i, r["AreaName"], "its area %d is a part of a zone: the client never opens such a map by itself" % a))
            continue
        assert not a or a in areas, (i, r["AreaName"], "its area has no staged row")
        out.append(row)
    held["world maps held"] = back
    return (header, out), (dh, maps), (ch, chunks)


def continent_row():
    """the flight map's frame: the box of the continent picture (w_worldmap.py makes TaxiMap1220.blp from it).
    WorldMapID 0: the map has no place on the picture of Azeroth, so no click there leads to it (with 1, as 870 has it, a strip
    between Kalimdor and Pandaria would)"""
    LS = setup()
    header, have = ours("WorldMapContinent")[1:]
    tiles = [tuple(map(int, t.split("_"))) for t in json.load(open(CENSUS))["tiles"]]
    r = next(r for r in LS.wma_rows().values() if not int(r["AreaID"]))
    left, right, top, bottom = (float(r[k]) for k in ("LocLeft", "LocRight", "LocTop", "LocBottom"))
    x0, y0, x1, y1 = TAXI_CROP
    west, east = (left - v / 1002 * (left - right) for v in (x0, x1))
    north, south = (top - v / 668 * (top - bottom) for v in (y0, y1))
    return header, [make(header, ID=max(int(x[0]) for x in have) + 1, MapID=MAP, LeftBoundary=min(x for x, _y in tiles),
                         RightBoundary=max(x for x, _y in tiles), TopBoundary=min(y for _x, y in tiles),
                         BottomBoundary=max(y for _x, y in tiles), Scale="0.7", TaxiMinX=num(south),
                         TaxiMinY=num(east), TaxiMaxX=num(north), TaxiMaxY=num(west), WorldMapID=0)]


# ---- checks -----------------------------------------------------------------------------------------------------------
def is_own(path):
    return path in OWN or COPIES.match(path)


def other_tables():
    """{table: [files]} of the other sessions' stages, one per content"""
    want = {t.lower() + e: t for t in TABLES for e in (".csv", ".dbc")}
    out, seen = defaultdict(list), set()
    for base in OTHERS:
        for dp, dn, fn in os.walk(base):
            dn[:] = [d for d in dn if d.lower() not in SKIP_DIRS and not is_own(os.path.join(dp, d).replace("\\", "/"))]
            for f in fn:
                t = want.get(f.lower())
                if t:
                    p = os.path.join(dp, f)
                    h = hash(open(p, "rb").read())
                    if (t, h) not in seen:
                        seen.add((t, h))
                        out[t].append(p)
    return out


def records(path):
    """(id, 4th field) of a CSV or DBC"""
    if path.lower().endswith(".dbc"):
        return [(r[0], r[3] if len(r) > 3 else 0) for r in dbc_records(path)]
    try:
        return [(int(r[0]), LC.I(r[3])) for r in read(path)[2]]
    except (ValueError, IndexError, UnicodeDecodeError):
        return []


def same(a, b):
    if a == b:
        return True
    try:
        x, y = float(a or 0), float(b or 0)
    except ValueError:
        return False
    return abs(x - y) <= 1e-3 * max(1.0, abs(x)) or (x - y) % (1 << 32) == 0


def compile_check(table, header, rows, order=None):
    """our CSV with and without the new rows, both compiled; the merged file must read back as old rows + new rows"""
    bom, head, have = ours(table)
    assert head == header
    merged = have + rows
    if order:
        merged = sorted(merged, key=order)
    names = {}
    for tag, data in (("base", have), ("merged", merged)):
        src = "%s/check/%s_%s.csv" % (OUT, table, tag)
        write(src, bom, header, data)
        names[tag] = "%s/check/%s_%s.dbc" % (OUT, table, tag)
        subprocess.run([sys.executable, "-B", COMPILER, "--csv", src, "--out", names[tag], "--table", table], check=True,
                       stdout=subprocess.PIPE, stdin=subprocess.DEVNULL)
    back = {}
    for tag, f in names.items():
        txt = subprocess.run([sys.executable, "-B", "-X", "utf8", COMPILER, "--dump", f, "--table", table], check=True,
                             stdout=subprocess.PIPE, stdin=subprocess.DEVNULL).stdout.decode("utf-8-sig")
        back[tag] = [r for r in csv.reader(io.StringIO(txt, newline="")) if r][1:]
    new = {int(r[0]) for r in rows}
    assert [r for r in back["merged"] if int(r[0]) not in new] == back["base"], (table, "an old row changed")
    got = {int(r[0]): r for r in back["merged"]}
    for r in rows:
        g = got[int(r[0])]
        bad = [(h, a, b) for h, a, b in zip(header, r, g) if not same(a.strip(), b)]
        assert not bad, (table, r[0], bad)
    os.replace(names["merged"], "%s/check/%s.dbc" % (OUT, table))
    for f in glob.glob("%s/check/%s_*" % (OUT, table)):
        os.remove(f)
    return len(back["base"]), len(back["merged"])


def main():
    global LEAVE_OUT
    LEAVE_OUT = True
    os.makedirs(OUT, exist_ok=True)
    held, others = {"other bits": set()}, other_tables()
    have_area = {int(r[0]): int(r[3]) for r in ours("AreaTable")[2]}
    for p in others["AreaTable"]:                  # rows of other stages that our CSV does not have yet
        held["other bits"] |= {b for i, b in records(p) if i not in have_area}
    (cells, land), spawns, leg = terrain_cells(), spawn_areas(), legion_areas()
    new = {}
    h = ours("Map")[1]
    like = next(r for r in ours("Map")[2] if r[0] == "870")
    row = list(like)
    for k, v in (("ID", MAP), ("Directory", FOLDER), ("MapName_Lang_enUS", NAME), ("LoadingScreenID", SCREEN_ID)):
        row[h.index(k)] = str(v)
    new["Map"] = (h, [row])
    h = ours("LoadingScreens")[1]
    new["LoadingScreens"] = (h, [[str(SCREEN_ID), NAME, SCREEN, "1"]])
    areas = set(area_ids(leg, cells)[1])
    new["WMOAreaTable"] = wmo_rows(areas, held)
    inside = {int(r[new["WMOAreaTable"][0].index("AreaTableID")]) for r in new["WMOAreaTable"][1]}
    new["AreaTable"] = area_rows(leg, cells, land, inside, held)
    new["WorldMapArea"], new["DungeonMap"], new["DungeonMapChunk"] = world_map_rows(areas, held)
    new["WorldMapContinent"] = continent_row()
    for t in TABLES:
        write("%s/%s.csv" % (OUT, t), ours(t)[0], *new[t])

    fail = []
    for t in TABLES:
        ids = {int(r[0]) for r in new[t][1]}
        assert len(ids) == len(new[t][1]), (t, "an id twice")
        places = {"our CSV": {int(r[0]) for r in ours(t)[2]}}
        for k, d in (("repo DBC", LC.REPO + "/Custom/DBCs"), ("server DBC", LC.SERVER_DBC)):
            f = "%s/%s.dbc" % (d, t)
            places[k] = dbc_ids(f, t) if os.path.exists(f) else set()
        if t == "AreaTable":
            places["live areatable_dbc"] = LIVE_AREA_IDS
        for p in others[t]:
            places[p] = {i for i, _b in records(p)}
        clash = {k: sorted(ids & v)[:5] for k, v in places.items() if ids & v}
        if clash:
            fail.append((t, "ids taken", clash))
        print("%-15s %4d new rows, ids free in %d places%s" % (t, len(ids), len(places), "" if not clash else ": NO " + str(clash)))
    bits = [int(r[3]) for r in new["AreaTable"][1] if int(r[3])]
    if len(set(bits)) != len(bits) or max(bits) >= BIT_TOP or set(bits) & set(have_area.values()):
        fail.append(("AreaTable", "bits"))
    leg, root = held.pop("legion"), held.pop("root")
    later = Counter()
    for a, n in (cells + Counter({k: 0 for k in spawns})).items():
        later[a] = n
    uncovered = [(a, leg[a]["AreaName_lang"] if a in leg else "?", leg[root(a)]["AreaName_lang"] if a in leg else "?", cells[a],
                  spawns[a]) for a in sorted(set(cells) | set(spawns)) if a and a not in areas and a not in have_area]
    if any(s for *_x, s in uncovered):
        fail.append(("AreaTable", "a spawn's area has no row", [u for u in uncovered if u[4]]))
    order = lambda r: (WA.s32(r[1]), WA.s32(r[2]), WA.s32(r[3]))  # noqa: E731
    for t in TABLES:
        mine = {r[0]: r for r in new[t][1]}
        moved = [i for i, r in shipped(t).items() if mine.get(i) != r]
        if moved:
            fail.append((t, "rows that are in the shared CSV already have changed or gone", len(moved), moved[:5]))
        n = compile_check(t, *new[t], order=order if t == "WMOAreaTable" else None)
        print("%-15s compiled and read back: %d old rows unchanged, %d rows with ours" % (t, *n))

    with open(OUT + "/sounds_later.csv", "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["Kind", "ID", "Name", "AmbienceID", "ZoneMusic", "IntroSound", "UwAmbience"])
        w.writerows(r for r in held["area sounds"] + held["wmo sounds"] if any(LC.I(x) for x in r[3:]))
    md = ["# Map 1220: what the staged rows leave out", "", "Written by tools/p1_map_rows.py. Terrain cells: 256 per tile.", ""]
    md += ["## Exploration bits", ""] + ["- %s: %s" % kv for kv in held["bits"].items()]
    md += ["- %s: %d / %d" % (k, *v) for k, v in held["bits per zone (below / from 4096)"].items()]
    md += ["", "Areas without a bit (AreaBit 0), with their terrain cells:", ""]
    md += ["- %d %s: %d" % x for x in held["no bit"]]
    md += ["", "## Areas without a tier in zones/tiers_<zone>.py (the zone's first tier taken), cells on land", ""] + ["- %d %s: %d cells" % x for x in held["no tier"]]
    md += ["", "## Parent moved up to the zone", ""] + ["- %d: %d -> %d" % x for x in held["parent moved up"]]
    md += ["", "## Area ids on the tiles without a staged row", ""]
    md += ["- %d %s (%s): %d cells, %d spawns" % x for x in uncovered]
    md += ["", "## WMOAreaTable", "", json.dumps(held["wmo"]), "", "Rows held back because their area has no staged row:", ""]
    md += ["- area %d %s: %d rows" % (a, leg[a]["AreaName_lang"] if a in leg else "?", n)
           for a, n in Counter(a for _k, a, _i in held["wmo foreign"]).most_common()]
    md += ["", "Pairs (WMO, name set) another map places too, so no row (area: rows):", ""]
    md += ["- area %d %s, maps %s: %d rows" % (a, leg[a]["AreaName_lang"] if a in leg else "none", ", ".join(m), n)
           for (a, m), n in Counter((a, tuple(m)) for _k, a, m in held["wmo shared"]).most_common()]
    md += ["", "## WorldMapArea rows held back", ""] + ["- %d %s: %s" % x for x in held["world maps held"]]
    with open(OUT + "/held.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(md) + "\n")
    print("bits", held["bits"], "| areas without a bit", len(held["no bit"]), "| without a tier", len(held["no tier"]))
    print("WMO", held["wmo"], "| held for a missing area", len(held["wmo foreign"]), "| on shared pairs", len(held["wmo shared"]))
    print("area ids on the tiles without a row", len(uncovered), "with", sum(u[3] for u in uncovered), "of", sum(cells.values()),
          "cells; spawns on them", sum(u[4] for u in uncovered))
    print("world maps held", held["world maps held"])
    print("FAILED " + repr(fail) if fail else "all checks passed")
    sys.exit(1 if fail else 0)


if __name__ == "__main__":
    main()
