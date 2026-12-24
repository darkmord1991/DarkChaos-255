#!/usr/bin/env python3
"""Broken Isles terrain: the table rows and map pictures that go with one release of tiles, for every release after Azsuna's.

    python p1_client_rows.py build  <release>    STAGE ONLY: only what the shared CSVs (Custom/CSV DBC) do not have yet
    python p1_client_rows.py fits   <release>    do the shared CSVs and the client's tables still look as at the build? 0 = yes
    python p1_client_rows.py repo   <release>    after the client write was proven: CSVs, DBCs and .cdbc into Custom/, copies of the old
                                                 files first (<out>/repo_before). No git add
    python p1_client_rows.py verify <release>    every file of the package read back from the test client

Writes K:/tmp/legion_step3/terrain/rows/<release>/: rows/ (only ours), csv/ (shared CSV + ours, old lines byte for byte), dbc/, client/ (tables
and pictures under their client path), numbers.json, manifest.json.

All rows come from K:/tmp/legion_step1/map_rows (world layer), so ids stay the same whatever comes first. Picked for a release:
areas of its ground cells, buildings with their name set, areas these name, parents; lights that reach over its tiles, with their colours and
skies; outlines of light that touch them; map windows (MAPS) with pieces, floors and pictures; plants of the ground; flight points of the zones,
lines between points that are there; inn triggers of the zones. Order: AreaTrigger before the first row of a higher map (the client stops
there), TaxiPath by id, TaxiPathNode by (path, node), WMOAreaTable by its key, everything else at the end.
Built on w_azsuna_client.py (its Csv, compiler and reader), which is not changed.
"""
import collections
import csv
import glob
import hashlib
import json
import math
import os
import re
import shutil
import struct
import sys
import time

sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), "K:/tmp/legion_step1/terrain/tools"]
import tree_check as TC                                                # noqa: E402
import w_azsuna_client as A                                            # noqa: E402

T = "K:/tmp/legion_step1/terrain/"
R = T + "client/"
A.ROWS = ROWS = "K:/tmp/legion_step1/map_rows"
ROOT = "K:/tmp/legion_step3/terrain/rows/"
WORLD = "K:/tmp/legion_step3/world"
# release: its zones, rings of sea, map windows, zones released before it (their flight points and inns count too)
_FIRST = ["azsuna", "eye", "dalaran"]
RELEASES = {"dalaran": (["dalaran"], 0, (1226,), ["azsuna", "eye"]),
            "suramar": (["suramar"], 4, (1232,), _FIRST),
            "zones3": (["valsharah", "highmountain", "stormheim"], 4, (1228, 1229, 1231), _FIRST + ["suramar"]),       # if Suramar went in alone
            # the four in one write, and the Broken Shore as scenery
            "zones5": (["suramar", "valsharah", "highmountain", "stormheim", "brokenshore"], 4, (1228, 1229, 1231, 1232), _FIRST)}
SCENERY = {"brokenshore"}                                              # tiles without content yet: no flight points, no inns, no map window
ZONE = {"dalaran": 7502, "azsuna": 7334, "eye": 7578, "valsharah": 7558, "highmountain": 7503, "stormheim": 7541, "suramar": 7637, "brokenshore": 7543}
NODBC = {"LightintBand": "LightIntBand", "LightfloatBand": "LightFloatBand"}
CDBC = ("CDBC/ZoneLight", "CDBC/ZoneLightPoint")
SIZE = 1600 / 3


def tiles_of(zones, rings):
    z = json.load(open(T + "zone_tiles.json"))
    p = lambda t: tuple(map(int, t.split("_")))                        # noqa: E731
    land = [p(t) for k in zones for t in z[k]]
    return sorted(set(land) | {p(t) for t in z["sea"] if rings and min(max(abs(p(t)[0] - a), abs(p(t)[1] - b)) for a, b in land) <= rings})


def zone_at(x, y, parent):
    """the zone of the ground cell under a point (a border tile carries cells of two zones)"""
    a, b = 32 - y / SIZE, 32 - x / SIZE
    d = open("%sworld/maps/DCBrokenIsles/DCBrokenIsles_%d_%d.adt" % (R, a, b), "rb").read()
    o = struct.unpack_from("<I", d, d.index(b"NICM") + 8 + 16 * (int(b % 1 * 16) * 16 + int(a % 1 * 16)))[0]
    assert d[o:o + 4] == b"KNCM"
    area = struct.unpack_from("<I", d, o + 8 + 0x34)[0]
    while parent.get(area):
        area = parent[area]
    return area


def asked(tiles):
    """what the tiles name: areas, plants, (building, name set); building -> its own number"""
    area, plant, pairs, num = collections.Counter(), set(), set(), {}
    for x, y in tiles:
        b = open("%sworld/maps/DCBrokenIsles/DCBrokenIsles_%d_%d.adt" % (R, x, y), "rb").read()
        r = TC.adt(b)
        area += r["area"]
        plant |= set(r["eff"]) - {0, 0xFFFFFFFF}
        ch, o = {}, 0
        while o + 8 <= len(b):
            n = struct.unpack_from("<I", b, o + 4)[0]
            ch.setdefault(b[o:o + 4][::-1], b[o + 8:o + 8 + n])
            o += 8 + n
        off = struct.unpack("<%dI" % (len(ch[b"MWID"]) // 4), ch[b"MWID"])
        for i in range(0, len(ch[b"MODF"]), 64):
            o = off[struct.unpack_from("<I", ch[b"MODF"], i)[0]]
            name = ch[b"MWMO"][o:ch[b"MWMO"].index(b"\0", o)].decode("latin1").replace("\\", "/").lower()
            if name not in num:
                d = open(R + name, "rb").read()
                num[name] = struct.unpack_from("<I", d, d.index(b"DHOM") + 8 + 32)[0]
            pairs.add((num[name], struct.unpack_from("<H", ch[b"MODF"], i + 60)[0]))
    return area, plant, pairs


def reaches(x, z, end, tiles):
    return any(math.hypot(max(a * SIZE - x, 0, x - (a + 1) * SIZE), max(b * SIZE - z, 0, z - (b + 1) * SIZE)) < end for a, b in tiles)


def pick(release):
    zones, rings, maps, before = RELEASES[release]
    tiles = set(tiles_of(zones, rings))
    zone_ids = {ZONE[z] for z in zones + before if z not in SCENERY}
    note, out = {"tiles": len(tiles)}, {}
    have = lambda t: {int(r[0]) for r in A.Csv("%s/%s.csv" % (A.SHARED, t)).rows}                 # noqa: E731
    area, plant, pairs = asked(tiles)
    head, wmo = A.ours("WMOAreaTable")
    wmo = [r for r in wmo if (int(r[1]), int(r[2])) in pairs]
    out["WMOAreaTable"] = (head, wmo)
    ah, areas = A.ours("AreaTable")
    known, par = {int(r[0]): r for r in areas}, ah.index("ParentAreaID")
    want = set(map(int, area)) | {int(r[head.index("AreaTableID")]) for r in wmo} - {0}
    note["areas without a row of ours"] = sorted(a for a in want if a not in known)
    want &= set(known)
    parent = {a: int(r[par]) for a, r in known.items()}
    mine = lambda r: zone_at(float(r[2]), float(r[3]), parent) in zone_ids                       # noqa: E731
    want |= {int(known[a][par]) for a in want} - {0}
    out["AreaTable"] = (ah, [r for r in areas if int(r[0]) in want])
    h, rows = A.ours("WorldMapArea")
    out["WorldMapArea"] = (h, [r for r in rows if int(r[0]) in maps])
    h, rows = A.ours("WorldMapOverlay")
    out["WorldMapOverlay"] = (h, [r for r in rows if int(r[1]) in maps])
    # floors: a window names its first floor, the floors of one building stand together
    h, rows = A.ours("DungeonMap")
    first = {int(r[A.ours("WorldMapArea")[0].index("DefaultDungeonFloor")]) for r in out["WorldMapArea"][1]} - {0}
    out["DungeonMap"] = (h, rows if first & {int(r[0]) for r in rows} else [])
    floors = {r[0] for r in out["DungeonMap"][1]}
    h, rows = A.ours("DungeonMapChunk")
    out["DungeonMapChunk"] = (h, [r for r in rows if r[h.index("DungeonMapID")] in floors])
    # light
    h, rows = A.ours("Light")
    lights = [r for r in rows if not any(float(v) for v in r[2:5]) or reaches(float(r[2]) / 36, float(r[4]) / 36, float(r[6]) / 36, tiles)]
    zh, zl = A.ours("CDBC/ZoneLight")
    ph, zp = A.ours("CDBC/ZoneLightPoint")
    ring = collections.defaultdict(list)
    for r in zp:
        ring[r[1]].append((float(r[2]), float(r[3])))
    def touches(p):                                                    # box of the outline over a tile: enough, more rows do no harm
        a, b = [v[0] for v in p], [v[1] for v in p]
        # the points count from the map's corner like the lights (17066.666 - world y, 17066.666 - world x), not in world coordinates
        return any(min(a) <= (x + 1) * SIZE and max(a) >= x * SIZE and min(b) <= (y + 1) * SIZE and max(b) >= y * SIZE for x, y in tiles)
    out["CDBC/ZoneLight"] = (zh, [r for r in zl if touches(ring[r[0]])])
    ids = {r[0] for r in out["CDBC/ZoneLight"][1]}
    out["CDBC/ZoneLightPoint"] = (ph, [r for r in zp if r[1] in ids])
    ids = {r[3] for r in out["CDBC/ZoneLight"][1]} | {r[0] for r in lights}
    out["Light"] = (h, [r for r in rows if r[0] in ids])
    params = {int(v) for r in out["Light"][1] for v in r[7:15]} - {0}
    h, rows = A.ours("LightParams")
    out["LightParams"] = (h, [r for r in rows if int(r[0]) in params])
    sky = {int(r[2]) for r in out["LightParams"][1]} - {0}
    h, rows = A.ours("LightSkybox")
    out["LightSkybox"] = (h, [r for r in rows if int(r[0]) in sky])
    for t, n in (("LightintBand", 18), ("LightfloatBand", 6)):
        h, rows = A.ours(t)
        out[t] = (h, [r for r in rows if (int(r[0]) - 1) // n + 1 in params])
    # plants
    with open(T + "ground_effects/csv/GroundEffectTexture.csv", encoding="utf-8-sig", newline="") as fh:
        rows = list(csv.reader(fh))
    out["GroundEffectTexture"] = (rows[0], [r for r in rows[1:] if int(r[0]) in plant])
    note["plants without a row"] = sorted(plant - {int(r[0]) for r in rows[1:]} - have("GroundEffectTexture"))
    # flights and inns
    h, rows = A.ours("TaxiNodes")
    old = {int(r[0]) for r in A.Csv(A.SHARED + "/TaxiNodes.csv").rows if r[1] == str(A.MAP)}
    out["TaxiNodes"] = (h, [r for r in rows if mine(r)])
    points = old | {int(r[0]) for r in out["TaxiNodes"][1]}
    h, rows = A.ours("TaxiPath")
    out["TaxiPath"] = (h, [r for r in rows if int(r[1]) in points and int(r[2]) in points])
    lines = {r[0] for r in out["TaxiPath"][1]}
    h, rows = A.ours("TaxiPathNode")
    out["TaxiPathNode"] = (h, [r for r in rows if r[1] in lines])
    h, rows = A.ours("AreaTrigger")
    out["AreaTrigger"] = (h, [r for r in rows if mine(r)])
    for t, (h, rows) in list(out.items()):
        there = have(t)
        new = [r for r in rows if int(r[0]) not in there]
        note[t] = "%d asked for, %d in the shared CSV already" % (len(rows), len(rows) - len(new))
        if new:
            out[t] = (h, new)
        else:
            out.pop(t)
    note["skies"] = [r[1].replace("\\", "/").lower() for r in out.get("LightSkybox", ((), ()))[1]]
    note["flight points"] = [r[5] for r in out.get("TaxiNodes", ((), ()))[1]]
    return out, note


def merged(t, base, rows):
    i32 = A.s32
    if t == "AreaTrigger":                                             # one run per map, and no row of a higher map before it
        at = next(i for i, r in enumerate(base.rows) if int(r[1]) > A.MAP)
        assert not any(r[1] == str(A.MAP) for r in base.rows[at:]), "rows of the map behind a higher one"
        body = base.recs[1:1 + at] + [base.line(r) for r in rows] + base.recs[1 + at:]
        return (b"\xef\xbb\xbf" if base.bom else b"") + (base.recs[0] + "".join(body)).encode("utf-8")
    key = {"WMOAreaTable": lambda r: (i32(r[1]), i32(r[2]), i32(r[3])), "TaxiPath": lambda r: int(r[0]),
           "TaxiPathNode": lambda r: (int(r[1]), int(r[2]))}.get(t)
    return base.merged(rows, key)


def pictures(release, out, note, test):
    """map windows, flight map, sky models that the test client lacks: [(source, client path)]"""
    art, files = WORLD + "/client/", []
    zones = {r[3] for r in out.get("WorldMapArea", ((), ()))[1]}
    for d in sorted(zones):
        files += [(p.replace("\\", "/"), "Interface/WorldMap/%s/%s" % (d, os.path.basename(p))) for p in sorted(glob.glob("%sInterface/WorldMap/%s/*" % (art, d)))]
    if "TaxiNodes" in out:
        files.append((art + "Interface/TaxiFrame/TaxiMap1220.blp", "Interface/TaxiFrame/TaxiMap1220.blp"))
    sky, names = WORLD + "/sky/baked/", set()
    for m in note["skies"]:
        m = re.sub(r"\.mdx$", ".m2", m)
        d = open(sky + m, "rb").read()
        nt, ot = struct.unpack_from("<2I", d, 0x50)
        names |= {m} | {"%s%02d.skin" % (m[:-3], i) for i in range(struct.unpack_from("<I", d, 0x44)[0])}
        for i in range(nt):
            kind, _f, n, o = struct.unpack_from("<4I", d, ot + 16 * i)
            if kind == 0 and n > 1:
                names.add(d[o:o + n - 1].decode("latin1").replace("\\", "/").lower())
    files += [(sky + f, f) for f in sorted(names)]
    keep = [(s, d) for s, d in files if not test.exists(d.replace("/", "\\"))]
    note["pictures the client has already"] = len(files) - len(keep)
    for s, _d in keep:
        if s.lower().endswith(".blp"):
            b = open(s, "rb").read(20)
            assert b[:4] == b"BLP2" and b[8] in (1, 2, 3) and (b[8] != 2 or b[11] in (0, 1)), s
    return keep


def build(release):
    dst = ROOT + release
    if os.path.isdir(dst):
        os.rename(dst, dst + time.strftime("_old_%H%M%S"))
    for d in ("rows/CDBC", "csv/CDBC", "dbc", "client/DBFilesClient", "check"):
        os.makedirs("%s/%s" % (dst, d))
    out, note = pick(release)
    chains = A.clients()
    man, table, bad = {"base": {}, "client": {}, "files": {}}, {}, []
    for t, (h, rows) in sorted(out.items()):
        base = A.Csv("%s/%s.csv" % (A.SHARED, t))
        assert h == base.header, (t, "header")
        man["base"][t] = base.md5
        name, ids = t.split("/")[-1], {int(r[0]) for r in rows}
        assert len(ids) == len(rows), t
        with open("%s/rows/%s.csv" % (dst, t), "wb") as fh:
            fh.write((base.line(h) + "".join(base.line(r) for r in rows)).encode("utf-8"))
        with open("%s/csv/%s.csv" % (dst, t), "wb") as fh:
            fh.write(merged(t, base, rows))
        if t in CDBC:
            f = name + ".cdbc"
            with open("%s/dbc/%s" % (dst, f), "wb") as fh:
                fh.write(A.cdbc_append(name, rows))
            here = open("%s/CDBCs/%s" % (A.REPO, f), "rb").read()
            if chains["test"].read("DBFilesClient\\" + f) != here:
                bad.append(f + ": the client's file is not the one in Custom/CDBCs")
            n_old = len(base.rows)
        else:
            f = NODBC.get(name, name) + ".dbc"
            fields = A.compile_csv(t, "%s/csv/%s.csv" % (dst, t), "%s/dbc/%s" % (dst, f))
            A.compile_csv(t, "%s/%s.csv" % (A.SHARED, t), "%s/check/%s" % (dst, f))
            a, b = A.records("%s/check/%s" % (dst, f), fields), A.records("%s/dbc/%s" % (dst, f), fields)
            assert [r for r in b if r[0] not in ids] == a and len(b) == len(a) + len(rows), (t, "an old row changed or moved")
            got = dict(b)
            for r in rows:
                for (n, ty), cell, raw in zip(fields, r, got[int(r[0])]):
                    v = raw.decode("utf-8") if ty == "string" else struct.unpack("<f", raw)[0] if ty == "float" else struct.unpack("<i", raw)[0]
                    assert v == cell if ty == "string" else abs(v - float(cell or 0)) <= 1e-5 * max(1, abs(v)) if ty == "float" else v == A.s32(cell or 0), (t, r[0], n, cell, v)
            n_old = len(a)
            for c in ("test", "live"):
                raw = chains[c].read("DBFilesClient\\" + f)
                with open("%s/check/%s.%s" % (dst, f, c), "wb") as fh:
                    fh.write(raw)
                cl = A.records("%s/check/%s.%s" % (dst, f, c), fields)
                clash = ids & {i for i, _v in cl}
                if clash:
                    bad.append("%s: ids in the %s client already: %s" % (t, c, sorted(clash)[:5]))
                if c == "test":
                    man["client"][f] = hashlib.md5(raw).hexdigest()
                    odd = [(x[0], [(n, u, v) for (n, _ty), u, v in zip(fields, x[1], y[1]) if u != v]) for x, y in zip(a, cl) if x != y]
                    if len(a) != len(cl) or odd:
                        note["%s: client and shared CSV differ" % t] = "%d / %d rows, %s" % (len(cl), len(a), str(odd[:3])[:300])
        table[t] = {"file": f, "ours": len(rows), "before": n_old, "ids": [min(ids), max(ids)]}
        shutil.copyfile("%s/dbc/%s" % (dst, f), "%s/client/DBFilesClient/%s" % (dst, f))
        for q in ("dbc/" + f, "csv/%s.csv" % t):
            man["files"][q] = hashlib.md5(open("%s/%s" % (dst, q), "rb").read()).hexdigest()
    files = pictures(release, out, note, chains["test"])
    for s, d in files:
        p = "%s/client/%s" % (dst, d)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        shutil.copyfile(s, p)
    bad += closure(dst, out, files, chains["test"])
    for dp, _d, fn in os.walk(dst + "/client"):
        for f in fn:
            p = os.path.join(dp, f)
            man["files"][os.path.relpath(p, dst).replace("\\", "/")] = hashlib.md5(open(p, "rb").read()).hexdigest()
    shutil.rmtree(dst + "/check")
    json.dump(man, open(dst + "/manifest.json", "w"), indent=1)
    json.dump({"tables": table, "notes": note, "faults": bad, "pictures": len(files)}, open(dst + "/numbers.json", "w"), indent=1)
    for t, v in table.items():
        print("%-22s ours %5d, before %6d, ids %d..%d" % (t, v["ours"], v["before"], *v["ids"]))
    print("pictures:", len(files), collections.Counter(d.rsplit("/", 1)[0] for _s, d in files))
    print(json.dumps(note, indent=1))
    print("FAULTS", bad) if bad else print("all checks passed")
    return 1 if bad else 0


def closure(dst, out, files, test):
    """every new row finds what it names, in the merged tables, in the package or in the client"""
    pack, bad = {d.lower() for _s, d in files}, []
    there = lambda f: f.replace("\\", "/").lower() in pack or test.exists(f.replace("/", "\\"))      # noqa: E731
    def ids(t):
        p = "%s/csv/%s.csv" % (dst, t)
        return {int(r[0]) for r in A.Csv(p if os.path.exists(p) else "%s/%s.csv" % (A.SHARED, t)).rows}
    new = lambda t: out[t][1] if t in out else []                      # noqa: E731
    if "Light" in out:
        lp = ids("LightParams")
        bad += ["Light %s: colours %s" % (r[0], p) for r in new("Light") for p in map(int, r[7:15]) if p and p not in lp]
    if "LightParams" in out:
        ib, fb, sk = ids("LightintBand"), ids("LightfloatBand"), ids("LightSkybox")
        for r in new("LightParams"):
            p = int(r[0])
            if any((p - 1) * 18 + b + 1 not in ib for b in range(18)) or any((p - 1) * 6 + b + 1 not in fb for b in range(6)) or int(r[2]) not in sk | {0}:
                bad.append("LightParams %d: bands or sky" % p)
    bad += ["LightSkybox %s: %s" % (r[0], r[1]) for r in new("LightSkybox") if not there(re.sub(r"(?i)\.mdx$", ".m2", r[1]))]
    at = ids("AreaTable")
    if "AreaTable" in out:
        i = out["AreaTable"][0].index("ParentAreaID")
        bad += ["AreaTable %s: parent" % r[0] for r in new("AreaTable") if int(r[i] or 0) not in at | {0}]
    if "WMOAreaTable" in out:
        i = out["WMOAreaTable"][0].index("AreaTableID")
        bad += ["WMOAreaTable %s: area %s" % (r[0], r[i]) for r in new("WMOAreaTable") if int(r[i]) not in at | {0}]
    dm = ids("DungeonMap")
    wm = ids("WorldMapArea")
    for r in new("WorldMapArea"):
        d, floor = r[3], int(r[9])
        if floor and floor not in dm or int(r[10]) not in wm | {0}:
            bad.append("WorldMapArea %s: floor or parent" % r[0])
        want = ["Interface\\WorldMap\\%s\\%s%d_%d.blp" % (d, d, int(f[2]), i) for f in new("DungeonMap") for i in range(1, 13)] if floor \
            else ["Interface\\WorldMap\\%s\\%s%d.blp" % (d, d, i) for i in range(1, 13)]
        bad += ["WorldMapArea %s: %s" % (r[0], f) for f in want if not there(f)]
    bad += ["DungeonMap %s: parent" % r[0] for r in new("DungeonMap") if int(r[7]) not in wm]
    bad += ["DungeonMapChunk %s: floor" % r[0] for r in new("DungeonMapChunk") if int(r[3]) not in dm]
    tn, tp = ids("TaxiNodes"), ids("TaxiPath")
    bad += ["TaxiPath %s: point" % r[0] for r in new("TaxiPath") if not {int(r[1]), int(r[2])} <= tn]
    bad += ["TaxiPathNode %s: line" % r[0] for r in new("TaxiPathNode") if int(r[1]) not in tp]
    n = collections.Counter(r[1] for r in new("TaxiPathNode"))
    bad += ["TaxiPath %s has no way points" % r[0] for r in new("TaxiPath") if n[r[0]] < 2]
    if new("TaxiNodes") and not there("Interface\\TaxiFrame\\TaxiMap1220.blp"):
        bad.append("no picture for the flight map")
    if "GroundEffectTexture" in out:
        gd = ids("GroundEffectDoodad")
        bad += ["GroundEffectTexture %s: plant %s" % (r[0], r[k]) for r in new("GroundEffectTexture") for k in range(1, 5) if A.s32(r[k]) > 0 and int(r[k]) not in gd]
    # the client's own scan of AreaTrigger: from the first row of the map to the first row of a higher one
    if "AreaTrigger" in out:
        rows, run = A.Csv(dst + "/csv/AreaTrigger.csv").rows, []
        for r in rows:
            if int(r[1]) > A.MAP:
                break
            if int(r[1]) == A.MAP:
                run.append(r[0])
        if not {r[0] for r in new("AreaTrigger")} <= set(run):
            bad.append("AreaTrigger: the client would not find our rows")
    return bad


def fits(release):
    dst = ROOT + release
    man, test = json.load(open(dst + "/manifest.json")), A.clients()["test"]
    a = [t for t, m in man["base"].items() if A.Csv("%s/%s.csv" % (A.SHARED, t)).md5 != m]
    b = [f for f, m in man["client"].items() if hashlib.md5(test.read("DBFilesClient\\" + f)).hexdigest() != m]
    c = [f for f, m in man["files"].items() if hashlib.md5(open("%s/%s" % (dst, f), "rb").read()).hexdigest() != m]
    print("changed since the build: shared CSVs %s; tables of the client %s; files of the package %s" % (a or "none", b or "none", c or "none"))
    return 1 if a or b or c else 0


def verify(release):
    dst = ROOT + release
    man, test, bad, n = json.load(open(dst + "/manifest.json")), A.clients()["test"], [], 0
    for f, m in man["files"].items():
        if f.startswith("client/"):
            b, n = test.read(f[7:].replace("/", "\\")), n + 1
            if b is None or hashlib.md5(b).hexdigest() != m:
                bad.append(f)
    print("read back from the test client: %d files, %d wrong %s" % (n, len(bad), bad[:10]))
    return 1 if bad else 0


def repo(release):
    dst = ROOT + release
    man, num = json.load(open(dst + "/manifest.json")), json.load(open(dst + "/numbers.json"))
    a = [t for t, m in man["base"].items() if A.Csv("%s/%s.csv" % (A.SHARED, t)).md5 != m]
    # the client write is proven by p1_client_release.py (read back, installed.json); its copy of what went in must be this package. No archive is opened here
    # (<release>_light: the light outlines that went in with a write of their own on 12-24)
    done = sorted((p for n in ("rows", "light") for p in glob.glob("K:/tmp/legion_step3/terrain/client_release/%s_%s_test/installed_*/tree" % (release, n))),
                  key=lambda p: p.replace("\\", "/").split("/")[-2])
    want = {f[7:]: m for f, m in man["files"].items() if f.startswith("client/")}
    wrong = [f for f, m in want.items() if not done or not os.path.exists(done[-1] + "/" + f) or hashlib.md5(open(done[-1] + "/" + f, "rb").read()).hexdigest() != m]
    if a or wrong:
        sys.exit("not copied. Shared CSVs changed since the build: %s; not in the client: %s" % (a or "none", wrong[:5] or "none"))
    for t, v in num["tables"].items():
        for src, to in (("csv/%s.csv" % t, "CSV DBC/%s.csv" % t), ("dbc/" + v["file"], ("CDBCs/" if t in CDBC else "DBCs/") + v["file"])):
            old = "%s/repo_before/%s" % (dst, to)
            os.makedirs(os.path.dirname(old), exist_ok=True)
            assert not os.path.exists(old), old
            shutil.copy2("%s/%s" % (A.REPO, to), old)
            shutil.copyfile("%s/%s" % (dst, src), "%s/%s" % (A.REPO, to))
            print("copied", to)
    return 0


if __name__ == "__main__":
    sys.exit({"build": build, "fits": fits, "verify": verify, "repo": repo}[sys.argv[1]](sys.argv[2]))
