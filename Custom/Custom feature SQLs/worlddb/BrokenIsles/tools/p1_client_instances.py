#!/usr/bin/env python3
"""Broken Isles: the map packages of the finished five-mans and raids as ONE tree (files and tables) for one client. STAGE ONLY.

    python p1_client_instances.py plan   [--client rehearsal|test]   what this client lacks -> <pack>/tree, root, rows, csv, dbc, lists; all checks
    python p1_client_instances.py fits   [--client rehearsal|test]   does the package still fit the client's tables and the shared CSVs? 0 = yes
    python p1_client_instances.py verify [--client rehearsal|test]   after the write: every file as the client finds it (highest archive first),
                                                                     and from the maps on everything they ask for, from the archives alone
    python p1_client_instances.py repo                               after the proven write of the REAL client: CSVs, DBCs, .cdbc and the layer list
                                                                     into Custom/, copies of the old ones first (<pack>/repo_before). No git add

The write itself is p1_client_release.py's (lock, backups, read back, way back); "plan" prints the command. A new instance is one line in INSTANCES.

Files   every instance has its own tree (dungeons/<Folder>/terrain/client). From its tiles, sky models, pictures of the map window, finder and
        journal the walk follows textures, models, buildings; it stops at a file the client has: that one stays the client's. A name that two
        instances bring goes in once; with different content the rules of choose() decide, else it is a fault. Before zones5 (terrain helper)
        is in the archives its staged tree and tables count as there.
Tables  dungeons/<Folder>/map_rows/*.csv and the outlines of light that d_map_rows.py makes but does not stage (light/csv/CDBC), as rows more
        in the shared CSV (or in zones5's, until that is in the repo). Rows of the isles' own WMOAreaTable that an instance's buildings need and
        the client lacks come along. AreaTrigger by map, WMOAreaTable by its key, all others at the end.
Merged  md5translate.trs, wxl-terrain-height.athb, wxl-particle-layers.tsv: the client's lines first, ours behind them.
INTO    archives without room: their new names go into another one (never a higher one than the layout's, so that a later deploy by the layout wins).
Pack:   K:/tmp/legion_step3/dungeons/client_package/<NAME>_<client>/
"""
import argparse
import ast
import collections
import csv
import glob
import importlib.util
import json
import os
import re
import shutil
import struct
import sys
import time
from concurrent.futures import ProcessPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import p1_client_release as P                                          # noqa: E402
import p1_client_rows as RW                                            # noqa: E402
import p1_model_pictures as MP                                         # noqa: E402

A, TC, load, save = RW.A, P.TC, P.load, P.save
NAME = "instances18"
INSTANCES = [                                                          # release order; a new one: one line
    (1466, "DarkheartThicket"),
    (1501, "BlackRookHold"),
    (1544, "VioletHoldLegion"),
    (1458, "NeltharionsLair"),
    (1477, "HallsOfValor"),
    (1492, "MawOfSouls"),
    (1571, "CourtOfStars"),
    (1516, "TheArcway"),
    (1651, "ReturnToKarazhan"),
    (1677, "CathedralOfEternalNight"),
    (1753, "SeatOfTheTriumvirate"),
    (1520, "EmeraldNightmare"),
    (1648, "TrialOfValor"),
    (1676, "TombOfSargeras"),
    (1456, "EyeOfAzshara"),
    (1493, "VaultOfTheWardens"),
    (1530, "TheNighthold"),
    (1712, "Antorus"),
]
INTO = {"patch-6.MPQ": "patch-5.MPQ", "patch-8.MPQ": "patch-5.MPQ"}
D = "K:/tmp/legion_step3/dungeons/"
PACKS = D + "client_package/"
ISLES = P.R                                                            # the isles' staged tree
Z5 = P.OUT + "zones5_test/"
R5 = RW.ROOT + "zones5/"
PARENT = {1230: 1225}                                                  # no window of the Broken Shore yet (scenery only): out to the isles instead
# a cell put right while the rows are merged (the instance's stage keeps its own): (table, row) -> (column, text, why)
HAND = {("LFGDungeons", i): ("TextureFilename", "THEVIOLETHOLD", "Legion's finder shows the old Violet Hold's picture, there is none of the instance's own") for i in ("1208", "1209")}
# faults of a stage that do not stop the write, looked at by hand: start of the text -> why it may stay
KNOWN = {}
RETAIL_EFFECTS = "K:/tmp/pandaria_step2/groundfx/retail_db2/GroundEffectTexture.csv"
LAYER_REPO = A.REPO + "/Client patches needed/_native/" + P.LAYERS
LATER = ()                                                             # staged, but not in INSTANCES: their trees count when the best version of a model is looked for
# a file (not a model) that two instances bring in different versions: start of its path -> (whose one is taken, why); looked at by hand
CHOICE = {}
TRS, ATHB, LAYERS = P.TRS, P.ATHB, P.LAYERS
norm = TC.norm


def named_by_rows(folder):
    """{model or picture: (table, number)} that the instance's rows of the looks name (client_rows/), as the client asks for it"""
    out = {}
    for f in sorted(glob.glob("%s%s/client_rows/*.csv" % (D, folder))):
        with open(f, encoding="utf-8-sig", newline="") as fh:
            for r in csv.reader(fh):
                for v in r:
                    if re.search(r"(?i)\.(md[xl]|m2|wmo|blp)$", v):
                        out.setdefault(re.sub(r"\.md[xl]$", ".m2", norm(v)), (os.path.basename(f)[:-4], r[0]))
    return out


def constants(map_id):
    """the plain values of tools/dungeons/map_<id>.py, without running it"""
    out = {}
    for n in ast.parse(open("%s/dungeons/map_%d.py" % (HERE, map_id), encoding="utf-8").read()).body:
        if isinstance(n, ast.Assign) and hasattr(n.targets[0], "id"):
            try:
                out[n.targets[0].id] = ast.literal_eval(n.value)
            except ValueError:
                pass
    return out


class Client:
    """what the client reads: its archives, and zones5's staged files as long as they are not in yet"""
    def __init__(self, client):
        self.name, self.root = client, P.CLIENTS[client]
        self.inv, self.stamp = P.inventory(self.root + "/Data")
        self.over = {}
        first = next(l.split("\t")[0].lower() for l in open(Z5 + "ship.txt", encoding="utf-8") if l.lower().split("\t")[0].endswith(".adt"))
        self.zones5 = first in self.inv
        self.rows5 = False
        if not self.zones5:
            for d in (Z5 + "tree", R5 + "client", Z5 + "root"):
                for dp, _d, fn in os.walk(d):
                    for f in fn:
                        q = os.path.join(dp, f)
                        self.over[os.path.relpath(q, d).replace("\\", "/").lower()] = q
        self.loose = self.over.get(ATHB, self.root + "/" + ATHB)

    def __contains__(self, p):
        return p in self.inv or p in self.over

    def read(self, p):
        return load(self.over[p]) if p in self.over else P.read(self.inv[p][0], p) if p in self.inv else None

    def where(self, p):
        return "zones5" if p in self.over else os.path.basename(self.inv[p][0])


# ---- files ---------------------------------------------------------------------------------------------------------------------
def refs(job):
    """(path, what it asks for, ground effects, [(building, name set)], areas, odd)"""
    root, rel = job
    low = rel.lower()
    if low.endswith(".wdt"):                                           # a map may be one building without tiles
        b = load(root + rel)
        ch = {t: (o, n) for t, o, n in TC.chunks(b)}
        out, pairs = [], []
        if b"MODF" in ch and ch[b"MODF"][1]:
            out = [norm(x) for x in TC.strings(b, *ch[b"MWMO"])]
            pairs = [(out[0], struct.unpack_from("<H", b, ch[b"MODF"][0] + 60)[0])]
        return low, out, [], pairs, [], []
    kind, r = TC.one((root, rel))[1:]
    out, pairs = [], []
    for t in r.get("tex", ()):
        t = norm(t)
        out += [t, t[:-4] + "_s.blp", "wxlheight/" + t[:-4] + "_h.blp"] if kind == "adt" else [t]
    for t in r.get("m2", ()):
        t = norm(t)
        out.append(t[:-4] + ".m2" if t.endswith((".mdx", ".mdl")) else t)
    out += [norm(x) for x in r.get("wmo", ())] + [x.lower() for x in r.get("skin", []) + r.get("anim", [])]
    if kind == "adt":
        b, ch = load(root + rel), {}
        for t, o, n in TC.chunks(b):
            ch.setdefault(t, (o, n))
        if b"MODF" in ch:
            off = struct.unpack_from("<%dI" % (ch[b"MWID"][1] // 4), b, ch[b"MWID"][0])
            for k in range(ch[b"MODF"][0], sum(ch[b"MODF"]), 64):
                o = ch[b"MWMO"][0] + off[struct.unpack_from("<I", b, k)[0]]
                pairs.append((norm(b[o:b.index(b"\0", o)].decode("latin1")), struct.unpack_from("<H", b, k + 60)[0]))
    return low, out, [e for e in r.get("eff", ()) if e and e != 0xFFFFFFFF], pairs, sorted(r.get("area", ())), r.get("odd", [])


def refs_or_not(job):
    """refs() for files that are not ours: a group of a building with a few loose bytes at its end names nothing anyway"""
    try:
        return refs(job)
    except (struct.error, ValueError, IndexError, KeyError) as e:
        return job[1].lower(), [], [], [], [], ["not read: %r" % e]


def tree_of(root):
    out = {}
    for dp, _d, fn in os.walk(root):
        for f in fn:
            q = os.path.relpath(os.path.join(dp, f), root).replace("\\", "/")
            assert q.lower() not in out, ("two files with one name", q)
            out[q.lower()] = q
    return out


class Inst:
    def __init__(self, map_id, folder):
        self.map, self.folder = map_id, folder
        self.T = D + folder + "/terrain/"
        self.R = self.T + "client/"
        self.c = constants(map_id)
        self.dir = self.c["DIR"]
        self.real = tree_of(self.R)
        self.ship, self.kept, self.pairs, self.areas, self.effects = {}, set(), set(), set(), set()
        self.lost, self.by, self.odd, self.grounds = {}, {}, {}, set()
        self.minimap = self.dir.lower() if "textures/minimap/%s" % self.dir.lower() in {os.path.dirname(p) for p in self.real} else "dc%d" % map_id
        self.tiles = {p for p in self.real if p.startswith("world/maps/%s/" % self.dir.lower()) and p.endswith(".adt")}

    def walk(self, cl, ex, plants, skies):
        """rounds: the files asked for that are new; the client's own ones end the way"""
        d = "world/maps/%s/%s" % ((self.dir.lower(),) * 2)
        seeds = self.tiles | {d + ".wdt", d + ".wdl"} | {p for p in self.real if p.startswith(("interface/", "textures/minimap/%s/" % self.minimap))}
        assert {p.split("/")[2] for p in self.real if p.startswith("world/maps/")} == {self.dir.lower()}, "folder of the map"
        todo, seen = {p: "the map" for p in seeds}, set()
        todo.update({p: "a sky" for p in skies})
        # objects of the server whose model is a building of the map's stage (the broken pieces of Krosus' walkway): the looks do not bring them
        self.looks = {p: w for p, w in named_by_rows(self.folder).items() if p in self.real and p not in cl}
        todo.update({p: "object look %s" % n for p, (t, n) in self.looks.items() if t == "GameObjectDisplayInfo"})
        while todo:
            new = []
            for p, why in todo.items():
                seen.add(p)
                self.by.setdefault(p, why)
                if p in cl:
                    if p in self.real:
                        self.kept.add(p)
                elif p in self.real:
                    self.ship[p] = self.R + self.real[p]
                    if p.endswith((".adt", ".wmo", ".m2", ".wdt")):
                        new.append((self.R, self.real[p]))
                elif not p.startswith("wxlheight/") and not p.endswith("_s.blp"):
                    self.lost[p] = why
            todo = {}
            for low, out, eff, pairs, areas, odd in ex.map(refs, new, chunksize=16):
                self.effects.update(eff)
                self.pairs.update(pairs)
                self.areas.update(areas)
                if odd:
                    self.odd[low] = odd
                if low.endswith(".adt"):
                    self.grounds |= {q for q in out if q.startswith("tileset/") and not q.endswith("_s.blp")}
                for q in out + [m for e in eff for m in plants.get(e, ())]:
                    if q not in seen:
                        todo.setdefault(q, low)


def alpha(b):
    return b[9] > 0


def choose(p, cands, picked):
    """{instance: path} with different contents -> the instance whose file is taken; None = nobody has decided"""
    if p.startswith("tileset/") and p.endswith("_s.blp"):              # retail's mask with alpha is right as a mask and as a picture
        good = {i: q for i, q in cands.items() if alpha(load(q)[:148])}
        if good and len({P.md5(load(q)) for q in good.values()}) == 1:
            i = next(iter(good))
            picked.append("%s\t%s\tthe mask with alpha" % (p, i))
            return i
    for k, (who, why) in CHOICE.items():
        if p.startswith(k) and who in cands:
            picked.append("%s\t%s\t%s" % (p, who, why))
            return who
    return None


def retail_files():
    """model path -> retail's files that the bakes of the isles and of the instances left (with their skin 00)"""
    dirs = [x.replace("\\", "/") for x in sorted(glob.glob(D + "*/terrain/bake/work_*") + glob.glob(D + "*/terrain/sky/modern") + glob.glob(D + "*/terrain/ground_effects/modern")
                                                 + glob.glob(P.T + "bake/work_*") + [P.T + "ground_effects/modern", RW.WORLD + "/sky/modern"])]
    out = collections.defaultdict(list)
    for d in dirs:
        for dp, _d, fn in os.walk(d):
            for f in fn:
                if f.lower().endswith(".m2") and "_lod" not in f.lower():
                    q = os.path.join(dp, f).replace("\\", "/")
                    out[q[len(d) + 1:].lower()].append(q)
    return out


def sums(job):
    return [P.md5(b"".join(load(q) for q in qs if os.path.exists(q))) for qs in job]


def quality(job):
    """(pictures lost against retail, batches with retail's own effect, pictures): how good a conversion of a model is"""
    ours, retail = job
    if not os.path.exists(ours[:-3] + "00.skin"):
        return 0, 0, 0
    b = MP.batches(ours[:-3] + "00.skin")
    lost = 0
    src = next((q for q in retail if os.path.exists(q[:-3] + "00.skin")), None)
    if src:
        a = MP.batches(src[:-3] + "00.skin")
        if len(a) == len(b):
            lost = sum(max(0, min(x[8], 3) - y[8]) for x, y in zip(a, b))
        else:
            want, part, mat = collections.Counter(), collections.Counter(), collections.Counter()
            for x in a:
                want[x[3]] += min(x[8], 3)
            for y in b:
                part[y[3]] += y[8]                                     # a surface drawn in two passes
                mat[y[6]] = max(mat[y[6]], y[8])                       # a surface that the bake cut in two (bones)
            lost = min(sum(max(0, c - part[q]) for q, c in want.items()), sum(max(0, min(x[8], 3) - mat[x[6]]) for x in a))
    return lost, sum(x[2] != 0 for x in b), sum(min(x[8], 3) for x in b)


def best_models(insts, cands, cl, ex, retail, picked, faults, notes):
    """every model once, whole (.m2, skins, animations) from one tree: the version that lost no picture and keeps retail's effects"""
    trees = {it.folder: (it.R, it.real) for it in insts}
    trees.update({f: (D + f + "/terrain/client/", tree_of(D + f + "/terrain/client/")) for f in LATER if f not in trees and os.path.isdir(D + f + "/terrain/client")})
    trees["isles"] = (ISLES, tree_of(ISLES))
    models = sorted(p for p in cands if p.endswith(".m2"))
    jobs, who = [], []
    for p in models:
        w = [f for f, (_r, real) in trees.items() if p in real]
        who.append(w)
        jobs.append([[trees[f][0] + trees[f][1][q] for q in (p, p[:-3] + "00.skin") if q in trees[f][1]] for f in w])
    out, tests, back = {}, [], []
    for p, w, h in zip(models, who, ex.map(sums, jobs, chunksize=32)):
        kinds = collections.OrderedDict()
        for f in [f for f in w if f in cands[p]] + [f for f in w if f not in cands[p]]:
            kinds.setdefault(h[w.index(f)], []).append(f)
        out[p] = next(iter(cands[p]))
        for v in kinds.values() if len(kinds) > 1 else [[out[p]]]:
            tests.append((trees[v[0]][0] + trees[v[0]][1][p], retail.get(p, ())))
            back.append((p, v))
    found = collections.defaultdict(list)
    for (p, v), k in zip(back, ex.map(quality, tests, chunksize=32)):
        found[p].append((k, v))
    res = {}
    for p, l in found.items():
        k, v = min(l, key=lambda x: (x[0][0], -x[0][1], -x[0][2]))     # the first one, an instance that asks for it, wins a draw
        if len(l) > 1:
            picked.append("%s\t%s\tof %s (pictures lost, own effects, pictures)" % (p, v[0], "; ".join("%s %s" % (x[1][0], x[0]) for x in l)))
            out[p] = v[0]
        if k[0]:
            notes["models with fewer pictures than retail, no better version anywhere"][p] += 1
        if p not in retail:
            notes["models without retail's file to compare"][p] += 1
        root, real = trees[out[p]]
        res[p] = (out[p], root + real[p])
        r = TC.one((root, real[p]))[2]
        for q in r.get("skin", []) + r.get("anim", []):
            q = q.lower()
            if q in cl:
                continue
            if q in real:
                res[q] = (out[p], root + real[q])
            else:
                faults.append("%s of %s has no %s" % (p, out[p], q))
    return res


def packed_of(q):
    return P.packed(q)


def particle_rows(chosen, table, there, retail):
    """rows of wxl-particle-layers.tsv for the new models, from the retail files that the bakes left"""
    spec = importlib.util.spec_from_file_location("make_particle_layers", P.LAYER_TOOL)
    tool = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(tool)
    by_id = tool.load_listfile(os.path.dirname(P.WOWEXPORT))[1]
    lines = [l for l in table.decode("utf-8").splitlines() if not l.startswith("#")]
    known, width = {l.split("\t")[0] for l in lines}, {l.count("\t") for l in lines}
    rows, bad = [], []
    for p in sorted(p for p in chosen if p.endswith(".m2")):
        name = p.replace("/", "\\")
        b = tool.baked_facts(load(chosen[p][1]))
        if not b or name in known:
            continue
        found, why = None, "no retail file"
        for q in retail.get(p, ()):
            facts = tool.retail_facts(load(q))
            found, why = tool.match(b, facts, by_id) if facts else (None, "retail file unreadable")
            if found:
                break
        if not found:
            bad.append("%s: %s" % (p, why))
            continue
        for r in found:
            rows.append("\t".join([name] + [tool.number(v) for v in r]))
            for t in r[1:3]:
                if b["textures"][t][0] == 0 and norm(b["textures"][t][2]) not in there:
                    bad.append("%s: layer texture %s is nowhere" % (p, b["textures"][t][2]))
    assert not rows or {r.count("\t") for r in rows} == width, width
    return rows, bad


# ---- tables --------------------------------------------------------------------------------------------------------------------
_csv = {}


def table_csv(path):
    if path not in _csv:
        _csv[path] = A.Csv(path)
    return _csv[path]


def base_of(t):
    """the CSV that goes with the client after zones5: the shared one, or zones5's until its rows are in the shared one"""
    shared, z = "%s/%s.csv" % (A.SHARED, t), "%scsv/%s.csv" % (R5, t)
    if not os.path.exists(z):
        return shared
    with open("%srows/%s.csv" % (R5, t), encoding="utf-8-sig", newline="") as fh:
        ours = {r[0] for r in list(csv.reader(fh))[1:]}
    if ours <= {r[0] for r in table_csv(shared).rows}:
        return shared
    assert json.load(open(R5 + "manifest.json"))["base"][t] == table_csv(shared).md5, t + ": the shared CSV changed since zones5's build"
    return z


def same(a, b):
    if a == b:
        return True
    try:
        if isinstance(a, str) and isinstance(b, str):                  # whole numbers (ids, colours) to the last digit
            return A.s32(a or 0) == A.s32(b or 0)
    except ValueError:
        pass
    try:
        return abs(float(a or 0) - float(b or 0)) <= 1e-5 * max(1, abs(float(b or 0)))
    except ValueError:
        return False


def read_rows(path, header, what):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        r = list(csv.reader(fh))
    assert r[0] == header, (what, "header")
    return r[1:]


def collect(insts, notes, faults):
    """{table: [(instance, row)]}: every row once, in the order of the instances; what the base has already stays out"""
    out = collections.defaultdict(list)
    names = sorted({os.path.basename(f)[:-4] for it in insts for f in glob.glob(D + it.folder + "/map_rows/*.csv")} - {"sounds_later"})
    for t in names:
        base = table_csv(base_of(t))
        have, mine, who = {r[0]: r for r in base.rows}, {}, {}
        for it in insts:
            f = "%s%s/map_rows/%s.csv" % (D, it.folder, t)
            for r in read_rows(f, base.header, (it.folder, t)) if os.path.exists(f) else ():
                old = have.get(r[0]) or mine.get(r[0])
                if t == "DungeonMap" and int(r[7]) in PARENT and r[7] not in {x[0] for x in table_csv(base_of("WorldMapArea")).rows}:
                    notes["DungeonMap: window to which the floor zooms out changed"]["%s %s -> %d" % (it.folder, r[7], PARENT[int(r[7])])] += 1
                    r = r[:7] + [str(PARENT[int(r[7])])] + r[8:]
                if (t, r[0]) in HAND:
                    col, text, why = HAND[t, r[0]]
                    k = base.header.index(col)
                    notes["%s: put right while merging" % t]["%s %s: %s -> %s (%s)" % (it.folder, r[0], r[k], text, why)] += 1
                    r = r[:k] + [text] + r[k + 1:]
                if old:
                    if all(same(x, y) for x, y in zip(old, r)):
                        notes["%s: there already, same row" % t]["the client" if r[0] in have else "an instance before"] += 1
                    else:
                        faults.append("%s %s (%s): the number is taken by %s, other content: %s" % (t, r[0], it.folder, who.get(r[0], "the client's table"), [
                            (h, x, y) for h, x, y in zip(base.header, old, r) if not same(x, y)][:4]))
                    continue
                mine[r[0]], who[r[0]] = r, it.folder
                out[t].append((it.folder, r))
    skies = collections.defaultdict(list)
    for i, r in [("the client", r) for r in table_csv(base_of("LightSkybox")).rows] + out["LightSkybox"]:
        skies[re.sub(r"\.md[xl]$", ".m2", r[1].lower().replace("/", "\\"))].append((i, r[0]))
    for n, v in skies.items():
        if len(v) > 1 and v[-1][0] != "the client":
            notes["one sky under two numbers"]["%s: %s" % (n, ", ".join("%s %s" % x for x in v))] += 1
    return out


def buildings(insts, rows, notes, faults):
    """WMOAreaTable: one row per (building, name set, group); the isles' own rows of buildings that only an instance places"""
    t = "WMOAreaTable"
    key = lambda r: tuple(A.s32(v) for v in r[1:4])                    # noqa: E731
    base = table_csv(base_of(t))
    at = base.header.index("AreaTableID")
    have, out = {key(r): r for r in base.rows}, []
    ids = {r[0] for r in base.rows}
    for who, r in rows.get(t, ()):
        old = have.get(key(r))
        if old:
            notes["WMOAreaTable: key there already, row left out"]["same area" if old[at] == r[at] else "%s: other area, %s stays, %s not taken" % (who, old[at], r[at])] += 1
            continue
        have[key(r)] = r
        ids.add(r[0])
        out.append((who, r))
    isles = read_rows(A.ROWS + "/WMOAreaTable.csv", base.header, "isles")
    by = collections.defaultdict(list)
    for r in isles:
        by[int(r[1]), int(r[2])].append(r)
    numbers = {}
    for it in insts:
        for name, nameset in sorted(it.pairs):
            if name not in numbers:
                b = load(it.R + it.real[name]) if name in it.real else b""
                numbers[name] = struct.unpack_from("<I", b, b.index(b"DHOM") + 8 + 32)[0] if b else None
            if numbers[name] is None:
                notes["buildings of the client, number not looked up"][name] += 1
                continue
            for r in by.get((numbers[name], nameset), ()):
                if key(r) not in have:
                    if r[0] in ids:
                        faults.append("WMOAreaTable %s of the isles: number taken" % r[0])
                        continue
                    have[key(r)] = r
                    ids.add(r[0])
                    out.append((it.folder, r))
                    notes["WMOAreaTable: rows of the isles' set that zones5 did not bring"][it.folder] += 1
    rows[t] = out
    return numbers


def outlines(insts, rows, notes):
    """ZoneLight, ZoneLightPoint: made by d_map_rows.py's light tool, numbered behind the shared ones"""
    zb, pb = table_csv(base_of("CDBC/ZoneLight")), table_csv(base_of("CDBC/ZoneLightPoint"))
    n, k = max(int(r[0]) for r in zb.rows), max(int(r[0]) for r in pb.rows)
    there = {tuple(r[1:4]) for r in zb.rows}
    for it in insts:
        d = "%s%s/map_rows/light/csv/CDBC/" % (D, it.folder)
        if not os.path.exists(d + "ZoneLight.csv"):
            continue
        num = {}
        for r in read_rows(d + "ZoneLight.csv", zb.header, it.folder):
            if tuple(r[1:4]) in there:
                continue
            assert r[2] == str(it.map), (it.folder, r)
            n += 1
            num[r[0]] = str(n)
            rows["CDBC/ZoneLight"].append((it.folder, [str(n)] + r[1:]))
        for r in read_rows(d + "ZoneLightPoint.csv", pb.header, it.folder):
            if r[1] in num:
                k += 1
                rows["CDBC/ZoneLightPoint"].append((it.folder, [str(k), num[r[1]]] + r[2:]))
        if num:
            notes["outlines of light taken from map_rows/light (not staged by the instance)"][it.folder] += len(num)


def merged(t, base, rows):
    if t == "AreaTrigger":                                             # the client takes one run per map and stops at the first higher one
        maps, lines = [int(r[1]) for r in base.rows], [[x] for x in base.recs[1:]]
        front = []
        for r in sorted(rows, key=lambda r: (int(r[1]), int(r[0]))):
            m = int(r[1])
            higher = next((i for i, v in enumerate(maps) if v > m), len(maps))
            mine = [i for i, v in enumerate(maps[:higher]) if v == m]
            i = mine[-1] if mine else higher - 1
            (lines[i] if i >= 0 else front).append(base.line(r))
        return (b"\xef\xbb\xbf" if base.bom else b"") + (base.recs[0] + "".join(front) + "".join("".join(x) for x in lines)).encode("utf-8")
    key = {"WMOAreaTable": lambda r: (A.s32(r[1]), A.s32(r[2]), A.s32(r[3])), "TaxiPath": lambda r: int(r[0]),
           "TaxiPathNode": lambda r: (int(r[1]), int(r[2]))}.get(t)
    return base.merged(rows, key)


def behind(theirs, compiled, ids, texts):
    """the client's table byte for byte, our records behind it (its CSV has some values rounded another way)"""
    (nf, old, t0), (new, t1) = P.table(theirs), P.table(compiled)[1:]
    block, out = bytearray(t0), []
    for r in new:
        if struct.unpack_from("<I", r)[0] in ids:
            r = bytearray(r)
            for k in texts:
                o = struct.unpack_from("<I", r, 4 * k)[0]
                if o:
                    struct.pack_into("<I", r, 4 * k, len(block))
                    block += t1[o:t1.index(b"\0", o) + 1]
            out.append(bytes(r))
    assert len(out) == len(ids)
    return struct.pack("<4s4I", b"WDBC", len(old) + len(out), nf, len(new[0]), len(block)) + b"".join(old) + b"".join(out) + bytes(block)


def triggers_seen(rows):
    """{map: ids} the client tests: from the first row of the map to the first row of a higher one"""
    out = {}
    for m in {int(r[1]) for r in rows}:
        run = out[m] = set()
        for r in rows:
            if int(r[1]) > m:
                break
            if int(r[1]) == m:
                run.add(r[0])
    return out


def tables(insts, cl, pack, faults, notes):
    """rows/, csv/, dbc/ and the tables of the tree"""
    rows = collect(insts, notes, faults)
    buildings(insts, rows, notes, faults)
    outlines(insts, rows, notes)
    man, table = {"base": {}, "client": {}, "files": {}}, {}
    for d in ("rows/CDBC", "csv/CDBC", "dbc", "check", "tree/DBFilesClient"):
        os.makedirs(pack + d, exist_ok=True)
    after = {}
    for t in sorted(k for k, v in rows.items() if v):
        path = base_of(t)
        base, new = table_csv(path), [r for _i, r in rows[t]]
        ids, name = {int(r[0]) for r in new}, t.split("/")[-1]
        if len(ids) != len(new) or ids & {int(r[0]) for r in base.rows}:
            faults.append(t + ": a number twice")
            continue
        man["base"][t] = [path, base.md5]
        P.save("%srows/%s.csv" % (pack, t), (base.line(base.header) + "".join(base.line(r) for r in new)).encode("utf-8"))
        P.save("%scsv/%s.csv" % (pack, t), merged(t, base, new))
        after[t] = A.Csv("%scsv/%s.csv" % (pack, t))
        f = name + ".cdbc" if t in RW.CDBC else RW.NODBC.get(name, name) + ".dbc"
        inside = "dbfilesclient/" + f.lower()
        theirs = cl.read(inside)
        if t in RW.CDBC:
            P.save("%sdbc/%s" % (pack, f), A.cdbc_append(name, new))
        else:
            fields = A.compile_csv(t, "%scsv/%s.csv" % (pack, t), "%sdbc/%s" % (pack, f))
            A.compile_csv(t, path, "%scheck/%s" % (pack, f))
            a, b = A.records("%scheck/%s" % (pack, f), fields), A.records("%sdbc/%s" % (pack, f), fields)
            assert [r for r in b if r[0] not in ids] == a and len(b) == len(a) + len(new), (t, "an old row changed or moved")
            P.save("%scheck/client.%s" % (pack, f), theirs)
            c = A.records("%scheck/client.%s" % (pack, f), fields)
            if [r[0] for r in a] != [r[0] for r in c] and {r[0] for r in a} == {r[0] for r in c}:      # the client's order is another one: it stays the client's
                line = dict(zip((int(r[0]) for r in base.rows), base.recs[1:]))
                P.save("%scheck/%s.csv" % (pack, name), (base.recs[0] + "".join(line[r[0]] for r in c) + "".join(base.line(r) for r in new)).encode("utf-8"))
                A.compile_csv(t, "%scheck/%s.csv" % (pack, name), "%sdbc/%s" % (pack, f))
                a, b = sorted(a), A.records("%sdbc/%s" % (pack, f), fields)
                assert sorted(r for r in b if r[0] not in ids) == a and len(b) == len(c) + len(new), (t, "client's order")
                a = [dict(a)[r[0]] for r in c]
                a = list(zip((r[0] for r in c), a))
                notes["the client's table has another order than the CSV: the DBC keeps the client's, the CSV its own"][t] += 1
            got = dict(b)
            for r in new:
                for (n, ty), cell, raw in zip(fields, r, got[int(r[0])]):
                    v = raw.decode("utf-8") if ty == "string" else struct.unpack("<f", raw)[0] if ty == "float" else struct.unpack("<i", raw)[0]
                    assert v == cell if ty == "string" else same(v, cell) if ty == "float" else v == A.s32(cell or 0), (t, r[0], n, cell, v)
                    if ty == "string" and len(raw) > 126:
                        faults.append("%s %s: text of %d bytes" % (t, r[0], len(raw)))
            odd = [(x[0], [(n, u, v) for (n, _t), u, v in zip(fields, x[1], y[1]) if u != v]) for x, y in zip(a, c) if x != y]
            if len(a) != len(c) or odd:
                notes["the client's table and the CSV differ"]["%s: %d / %d rows, %s" % (t, len(c), len(a), str(odd[:2])[:200])] += 1
        man["client"][f] = P.md5(theirs)
        try:                                                           # the same test as in the write
            try:
                more, _s = P.no_row_lost(load("%sdbc/%s" % (pack, f)), theirs)
            except AssertionError as e:
                if " field " not in str(e) or t in ("AreaTrigger", "WMOAreaTable", "TaxiPath", "TaxiPathNode"):
                    raise
                P.save("%sdbc/%s" % (pack, f), behind(theirs, load("%sdbc/%s" % (pack, f)), ids, [k for k, (_n, ty) in enumerate(fields) if ty == "string"]))
                more, _s = P.no_row_lost(load("%sdbc/%s" % (pack, f)), theirs)
                last = A.records("%sdbc/%s" % (pack, f), fields)[-len(new):]
                assert last == [(r[0], got[r[0]]) for r in last] and {r[0] for r in last} == ids, "our rows behind the client's table"
                notes["the client's table and the CSV round differently: ours are put behind the client's own bytes"]["%s: %s" % (t, e)] += 1
            if more != len(new):
                faults.append("%s: %d rows more than the client's table, %d are ours" % (t, more, len(new)))
        except AssertionError as e:
            faults.append("%s: a row of the client's table would be lost: %s" % (t, e))
        real = next((n for n in P.names(cl.inv[inside][0]) if n.replace("\\", "/").lower() == inside), "DBFilesClient\\" + f) if inside in cl.inv else "DBFilesClient\\" + f
        shutil.copyfile("%sdbc/%s" % (pack, f), pack + "tree/" + real.replace("\\", "/"))
        table[t] = {"file": f, "ours": len(new), "before": len(base.rows), "per instance": dict(collections.Counter(i for i, _r in rows[t]))}
        for q in ("dbc/" + f, "csv/%s.csv" % t):
            man["files"][q] = P.md5(load(pack + q))
    if "AreaTrigger" in after:
        x, y = triggers_seen(table_csv(base_of("AreaTrigger")).rows), triggers_seen(after["AreaTrigger"].rows)
        ours = {r[0] for _i, r in rows["AreaTrigger"]}
        if any(not v <= y[m] for m, v in x.items()) or not ours <= set().union(*y.values()):
            faults.append("AreaTrigger: the client would not find a row")
    shutil.rmtree(pack + "check")
    return rows, after, man, table


def closure(insts, rows, after, exists, group_ids, faults, notes):
    """every new row finds what it names: in the merged tables, in the package, in the client"""
    cols = lambda t: {h: i for i, h in enumerate(table_csv(base_of(t)).header)}                                # noqa: E731
    new = lambda t: [r for _i, r in rows.get(t, ())]                                                         # noqa: E731
    ids = lambda t: {int(r[0]) for r in (after.get(t) or table_csv(base_of(t))).rows}                       # noqa: E731
    bad = faults.append
    maps, areas, wma, screens = ids("Map"), ids("AreaTable"), ids("WorldMapArea"), ids("LoadingScreens")
    c = cols("Map")
    by_dir = {}
    for r in after["Map"].rows if "Map" in after else ():
        by_dir.setdefault(r[c["Directory"]].lower(), []).append(r[0])
    for r in new("Map"):
        if int(r[c["AreaTableID"]]) not in areas or int(r[c["LoadingScreenID"]]) not in screens or int(r[c["CorpseMapID"]]) not in maps:
            bad("Map %s: zone, loading screen or place of the dead" % r[0])
        d = r[c["Directory"]].lower()
        if not exists("world/maps/%s/%s.wdt" % (d, d)) or len(by_dir[d]) != 1:
            bad("Map %s: folder %s, rows %s" % (r[0], d, by_dir[d]))
    c = cols("LoadingScreens")
    for r in new("LoadingScreens"):
        n = r[c["FileName"]][:-4]
        bad("LoadingScreens %s" % r[0]) if not exists(n + ".blp") or not exists(n + "wide.blp") else None
    for t, col, pool in (("MapDifficulty", "MapID", maps), ("AreaTable", "ContinentID", maps), ("DungeonEncounter", "MapID", maps), ("LFGDungeons", "MapID", maps),
                         ("AreaTrigger", "ContinentID", maps), ("DungeonMap", "MapID", maps), ("DungeonMapChunk", "MapID", maps), ("WorldMapArea", "MapID", maps),
                         ("Light", "ContinentID", maps), ("DungeonMap", "ParentWorldMapID", wma), ("DungeonMapChunk", "DungeonMapID", ids("DungeonMap")),
                         ("WorldMapArea", "AreaID", areas), ("WMOAreaTable", "AreaTableID", areas | {0}), ("AreaTable", "ParentAreaID", areas | {0}),
                         ("LightParams", "LightSkyboxID", ids("LightSkybox") | {0}), ("CDBC/ZoneLight", "MapID", maps), ("CDBC/ZoneLight", "LightID", ids("Light")),
                         ("CDBC/ZoneLightPoint", "ZoneLightID", ids("CDBC/ZoneLight"))):
        k = cols(t)[col]
        miss = collections.Counter(r[k] for r in new(t) if int(r[k]) not in pool)
        if miss:
            bad("%s.%s names what is nowhere: %s" % (t, col, dict(miss)))
    # areas: exploration bits
    k = cols("AreaTable")["AreaBit"]
    bits = collections.Counter(r[k] for r in after["AreaTable"].rows) if "AreaTable" in after else {}
    twice = sorted({r[k] for r in new("AreaTable") if bits[r[k]] > 1 and int(r[k])}, key=int)      # 0: nothing to explore, many have it
    if twice:
        bad("AreaTable: exploration bits twice %s" % twice[:9])
    known = areas
    for it in insts:
        lack = sorted(a for a in it.areas if a and a not in known)
        if lack:
            bad("%s: ground cells name areas without a row: %s" % (it.folder, lack))
    # light
    par, ib, fb = ids("LightParams"), ids("LightintBand"), ids("LightfloatBand")
    bad("Light: colours without a row") if any(int(v) not in par for r in new("Light") for v in r[7:15] if int(v)) else None
    for r in new("LightParams"):
        p = int(r[0])
        if any((p - 1) * 18 + b + 1 not in ib for b in range(18)) or any((p - 1) * 6 + b + 1 not in fb for b in range(6)):
            bad("LightParams %d: bands" % p)
    for r in new("LightSkybox"):
        if not exists(re.sub(r"(?i)\.md[xl]$", ".m2", r[1])):
            bad("LightSkybox %s: %s" % (r[0], r[1]))
    lit = collections.Counter(r[1] for r in (after.get("Light") or table_csv(base_of("Light"))).rows if not any(float(v) for v in r[2:5]))
    for it in insts:
        if lit[str(it.map)] != 1:
            bad("%s: %d rows of light for the whole map" % (it.folder, lit[str(it.map)]))
    # the map window
    c, floors = cols("WorldMapArea"), collections.defaultdict(list)
    for r in new("DungeonMap"):
        floors[r[1]].append(int(r[2]))
    for r in new("WorldMapArea"):
        d, m = r[c["AreaName"]], r[c["MapID"]]
        want = ["%s%d_%d" % (d, f, i) for f in floors[m] for i in range(1, 13)] if m in floors else ["%s%d" % (d, i) for i in range(1, 13)]
        lack = [x for x in want if not exists("Interface/WorldMap/%s/%s.blp" % (d, x))]
        if lack:
            bad("WorldMapArea %s: pictures %s" % (r[0], lack[:3]))
        if sorted(floors[m]) != list(range(1, len(floors[m]) + 1)):
            bad("DungeonMap of %s: floors %s" % (m, sorted(floors[m])))
    c = cols("LFGDungeons")
    for r in new("LFGDungeons"):
        n = r[c["TextureFilename"]]
        lack = [x for x in ("Interface/LFGFrame/LFGIcon-%s.blp" % n, "Interface/LFGFrame/UI-LFG-BACKGROUND-%s.blp" % n) if not exists(x)]
        if lack:
            bad("LFGDungeons %s: %s" % (r[0], lack))
    odd = collections.Counter(i for i, r in rows.get("DungeonMapChunk", ()) if int(r[2]) not in group_ids.get(i, ()))
    if odd:
        notes["DungeonMapChunk: group number in no building of the instance"].update(odd)
    # plants
    gd = ids("GroundEffectDoodad")
    for r in new("GroundEffectTexture"):
        if any(A.s32(v) > 0 and int(v) not in gd for v in r[1:5]):
            bad("GroundEffectTexture %s: plant" % r[0])
    ge = ids("GroundEffectTexture")
    with open(RETAIL_EFFECTS, encoding="utf-8-sig", newline="") as fh:
        retail = {int(r["ID"]) for r in csv.DictReader(fh)}
    for it in insts:
        lack = {e for e in it.effects if e not in ge}
        if lack & retail:
            bad("%s: ground effects that retail has and we do not: %s" % (it.folder, sorted(lack & retail)))
        if lack - retail:
            notes["ground effects that Blizzard's own table does not have either (no plants)"][it.folder] += len(lack - retail)
    for it in insts:                                                   # nothing forgotten: one row or more per map in the tables every map needs
        for t, col in (("Map", 0), ("MapDifficulty", 1), ("WorldMapArea", 1), ("LFGDungeons", cols("LFGDungeons")["MapID"]), ("DungeonEncounter", 1)):
            if not any(r[col] == str(it.map) for r in (after.get(t) or table_csv(base_of(t))).rows):
                bad("%s: no row in %s" % (it.folder, t))


# ---- the plan ------------------------------------------------------------------------------------------------------------------
def plant_models(insts):
    """ground effect -> models of its plants, from the shared tables and the instances' rows"""
    doodad, out = {}, {}
    rd = lambda f: list(csv.DictReader(open(f, encoding="utf-8-sig", newline="")))                           # noqa: E731
    files = lambda t: [base_of(t)] + [f for it in insts for f in glob.glob("%s%s/map_rows/%s.csv" % (D, it.folder, t))]      # noqa: E731
    for f in files("GroundEffectDoodad"):
        for r in rd(f):
            doodad[r["ID"]] = "world/nodxt/detail/" + norm(r["Doodadpath"]).rsplit("/", 1)[-1].rsplit(".", 1)[0] + ".m2"
    for f in files("GroundEffectTexture"):
        for r in rd(f):
            out[int(r["ID"])] = [doodad[r["DoodadId_%d" % k]] for k in range(1, 5) if r["DoodadId_%d" % k] in doodad]
    return out


def sky_models(it):
    """the sky models that the instance's colours name"""
    box = {}
    for f in [base_of("LightSkybox")] + glob.glob("%s%s/map_rows/LightSkybox.csv" % (D, it.folder)):
        for r in A.Csv(f).rows:
            box[r[0]] = re.sub(r"\.md[xl]$", ".m2", norm(r[1]))
    f = "%s%s/map_rows/LightParams.csv" % (D, it.folder)
    if not os.path.exists(f):
        return set()
    return {box[r[2]] for r in A.Csv(f).rows if int(r[2])}


def grey(q):
    """share of vertex colours that are exactly 96,96,96 in a building's group (wmo-fix-mocv.js made such buildings white)"""
    b, worst = load(q), 0.0
    for t, o, n in TC.chunks(b):
        if t == b"MOGP":
            for t2, o2, n2 in TC.chunks(b, o + 68, o + n):
                if t2 == b"MOCV" and n2:
                    v = b[o2:o2 + n2]
                    worst = max(worst, sum(v[i:i + 3] == b"\x60\x60\x60" for i in range(0, n2 // 4 * 4, 4)) / (n2 // 4))
    return worst


def group_number(q):
    b = load(q)
    o = b.find(b"PGOM")
    return struct.unpack_from("<I", b, o + 8 + 0x38)[0] if o >= 0 else None


def wdt_facts(b):
    ch = {t: (o, n) for t, o, n in TC.chunks(b)}
    at = ch[b"MAIN"][0]
    return struct.unpack_from("<I", b, ch[b"MPHD"][0])[0], {(k % 64, k // 64) for k in range(4096) if struct.unpack_from("<I", b, at + 8 * k)[0] & 1}, b"MODF" in ch and ch[b"MODF"][1] > 0


def plan(client):
    t0 = time.time()
    pack = "%s%s_%s/" % (PACKS, NAME, client)
    if os.path.isdir(pack):
        shutil.rmtree(pack)
    os.makedirs(pack + "tree")
    say = lambda *x: print("%5.0f s" % (time.time() - t0), *x, flush=True)                                   # noqa: E731
    cl = Client(client)
    say(client, len(cl.stamp), "archives,", len(cl.inv), "names; zones5", "is in" if cl.zones5 else "counted from its staged tree (%d files)" % len(cl.over))
    insts = [Inst(m, f) for m, f in INSTANCES]
    faults, notes = [], collections.defaultdict(collections.Counter)
    plants = plant_models(insts)
    with ProcessPoolExecutor(8) as ex:
        for it in insts:
            it.walk(cl, ex, plants, sky_models(it))
            say("%-24s ship %5d, of the client %5d, asked for but nowhere %d" % (it.folder, len(it.ship), len(it.kept), len(it.lost)))
            faults += ["%s: %s is nowhere, asked for by %s" % (it.folder, p, w) for p, w in sorted(it.lost.items())]
        # one version per name
        cands = collections.defaultdict(dict)
        for it in insts:
            for p, q in it.ship.items():
                cands[p][it.folder] = q
        picked, versions, first = [], [], {p: next(iter(c)) for p, c in cands.items()}
        retail = retail_files()
        chosen = best_models(insts, cands, cl, ex, retail, picked, faults, notes)
        half = re.compile(r"(\d\d\.skin|\d{4}-\d\d\.anim)$")
        plain = [p for p in sorted(cands) if not p.endswith(".m2") and not (half.search(p) and half.sub("", p) + ".m2" in cands)]
        jobs = [[[q] for q in cands[p].values()] if len(cands[p]) > 1 else [] for p in plain]
        for p, h in zip(plain, ex.map(sums, jobs, chunksize=64)):
            c = cands[p]
            i = first[p]
            if len(set(h)) > 1:
                i = choose(p, c, picked)
                versions.append("%s\t%s\t%s" % (p, "; ".join("%s %d %s" % (x, os.path.getsize(q), k[:8]) for (x, q), k in zip(c.items(), h)), i or "OPEN"))
                if i is None:
                    faults.append("two versions, nobody has decided: %s: %s" % (p, dict(zip(c, (k[:6] for k in h)))))
                    i = first[p]
            chosen[p] = (i, c[i])
        for p in chosen:
            first.setdefault(p, first.get(half.sub("", p) + ".m2", chosen[p][0]))
        P.text(pack + "versions.txt", versions)
        say("names", len(chosen), "of them in several instances", sum(len(c) > 1 for c in cands.values()), "other files with different content", len(versions), "models with several versions", len(picked))
        # the client's own version stays: what differs, and whether two halves of one model or building come from two versions
        differ = []
        for it in insts:
            for p in sorted(it.kept):
                x, y = cl.read(p), load(it.R + it.real[p])
                if x != y:
                    differ.append((p, it.folder, cl.where(p), len(x), len(y)))
                    if p.startswith("tileset/") and p.endswith("_s.blp") and not alpha(x) and alpha(y) and p[:-6] + ".blp" in chosen:
                        faults.append("%s: the client's mask (%s) has no alpha, %s brings its ground texture: the ground would glare" % (p, cl.where(p), it.folder))
        other = {p for p, *_r in differ}
        for p in chosen:
            half = [q for q in other if q.startswith(p[:-3]) and q.endswith((".skin", ".anim"))] if p.endswith(".m2") else \
                [q for q in other if re.fullmatch(re.escape(p[:-4]) + r"_\d\d\d\.wmo", q)] if p.endswith(".wmo") else []
            faults += ["%s comes, but the client keeps another version of %s" % (p, q) for q in half]
        P.text(pack + "kept.txt", ["\t".join(map(str, r)) for r in differ])
        # the tree
        for p, (_i, q) in chosen.items():
            d = pack + "tree/" + q[len(q) - len(p):]
            os.makedirs(os.path.dirname(d), exist_ok=True)
            os.link(q, d)
        there = set(chosen) | set(cl.inv) | set(cl.over)
        exists = lambda f: norm(f) in there                                                                  # noqa: E731
        # once more from the finished choice: everything that a file of the package names is there
        look = [(q[:len(q) - len(p)], q[len(q) - len(p):]) for p, (_i, q) in chosen.items() if p.endswith((".adt", ".wmo", ".m2"))]
        for low, out, eff, _pairs, _areas, _odd in ex.map(refs, look, chunksize=32):
            for q in out + [m for e in eff for m in plants.get(e, ())]:
                if q not in there and not q.startswith("wxlheight/") and not q.endswith("_s.blp"):
                    faults.append("%s names %s, which is nowhere" % (low, q))
        for it in insts:
            faults += ["%s: %s %s names %s, which lies in the map's stage and is not in the package" % (it.folder, t, n, p) for p, (t, n) in it.looks.items() if p not in there]
        # ---- merged text files
        cur = cl.read(TRS)
        index = P.minimap_index(cur)
        known = {l.split("\t")[0].lower(): l.split("\t")[1].lower() for _d, ls in index for l in ls}
        add = collections.OrderedDict()
        for it in insts:
            placed = {p[len("world/"):-4] for p in it.by if p.endswith(".wmo") and p in it.real and p.startswith("world/")}
            tiles = 0
            for d, ls in P.minimap_index(load(it.R + it.real[TRS])):
                for l in ls:
                    a, b = l.split("\t")
                    k, q = norm(a), "textures/minimap/" + norm(b)
                    tile = k.startswith(it.dir.lower() + "/")
                    tiles += tile
                    if not tile and k.rsplit("_", 3)[0] not in placed:
                        continue
                    if a.lower() in known:
                        if known[a.lower()] != b.lower():
                            notes["minimap line there with another picture"][it.folder] += 1
                        continue
                    if len(b) > 39 or q not in it.real and q not in there:
                        faults.append("minimap line of %s: %s" % (it.folder, l))
                        continue
                    known[a.lower()] = b.lower()
                    add.setdefault(d, []).append(l)
                    if q not in there:
                        chosen[q] = (it.folder, it.R + it.real[q])
                        first[q] = it.folder
                        there.add(q)
                        d2 = pack + "tree/" + it.real[q]
                        os.makedirs(os.path.dirname(d2), exist_ok=True)
                        os.link(it.R + it.real[q], d2)
            pics = sum(p.startswith("textures/minimap/%s/" % it.minimap) for p in it.real)
            if tiles != pics:
                faults.append("%s: %d minimap lines of tiles, %d pictures" % (it.folder, tiles, pics))
        eol = b"\r\n" if b"\r\n" in cur else b"\n"
        end = cur if cur.endswith(b"\n") else cur + eol
        P.save(pack + "tree/textures/minimap/md5translate.trs", end + b"".join(
            ("dir: " + d).encode("latin1") + eol + b"".join(l.encode("latin1") + eol for l in ls) for d, ls in add.items()))
        height, crow = load(cl.loose), P.height_rows(load(cl.loose))
        more, side_h = {}, []
        for it in insts:
            f = it.T + "height/wxl-terrain-height.map.athb"
            for k, r in P.height_rows(load(f)).items() if os.path.exists(f) else ():
                p = norm(k.decode("latin1"))
                if k in crow or p not in it.grounds:
                    continue
                if p in cl:                                            # the client draws it without a row, on other maps too
                    side_h.append(p)
                    chosen.pop("wxlheight/" + p[:-4] + "_h.blp", None)
                    q = pack + "tree/wxlheight/" + p[:-4] + "_h.blp"
                    if os.path.exists(q):
                        os.remove(q)
                elif more.setdefault(k, r) != r:
                    faults.append("height row of %s: other values in %s" % (p, it.folder))
        n0, = struct.unpack_from("<I", height, 8)
        P.save(pack + "root/" + ATHB, height[:8] + struct.pack("<I", n0 + len(more)) + height[12:] + b"".join(more.values()))
        assert len(P.height_rows(load(pack + "root/" + ATHB))) == len(crow) + len(more)
        for p in chosen:
            if p.startswith("wxlheight/") and (p[len("wxlheight/"):-6] + ".blp").encode() .replace(b"/", b"\\") not in set(crow) | set(more) and \
                    (p[len("wxlheight/"):-6] + ".blp").encode() not in set(crow) | set(more):
                notes["height map without a row in the table"][p] += 1
        layers = cl.read(LAYERS)
        prow, pbad = particle_rows(chosen, layers, there, retail)
        eol = "\r\n" if b"\r\n" in layers else "\n"
        P.save(pack + "root/" + LAYERS, layers + "".join(r + eol for r in prow).encode("utf-8"))
        say("minimap lines", sum(map(len, add.values())), "height rows", len(more), "particle rows", len(prow))
        # ---- tables
        rows, after, man, table = tables(insts, cl, pack, faults, notes)
        for d in glob.glob(pack + "tree/DBFilesClient/*"):
            there.add("dbfilesclient/" + os.path.basename(d).lower())
        groups = {}
        for it in insts:
            qs = [it.R + r for p, r in it.real.items() if re.search(r"_\d\d\d\.wmo$", p)]
            groups[it.folder] = set(ex.map(group_number, qs, chunksize=32))
        closure(insts, rows, after, exists, groups, faults, notes)
        say("tables", len(table), "rows", sum(v["ours"] for v in table.values()))
        # ---- checks of the tree
        ship = tree_of(pack + "tree")
        for it in insts:
            d = "world/maps/%s/%s" % ((it.dir.lower(),) * 2)
            flags, on, one = wdt_facts(cl.read(d + ".wdt") if d + ".wdt" in cl else load(pack + "tree/" + ship[d + ".wdt"]))
            have = {tuple(map(int, p[:-4].split("_")[-2:])) for p in there if p.startswith(d + "_") and p.endswith(".adt")}
            notes["flags of the WDT"]["%s %#x, %d tiles%s" % (it.folder, flags, len(on), ", one building" if one else "")] += 1
            if on != have or flags & 4:                                    # our tiles hold alpha maps of 2,048 bytes: without flag 4
                faults.append("%s: tiles flagged %d, there %d, flags %#x" % (it.folder, len(on), len(have), flags))
        for p in ship:
            if len(p) > (126 if p.startswith(("interface/", "tileset/")) else 259):      # CTexture and the buildings hold 260
                faults.append("path of %d characters: %s" % (len(p), p))
            if p.endswith(".wmo") and re.search(r"_\d\d\d[^_/]*\.wmo$", p) and not re.search(r"_\d\d\d\.wmo$", p):
                faults.append("a building the vmap extractor takes for a group: " + p)
        roots = {n for it in insts for n, _s in it.pairs}
        faults += ["a building the vmap extractor takes for a group: " + n for n in roots if re.search(r"_\d\d\d[^_/]*\.wmo$", n)]
        wmos = [p for p in ship if re.search(r"_\d\d\d\.wmo$", p)]
        for p, g in zip(wmos, ex.map(grey, [pack + "tree/" + ship[p] for p in wmos], chunksize=16)):
            if g > .05:
                faults.append("white building, %.0f%% grey 96: %s" % (100 * g, p))
            elif g > .02:
                notes["buildings with 2 to 5 % grey 96"][p] += 1
        odd = collections.Counter()
        blps = [(pack + "tree/", ship[p]) for p in ship if p.endswith(".blp")]
        for rel, _k, r in ex.map(TC.one, blps, chunksize=64):
            for o in r["odd"]:
                odd[o] += 1
                base = norm(rel)[:-6] + ".blp"
                if o == "shine mask without alpha" and base in there:
                    faults.append("%s: a mask without alpha beside its ground texture" % rel)
                elif o not in ("shine mask without alpha",) and not o.startswith("size"):
                    faults.append("%s: %s" % (rel, o))
        for it in insts:
            for p, o in it.odd.items():
                faults.append("%s: %s: %s" % (it.folder, p, o))
        notes["pictures with an odd header"].update(odd)
        side = [p for p in chosen if p.startswith("tileset/") and p.endswith("_s.blp") and p[:-6] + ".blp" in cl]
        # ---- sizes
        size = collections.defaultdict(lambda: [0, 0, 0])
        lines, per = [], collections.defaultdict(lambda: [0, 0])
        z = dict(zip(ship, ex.map(packed_of, [pack + "tree/" + r for r in ship.values()], chunksize=32)))
        for p, r in sorted(ship.items()):
            a = P.dest_for(r.replace("/", "\\"))
            if p not in cl:
                a = INTO.get(a, a)
            n = os.path.getsize(pack + "tree/" + r)
            for k, v in enumerate((1, n, z[p])):
                size[a][k] += v
            who = first[p] if p in chosen else "merged"
            per[who][0] += 1
            per[who][1] += n
            lines.append("%s\t%d\t%s\t%s" % (r, n, a, who))
    stay = [(x, why) for x in faults for k, why in KNOWN.items() if x.startswith(k)]
    faults = [x for x in faults if x not in dict(stay)]
    P.text(pack + "ship.txt", lines)
    P.text(pack + "picked.txt", picked)
    P.text(pack + "side.txt", ["shine picture for a ground texture the client had without one\t" + p for p in sorted(side)] +
           ["left out: height row for a ground texture the client has without one\t" + p for p in sorted(set(side_h))])
    room = {}
    for a, (n, raw, zz) in sorted(size.items()):
        now = os.path.getsize("%s/Data/%s" % (cl.root, a))
        head = load_head("%s/Data/%s" % (cl.root, a))
        room[a] = {"files": n, "MB raw": round(raw / 1e6, 1), "MB packed": round(zz / 1e6, 1), "MB now": round(now / 1e6), "MB free after": round((P.CAP - now - zz) / 1e6),
                   "free places in the hash table after": head[0] - head[1] - n}
        if room[a]["MB free after"] < 100 or room[a]["free places in the hash table after"] < 1000:
            faults.append("%s is full: %s" % (a, room[a]))
    for dp, _d, fn in os.walk(pack + "tree"):
        for f in fn:
            q = os.path.join(dp, f)
            man["files"][os.path.relpath(q, pack).replace("\\", "/")] = P.md5(load(q))
    for f in (ATHB, LAYERS):
        man["files"]["root/" + f] = P.md5(load(pack + "root/" + f))
    man["merged base"] = {TRS: P.md5(cl.read(TRS)), LAYERS: P.md5(cl.read(LAYERS)), ATHB: P.md5(load(cl.loose))}
    P.save(pack + "manifest.json", json.dumps(man, indent=1).encode())
    res = {"name": NAME, "client": client, "zones5 in the archives": cl.zones5, "instances": [f for _m, f in INSTANCES], "archives": room,
           "files and MB per instance (first one that brings it)": {k: [v[0], round(v[1] / 1e6, 1)] for k, v in per.items()}, "tables": table,
           "kept, other content": len({r[0] for r in differ}), "two versions": len(versions), "shine beside a texture of the client": len(side),
           "height rows": [n0, len(more), len(set(side_h))], "particle rows": len(prow), "particle models without a row": pbad,
           "minimap lines": {it.folder: sum(1 for d, ls in add.items() for l in ls if norm(l).startswith(it.dir.lower() + "/")) for it in insts},
           "minimap lines in all": sum(map(len, add.values())), "notes": {k: dict(v.most_common(20)) for k, v in notes.items()}, "open, may stay": stay, "faults": faults, "stamp": cl.stamp}
    P.save(pack + "summary.json", json.dumps(res, indent=1).encode())
    print(json.dumps({k: v for k, v in res.items() if k not in ("stamp", "faults", "tables")}, indent=1))
    for t, v in table.items():
        print("%-22s %5d rows more, %6d before  %s" % (t, v["ours"], v["before"], " ".join("%s=%d" % x for x in v["per instance"].items())))
    print("FAULTS %d" % len(faults) if faults else "all checks passed")
    print("\n".join("  " + x[:300] for x in faults[:80]))
    print("write: PY p1_client_release.py apply %s --tree %stree --root %sroot %s%s" % (
        NAME, pack, pack, " ".join("--into %s=%s" % x for x in INTO.items()), "" if client == "test" else " --client " + client))
    say("done")
    return 1 if faults else 0


def load_head(p):
    with open(p, "rb") as fh:
        return struct.unpack_from("<2I", fh.read(32), 24)


def fits(client):
    pack = "%s%s_%s/" % (PACKS, NAME, client)
    man, cl = json.load(open(pack + "manifest.json")), Client(client)
    a = [t for t, (p, m) in man["base"].items() if base_of(t) != p or A.Csv(p).md5 != m]
    b = [f for f, m in man["client"].items() if P.md5(cl.read("dbfilesclient/" + f.lower())) != m]
    b += [f for f, m in man["merged base"].items() if P.md5(load(cl.loose) if f == ATHB else cl.read(f)) != m]
    c = [f for f, m in man["files"].items() if not os.path.exists(pack + f) or P.md5(load(pack + f)) != m]
    d = [f[5:] for f in man["files"] if f.startswith("tree/") and f[5:].lower() in cl and not f.lower().endswith(("dbc", ".trs"))]
    print("changed since the plan: shared CSVs %s; tables of the client %s; files of the package %s; names the client has by now %s" % (a or "none", b or "none", c[:5] or "none", d[:5] or "none"))
    return 1 if a or b or c or d else 0


def verify(client):
    """every file of the package as the client finds it: from the highest archive that has the name"""
    pack = "%s%s_%s/" % (PACKS, NAME, client)
    man, cl = json.load(open(pack + "manifest.json")), Client(client)
    want = {f[5:].lower(): m for f, m in man["files"].items() if f.startswith("tree/")}
    bad, at = [], collections.Counter()
    for p, m in want.items():
        b = P.read(cl.inv[p][0], p) if p in cl.inv else None
        if b is None or P.md5(b) != m:
            bad.append(p)
        else:
            at[os.path.basename(cl.inv[p][0])] += 1
    for f, b in ((LAYERS, P.read(cl.inv[LAYERS][0], LAYERS)), (ATHB, load(cl.root + "/" + ATHB))):
        if P.md5(b) != man["files"]["root/" + f]:
            bad.append(f)
    print("read as the client reads: %d files right, %d wrong %s; from %s" % (sum(at.values()), len(bad), bad[:10], dict(at)))
    lost = whole(cl, pack)
    P.text(pack + "lost.txt", ["\t".join(x) for x in lost])
    old = [x for x in lost if x[1] in cl.inv and x[1] not in want]     # an older file of the client names it: not from this package
    lost = [x for x in lost if x not in old]
    print("from the maps on, only with the client's archives: %d files are nowhere %s; asked for by the client's own older files %s" % (len(lost), lost[:5], old))
    return 1 if bad or lost else 0


def whole(cl, pack):
    """every file that the maps ask for, step by step, read from the archives alone: also what the client's own versions name"""
    insts, tmp = [Inst(m, f) for m, f in INSTANCES], pack + "asked/"
    shutil.rmtree(tmp, ignore_errors=True)
    plants, lost, seen, n, skipped = plant_models(insts), [], set(), collections.Counter(), []
    todo = {}
    for it in insts:
        d = "world/maps/%s/%s" % ((it.dir.lower(),) * 2)
        on = wdt_facts(cl.read(d + ".wdt"))[1]
        todo.update({x: it.folder for x in [d + ".wdt", d + ".wdl"] + ["%s_%d_%d.adt" % (d, x, y) for x, y in on]})
        todo.update({x: it.folder + ", sky" for x in sky_models(it)})
    with ProcessPoolExecutor(8) as ex:
        while todo:
            new = []
            for p, why in sorted(todo.items()):
                seen.add(p)
                if p not in cl.inv:
                    lost.append((p, why))
                elif p.endswith((".adt", ".wmo", ".m2", ".wdt")):
                    P.save(tmp + p, cl.read(p))
                    new.append((tmp, p))
                n[p.rsplit(".", 1)[-1]] += 1
            todo = {}
            for low, out, eff, _pairs, _areas, odd in ex.map(refs_or_not, new, chunksize=16):
                if odd and odd[0].startswith("not read"):
                    skipped.append("%s (%s)" % (low, cl.where(low)))
                for q in out + [m for e in eff for m in plants.get(e, ())]:
                    if q not in seen and not q.startswith("wxlheight/") and not q.endswith("_s.blp"):
                        todo.setdefault(q, low)
    shutil.rmtree(tmp)
    print("asked for:", dict(n), "| not read through:", len(skipped), skipped[:6])
    return lost


def repo():
    pack = "%s%s_test/" % (PACKS, NAME)
    man, res = json.load(open(pack + "manifest.json")), json.load(open(pack + "summary.json"))
    if verify("test"):
        sys.exit("not copied: the test client does not hold this package")
    wrong = [t for t, (p, m) in man["base"].items() if A.Csv("%s/%s.csv" % (A.SHARED, t)).md5 != m]
    if wrong:
        sys.exit("not copied, the shared CSV is not the one the package was built on (first p1_client_rows.py repo zones5?): %s" % wrong)
    jobs = [(src, to) for t, v in res["tables"].items() for src, to in (("csv/%s.csv" % t, "CSV DBC/%s.csv" % t), ("dbc/" + v["file"], ("CDBCs/" if t in RW.CDBC else "DBCs/") + v["file"]))]
    for src, to in jobs + [(None, LAYER_REPO[len(A.REPO) + 1:])]:
        old = "%srepo_before/%s" % (pack, to)
        os.makedirs(os.path.dirname(old), exist_ok=True)
        assert not os.path.exists(old), old
        shutil.copy2("%s/%s" % (A.REPO, to), old)
        if src:
            shutil.copyfile(pack + src, "%s/%s" % (A.REPO, to))
        else:                                                          # the layer list: our rows behind the repo's own
            have, eol = load(LAYER_REPO), b"\r\n" if b"\r\n" in load(LAYER_REPO) else b"\n"
            lines = {x for x in have.replace(b"\r", b"").split(b"\n")}
            ours = [x for x in load(pack + "root/" + LAYERS).replace(b"\r", b"").split(b"\n") if x and x not in lines and not x.startswith(b"#")]
            P.save(LAYER_REPO, have + (b"" if have.endswith(b"\n") else eol) + b"".join(x + eol for x in ours))
            print("layer list: %d rows more" % len(ours))
        print("copied", to)
    return 0


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("step", choices=("plan", "fits", "verify", "repo"))
    ap.add_argument("--client", choices=("test", "rehearsal"), default="rehearsal")
    a = ap.parse_args()
    sys.exit(repo() if a.step == "repo" else {"plan": plan, "fits": fits, "verify": verify}[a.step](a.client))
