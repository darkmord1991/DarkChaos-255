#!/usr/bin/env python3
"""Broken Isles, world layer: the tables and pictures the test client needs with the Azsuna terrain (owner's order 12-23). STAGE ONLY.

    python w_azsuna_client.py           build the package and check it (about 20 seconds)
    python w_azsuna_client.py --check   only look whether the package still fits today's shared CSVs (0 = yes)
    python w_azsuna_client.py --verify  after the client write: every file of the package read back from the test client and compared
    python w_azsuna_client.py --repo    copy the tables into Custom/CSV DBC, Custom/DBCs and Custom/CDBCs (for the person who has just
                                        written the client; refuses when a shared CSV has changed since the build)

Writes K:/tmp/legion_step3/world/azsuna_client/
  rows/     only our new rows                      csv/   today's shared CSV with our rows, every old line byte for byte
  dbc/      csv/ compiled, plus the two .cdbc      client/ everything under its client path (the tables too), for dc_mpq_deploy.py
  manifest.json, README.md

What goes in: exactly the rows that something on the release's 245 tiles asks for (tiles: the terrain helper's tiles.json): the areas
of the terrain cells, the buildings placed there (WMO, name set) and the areas these name, the parents, the map window of Azsuna and
the Eye, the lights a camera on those tiles can stand in. All rows come from map_rows/ (p1_map_rows.py, w_worldmap.py, w_lights.py),
so the ids stay the same when the other zones follow. Order in the files: WMOAreaTable by its key, all others at the end.
"""
import collections
import csv
import hashlib
import io
import json
import os
import re
import shutil
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, "K:/Dark-Chaos/wow.export-main/tools", "K:/Dark-Chaos/retroport_tools"]
import csv2wdbc as C  # noqa: E402
import dc_mpq_layout  # noqa: E402

MAP, FOLDER = 1220, "DCBrokenIsles"
WORLD = "K:/tmp/legion_step3/world"
ROWS, OUT = WORLD + "/map_rows", WORLD + "/azsuna_client"
REPO = "K:/Dark-Chaos/DarkChaos-255-Master/Custom"
SHARED = REPO + "/CSV DBC"
TERRAIN = "K:/tmp/legion_step1/terrain"
NEED = "K:/tmp/legion_step3/terrain/rows_needed_azsuna.json"
TILES = "K:/tmp/legion_step3/terrain/azsuna_release/tiles.json"
SERVER_DBC = "K:/Dark-Chaos/Server/data/dbc"
CHECKS = "K:/Dark-Chaos/darkclient335/Tools/DarkChaosChecks"
MAPS = (1225, 1227, 1236)                          # Broken Isles, Azsuna, Eye of Azshara
# table: name of the .dbc
TABLES = {"Map": "Map", "LoadingScreens": "LoadingScreens", "AreaTable": "AreaTable", "WMOAreaTable": "WMOAreaTable",
          "WorldMapArea": "WorldMapArea", "WorldMapContinent": "WorldMapContinent", "WorldMapOverlay": "WorldMapOverlay",
          "Light": "Light", "LightParams": "LightParams", "LightintBand": "LightIntBand", "LightfloatBand": "LightFloatBand",
          "LightSkybox": "LightSkybox", "GroundEffectTexture": "GroundEffectTexture"}
CDBC = {"CDBC/ZoneLight": "ZoneLight", "CDBC/ZoneLightPoint": "ZoneLightPoint"}
LIVE = {"Map": "map_dbc", "AreaTable": "areatable_dbc", "WMOAreaTable": "wmoareatable_dbc", "WorldMapArea": "worldmaparea_dbc",
        "WorldMapOverlay": "worldmapoverlay_dbc", "Light": "light_dbc"}


def s32(v):
    v = int(v) & 0xFFFFFFFF
    return v - (1 << 32) if v >> 31 else v


class Csv:
    """a shared CSV as its records, each with its own bytes (Map has texts over several lines, the light files mix line ends)"""
    def __init__(self, path):
        raw = open(path, "rb").read()
        self.md5 = hashlib.md5(raw).hexdigest()
        self.bom = raw.startswith(b"\xef\xbb\xbf")
        text = raw[3:].decode("utf-8") if self.bom else raw.decode("utf-8")
        self.recs, keep = [], ""
        for line in text.splitlines(keepends=True):
            keep += line
            if keep.count('"') % 2 == 0:
                self.recs.append(keep)
                keep = ""
        assert not keep and "".join(self.recs) == text, path
        self.nl = "\r\n" if sum(r.endswith("\r\n") for r in self.recs) * 2 > len(self.recs) else "\n"
        assert self.recs[-1].endswith("\n"), path + ": the last line has no end"
        self.header = self.cells(0)
        self.quoted = len(self.recs) > 1 and self.recs[1].startswith('"')
        self.rows = [self.cells(i) for i in range(1, len(self.recs))]

    def cells(self, i):
        return next(csv.reader(io.StringIO(self.recs[i], newline="")))

    def line(self, row):
        s = io.StringIO()
        csv.writer(s, quoting=csv.QUOTE_ALL if self.quoted else csv.QUOTE_MINIMAL, lineterminator=self.nl).writerow(row)
        return s.getvalue()

    def merged(self, rows, order=None):
        """our rows at the end, or, with `order`, each in its place of the sorted file"""
        new = [(r, self.line(r)) for r in rows]
        if order is None:
            body = self.recs[1:] + [x for _r, x in new]
        else:
            assert [order(r) for r in self.rows] == sorted(order(r) for r in self.rows), "the shared file is not sorted"
            body = [x for _k, _n, x in sorted([(order(r), 0, x) for r, x in zip(self.rows, self.recs[1:])]
                                              + [(order(r), 1, x) for r, x in new], key=lambda q: q[:2])]
        return (b"\xef\xbb\xbf" if self.bom else b"") + (self.recs[0] + "".join(body)).encode("utf-8")


def ours(table):
    with open("%s/%s.csv" % (ROWS, table), encoding="utf-8-sig", newline="") as fh:
        r = list(csv.reader(fh))
    return r[0], r[1:]


def records(path, fields):
    """[(id, decoded cells)] of a WDBC file, texts resolved"""
    b = open(path, "rb").read()
    n, _nf, size, _ss = struct.unpack_from("<4I", b, 4)
    assert size == sum(C.field_size(t) for _n, t in fields), (path, size)
    base, out = 20 + n * size, []
    for i in range(n):
        rec, v, o = b[20 + i * size:20 + (i + 1) * size], [], 0
        for _name, t in fields:
            q = rec[o:o + C.field_size(t)]
            o += len(q)
            if t == "string":
                p = base + struct.unpack("<I", q)[0]
                q = b[p:b.index(b"\0", p)]
            v.append(q)
        out.append((struct.unpack_from("<i", rec)[0], tuple(v)))
    return out


def compile_csv(table, src, dst):
    fields, keep = C.load_fields(C.DEFAULT_DEFS, table, "12340"), sys.stdout
    sys.stdout = io.StringIO()
    try:
        C.compile_csv(src, dst, fields, table)
    finally:
        sys.stdout = keep
    return fields


def placed(byname):
    """(WMO id, name set) of every building the release's tiles place"""
    out = set()
    for t in sorted({t for v in json.load(open(TILES)).values() for t in v}):
        d, pos, ch = open("%s/client/world/maps/%s/%s_%s.adt" % (TERRAIN, FOLDER, FOLDER, t), "rb").read(), 0, {}
        while pos + 8 <= len(d):
            tag, n = d[pos:pos + 4][::-1], struct.unpack_from("<I", d, pos + 4)[0]
            if tag in (b"MWMO", b"MWID", b"MODF"):
                ch[tag] = d[pos + 8:pos + 8 + n]
            pos += 8 + n
        off = struct.unpack("<%dI" % (len(ch[b"MWID"]) // 4), ch[b"MWID"])
        for i in range(0, len(ch[b"MODF"]), 64):
            o = off[struct.unpack_from("<I", ch[b"MODF"], i)[0]]
            name = ch[b"MWMO"][o:ch[b"MWMO"].index(b"\0", o)].decode("latin1").replace("\\", "/").lower()
            out.add((byname[name], struct.unpack_from("<H", ch[b"MODF"], i + 60)[0]))
    return out


def clients():
    here = os.getcwd()
    os.chdir(CHECKS)
    sys.path.insert(0, CHECKS)
    try:
        from dcchecks import chain, common, mpq
        cfg = common.Config()
        lib = mpq.StormLib(cfg["stormlib"])
        return {c: chain.Chain(lib, cfg.client(c)["data"], cfg.client(c)["locale"], c) for c in ("test", "live")}
    finally:
        os.chdir(here)


def pick():
    """{table: (header, our rows of the release)} and notes"""
    need, note = json.load(open(NEED)), {}
    pairs = placed({k.lower(): v[0] for k, v in need["buildings"].items()})
    head, wmo = ours("WMOAreaTable")
    wmo = [r for r in wmo if (int(r[1]), int(r[2])) in pairs]
    at = head.index("AreaTableID")
    named = {int(r[at]) for r in wmo} - {0}
    ah, areas = ours("AreaTable")
    have, par = {int(r[0]): r for r in areas}, ah.index("ParentAreaID")
    cells = set(map(int, need["area"]))
    want = cells | named
    foreign = {a for a in want if a not in have}
    want |= {int(have[a][par]) for a in want - foreign} - {0}
    want |= {int(r[2]) for r in ours("WorldMapArea")[1] if int(r[0]) in MAPS} - {0}
    note["areas"] = {"on the tiles": len(cells), "only in buildings": len(named - cells), "in all": len(want - foreign)}
    note["areas without a row of ours"] = sorted(foreign)
    note["pairs"] = len(pairs)
    lights = json.load(open(ROWS + "/lights.json"))
    par_ids = set(lights["LightParams"])
    keep = {"Light": set(lights["Light"]), "LightParams": par_ids, "LightSkybox": set(lights["LightSkybox"]),
            "LightintBand": {(p - 1) * 18 + b + 1 for p in par_ids for b in range(18)},
            "LightfloatBand": {(p - 1) * 6 + b + 1 for p in par_ids for b in range(6)},
            "CDBC/ZoneLight": set(lights["ZoneLight"]), "AreaTable": want - foreign, "WorldMapArea": set(MAPS)}
    out = {}
    for t in list(TABLES) + list(CDBC):
        if t == "GroundEffectTexture":
            with open(TERRAIN + "/ground_effects/csv/GroundEffectTexture.csv", encoding="utf-8-sig", newline="") as fh:
                rows = list(csv.reader(fh))
            lack = set(map(int, need["effects client lacks"]))
            h, rows = rows[0], [r for r in rows[1:] if int(r[0]) in lack]
        elif t == "WMOAreaTable":
            h, rows = head, wmo
        else:
            h, rows = ours(t)
            if t in keep:
                rows = [r for r in rows if int(r[0]) in keep[t]]
                missing = keep[t] - {int(r[0]) for r in rows} - (set(range(1, 231)) if t == "LightSkybox" else set())
                assert not missing, (t, sorted(missing)[:9])
            elif t == "WorldMapOverlay":
                rows = [r for r in rows if int(r[1]) in MAPS]
            elif t == "CDBC/ZoneLightPoint":
                rows = [r for r in rows if int(r[1]) in keep["CDBC/ZoneLight"]]
        assert rows, t
        out[t] = (h, rows)
    c = out["WorldMapContinent"]
    assert c[1][0][c[0].index("WorldMapID")] == "0", "WorldMapContinent: a place on the picture of Azeroth"
    note["models"] = [lights["models"][str(s)] for s in lights["LightSkybox"]]
    return out, note


def cdbc_append(name, rows):
    """the shared .cdbc with our records behind its own, whose bytes stay"""
    b = open("%s/CDBCs/%s.cdbc" % (REPO, name), "rb").read()
    n, nf, size, ss = struct.unpack_from("<4I", b, 4)
    body, strings = b[20:20 + n * size], b[20 + n * size:]
    assert len(strings) == ss
    ids = [struct.unpack_from("<i", body, i * size)[0] for i in range(n)]
    assert ids == list(range(1, n + 1)) and int(rows[0][0]) == n + 1, (name, "numbers with a gap")
    for r in rows:
        if name == "ZoneLight":
            body += struct.pack("<4i", int(r[0]), len(strings), int(r[2]), int(r[3]))
            strings += r[1].encode("utf-8") + b"\0"
        else:
            body += struct.pack("<2i2fi", int(r[0]), int(r[1]), float(r[2]), float(r[3]), int(r[4]))
    return struct.pack("<4s4I", b"WDBC", n + len(rows), nf, size, len(strings)) + body + strings


def client_files(chains, note):
    """(source, client path) of the pictures and sky models the test client lacks"""
    art = WORLD + "/client/Interface/WorldMap"
    out = [("%s/%s/%s" % (art, d, f), "Interface/WorldMap/%s/%s" % (d, f))
           for d in ("BrokenIsles", "Azsuna", "AszunaDungeonExterior") for f in sorted(os.listdir("%s/%s" % (art, d)))]
    out.append((art + "/BrokenIsles.zmp", "Interface/WorldMap/BrokenIsles.zmp"))
    for f in ("loadscreenbrokenisles.blp", "loadscreenbrokenisleswide.blp"):
        out.append(("%s/client/interface/glues/loadingscreens/%s" % (TERRAIN, f), "Interface/Glues/LoadingScreens/" + f))
    sky, left = WORLD + "/sky/baked/", []
    names = set()
    for m in note["models"]:
        if chains["test"].exists(m.replace("/", "\\")):
            continue
        d = open(sky + m, "rb").read()
        views, (nt, ot) = struct.unpack_from("<I", d, 0x44)[0], struct.unpack_from("<2I", d, 0x50)
        names |= {m} | {"%s%02d.skin" % (m[:-3], i) for i in range(views)}
        for i in range(nt):
            kind, _f, n, o = struct.unpack_from("<4I", d, ot + 16 * i)
            if kind == 0 and n > 1:
                names.add(d[o:o + n - 1].decode("latin1").replace("\\", "/").lower())
    for f in sorted(names):
        if chains["test"].exists(f.replace("/", "\\")):
            left.append(f)                         # the client's own version stays
        else:
            out.append((sky + f, f))
    note["sky pictures the client has already"] = left
    return out


def build():
    with open(SHARED + "/Map.csv", encoding="utf-8-sig", newline="") as fh:
        if any(r and r[0] == "1220" for r in csv.reader(fh)):
            sys.exit("the package is in the shared CSVs already (12-23 23:48 CET); its rows/ folder is the record of it, do not build it again")
    import w_common as W
    out, note = pick()
    chains = clients()
    for d in ("rows", "csv", "dbc", "client", "check"):
        shutil.rmtree("%s/%s" % (OUT, d), ignore_errors=True)
        os.makedirs("%s/%s" % (OUT, d))
    man, table, diff, clash = {"base": {}, "files": {}}, [], [], []
    for t, (h, rows) in out.items():
        base = Csv("%s/%s.csv" % (SHARED, t))
        assert h == base.header, (t, "header")
        man["base"][t] = base.md5
        ids, name = {int(r[0]) for r in rows}, t.split("/")[-1]
        assert len(ids) == len(rows), (t, "an id twice")
        places = {"CSV": {int(r[0]) for r in base.rows}}
        key = (lambda r: (s32(r[1]), s32(r[2]), s32(r[3]))) if t == "WMOAreaTable" else None
        for d, data in (("rows", base.line(h) + "".join(base.line(r) for r in rows)), ("csv", base.merged(rows, key))):
            p = "%s/%s/%s.csv" % (OUT, d, t)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            with open(p, "wb") as fh:
                fh.write(data if isinstance(data, bytes) else data.encode("utf-8"))
        if t in CDBC:
            dst = "%s/dbc/%s.cdbc" % (OUT, name)
            with open(dst, "wb") as fh:
                fh.write(cdbc_append(name, rows))
            for c in chains:
                b = chains[c].read("DBFilesClient\\%s.cdbc" % name)
                if b:
                    n, _f, size, _s = struct.unpack_from("<4I", b, 4)
                    places[c + " client"] = {struct.unpack_from("<i", b, 20 + i * size)[0] for i in range(n)}
                    if c == "test" and b != open("%s/CDBCs/%s.cdbc" % (REPO, name), "rb").read():
                        diff.append("%s: the client's file is not the one in Custom/CDBCs" % name)
            n_old = len(base.rows)
        else:
            dst, old = "%s/dbc/%s.dbc" % (OUT, TABLES[t]), "%s/check/%s_base.dbc" % (OUT, TABLES[t])
            fields = compile_csv(t, "%s/csv/%s.csv" % (OUT, t), dst)
            compile_csv(t, "%s/%s.csv" % (SHARED, t), old)
            a, b = records(old, fields), records(dst, fields)
            assert [r for r in b if r[0] not in ids] == a, (t, "an old row changed or moved")
            assert len(b) == len(a) + len(rows)
            got = dict(b)
            for r in rows:                         # our rows read back cell by cell
                for (n, ty), cell, raw in zip(fields, r, got[int(r[0])]):
                    v = (raw.decode("utf-8") if ty == "string" else struct.unpack("<f", raw)[0] if ty == "float" else struct.unpack("<i", raw)[0])
                    ok = v == cell if ty == "string" else abs(v - float(cell or 0)) <= 1e-5 * max(1, abs(v)) if ty == "float" else v == s32(cell or 0)
                    assert ok, (t, r[0], n, cell, v)
            n_old = len(a)
            for c in chains:
                raw = chains[c].read("DBFilesClient\\%s.dbc" % TABLES[t])
                p = "%s/check/%s_%s.dbc" % (OUT, TABLES[t], c)
                open(p, "wb").write(raw)
                cl = records(p, fields)
                places[c + " client"] = {i for i, _v in cl}
                if c == "test":
                    mine, theirs = dict(a), dict(cl)
                    only, lack = sorted(set(theirs) - set(mine)), sorted(set(mine) - set(theirs))
                    odd = [i for i in mine if i in theirs and mine[i] != theirs[i]]
                    space = all(x == y or x.strip() == y.strip() for i in odd for x, y in zip(mine[i], theirs[i]))
                    if only or lack or odd or [i for i, _ in a] != [i for i, _ in cl]:
                        diff.append("%s: rows only in the client %s; only in the CSV %s; %d rows differ%s; same order: %s" % (
                            t, only or "none", lack or "none", len(odd), " (only in a space at the end of the name)" if odd and space else "",
                            [i for i, _ in a] == [i for i, _ in cl]))
                    if t == "AreaTable":
                        bits = {struct.unpack("<i", v[3])[0] for v in theirs.values()}
                        clash += [("AreaBit in the test client", r[3]) for r in rows if int(r[3]) and int(r[3]) in bits]
                elif t == "AreaTable":
                    bits = {struct.unpack("<i", v[3])[0] for _i, v in cl}
                    clash += [("AreaBit in the live client", r[3]) for r in rows if int(r[3]) and int(r[3]) in bits]
        srv = "%s/%s.dbc" % (SERVER_DBC, TABLES.get(t, name))
        if t in TABLES and os.path.exists(srv):
            srv_rows = records(srv, fields)
            places["server folder"] = {i for i, _v in srv_rows}
            if t == "AreaTable":
                bits = {struct.unpack("<i", v[3])[0] for _i, v in srv_rows}
                clash += [("AreaBit in the server folder", r[3]) for r in rows if int(r[3]) and int(r[3]) in bits]
        if t in LIVE:
            places["live " + LIVE[t]] = {int(r[0]) for r in W.live("SELECT ID FROM %s" % LIVE[t])}
        for k, v in places.items():
            if ids & v:
                clash.append((t, k, sorted(ids & v)[:5]))
        old = n_old
        table.append((t, os.path.basename(dst), len(rows), old, old + len(rows), min(ids), max(ids), len(places)))
        man["files"]["dbc/" + os.path.basename(dst)] = hashlib.md5(open(dst, "rb").read()).hexdigest()
        man["files"]["csv/%s.csv" % t] = hashlib.md5(open("%s/csv/%s.csv" % (OUT, t), "rb").read()).hexdigest()
    for r in out["WMOAreaTable"][1]:
        a = int(r[out["WMOAreaTable"][0].index("AreaTableID")])
        assert not a or a in {int(x[0]) for x in out["AreaTable"][1]} or a in note["areas without a row of ours"], (r[0], a)
    # the key of WMOAreaTable must be new too, and the merged file sorted
    k = [(s32(r[1]), s32(r[2]), s32(r[3])) for r in Csv(OUT + "/csv/WMOAreaTable.csv").rows]
    assert k == sorted(k)
    dup = [x for x, n in collections.Counter(k).items() if n > 1]
    note["WMOAreaTable keys twice, ours among them"] = [x for x in dup if x in {(s32(r[1]), s32(r[2]), s32(r[3])) for r in out["WMOAreaTable"][1]}]
    # continents: numbers before and after
    order = lambda p: [r[0] for r in Csv(p).rows if r[2] == "0"]  # noqa: E731
    before, after = order(SHARED + "/WorldMapArea.csv"), order(OUT + "/csv/WorldMapArea.csv")
    assert after[:len(before)] == before and after[len(before):] == ["1225"]
    note["continents"] = (len(before), len(after))
    files, where = client_files(chains, note), collections.Counter()
    size, packed = collections.Counter(), collections.Counter()
    for src, dst in files:
        p = "%s/client/%s" % (OUT, dst)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        shutil.copyfile(src, p)
        man["files"]["client/" + dst] = hashlib.md5(open(src, "rb").read()).hexdigest()
        q = dc_mpq_layout.dest_for(dst.replace("/", "\\"))
        where[q] += 1
        size[q] += os.path.getsize(src)
        if chains["test"].exists(dst.replace("/", "\\")):
            clash.append(("the test client has this file already", dst))
        if dst.lower().endswith(".blp"):
            b = open(src, "rb").read(20)
            if b[:4] != b"BLP2" or b[8] != 2 or b[11] > 1:
                clash.append(("a picture 3.3.5 does not draw", dst))
        packed[q] += len(zlib.compress(open(src, "rb").read(), 6))
    broken, note["plants"] = closure(chains, files)
    clash += [("names something that is not there",) + b for b in broken]
    for f in sorted(os.listdir(OUT + "/dbc")):
        os.makedirs(OUT + "/client/DBFilesClient", exist_ok=True)
        shutil.copyfile("%s/dbc/%s" % (OUT, f), "%s/client/DBFilesClient/%s" % (OUT, f))
        man["files"]["client/DBFilesClient/" + f] = man["files"]["dbc/" + f]
    note["archives"] = {q: (n, size[q], packed[q]) for q, n in sorted(where.items())}
    shutil.rmtree(OUT + "/check")
    with open(OUT + "/manifest.json", "w", encoding="utf-8") as fh:
        json.dump(man, fh, indent=1)
    with open(OUT + "/numbers.json", "w", encoding="utf-8") as fh:
        json.dump({"tables": table, "differences": diff, "clashes": clash, "notes": note}, fh, indent=1)
    for r in table:
        print("%-22s %-24s ours %5d, before %6d, after %6d, ids %d..%d, free in %d places" % r)
    print("test client against today's CSV:", *(diff or ["no difference"]), sep="\n  ")
    print("files:", note["archives"])
    print({k: v for k, v in note.items() if k not in ("archives", "models", "plants")})
    print("CLASHES", clash) if clash else print("all checks passed")
    return 1 if clash else 0


def closure(chains, files):
    """every row we add finds what it names: in the merged tables, in the package or in the test client"""
    t = {n: Csv("%s/csv/%s.csv" % (OUT, n)) for n in list(TABLES) + list(CDBC)}
    new = {n: [r for r in Csv("%s/rows/%s.csv" % (OUT, n)).rows] for n in t}
    col = lambda n, c: t[n].header.index(c)  # noqa: E731
    ids = {n: {int(r[0]) for r in c.rows} for n, c in t.items()}
    pack, bad = {d.replace("/", "\\").lower() for _s, d in files}, []
    there = lambda f: f.lower() in pack or chains["test"].exists(f)  # noqa: E731
    texts = {n: {int(r[0]): r for r in c.rows} for n, c in t.items() if n in ("LightParams", "LightSkybox", "LoadingScreens", "WorldMapArea")}
    for r in new["Light"]:
        for p in map(int, r[7:15]):
            if p and p not in ids["LightParams"]:
                bad.append(("Light", r[0], "param", p))
    for r in new["LightParams"]:
        p, s = int(r[0]), int(r[2])
        if any((p - 1) * 18 + b + 1 not in ids["LightintBand"] for b in range(18)) or any((p - 1) * 6 + b + 1 not in ids["LightfloatBand"] for b in range(6)):
            bad.append(("LightParams", p, "bands"))
        if s and (s not in texts["LightSkybox"] or not there(re.sub(r"(?i)\.mdx$", ".m2", texts["LightSkybox"][s][1]))):
            bad.append(("LightParams", p, "sky", s))
    bad += [("ZoneLight", r[0], "light", r[3]) for r in new["CDBC/ZoneLight"] if int(r[3]) not in ids["Light"]]
    bad += [("AreaTable", r[0], "parent", r[col("AreaTable", "ParentAreaID")]) for r in new["AreaTable"]
            if int(r[col("AreaTable", "ParentAreaID")] or 0) not in ids["AreaTable"] | {0}]
    s = texts["LoadingScreens"][int(new["Map"][0][col("Map", "LoadingScreenID")])]
    bad += [("LoadingScreens", s[0], f) for f in (s[2], s[2][:-4] + "wide.blp") if not there(f)]
    for r in new["WorldMapArea"]:
        d = r[3]
        bad += [("WorldMapArea", r[0], f) for f in ["Interface\\WorldMap\\%s\\%s%d.blp" % (d, d, i) for i in range(1, 13)]
                + ([] if r[2] == "0" else ["Interface\\WorldMap\\%s\\%sHighlight.blp" % (d, d)]) if not there(f)]
        if r[2] == "0" and not there("Interface\\WorldMap\\%s.zmp" % d):
            bad.append(("WorldMapArea", r[0], "zmp"))
    h = t["WorldMapOverlay"].header
    for r in new["WorldMapOverlay"]:
        v = dict(zip(h, r))
        w, x = int(v["TextureWidth"]), int(v["TextureHeight"])
        d = texts["WorldMapArea"][int(v["MapAreaID"])][3]
        bad += [("WorldMapOverlay", r[0], i) for i in range(1, -(-w // 256) * -(-x // 256) + 1)
                if not there("Interface\\WorldMap\\%s\\%s%d.blp" % (d, v["TextureName"], i))]
        bad += [("WorldMapOverlay", r[0], "area", r[i]) for i in range(2, 6) if r[i] != "0" and int(r[i]) not in ids["AreaTable"]]
    with open(SHARED + "/GroundEffectDoodad.csv", encoding="utf-8-sig", newline="") as fh:
        plants = {r[0]: r[1] for r in csv.reader(fh)}
    lack = set()
    for r in new["GroundEffectTexture"]:
        for k in (1, 2, 3, 4):
            if r[k] not in ("0", "-1", "4294967295"):
                if r[k] not in plants:
                    bad.append(("GroundEffectTexture", r[0], "plant", r[k]))
                else:
                    lack.add(plants[r[k]])
    return bad, sorted(lack)


def verify():
    man, chain, bad, n = json.load(open(OUT + "/manifest.json")), clients()["test"], [], 0
    for f, m in man["files"].items():
        if f.startswith("client/"):
            b = chain.read(f[7:].replace("/", "\\"))
            n += 1
            if b is None or hashlib.md5(b).hexdigest() != m:
                bad.append(f + (": missing" if b is None else ": other content"))
    print("read back from the test client: %d files, %d wrong" % (n, len(bad)), *bad[:40], sep="\n  ")
    return 1 if bad else 0


def fits():
    man = json.load(open(OUT + "/manifest.json"))
    bad = [t for t, m in man["base"].items() if hashlib.md5(open("%s/%s.csv" % (SHARED, t), "rb").read()).hexdigest() != m]
    broken = [f for f, m in man["files"].items() if hashlib.md5(open("%s/%s" % (OUT, f), "rb").read()).hexdigest() != m]
    print("shared CSVs changed since the build: %s; files of the package changed: %s" % (bad or "none", broken or "none"))
    return man, bad or broken


def repo():
    man, bad = fits()
    if bad:
        sys.exit("not copied: run w_azsuna_client.py again, then write the client's tables again too")
    for t in man["base"]:
        shutil.copyfile("%s/csv/%s.csv" % (OUT, t), "%s/%s.csv" % (SHARED, t))
        n = t.split("/")[-1]
        f, d = (n + ".cdbc", "CDBCs") if t in CDBC else (TABLES[t] + ".dbc", "DBCs")
        shutil.copyfile("%s/dbc/%s" % (OUT, f), "%s/%s/%s" % (REPO, d, f))
        print("copied", t, "and", f)


if __name__ == "__main__":
    if "--check" in sys.argv:
        sys.exit(1 if fits()[1] else 0)
    if "--verify" in sys.argv:
        sys.exit(verify())
    if "--repo" in sys.argv:
        repo()
    else:
        sys.exit(build())
