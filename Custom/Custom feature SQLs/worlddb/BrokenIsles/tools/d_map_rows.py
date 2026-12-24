#!/usr/bin/env python3
"""Broken Isles five-mans: the client / server table rows of one instance as CSV files with our headers. STAGE ONLY.

    .venv/Scripts/python.exe -B -X utf8 d_map_rows.py 1456 [--live] </dev/null       about a minute; after "d_map.py <map> server"

Writes <stage>/map_rows/
  Map, MapDifficulty, LoadingScreens, AreaTable, WMOAreaTable, WorldMapArea, DungeonMap, DungeonMapChunk, DungeonEncounter,
  LFGDungeons, AreaTrigger, TransportAnimation, Light, LightParams, LightintBand, LightfloatBand, LightSkybox,
  GroundEffectTexture, GroundEffectDoodad (.csv)      only the new rows; a table without a new row gets no file
  sounds_later.csv    Legion's sound ids of the areas and buildings (the staged rows hold 0, as on the isles)
  rows.md             the ids per table, what was left out and why
  check/              our CSV plus the new rows, compiled, read back and compared
--live   asks the live world database too (SELECT only) whether one of the ids is taken there

Ids: Legion's where they are free (Map, AreaTable, WMOAreaTable, LoadingScreens, LFGDungeons); the others from fixed blocks per
instance (BLOCKS, i = place in d_setup.ORDER), so two instances never meet. Every id is looked up in our CSV, in the DBCs of the
repository and of the server, in the other stages and, with --live, in the live database; a taken one stops the run.
Rules are the Pandaria five-mans' (make_spec_mgp.py): three difficulties, one DungeonEncounter row per boss and difficulty with
the bit of the instance script, group finder rows for normal and heroic only, floors by WMO group.
The four light tables come from darkclient335's make_zone_lights.py, run on copies. Merge note: AreaTrigger must stay sorted by
map, WMOAreaTable by its signed key (building, name set, group); everything else goes to the end.
"""
import collections
import csv
import json
import os
import re
import shutil
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import d_map as T  # noqa: E402
import d_setup as D  # noqa: E402
import p1_map_rows as MR  # noqa: E402

M = T.M
WAGO = "K:/tmp/legion_step0/wago_735/"               # tables of Legion 7.3.5
LIGHTS = "K:/Dark-Chaos/darkclient335/Tools/DarkChaosZoneLights/make_zone_lights.py"
WORLD_ROWS = "K:/tmp/legion_step3/world/map_rows"
ISLES = 1220
# table -> (first id of instance 0, ids per instance); AreaBit: exploration bits from 4096 up, for the native client and the server
BLOCKS = {"MapDifficulty": (11300, 5), "DungeonEncounter": (3000, 40), "WorldMapArea": (1240, 2), "DungeonMap": (2100, 25),
          "DungeonMapChunk": (8400, 250), "AreaTrigger": (10700, 20), "TransportAnimation": (236000, 1000), "Light": (6300, 40),
          "LightParams": (22800, 40), "AreaBit": (4700, 40)}
NAMED, EMPTY = "16712190", "16712188"
AREA_FLAGS = 0x04000000 | 0x20000000                 # inside, no take-off
NORTHREND_LIGHT = (569, 648, 569, 648, 3, 0, 0, 0)   # for a map without light rows: neutral daylight
LEVEL_CAP = 255
TABLES = ("Map", "MapDifficulty", "LoadingScreens", "AreaTable", "WMOAreaTable", "WorldMapArea", "DungeonMap", "DungeonMapChunk",
          "DungeonEncounter", "LFGDungeons", "AreaTrigger", "TransportAnimation", "Light", "LightParams", "LightintBand",
          "LightfloatBand", "LightSkybox", "GroundEffectTexture", "GroundEffectDoodad")
ORDERS = {"WMOAreaTable": lambda r: (MR.WA.s32(r[1]), MR.WA.s32(r[2]), MR.WA.s32(r[3]))}


def wago(name):
    return T.rows(WAGO + name + ".csv")


def first(table):
    a, step = BLOCKS[table]
    place = D.ORDER.index(M.map)
    if table == "WorldMapArea" and place > 4:      # 1250-1293 are other maps' rows in our CSV
        a = 3200
    if table == "Light" and place == 17:           # so are 7000-7002, and 7003-7316 are the Broken Isles' own
        a = 7340 - step * place
    return a + step * place


def make(table, **values):
    """a row of our table; a text column gets its mask"""
    head = MR.ours(table)[1]
    for h in head:
        if h.endswith("_Mask"):
            values.setdefault(h, NAMED if values.get(h[:-4] + "enUS") else EMPTY)
    return MR.make(head, **values)


def num(v, n=4):
    s = ("%.*f" % (n, float(v))).rstrip("0").rstrip(".")
    return "0" if s in ("-0", "") else s


def boxes():
    """{retail UiMap: ((x0, y0, x1, y1), [building groups])} of this map, from the retail client"""
    out = {}
    for r in sorted(T.rows(T.RET + "/UiMapAssignment.csv"), key=lambda r: r["WMOGroupID"] == "0"):
        if int(r["MapID"]) == M.map:
            box = tuple(float(r["Region[%d]" % k]) for k in (0, 1, 3, 4))
            b = out.setdefault(int(r["UiMapID"]), (box, set()))
            if b[0] != box and b[1] and r["WMOGroupID"] == "0":     # 1492's ship: the open air beside it has boxes of its own
                continue
            assert b[0] == box, r
            b[1].update({int(r["WMOGroupID"])} - {0})
    return out


def lights(notes):
    """Light, LightParams and the bands: the map's own rows of 7.3.5 through make_zone_lights.py, plus a row for the whole map"""
    d = M.R + "/light"
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d + "/csv/CDBC")
    os.makedirs(d + "/cdbc")
    os.makedirs(d + "/src")
    names = ("Light", "LightParams", "LightintBand", "LightfloatBand", "LightSkybox")
    mine = [r for r in wago("Light") if int(r["ContinentID"]) == M.map]
    base = {t: {r[0] for r in MR.ours(t)[2]} for t in names}
    if not mine:
        notes.append("Light: Legion has no row for this map; one row for the whole map with Northrend's neutral light, else the client draws it fully bright")
        return {"Light": [make("Light", ID=first("Light"), ContinentID=M.map, **{"LightParamsID_%d" % (k + 1): v for k, v in enumerate(NORTHREND_LIGHT)})]}
    for t in names:
        shutil.copyfile(T.CSVS + t + ".csv", "%s/csv/%s.csv" % (d, t))
    zero = {r["ID"] for r in mine if all(float(r["GameCoords_%d" % k]) == 0 for k in range(3))}
    if zero:                                       # Legion has a row for the whole map: the tool gives its colours to a row that is there
        MR.write(d + "/csv/Light.csv", *MR.ours("Light")[:2], MR.ours("Light")[2] + [[str(first("Light")), str(M.map)] + ["0"] * (len(MR.ours("Light")[1]) - 2)])
    for t in ("Light", "LightParams", "LightData", "LightSkybox", "ZoneLight", "ZoneLightPoint"):
        with open(WAGO + t + ".csv", encoding="utf-8-sig") as fh:
            head, rest = fh.readline(), fh.read()
        with open("%s/src/%s.csv" % (d, t), "w", encoding="utf-8", newline="\n") as fh:      # wago writes Pos_0, the tool reads Pos[0]
            fh.write(re.sub(r"_(\d+)\b", r"[\1]", head) + rest)
    params = sorted({int(r["LightParamsID_%d" % k]) for r in mine for k in range(8)} - {0})
    have = {int(r["LightParamID"]) for r in wago("LightData")}
    side = {"params": {str(p): first("LightParams") + k for k, p in enumerate(p for p in params if p in have)}, "skyboxes": {},
            "maps": {str(M.map): {"source": M.map, "default": None, "lights": {
                r["ID"]: first("Light") + 1 + k for k, r in enumerate(sorted((r for r in mine if r["ID"] not in zero), key=lambda r: int(r["ID"])))}}}}
    with open(d + "/csv/CDBC/ZoneLightImport.json", "w", encoding="utf-8") as fh:
        json.dump(side, fh)
    tool = [LIGHTS]
    if len(zero) == len(mine):                     # only a light for the whole map: the tool's report asks for the lowest id of no lights
        tool = ["-c", "import sys; f = sys.argv.pop(1); t = \"min(entry['lights'].values()), max(entry['lights'].values())\"; "
                "s = open(f, encoding='utf-8').read(); assert s.count(t) == 1; "
                "exec(compile(s.replace(t, '0, 0'), f, 'exec'), {'__name__': '__main__', '__file__': f})", LIGHTS]
    out = subprocess.run([sys.executable, "-B", "-X", "utf8", *tool, "--source", d + "/src", "--source-map", str(M.map), "--maps", str(M.map),
                          "--csv", d + "/csv", "--cdbc", d + "/cdbc", "--client", "test"], check=True, stdin=subprocess.DEVNULL,
                         stdout=subprocess.PIPE, stderr=subprocess.STDOUT, cwd=d).stdout.decode("utf-8", "replace")
    with open(d + "/make_zone_lights.log", "w", encoding="utf-8") as fh:
        fh.write(out)
    notes += ["Light: " + x for x in out.splitlines() if x.startswith(("skybox", "params without", "zone "))]
    res = {}
    for t in names:
        _bom, head, data = MR.read("%s/csv/%s.csv" % (d, t))
        res[t] = [r for r in data if r[0] not in base[t]]
    # the converter compares sky names as they are written: one that our table has as .mdx, or in other letters, is no new one
    stem = lambda s: os.path.splitext(s.lower().replace("/", "\\"))[0]                                      # noqa: E731
    have = {stem(r[1]): r[0] for r in MR.ours("LightSkybox")[2]}
    twins = {r[0]: have[stem(r[1])] for r in res["LightSkybox"] if stem(r[1]) in have}
    res["LightSkybox"] = [r for r in res["LightSkybox"] if r[0] not in twins]
    k = MR.ours("LightParams")[1].index("LightSkyboxID")
    for r in res["LightParams"]:
        r[k] = twins.get(r[k], r[k])
    if twins:
        notes[:] = [x for x in notes if not any(x.endswith("added as " + i) for i in twins)]
        notes.append("Light: skies our table has already: %s" % ", ".join(sorted(twins.values())))
    # sky models that d_map.py's step "sky" has staged: the converter knows only those the client has
    boxes_, theirs = T.sky_names(), {r[1].lower(): r[0] for r in MR.ours("LightSkybox")[2] + res["LightSkybox"]}
    par = {int(r["ID"]): int(r["LightSkyboxID"]) for r in wago("LightParams")}
    col, done = MR.ours("LightParams")[1].index("LightSkyboxID"), set()
    for p, d_ in side["params"].items():
        name, flags = boxes_.get(par[int(p)], ("", 0))
        for r in res["LightParams"]:
            if name and r[0] == str(d_) and r[col] in ("0", ""):
                if name not in theirs:
                    if not os.path.exists("%s/sky/baked/%s.m2" % (M.T, os.path.splitext(name)[0].replace("\\", "/"))):
                        notes.append("Light: sky model %s is neither in the client nor staged" % name)
                        continue
                    theirs[name] = str(par[int(p)])
                    res["LightSkybox"].append(make("LightSkybox", ID=par[int(p)], Name=name, Flags=flags))
                r[col] = theirs[name]
                done.add("%s %s" % (theirs[name], name))
    if done:
        notes[:] = [x for x in notes if not (x.startswith("Light: skybox") and any(y.split(" ", 1)[1] in x for y in done))]
        notes.append("Light: sky models %s" % ", ".join(sorted(done)))
    default = M.d.DEFAULT_LIGHT                    # the Light row whose colours the rest of the map takes
    if default and not any(all(float(r[k]) == 0 for k in (2, 3, 4)) for r in res["Light"]):
        like = next(r for r in res["Light"] if r[0] == str(side["maps"][str(M.map)]["lights"][str(default)]))
        res["Light"].insert(0, [str(first("Light")), str(M.map), "0", "0", "0", "0", "0"] + like[7:])
        notes.append("Light: row %d for the whole map takes the colours of Legion's row %d" % (first("Light"), default))
    return res


def lifts(notes):
    """TransportAnimation of the instance's lifts (LIFTS in the data file), from the retail client"""
    f = M.R + "/retail/TransportAnimation.csv"
    if M.d.LIFTS and not os.path.exists(f):
        os.makedirs(M.R + "/retail", exist_ok=True)
        subprocess.run(["node", "K:/Dark-Chaos/wow.export-main/tools/db2-decode.js", "--install", T.RETAIL, "--table", "TransportAnimation", "--out", f],
                       check=True, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=T.node_env())
    out, n = [], first("TransportAnimation")
    old = {int(r[1]) for r in MR.ours("TransportAnimation")[2]}
    src = T.rows(f) if M.d.LIFTS else []
    for e in M.d.LIFTS:
        q = sorted((r for r in src if int(r["TransportID"]) == e), key=lambda r: int(r["TimeIndex"]))
        assert q and e not in old, ("lift", e, len(q))
        for r in q:
            out.append(make("TransportAnimation", ID=n, TransportID=e, TimeIndex=r["TimeIndex"], PosX=num(r["Pos[0]"]), PosY=num(r["Pos[1]"]),
                            PosZ=num(r["Pos[2]"]), SequenceID=r["SequenceID"]))
            n += 1
        notes.append("Lift %d: goes %s yards, one round %s ms" % (e, " to ".join(num(v, 1) for v in (
            min(float(r["Pos[2]"]) for r in q), max(float(r["Pos[2]"]) for r in q))), q[-1]["TimeIndex"]))
    return out


def build(notes, held):
    new = {}
    d = M.d
    scr = next(r for r in wago("Map") if int(r["ID"]) == M.map)["LoadingScreenID"]
    raid = M.map in D.RAIDS                        # four difficulties, weekly lock (as Siege of Orgrimmar's rows)
    new["Map"] = [make("Map", ID=M.map, Directory=d.DIR, InstanceType=2 if raid else 1, MapName_Lang_enUS=d.NAME, AreaTableID=M.zone, LoadingScreenID=scr,
                       MinimapIconScale=1, CorpseMapID=getattr(d, "OUTSIDE_MAP", ISLES), CorpseX=num(d.OUTSIDE[0]), CorpseY=num(d.OUTSIDE[1]), TimeOfDayOverride=-1,
                       ExpansionID=2, MaxPlayers=0 if raid else 5, **({"Flags": 285} if raid else {}))]
    new["LoadingScreens"] = [make("LoadingScreens", ID=scr, Name=d.NAME, HasWideScreen=1,
                                  FileName="Interface\\Glues\\LoadingScreens\\loadscreen%s.blp" % d.DIR.lower())]
    new["MapDifficulty"] = [make("MapDifficulty", ID=first("MapDifficulty") + k, MapID=M.map, Difficulty=k, Message_Lang_enUS=text,
                                 RaidDuration=reset, MaxPlayers=5, Difficultystring=name) for k, (text, reset, name) in enumerate((
                                     ("", 0, ""), ("Heroic mode unlocked for %s." % d.NAME, 86400, "DUNGEON_DIFFICULTY_5PLAYER_HEROIC"),
                                     ("Mythic mode unlocked for %s." % d.NAME, 0, "DUNGEON_DIFFICULTY_5PLAYER_MYTHIC")))]
    if raid:
        new["MapDifficulty"] = [make("MapDifficulty", ID=first("MapDifficulty") + k, MapID=M.map, Difficulty=k, RaidDuration=604800, MaxPlayers=n_, Difficultystring=name,
                                     Message_Lang_enUS="You must be level 255 and in a raid group to enter.") for k, (n_, name) in enumerate((
                                         (10, "RAID_DIFFICULTY_10PLAYER"), (25, "RAID_DIFFICULTY_25PLAYER"), (10, "RAID_DIFFICULTY_10PLAYER_HEROIC"),
                                         (25, "RAID_DIFFICULTY_25PLAYER_HEROIC")))]
    # areas
    areas = sorted((r for r in wago("AreaTable") if int(r["ContinentID"]) == M.map and int(r["ID"]) not in d.NO_AREA), key=lambda r: (int(r["ID"]) != M.zone, int(r["ID"])))
    assert int(areas[0]["ID"]) == M.zone and all(int(r["ParentAreaID"]) in (0, M.zone) for r in areas), [r["ID"] for r in areas]
    new["AreaTable"] = [make("AreaTable", ID=r["ID"], ContinentID=M.map, ParentAreaID=0 if int(r["ID"]) == M.zone else M.zone,
                             AreaBit=first("AreaBit") + k, Flags=AREA_FLAGS, SoundProviderPrefUnderwater=11, AreaName_Lang_enUS=r["AreaName_lang"],
                             MinElevation=-500) for k, r in enumerate(areas)]
    assert len(areas) <= BLOCKS["AreaBit"][1]
    # ISLES_AREAS: areas of the isles that ground cells of this map name and the isles' own tiles do not: the isles' staged row, word for word
    more = set(getattr(d, "ISLES_AREAS", ())) - {int(r[0]) for r in MR.ours("AreaTable")[2]}
    if more:
        _b, head, isles_rows = MR.read(WORLD_ROWS + "/AreaTable.csv")
        got = [r for r in isles_rows if int(r[0]) in more]
        assert head == MR.ours("AreaTable")[1] and len(got) == len(more), more
        new["AreaTable"] += got
        notes.append("AreaTable: %s: the isles' own row, word for word (ground cells of this map name it, the isles' tiles do not)" % sorted(more))
    held["area sounds"] = [("area", r["ID"], r["AreaName_lang"], r["AmbienceID"], r["ZoneMusic"], r["IntroSound"], r["UwAmbience"]) for r in areas]
    # buildings: the island's rule, on this map's collision files
    MR.MAP, MR.VMAPS = M.map, M.S + "/server/vmaps"
    new["WMOAreaTable"] = MR.wmo_rows({int(r["ID"]) for r in areas}, held)[1]
    isles = {(r["WMOID"], r["NameSetID"], r["WMOGroupID"]): r for r in T.rows(WORLD_ROWS + "/WMOAreaTable.csv")}
    twice = [r for r in new["WMOAreaTable"] if tuple(r[1:4]) in isles]
    new["WMOAreaTable"] = [r for r in new["WMOAreaTable"] if tuple(r[1:4]) not in isles]
    notes.append("WMOAreaTable: %s; %d rows are among the isles' own rows and not repeated, %d of those name an area of the isles: %s" % (
        json.dumps(held["wmo"]), len(twice), sum(isles[tuple(r[1:4])]["AreaTableID"] != "0" for r in twice),
        sorted({isles[tuple(r[1:4])]["AreaTableID"] for r in twice} - {"0"})))
    # map window
    ui = boxes()
    x0, y0, x1, y1 = ui[d.UIMAP][0]
    wma = first("WorldMapArea")
    new["WorldMapArea"] = [make("WorldMapArea", ID=wma, MapID=M.map, AreaID=M.zone, AreaName=d.ART, LocLeft=num(y1, 3), LocRight=num(y0, 3),
                                LocTop=num(x1, 3), LocBottom=num(x0, 3), DisplayMapID=-1)]
    dm, ch = first("DungeonMap"), first("DungeonMapChunk")
    new["DungeonMap"], new["DungeonMapChunk"] = [], []
    for floor, (u, _name) in sorted(d.FLOORS.items()):
        x0, y0, x1, y1 = ui[u][0]
        new["DungeonMap"].append(make("DungeonMap", ID=dm + floor - 1, MapID=M.map, FloorIndex=floor, MinX=num(y0, 3), MaxX=num(y1, 3),
                                      MinY=num(x0, 3), MaxY=num(x1, 3), ParentWorldMapID=d.PARENT_MAP))
        for g in sorted(ui[u][1]):
            new["DungeonMapChunk"].append(make("DungeonMapChunk", ID=ch, MapID=M.map, WmoGroupID=g, DungeonMapID=dm + floor - 1, MinZ=-10000))
            ch += 1
    # bosses, group finder
    boss = {int(r["ID"]): r for r in wago("DungeonEncounter") if int(r["MapID"]) == M.map}
    assert set(boss) >= {e for e, _b in d.ENCOUNTERS}, sorted(boss)
    n = len(d.ENCOUNTERS)
    diffs = 4 if raid else 3                       # Antorus, the last in ORDER, runs over its block of 40 with 44 rows
    assert diffs * n <= BLOCKS["DungeonEncounter"][1] or M.map == D.ORDER[-1]
    new["DungeonEncounter"] = [make("DungeonEncounter", ID=first("DungeonEncounter") + diff * n + k, MapID=M.map, Difficulty=diff, OrderIndex=k,
                                    Bit=bit, Name_Lang_enUS=boss[e]["Name_lang"]) for diff in range(diffs) for k, (e, bit) in enumerate(d.ENCOUNTERS)]
    lv = (M.lo, M.hi, max(M.lo, M.hi - 1), M.lo, M.hi)
    new["LFGDungeons"] = [make("LFGDungeons", ID=i, Name_Lang_enUS=d.NAME, MinLevel=v[0], MaxLevel=v[1], Target_Level=v[2], Target_Level_Min=v[3],
                               Target_Level_Max=v[4], MapID=M.map, Difficulty=diff, Flags=3, TypeID=1, Faction=-1, TextureFilename=d.ART.upper(),
                               ExpansionLevel=2, Group_Id=4 + diff) for i, v, diff in ((d.LFG[0], lv, 0), (d.LFG[1], (LEVEL_CAP,) * 5, 1))]
    if getattr(d, "LFG_PARTS", None):              # an instance in halves (1651): (id, name, difficulty) per row
        new["LFGDungeons"] = [make("LFGDungeons", ID=i, Name_Lang_enUS=name, MinLevel=v[0], MaxLevel=v[1], Target_Level=v[2], Target_Level_Min=v[3],
                                   Target_Level_Max=v[4], MapID=M.map, Difficulty=diff, Flags=3, TypeID=1, Faction=-1, TextureFilename=d.ART.upper(),
                                   ExpansionLevel=2, Group_Id=4 + diff) for i, name, diff in d.LFG_PARTS for v in ((LEVEL_CAP,) * 5 if diff else lv,)]
    if raid:                                       # 10 and 25 players only, as every raid here
        for diff, r in enumerate(new["LFGDungeons"]):
            head = MR.ours("LFGDungeons")[1]
            for h, v in (("MinLevel", 255), ("Target_Level", 255), ("Target_Level_Min", 255), ("Difficulty", diff), ("Flags", 0), ("TypeID", 2), ("Group_Id", 8 + diff)):
                r[head.index(h)] = str(v)
    # ways in and out: (map, x, y, z, radius or (length, width, height, yaw))
    new["AreaTrigger"] = []
    for k, (_name, (mp, x, y, z, s)) in enumerate(d.TRIGGERS.items()):
        box = dict(Radius=s) if not isinstance(s, tuple) else dict(Box_Length=s[0], Box_Width=s[1], Box_Height=s[2], Box_Yaw=s[3])
        new["AreaTrigger"].append(make("AreaTrigger", ID=first("AreaTrigger") + k, ContinentID=mp, X=x, Y=y, Z=z, **box))
    new["TransportAnimation"] = lifts(notes)
    new.update(lights(notes))
    for t in ("GroundEffectTexture", "GroundEffectDoodad"):
        f = "%s/ground_effects/csv/%s.csv" % (M.T, t)
        new[t] = MR.read(f)[2] if os.path.exists(f) else []
    return {t: new[t] for t in TABLES if new.get(t)}


def by_map(new):
    """AreaTrigger: a new row goes behind the last old row of its map, else before the first row of a higher map"""
    old = MR.ours("AreaTrigger")[2]
    at = {r[0]: k for k, r in enumerate(old)}
    for r in new:
        mine = [k for k, x in enumerate(old) if int(x[1]) == int(r[1])]
        more = [k for k, x in enumerate(old) if int(x[1]) > int(r[1])]
        at[r[0]] = (mine[-1] if mine else more[0] - 1 if more else len(old)) + .5
    return lambda r: (at[r[0]], int(r[0]))


def taken(new, live):
    """{(table, where): ids} of ours that somebody else has"""
    MR.TABLES = tuple(TABLES)
    MR.OTHERS = ["K:/tmp/pandaria_step2", "K:/tmp/pandaria_area_retag", "K:/tmp/legion_step3", WORLD_ROWS, JT_ROWS] + [
        D.stage_of(m) + "/map_rows" for m in D.ORDER if m != M.map and os.path.isdir(D.stage_of(m) + "/map_rows")]
    MR.OWN = {M.stage} | {"K:/tmp/legion_step3/" + x for x in ("azsuna_before", "check_azsuna", "tools_before", "joint_before")}
    others, out, places = MR.other_tables(), {}, collections.Counter()
    # check/: compiled copies of a map_rows/ that is read itself; client_release/: rehearsals of client archives, whole tables that come and go
    others = {t: [p for p in ps if not re.search("/map_rows/check/|/client_release/", p.replace("\\", "/"))] for t, ps in others.items()}
    for t, r in new.items():
        ids = {int(x[0]) for x in r}
        assert len(ids) == len(r), (t, "an id twice")
        have = {"our CSV": {int(x[0]) for x in MR.ours(t)[2]}}
        for k, d in (("repo DBC", MR.LC.REPO + "/Custom/DBCs"), ("server DBC", MR.LC.SERVER_DBC)):
            f = "%s/%s.dbc" % (d, t)
            have[k] = {x[0] for x in MR.dbc_records(f, 1)} if os.path.exists(f) else set()
        for p in others[t]:
            if "retail_db2" in p or "/map_rows/light/" in p.replace("\\", "/"):      # a plain dump of Legion's table: the same ids are the same rows
                continue
            mine = {int(x[0]): x for x in r}
            same = 0
            if p.lower().endswith(".csv"):              # another stage may hold the very same row (plants)
                for x in MR.read(p)[2]:
                    if x[0].isdigit() and int(x[0]) in mine and len(x) == len(mine[int(x[0])]) and all(MR.same(a, b) for a, b in zip(x, mine[int(x[0])])):
                        same += 1
                        mine.pop(int(x[0]))
            have[p] = {i for i, _b in MR.records(p)} & set(mine) if same else {i for i, _b in MR.records(p)}
            if t == "AreaTable" and p.lower().endswith(".dbc"):      # compiled copies of the isles' stages hold ISLES_AREAS as well
                have[p] -= {int(x[0]) for x in r if int(x[1]) == ISLES}
        places[t] = len(have)
        for k, v in have.items():
            if ids & v:
                out[t, k] = sorted(ids & v)[:8]
    bits = {int(x[3]) for x in new["AreaTable"]} - {0}      # 0: nothing to explore
    used = {int(x[3]) for x in MR.ours("AreaTable")[2]} | {b for p in others["AreaTable"] for _i, b in MR.records(p)}
    if bits & used:
        out["AreaTable", "exploration bits"] = sorted(bits & used)
    if live:
        q = []
        for t in new:
            name = {"LightintBand": "", "LightfloatBand": "", "TransportAnimation": "transportanimation_dbc"}.get(t, t.lower() + "_dbc")
            if name:
                q.append("SELECT '%s', ID FROM %s WHERE ID IN (%s)" % (t, name, ",".join(x[0] for x in new[t])))
        q.append("SELECT 'areatrigger', entry FROM areatrigger WHERE entry IN (%s)" % ",".join(x[0] for x in new["AreaTrigger"]))
        host = MR_HOST[:-1] + ["nice mysql -N -B --force acore_world"]
        r = subprocess.run(host, input=(";\n".join(q) + ";\n").encode(), stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        for x in r.stdout.decode().split("\n"):
            if "\t" in x:
                t, i = x.split("\t")
                out.setdefault((t, "live database"), []).append(int(i))
        lost = [x[-90:] for x in r.stderr.decode().split("\n") if "ERROR" in x]
        print("live database asked; tables it does not have:", lost)
    print("places looked at per table:", dict(places))
    return out


JT_ROWS = T.JT + "/ground_effects/csv"
MR_HOST = ["ssh", "-o", "BatchMode=yes", "wowcore@192.168.178.175", ""]


def main():
    T.setup(int(sys.argv[1]))
    notes, held = [], {"other bits": set()}
    MR.OUT = M.R
    new = build(notes, held)
    for f in os.listdir(M.R):
        if f.endswith(".csv"):
            os.remove(M.R + "/" + f)
    for t, r in new.items():
        MR.write("%s/%s.csv" % (M.R, t), *MR.ours(t)[:2], r)
    clash = taken(new, "--live" in sys.argv)
    shutil.rmtree(M.R + "/check", ignore_errors=True)
    lines = ["# Map %d %s: staged rows" % (M.map, M.d.NAME), "", "Written by tools/d_map_rows.py.", "", "| Table | rows | ids | rows before / after |", "|---|---|---|---|"]
    for t, r in new.items():
        n = MR.compile_check(t, MR.ours(t)[1], r, order=by_map(r) if t == "AreaTrigger" else ORDERS.get(t))
        ids = sorted(int(x[0]) for x in r)
        run, parts = [ids[0], ids[0]], []
        for i in ids[1:] + [None]:
            if i is not None and i == run[1] + 1:
                run[1] = i
                continue
            parts.append("%d" % run[0] if run[0] == run[1] else "%d-%d" % tuple(run))
            run = [i, i]
        lines.append("| %s | %d | %s | %d / %d |" % (t, len(r), ", ".join(parts[:14]) + (" ..." if len(parts) > 14 else ""), *n))
    with open(M.R + "/sounds_later.csv", "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh)
        w.writerow(["Kind", "ID", "Name", "AmbienceID", "ZoneMusic", "IntroSound", "UwAmbience"])
        w.writerows(r for r in held["area sounds"] + held["wmo sounds"] if any(MR.LC.I(x) for x in r[3:]))
    lines += ["", "Area triggers: " + "; ".join("%d %s" % (first("AreaTrigger") + k, n) for k, n in enumerate(M.d.TRIGGERS)), ""] + ["- " + x for x in notes]
    if M.d.FLOORS:
        lines += ["", "Names of the floors for the map window (DC-Mapupgrades/Core.lua, DUNGEON_FLOOR_NAMES):", ""]
        lines += ['    DUNGEON_FLOOR_%s%d = "%s",' % (M.d.ART.upper(), f, n) for f, (_u, n) in sorted(M.d.FLOORS.items())]
    lines += ["", "Ids somebody else has: " + (json.dumps({" / ".join(k): v for k, v in clash.items()}) if clash else "none")]
    with open(M.R + "/rows.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("\n".join(x[:400] for x in lines))
    sys.exit(1 if clash else 0)


if __name__ == "__main__":
    main()
