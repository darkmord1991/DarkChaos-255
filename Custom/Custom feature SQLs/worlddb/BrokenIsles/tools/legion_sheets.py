#!/usr/bin/env python3
"""Contact sheets of the looks of one zone (or of any display ids), drawn offline, without a game client.

    python legion_sheets.py <zone> [creatures] [people] [objects] [--set] [--out <folder>] [--only id,id] [--size n]

Reads tables and files out of the archives of the test client K:/WoWDecompDark, so a sheet shows what is in there. With --set
the zone's set that is not written yet (K:/tmp/legion_step3/looks/rel_<zone>/set) lies on top.
creatures  every look without a baked skin: one picture per model + textures + geosets, in its standing pose
people     every look with a baked skin: body, hair, beard, gear pieces, helm, shoulders, cape as the client puts them together
           (CharacterComponent.cpp GeosRenderPrep; geosets, helm rules and attachment points from the client's tables and models)
objects    every object model of the zone (a building made of WMO files is only named)
Light, glow and particles are rough: this is for wrong or missing textures, holes, wrong pieces and shapes.
Pink = a texture the model asks for is missing. The report names every fault it finds by itself.
"""
import io
import math
import os
import struct
import sys
from collections import defaultdict
from multiprocessing import Pool

import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, "K:/tmp/pandaria_step2/visuals/tools"]
import legion_client_release as L  # noqa: E402
import render as R  # noqa: E402

RACES = {1: "human", 2: "orc", 3: "dwarf", 4: "nightelf", 5: "scourge", 6: "tauren", 7: "gnome", 8: "troll", 9: "goblin", 10: "bloodelf", 11: "draenei"}
SRC = None


class Source:
    def __init__(self, stage):
        self.ch, self.set, self.t, self.miss = L.chain(), stage, {}, set()

    def file(self, name):
        if self.set:
            p = self.set + "/tree/" + name.replace("\\", "/")
            if os.path.exists(p):
                with open(p, "rb") as fh:
                    return fh.read()
        return self.ch.read(name.replace("/", "\\"))

    def table(self, t):
        """{id: row as a dict of texts}, from the client's DBC"""
        if t not in self.t:
            self.t[t] = Table(self.ch.read("DBFilesClient\\%s.dbc" % t), L.csv2wdbc.load_fields(L.csv2wdbc.DEFAULT_DEFS, t, "12340"))
            p = "%s/rows/%s.csv" % (self.set, t)
            if self.set and os.path.exists(p):
                head, rows = L.read(p)
                self.t[t].more = {int(k): dict(zip(head, r)) for k, r in rows.items()}
        return self.t[t]


class Table:
    def __init__(self, b, fields):
        self.b, self.fields, self.more = b, fields, {}
        _m, self.n, _f, self.size, _s = struct.unpack_from("<4s4I", b, 0)
        self.at = {struct.unpack_from("<I", b, 20 + i * self.size)[0]: 20 + i * self.size for i in range(self.n)}
        self.texts = 20 + self.n * self.size

    def get(self, k):
        k = int(k)
        if k in self.more:
            return self.more[k]
        return self.row(self.at[k]) if k in self.at else None

    def every(self):
        """all rows of a table whose first column is no id of its own"""
        return [self.row(20 + i * self.size) for i in range(self.n)]

    def row(self, o):
        out = {}
        for name, typ in self.fields:
            w = L.csv2wdbc.field_size(typ)
            if not w:
                continue
            if typ == "string":
                s = self.texts + struct.unpack_from("<I", self.b, o)[0]
                out[name] = self.b[s:self.b.index(b"\0", s)].decode("utf-8", "replace")
            else:
                out[name] = str(struct.unpack_from({"float": "<f"}.get(typ, {4: "<i", 2: "<h", 1: "<b", 8: "<q"}[w]), self.b, o)[0])
            o += w
        return out

    def all(self):
        return {**{k: self.get(k) for k in self.at}, **self.more}


def source():
    global SRC
    return SRC


def tex(path):
    b = source().file(path) if path else None
    if not b:
        return None
    im = Image.open(io.BytesIO(b)).convert("RGBA")
    if max(im.size) > 512:          # each channel alone: shrunk as RGBA a picture turns black where its alpha is 0
        to = [max(1, x * 512 // max(im.size)) for x in im.size]
        im = Image.merge("RGBA", [c.resize(to, Image.LANCZOS) for c in im.split()])
    return np.asarray(im, np.float32) / 255


PINK = np.zeros((2, 2, 4), np.float32) + np.array([1, 0, 1, 1], np.float32)


class Model(R.M):
    """render.py's model, with the texture kinds and the attachment points"""

    def __init__(self, path):
        super().__init__(path, False)
        n, o = struct.unpack_from("<II", self.d, 0x50)
        self.kind = [struct.unpack_from("<I", self.d, o + 16 * i)[0] for i in range(n)]
        n, o = struct.unpack_from("<II", self.d, 0xF0)
        self.spots = {}
        for i in range(n):
            k, bone, _u, x, y, z = struct.unpack_from("<IHH3f", self.d, o + 40 * i)
            self.spots.setdefault(k, (bone, np.array([x, y, z])))
        self.still = bool(self.seq) and not struct.unpack_from("<I", self.d, struct.unpack_from("<I", self.d, 0x20)[0] + 64 * self.cur + 12)[0] & 0x20

    def track(self, o, t, fmt, n, default, seq=None):
        if self.still:          # its keys lie in an .anim file
            return default
        if fmt != "4h":
            return super().track(o, t, fmt, n, default, seq)
        # a turn: the key before, not a mean of two (two keys may name the same turn with opposite signs)
        d = self.d
        g = struct.unpack_from("<h", d, o + 2)[0]
        nt, ot, nv, ov = struct.unpack_from("<4I", d, o + 4)
        if not nt or not nv:
            return default
        i = 0 if 0 <= g < len(self.gs) else min(self.cur if seq is None else seq, nt - 1, nv - 1)
        (c, q), (cv, qv) = struct.unpack_from("<II", d, ot + 8 * i), struct.unpack_from("<II", d, ov + 8 * i)
        if not c or not cv:
            return default
        k = max(0, min(int(np.searchsorted(np.frombuffer(d, "<u4", c, q), t, "right")) - 1, cv - 1))
        return np.array(struct.unpack_from("<4h", d, qv + 8 * k), np.float64)


R.readfile = lambda p, client=False: source().file(p)


MULTIPLIED = {17: 2, 18: 2, 21: 1, 33: 2, 35: 1}      # retail effects of two pictures drawn on top of each other


def second(m, q, paint, blend, t):
    """(picture, coordinates, factor, alpha too) of a batch's second picture, as M2Shared.cpp SubstituteSimpleShaders and
    GetEffect choose it; None when there is none or it only shines on top"""
    U = lambda n, at: struct.unpack_from("<%dh" % n, m.d, at) if n else ()
    combos, coords = U(*struct.unpack_from("<II", m.d, 0x130)) if m.d[0x10] & 8 else (), U(*struct.unpack_from("<II", m.d, 0x88))
    if q[8] < 2 or q[9] + 1 >= len(m.tl):
        return None
    place = coords[q[10] + 1] if q[10] + 1 < len(coords) else 1
    if q[2] & 0x8000:
        if q[2] & 0x7FFF not in MULTIPLIED:
            return None
        op = {1: 1, 2: 4}[MULTIPLIED[q[2] & 0x7FFF]]
    elif m.d[7] & 0x40:           # a staged model: M2Staged.cpp DecodePacked takes one picture unless both ops and the second coordinates are named
        op = {1: 1, 4: 4, 6: 4}.get(q[2] & 7) if q[2] & 0x4000 and q[2] >> 4 & 7 and not q[2] & 8 else None
        place = 1
    else:
        op = (combos[q[2] + 1] if q[2] + 1 < len(combos) else int(blend != 0)) if m.d[0x10] & 8 else 0
    k = m.tl[q[9] + 1]
    if place < 0 or place > 2 or op not in (0, 1, 4) or not 0 <= k < len(m.kind):
        return None
    im = paint.get(m.kind[k]) if m.kind[k] else tex(m.tex[k])
    if im is None:
        return None
    uv, ai = m.v["t2" if place else "t"], m.al[q[12] + 1] if q[12] + 1 < len(m.al) else -1
    if 0 <= ai < m.tt[0]:
        uv = uv + m.track(m.tt[1] + 60 * ai, t, "3f", 3, np.zeros(3))[:2]
    return im, uv, 2 if op == 4 else 1, op != 0


def pieces(m, paint, shown, pose, place=None):
    """[(points, uv, triangles, picture, blend, colour, alpha)] of the visible sections; paint {texture kind: picture}"""
    if m.v is None or not m.skin:
        return [], ["no skin file"] if m.v is not None and len(m.v) else []
    P = np.concatenate([m.v["p"], np.ones((len(m.v), 1))], 1)
    B, w = np.array(pose), m.v["w"] / 255.
    vp = np.einsum("vk,vkij,vj->vi", w, B[np.minimum(m.v["b"].astype(int), len(B) - 1)], P)[:, :3]
    if place is not None:
        vp = (place @ np.concatenate([vp, np.ones((len(vp), 1))], 1).T).T[:, :3]
    U = lambda f, q: struct.unpack_from("<" + f, m.skin, q)
    nv, ov, ni, oi = U("4I", 4)
    _ns, os_, nb, ob = U("4I", 0x1C)
    vi, ix = np.frombuffer(m.skin, "<u2", nv, ov), np.frombuffer(m.skin, "<u2", ni, oi)
    out, faults = [], []
    for i in range(nb):
        q = U("BbHHHhHHHHHHH", ob + 24 * i)
        sec = U("HHHHHH", os_ + 48 * q[3])
        if q[7] or (shown is not None and not shown(sec[0])):
            continue
        k = m.tl[q[9]] if q[9] < len(m.tl) else -1
        if not 0 <= k < len(m.kind):
            faults.append("batch %d without a texture" % i)
            continue
        kind = m.kind[k]
        im = paint.get(kind) if kind else tex(m.tex[k])
        if im is None:
            if kind == 0 and not m.tex[k]:
                continue
            faults.append("geoset %d: no texture (kind %d%s)" % (sec[0], kind, " " + m.tex[k] if m.tex[k] else ""))
            im = PINK
        t = 500
        wi = m.wl[q[11]] if q[11] < len(m.wl) else 0
        a = float(m.track(m.wt[1] + 20 * wi, t, "h", 1, [32767])[0]) / 32767 if wi < m.wt[0] else 1
        c = np.ones(3)
        if 0 <= q[5] < m.col[0]:
            c = m.track(m.col[1] + 40 * q[5], t, "3f", 3, c)
            a *= float(m.track(m.col[1] + 40 * q[5] + 20, t, "h", 1, [32767])[0]) / 32767
        bm, two = (m.mat[q[6]][1], m.mat[q[6]][0] & 4) if q[6] < len(m.mat) else (0, 0)
        s = sec[4] + (sec[1] << 16)
        if a > .01:
            both = second(m, q, paint, bm, t)
            uv, ai = m.v["t"], m.al[q[12]] if q[12] < len(m.al) else -1
            if 0 <= ai < m.tt[0]:
                uv = uv + m.track(m.tt[1] + 60 * ai, t, "3f", 3, np.zeros(3))[:2]
            out.append((vp, uv, vi[ix[s:s + sec[5]]].reshape(-1, 3), im, bm, np.asarray(c, float), a, m.mat[q[6]][0] & 1 if q[6] < len(m.mat) else 0, both))
    return out, faults


def picture(parts, wide, high, yaw=30):
    """all triangles as points close enough together, nearest first; see-through layers one after the other on top"""
    a = math.radians(yaw)
    img = np.empty((high, wide, 3), np.float32)
    img[:] = (.24, .27, .32)
    if not parts:
        return img, 0
    right, fwd = np.array([math.sin(a), -math.cos(a), 0]), np.array([math.cos(a), math.sin(a), 0])
    tilt = math.radians(10)
    up = np.array([0, 0, 1]) * math.cos(tilt) - fwd * math.sin(tilt)
    view = fwd * math.cos(tilt) + np.array([0, 0, 1]) * math.sin(tilt)
    used = np.concatenate([p[0][np.unique(p[2])] for p in parts if p[2].size])
    X, Y = used @ right, used @ up
    x0, x1, y0, y1 = [f(v) for v in (X, Y) for f in (np.min, np.max)]
    k = min((wide - 8) / max(x1 - x0, 1e-3), (high - 8) / max(y1 - y0, 1e-3))
    depth = np.full(wide * high, -1e9)
    flat = img.reshape(-1, 3)
    for solid in (True, False):
        for vp, uv, T, im, bm, c, al, unlit, both in sorted((p for p in parts if (p[4] <= 1) == solid), key=lambda p: p[4]):
            if not T.size:
                continue
            xs, ys, zs = (vp @ right - (x0 + x1) / 2) * k + wide / 2, high / 2 - (vp @ up - (y0 + y1) / 2) * k, vp @ view
            A, B, C = T[:, 0], T[:, 1], T[:, 2]
            n = np.cross(vp[B] - vp[A], vp[C] - vp[A])
            ln = np.linalg.norm(n, axis=1)
            shade = 1.0 if unlit else .55 + .5 * np.abs(n @ (view * .8 + np.array([0, 0, .6]))) / np.maximum(ln, 1e-12)
            side = np.maximum.reduce([np.hypot(xs[A] - xs[B], ys[A] - ys[B]), np.hypot(xs[B] - xs[C], ys[B] - ys[C]), np.hypot(xs[C] - xs[A], ys[C] - ys[A])])
            step = np.clip(np.ceil(side * 1.5), 1, 400).astype(int)
            for s in np.unique(step):
                sel = np.nonzero(step == s)[0]
                g = (np.arange(s) + .5) / s
                b1, b2 = [z.ravel() for z in np.meshgrid(g, g)]
                keep = b1 + b2 <= 1 + .5 / s
                b1, b2 = b1[keep], b2[keep]
                b0 = 1 - b1 - b2
                for lo in range(0, len(sel), max(1, 400000 // len(b1))):
                    e = sel[lo:lo + max(1, 400000 // len(b1))]
                    mix = lambda v: (v[A[e]][:, None] * b0 + v[B[e]][:, None] * b1 + v[C[e]][:, None] * b2).ravel()
                    px, py, z = mix(xs).astype(int), mix(ys).astype(int), mix(zs)
                    u, v = mix(uv[:, 0].astype(float)), mix(uv[:, 1].astype(float))
                    H, W = im.shape[:2]
                    smp = im[np.floor(v * H).astype(int) % H, np.floor(u * W).astype(int) % W]
                    if both is not None:
                        u, v = mix(both[1][:, 0].astype(float)), mix(both[1][:, 1].astype(float))
                        H, W = both[0].shape[:2]
                        two = both[0][np.floor(v * H).astype(int) % H, np.floor(u * W).astype(int) % W]
                        smp = np.concatenate([smp[:, :3] * two[:, :3] * both[2], smp[:, 3:] * (two[:, 3:] * both[2] if both[3] else 1)], 1)
                    ok = (px >= 0) & (px < wide) & (py >= 0) & (py < high)
                    if bm == 1:
                        ok &= smp[:, 3] * al > .5
                    at = (py * wide + px)[ok]
                    z, smp = z[ok], smp[ok]
                    sh = np.repeat(np.broadcast_to(shade, len(T))[e], len(b1))[ok][:, None]
                    order = np.argsort(z, kind="stable")
                    at, z, smp, sh = at[order], z[order], smp[order], sh[order]
                    last = np.zeros(len(at), bool)
                    if len(at):
                        _u, first = np.unique(at[::-1], return_index=True)
                        last[len(at) - 1 - first] = True
                    at, z, smp, sh = at[last], z[last], smp[last], sh[last]
                    front = z > depth[at] + (0 if solid else -1e-3)
                    at, z, smp, sh = at[front], z[front], smp[front], sh[front]
                    col = np.clip(smp[:, :3] * c * sh, 0, 1)
                    if solid:
                        flat[at], depth[at] = col, z
                    elif bm in (3, 4):
                        flat[at] += col * (smp[:, 3:] if bm == 4 else 1) * al * .8
                    elif bm == 5:
                        flat[at] *= col
                    elif bm == 6:
                        flat[at] *= 2 * col
                    else:
                        q = smp[:, 3:] * al
                        flat[at] = flat[at] * (1 - q) + col * q
    img = np.clip(img, 0, 1)
    return img, float((np.abs(img - np.array([.24, .27, .32])).sum(2) > .02).mean())


def standing(m):
    cam = (np.array([0., 1, 0]), np.array([0., 0, 1]), np.array([-1., 0, 0]))
    return m.pose(500, cam)


def creature(job):
    disp, w, h = job
    s = source()
    d = s.table("CreatureDisplayInfo").get(disp)
    md = s.table("CreatureModelData").get(d["ModelID"])
    path = L.m2name(md["ModelName"])
    folder = path.rsplit("/", 1)[0]
    try:
        m = Model(path)
    except Exception as e:
        return "model %s: %r" % (path, e), None, path
    paint = {k: tex(("%s/%s.blp" % (folder, d["TextureVariation_%d" % (k - 10)]))) for k in (11, 12, 13) if d["TextureVariation_%d" % (k - 10)].strip()}
    g = int(d["CreatureGeosetData"]) & 0xFFFFFFFF
    want = {(i + 1): (g >> 4 * i) & 15 for i in range(8)}
    shown = lambda x: not (100 <= x < 900 and want.get(x // 100)) or x % 100 == want[x // 100]
    parts, faults = pieces(m, paint, shown, standing(m))
    img, full = picture(parts, w, h)
    if full < .004:         # only light and dust: the emitters
        im2 = R.frame(m, 1500, min(w, h))[0]
        if im2 is not None:
            img[:im2.shape[0], :im2.shape[1]] = im2[:h, :w]
        else:
            faults.append("nothing drawn")
    return "; ".join(sorted(set(faults))), img, os.path.basename(path)[:-3]


def thing(job):
    disp, w, h = job
    path = L.m2name(source().table("GameObjectDisplayInfo").get(disp)["ModelName"])
    if not path.endswith(".m2"):
        return "building, not drawn: " + path, None, os.path.basename(path)
    try:
        m = Model(path)
    except Exception as e:
        return "model %s: %r" % (path, e), None, path
    parts, faults = pieces(m, {}, None, standing(m))
    img, full = picture(parts, w, h)
    if full < .004:
        im2 = R.frame(m, 1500, min(w, h))[0]
        if im2 is not None:
            img[:im2.shape[0], :im2.shape[1]] = im2[:h, :w]
        else:
            faults.append("nothing drawn")
    return "; ".join(sorted(set(faults))), img, os.path.basename(path)[:-3]


LOOK = {}


def lookup(s):
    """CharSections, hair and beard rows by what the client asks for"""
    if not LOOK:
        for r in s.table("CharSections").all().values():
            LOOK.setdefault(("sec",) + tuple(int(r[k]) for k in ("RaceID", "SexID", "BaseSection", "VariationIndex", "ColorIndex")), r)
        for r in s.table("CharHairGeosets").all().values():
            LOOK.setdefault(("hair",) + tuple(int(r[k]) for k in ("RaceID", "SexID", "VariationID")), r)
        for r in s.table("CharacterFacialHairStyles").every():
            LOOK.setdefault(("beard",) + tuple(int(r[k]) for k in ("RaceID", "SexID", "VariationID")), r)
    return LOOK


def person(job):
    disp, w, h = job
    s, faults = source(), []
    d = s.table("CreatureDisplayInfo").get(disp)
    e = s.table("CreatureDisplayInfoExtra").get(d["ExtendedDisplayInfoID"])
    path = L.m2name(s.table("CreatureModelData").get(d["ModelID"])["ModelName"])
    race, sex, col, hs, hc, fh = [int(e[k]) for k in ("DisplayRaceID", "DisplaySexID", "SkinID", "HairStyleID", "HairColorID", "FacialHairID")]
    look = lookup(s)
    try:
        m = Model(path)
    except Exception as x:
        return "model %s: %r" % (path, x), None, path
    skin = tex("textures/bakednpctextures/" + e["BakeName"].strip())
    if skin is None:
        faults.append("no baked skin " + e["BakeName"])
    paint = {1: skin}
    r = look.get(("sec", race, sex, 0, 0, col))
    if r is None:
        faults.append("no CharSections skin %d" % col)
    elif r["TextureName_2"].strip():
        paint[8] = tex(r["TextureName_2"])
    r = look.get(("sec", race, sex, 3, hs, hc))
    if r is not None and r["TextureName_1"].strip():
        paint[6] = tex(r["TextureName_1"])
    elif r is None:
        faults.append("no hair %d colour %d" % (hs, hc))
    else:       # SetHairColor and SetBeardStyle: a bald man, or a beard without hair, wears the hair picture of style 1
        bald = sex == 0 and hs == 0 and int(s.table("ChrRaces").get(race)["Flags"]) & 8
        beard = look.get(("beard", race, sex, fh))
        r = look.get(("sec", race, sex, 3, 1, hc))
        if r and (bald or beard and any(int(beard["Geoset_%d" % k]) for k in (1, 2, 3))):
            paint[6] = tex(r["TextureName_1"])
    items = {}
    for i, slot in enumerate(("helm", "shoulder", "shirt", "chest", "belt", "legs", "boots", "wrist", "gloves", "tabard", "cape"), 1):
        v = int(e["NPCItemDisplay_%d" % i])
        if v:
            items[slot] = s.table("ItemDisplayInfo").get(v)
            if items[slot] is None:
                faults.append("no ItemDisplayInfo %d" % v)
                del items[slot]
    G = lambda slot, k: int(items[slot]["GeosetGroup_%d" % k]) if slot in items else 0
    hair = look.get(("hair", race, sex, hs))
    geo = {0: 0, 4: 1, 5: 1, 7: 2, 13: 1, 15: 1, 18: 1}      # group: number, as the component starts
    head = int(hair["GeosetID"]) if hair else 1
    scalp = head or 1
    b = look.get(("beard", race, sex, fh))
    g = [int(b["Geoset_%d" % k]) for k in range(1, 6)] if b else [0] * 5
    geo[1], geo[3], geo[2], geo[16], geo[17] = g
    hide = set()
    if "helm" in items:
        v = s.table("HelmetGeosetVisData").get(items["helm"]["HelmetGeosetVis_%d" % (1 + sex)])
        if v:
            mask = 1 << race
            for k, what in enumerate(("hair", 1, 2, 3, 7, 16, 17), 1):
                if int(v["HideGeoset_%d" % k]) & mask:
                    hide.add(what)
    if "hair" in hide:
        scalp = 1
    for k in (1, 2, 3, 16, 17):
        if k in hide:
            geo[k] = 0
    if 7 in hide:
        geo[7] = 1
    if G("gloves", 1):
        geo[4] = G("gloves", 1) + 1
    elif G("chest", 1):
        geo[8] = G("chest", 1) + 1
    robe = G("chest", 3) or G("legs", 3)
    if robe:
        for k in (5, 9, 11):
            geo.pop(k, None)
        geo[13] = robe + 1
    else:
        geo[9] = 1 if G("boots", 1) else G("legs", 2) + 1
        if G("boots", 1):
            geo[5] = G("boots", 1) + 1
        if "tabard" in items:
            geo[12] = G("tabard", 1) + 1
        if G("legs", 1) > 2:
            geo.pop(13)
        if G("legs", 1):
            geo[11] = G("legs", 1) + 1
        if G("shirt", 2) and "tabard" not in items:
            geo[10] = G("shirt", 2) + 1
    if G("cape", 1):
        geo[15] = G("cape", 1) + 1
    if G("belt", 1):
        geo[18] = G("belt", 1) + 1
    if "cape" in items:
        c = items["cape"]["ModelTexture_1"].strip()
        paint[2] = tex("item/objectcomponents/cape/%s.blp" % c) if c else None
    want = {k * 100 + v for k, v in geo.items() if k} | {0, scalp}
    pose = standing(m)
    ids = {struct.unpack_from("<H", m.skin, struct.unpack_from("<I", m.skin, 0x20)[0] + 48 * i)[0] for i in range(struct.unpack_from("<I", m.skin, 0x1C)[0])}
    if len(ids) <= 2:       # a model of one piece (naga, vrykul of old)
        want |= ids
    parts, more = pieces(m, paint, want.__contains__, pose)
    faults += more
    for slot, spots in (("helm", (11,)), ("shoulder", (6, 5))):
        if slot not in items:
            continue
        for k, spot in enumerate(spots, 1):
            name = items[slot]["ModelName_%d" % k].strip()
            if not name:
                continue
            name = name.rsplit(".", 1)[0]
            f = "item/objectcomponents/head/%s_%s%s.m2" % (name, s.table("ChrRaces").get(race)["ClientPrefix"].lower(),
                                                           "mf"[sex]) if slot == "helm" else "item/objectcomponents/shoulder/%s.m2" % name
            try:
                im = Model(f)
            except Exception:
                faults.append("%s model missing: %s" % (slot, f))
                continue
            if spot not in m.spots:
                faults.append("no attachment %d" % spot)
                continue
            bone, p = m.spots[spot]
            at = pose[bone] @ np.block([[np.eye(3), p[:, None]], [np.zeros((1, 3)), np.ones((1, 1))]])
            t = items[slot]["ModelTexture_%d" % k].strip()
            more_parts, more = pieces(im, {2: tex("item/objectcomponents/%s/%s.blp" % ("head" if slot == "helm" else "shoulder", t)) if t else None}, None, standing(im), at)
            parts += more_parts
            faults += ["%s: %s" % (name, x) for x in more]
    img, _full = picture(parts, w, h, 25)
    return "; ".join(sorted(set(faults))), img, "%s %s" % (RACES.get(race, os.path.basename(path)[:-3]), "mf"[sex])


def work(a):
    kind, job = a
    try:
        return (job[0],) + {"creatures": creature, "people": person, "objects": thing}[kind](job)
    except Exception as e:
        import traceback
        return job[0], "tool: %s" % traceback.format_exc().splitlines()[-3:], None, repr(e)


def start(stage):
    global SRC
    SRC = Source(stage)


def jobs(zone, kind, stage):
    """the looks of the zone that came with it, one per picture"""
    start(stage)
    s = SRC
    if kind == "objects":
        p = "%s/set/rows/GameObjectDisplayInfo.csv" % L.zone_stage(zone)
        return sorted(int(k) for k in L.read(p)[1]) if os.path.exists(p) else []
    head, rows = L.read("%s/set/rows/CreatureDisplayInfo.csv" % L.zone_stage(zone))
    out, seen = [], set()
    for k, r in rows.items():
        r = dict(zip(head, r))
        man = r["ExtendedDisplayInfoID"] != "0"
        if man != (kind == "people"):
            continue
        key = r["ExtendedDisplayInfoID"] if man else (r["ModelID"], r["TextureVariation_1"], r["TextureVariation_2"], r["TextureVariation_3"], r["CreatureGeosetData"])
        if key not in seen:
            seen.add(key)
            out.append((r["ModelID"], int(k)))
    return [k for _m, k in sorted(out, key=lambda x: (int(x[0]), x[1]))]


def sheets(zone, kind, stage, out, only, size):
    ids = only or jobs(zone, kind, stage)
    w, h = (size, int(size * 1.35)) if kind == "people" else (size, size)
    per = {"people": 15, "creatures": 14, "objects": 14}[kind]
    rows = max(1, 1900 // (h + 26))
    os.makedirs(out, exist_ok=True)
    with Pool(6, start, (stage,)) as pool:
        done = pool.map(work, [(kind, (i, w, h)) for i in ids], chunksize=4)
    bad = [(i, f, n) for i, f, _p, n in done if f]
    for page in range(0, len(done), per * rows):
        part = done[page:page + per * rows]
        im = Image.new("RGB", (per * w, -(-len(part) // per) * (h + 26)), (12, 12, 12))
        d = ImageDraw.Draw(im)
        for k, (i, fault, img, name) in enumerate(part):
            x, y = k % per * w, k // per * (h + 26)
            if img is not None:
                im.paste(Image.fromarray((np.clip(img, 0, 1) * 255).astype(np.uint8)), (x, y + 25))
            d.text((x + 2, y), str(i), fill=(255, 90, 90) if fault else (255, 230, 120))
            d.text((x + 2, y + 12), name[:w // 6], fill=(200, 200, 200))
        p = "%s/%s_%s_%d.png" % (out, L.ZONES.get(zone, zone), kind, page // (per * rows) + 1)
        im.save(p)
        print(p, im.size, len(part))
    print("%s: %d looks, %d with a remark" % (kind, len(done), len(bad)))
    for b in bad:
        print("   ", *b)
    return bad


if __name__ == "__main__":
    A = sys.argv[1:]
    Z = int(A.pop(0))
    pick = lambda name, default=None: A.pop(A.index(name) + 1) if name in A else default
    OUTDIR, ONLY, SIZE = pick("--out", L.zone_stage(Z) + "/sheets"), pick("--only"), int(pick("--size", "140"))
    STAGE = L.zone_stage(Z) + "/set" if "--set" in A else None
    KINDS = [k for k in ("creatures", "people", "objects") if k in A] or ["creatures", "people", "objects"]
    for K in KINDS:
        sheets(Z, K, STAGE, OUTDIR, [int(x) for x in ONLY.split(",")] if ONLY else None, SIZE)
