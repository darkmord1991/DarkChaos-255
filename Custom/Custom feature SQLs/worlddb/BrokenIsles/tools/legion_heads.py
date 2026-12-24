#!/usr/bin/env python3
"""Broken Isles looks: retail's high-resolution NPC skins on our high-resolution race models.

    python legion_heads.py maps [--sheet out.png]     head maps of every race and sex -> looks/heads/maps/<race>_<sex>.npz
    python legion_heads.py bakes                      the skins of every character NPC in looks/out/p2_looks_<zone>.json

Our ten stock races use Ascension's high-resolution models since August 2026. Their body is retail's body, but the head is
drawn from the classic face block (0,320,256,192 of the 512 composite) with a frontal unwrap of its own. Two kinds of
retail NPC skins exist:
  * the small one, 256x256: classic layout, but the face is the old side view. On these models the face is lost: an ear or
    hair sits where the eyes belong. Right only for models that are still the old ones (tuskarr);
  * the large one, 512x256 or 1024x512: left half the body, right half a head sheet of retail's own model.
So the body is taken from the left half and the face block is warped out of the right half through the two meshes, with the
mapping of Races28to31/tools/gen_allied_classic_textures.py (used from there, not copied). Proof per race: the warp of
retail's plain face 00 against the client's own face 00 (correlation).
Goblins and worgen have only a new 512x256 skin, but our models are the old ones: body from the skin, face from our own rows
(own_face). Pandaren: the whole head sheet squeezed into the face block (looked at, 12-23).
Tauren are the exception: there our face block is retail's sheet itself, only stretched along its height (`stretched`).
"""
import os
import struct
import sys

import numpy as np
from PIL import Image

from legion_common import STAGE

HERE = os.path.dirname(os.path.abspath(__file__))
RACES = os.path.abspath(os.path.join(HERE, "..", "..", "Races28to31", "tools"))
sys.path.insert(0, RACES)
import gen_allied_classic_textures as A  # noqa: E402

HEADS = STAGE + "/looks/heads"
CLIENT = "K:/WoWDecompDark/Data"
NAMES = {1: "Human", 2: "Orc", 3: "Dwarf", 4: "NightElf", 5: "Scourge", 6: "Tauren", 7: "Gnome", 8: "Troll", 10: "BloodElf",
         11: "Draenei"}
SEX = ("male", "female")
MIN_PROOF = 0.75
LONG = 1.35     # times the usual length on the sheet for its size: such a triangle is checked for a cut
REACH = A.MAX_MATCH + 2 * A.NORMAL_WEIGHT       # no surface further away than this can win in A.project and still count
CUT = 0.02      # of retail's sheet: further off than this inside a triangle means its corners sit on both sides of a cut
SAMPLE_BAKE = {("NightElf", "female"): "creaturedisplayextra-130976_hd.blp"}


def archives(skip=()):
    """the root archives of the test client, highest priority first, read only"""
    def rank(n):
        n = n.lower()
        return (2, n[6:-4]) if n.startswith("patch-") else ((1, "") if n == "patch.mpq" else (0, n))
    out = []
    for n in sorted((n for n in os.listdir(CLIENT) if n.lower().endswith(".mpq") and n.lower() not in skip), key=rank, reverse=True):
        h = A.stage.ctypes.c_void_p()
        if A.stage.S.SFileOpenArchive(os.path.join(CLIENT, n), 0, 0x100, A.stage.ctypes.byref(h)):
            out.append(h)
    return out


def decode(path):
    """a texture of the client, or a head that npc_face_choice.py put together"""
    return Image.open(path).convert("RGBA") if path.endswith(".png") else A.decode_rgba(path)


def client_image(arch, path):
    tmp = "%s/client_probe_%d.blp" % (HEADS, os.getpid())
    with open(tmp, "wb") as fh:
        fh.write(A.stage.read(arch, path))
    return A.dark.blp_decode(tmp).convert("RGB")


def retail_sheet(race, sex):
    """retail's head sheet with face 00 on skin 00; None when the listfile does not name the files"""
    base = "%s/src/character/%s/%s/%s%s" % (HEADS, race.lower(), sex, race.lower(), sex)
    skin, face = base + "skin00_00_hd.blp", base + "faceupper00_00_hd.blp"
    if not os.path.exists(skin):
        bake = SAMPLE_BAKE.get((race, sex))         # no face 00 sheet in the listfile: a bare NPC skin finds the eyes too
        if not bake:
            return None
        im = A.decode_rgba(STAGE + "/looks/bakes/src/textures/bakednpctextures/" + bake)
        return im.crop((im.width // 2, 0, im.width, im.height)).resize((A.SHEET, A.SHEET)).convert("RGB")
    im = A.decode_rgba(skin)
    im = im.crop((im.width // 2, 0, im.width, im.height)).resize((A.SHEET, A.SHEET))
    if os.path.exists(face):
        up = A.decode_rgba(face).resize((A.SHEET, A.SHEET))
        im.paste(up, (0, 0), up)
    return im.convert("RGB")


def head_vertices(mesh, geosets, block):
    """the vertices of the painted head: ours by its place on the texture, retail's by its geosets"""
    t = mesh.triangles(geosets, 1)
    if block:
        uv = mesh.v["uv"][t]
        t = t[(uv[:, :, 0].max(1) < 0.5) & (uv[:, :, 1].min(1) > 0.62)]
    else:
        t = t[A.islands(t)[0]]
    return mesh.v["p"][np.unique(t)].astype(np.float64)


def align(ours, theirs):
    """Retail built some races in another size (gnome, tauren): scale and move its head onto ours, by the nearest points."""
    a, b = head_vertices(ours, {0}, True), head_vertices(theirs, A.RETAIL_HEAD_GEOSETS, False)

    def gap(q):
        return np.sqrt(((a[:, None] - q[None]) ** 2).sum(-1)).min(1)
    if np.median(gap(b)) < 0.004:
        return 1.0
    s = np.ptp(a, axis=0)[1:].mean() / np.ptp(b, axis=0)[1:].mean()
    t = (a.max(0) + a.min(0)) / 2 - s * (b.max(0) + b.min(0)) / 2
    for _ in range(40):
        q = b * s + t
        d = ((a[:, None] - q[None]) ** 2).sum(-1)
        j = d.argmin(1)
        near = np.sqrt(d[np.arange(len(a)), j])
        ok = near <= np.percentile(near, 80)
        x, y = b[j][ok], a[ok]
        xm, ym = x.mean(0), y.mean(0)
        s = float(((x - xm) * (y - ym)).sum() / ((x - xm) ** 2).sum())
        t = ym - s * xm
    v = theirs.v.copy()
    v["p"] = (v["p"] * s + t).astype("<f4")
    theirs.v = v
    return s


class Warp(A.Warp):
    """the race port's warp; retail's head is aligned first, and a head without separate eye islands is fine"""

    def __init__(self, *args):
        made, plain = [], A.Mesh

        def mesh(*data):
            made.append(plain(*data))
            if len(made) == 2:
                self.scale = align(*made)
            return made[-1]
        A.Mesh = mesh
        try:
            super().__init__(*args)
        finally:
            A.Mesh = plain
        head = made[1].triangles(A.RETAIL_HEAD_GEOSETS, 1)
        self.mended = self.mend(made[0], made[1], self.main, head[A.islands(head)[0]], self.map_u, self.map_v, self.drawn)
        self.head_map = (self.map_u.copy(), self.map_v.copy(), self.drawn.copy())
        self.more_parts(*made)

    @staticmethod
    def mend(ours, theirs, triangles, surface, map_u, map_v, drawn):
        """Retail's sheet has cuts. A corner on a cut has two places there, and a triangle whose corners took different sides
        runs right across the sheet: pale stripes over the dwarf's ear. Points inside a triangle know their side, so every
        triangle is tested inside, and one that is off is mapped texel by texel."""
        inner = np.array([[1, 1, 1], [4, 1, 1], [1, 4, 1], [1, 1, 4], [2, 2, 1], [2, 1, 2], [1, 2, 2]], float)
        inner /= inner.sum(1, keepdims=True)
        corners = theirs.v["p"][surface].astype(np.float64)
        low, high = corners.min(1), corners.max(1)
        if not len(triangles):
            return 0
        p, n = ours.v["p"][triangles].astype(np.float64), ours.v["n"][triangles].astype(np.float64)

        def onto(points, normals):
            normals = normals / np.maximum(np.linalg.norm(normals, axis=1, keepdims=True), 1e-9)
            uv, far = np.zeros((len(points), 2)), np.full(len(points), np.inf)
            for i in range(0, len(points), 64):         # only the surface nearby; what is left out is too far away to count
                q = points[i:i + 64]
                s = surface[((low < q.max(0) + REACH) & (high > q.min(0) - REACH)).all(1)]
                if len(s):
                    uv[i:i + 64], far[i:i + 64] = A.project(q, normals[i:i + 64], theirs, s)
            return uv, far
        at = (ours.v["uv"][triangles] * A.SHEET - [0.0, A.BLOCK_TOP]) * A.SUPERSAMPLE
        h, w = drawn.shape
        want, far = onto(np.einsum("kc,tcx->tkx", inner, p).reshape(-1, 3), np.einsum("kc,tcx->tkx", inner, n).reshape(-1, 3))
        spot = np.einsum("kc,tcx->tkx", inner, at).reshape(-1, 2).astype(int)
        x, y = np.clip(spot[:, 0], 0, w - 1), np.clip(spot[:, 1], 0, h - 1)
        off = np.hypot(map_u[y, x] - want[:, 0], map_v[y, x] - want[:, 1])
        off = ((off > CUT) | ~drawn[y, x]) & (far < A.MAX_MATCH)
        # a triangle across a cut is long on the sheet for its size; the others stay (thin ears: a point can meet the back side)
        on = np.stack([map_u[y, x], map_v[y, x]], 1).reshape(-1, len(inner), 2)[:, 1:4]
        size = np.linalg.norm(p - np.roll(p, 1, 1), axis=2).max(1)
        rate = np.linalg.norm(on - np.roll(on, 1, 1), axis=2).max(1) / np.maximum(size, 1e-6)
        gone = ~drawn[y, x].reshape(-1, len(inner)).all(1)
        bad = np.flatnonzero(off.reshape(-1, len(inner)).any(1) & (gone | (rate > LONG * np.median(rate[~gone]))))
        for t in bad:
            nil = np.zeros((3, h, w))
            mine = np.zeros((h, w), bool)
            A.rasterise([0], at[t:t + 1], np.eye(3)[None, :, :2], w, h, nil[0], nil[1], mine)
            ys, xs = np.nonzero(mine)
            if not len(ys):
                continue
            share = np.clip(np.stack([nil[0][ys, xs], nil[1][ys, xs], 1 - nil[0][ys, xs] - nil[1][ys, xs]], 1), 0, 1)
            share = share / share.sum(1, keepdims=True) * 0.97 + 0.01        # never exactly on the cut
            uv, far = onto(share @ p[t], share @ n[t])
            fit = far < A.MAX_MATCH
            map_u[ys[fit], xs[fit]], map_v[ys[fit], xs[fit]] = uv[fit, 0], uv[fit, 1]
            drawn[ys[fit], xs[fit]] = True
        return len(bad)

    def more_parts(self, ours, theirs):
        """Ears, jaws and beards are parts of their own (the undead's whole lower face is one): the same mapping for every
        other part that is painted from the face block, wherever the head itself left it free."""
        geosets = {struct.unpack_from("<H", ours.skin, ours.sections[1] + 48 * i)[0] for i in range(ours.sections[0])} - {0}
        part = ours.triangles(geosets, 1)
        if not len(part):
            return
        uv = ours.v["uv"][part]
        part = part[(uv[:, :, 0].max(1) < 0.5) & (uv[:, :, 1].min(1) > 0.62)]
        surface = theirs.triangles({struct.unpack_from("<H", theirs.skin, theirs.sections[1] + 48 * i)[0]
                                    for i in range(theirs.sections[0])}, 1)
        surface = surface[theirs.v["uv"][surface][:, :, 0].min(1) > 0.49]
        if not len(part) or not len(surface):
            return
        vertices = np.unique(part)
        normals = ours.v["n"][vertices].astype(np.float64)
        normals /= np.maximum(np.linalg.norm(normals, axis=1, keepdims=True), 1e-9)
        coords, distance = A.project(ours.v["p"][vertices].astype(np.float64), normals, theirs, surface)
        lookup = np.full(len(ours.v), -1)
        lookup[vertices] = np.arange(len(vertices))
        close = (distance[lookup[part]] < A.MAX_MATCH).all(1)
        target = (ours.v["uv"][part] * A.SHEET - [0.0, A.BLOCK_TOP]) * A.SUPERSAMPLE
        source = coords[lookup[part]]
        stretch = self.stretch(target, source * A.SHEET)
        keep = close & (stretch < np.median(stretch) * A.MAX_STRETCH)
        u, v, drawn = np.zeros_like(self.map_u), np.zeros_like(self.map_v), np.zeros_like(self.drawn)
        A.rasterise(part[keep], target[keep], source[keep], u.shape[1], u.shape[0], u, v, drawn)
        spot = np.concatenate([target, (target + np.roll(target, 1, 1)) / 2, target.mean(1, keepdims=True)], 1).astype(int)
        open_ = ~self.drawn[np.clip(spot[..., 1], 0, u.shape[0] - 1), np.clip(spot[..., 0], 0, u.shape[1] - 1)]
        # a triangle across a cut is long on the sheet for its size; and what the head covers already is not used
        long_ = np.linalg.norm(source - np.roll(source, 1, 1), axis=2).max(1)
        size = np.linalg.norm(ours.v["p"][part] - np.roll(ours.v["p"][part], 1, 1), axis=2).max(1)
        rate = long_ / np.maximum(size, 1e-6)
        self.mended += self.mend(ours, theirs, part[close & open_.any(1) & (long_ > CUT) & (rate > LONG * np.median(rate))],
                                 surface, u, v, drawn)
        new = drawn & ~self.drawn
        self.map_u[new], self.map_v[new] = u[new], v[new]
        self.drawn |= new
        self.coverage = float(self.drawn.mean())
        self.head_map = (self.map_u.copy(), self.map_v.copy(), self.drawn.copy())

    def eye_islands(self, block, groups):
        got = super().eye_islands(block, groups)
        self.has_eyes = bool(got)
        got = got or [min(range(len(groups)), key=lambda i: len(groups[i]))]
        self.main = np.concatenate([block[g] for i, g in enumerate(groups) if i not in got])
        return got


def build(arch, rid, sx):
    race, sex = NAMES[rid], SEX[sx]
    title = "Character\\%s\\%s\\%s%s" % (race, sex.capitalize(), race, sex.capitalize())
    truth = np.concatenate([np.asarray(client_image(arch, title + n), dtype=np.float64)
                            for n in ("FaceUpper00_00.blp", "FaceLower00_00.blp")])
    sheet = retail_sheet(race, sex)
    spec = dict(parent=race, retail="%s/src/character/%s/{sex}" % (HEADS, race.lower()), model=race.lower() + "{sex}_hd", extra="sheet")
    warp = Warp(spec, sex, arch, sheet)
    note = {}
    if sheet is not None:
        if warp.has_eyes:
            warp.set_disc(truth)
        else:
            A.spread(warp.map_u, warp.map_v, warp.drawn)
        got = A.sample(sheet, warp.head_map[0], warp.head_map[1])
        got = np.asarray(Image.fromarray(got.astype(np.uint8)).resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.BOX), dtype=np.float64)
        mask = np.asarray(Image.fromarray(warp.head_map[2]).resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.NEAREST))
        note = {"proof": float(np.corrcoef(got[mask] @ A.LUMA, truth[mask] @ A.LUMA)[0, 1]), "disc": warp.disc_score if warp.has_eyes else 0}
    else:
        A.spread(warp.map_u, warp.map_v, warp.drawn)
    note.update(scale=warp.scale, match=warp.match[0] * 1000, p95=warp.match[1] * 1000, cover=warp.coverage, dropped=warp.dropped, mended=warp.mended)
    return warp, truth, sheet, note


KNOTS = np.linspace(0, 1, 21)


def stretched(arch, rid, sx):
    """Tauren: our face block is no unwrap of its own, it is retail's sheet, stretched along its height. The curve comes from
    the vertices both models share: same place across, and the one curve that puts every height on its partner."""
    race, sex = NAMES[rid], SEX[sx]
    title = "Character\\%s\\%s\\%s%s" % (race, sex.capitalize(), race, sex.capitalize())
    truth = np.concatenate([np.asarray(client_image(arch, title + n), dtype=np.float64)
                            for n in ("FaceUpper00_00.blp", "FaceLower00_00.blp")])
    ours = A.Mesh(A.stage.read(arch, title + ".m2"), A.stage.read(arch, title + "00.skin"))
    base = "%s/src/character/%s/%s/%s%s_hd" % (HEADS, race.lower(), sex, race.lower(), sex)
    with open(base + ".m2", "rb") as a, open(base + "00.skin", "rb") as b:
        theirs = A.Mesh(a.read(), b.read())

    def places(mesh, geosets, block):
        t = mesh.triangles(geosets, 1)
        uv = mesh.v["uv"][t]
        t = t[(uv[:, :, 0].max(1) < 0.502) & (uv[:, :, 1].min(1) > 0.62)] if block else t[uv[:, :, 0].min(1) > 0.49]
        p = mesh.v["uv"][np.unique(t)].astype(np.float64)
        return t, p * [2, A.SHEET / A.BLOCK_H] - [0, A.BLOCK_TOP / A.BLOCK_H] if block else (p - [0.5, 0]) * [2, 1]
    tri, o = places(ours, {0}, True)
    _t, q = places(theirs, A.RETAIL_HEAD_GEOSETS, False)
    ear_tri, ear = places(ours, {702}, True)
    ear_q = places(theirs, {702}, False)[1]

    def pair(o, q, curve, tol):
        """every vertex' partner: same place across, next in height; and whether it is one"""
        du = np.abs(o[:, None, 0] - q[None, :, 0])
        dv = np.abs(np.interp(o[:, 1], KNOTS, curve)[:, None] - q[None, :, 1])
        j = (du * 8 + dv).argmin(1)
        n = np.arange(len(o))
        return j, (du[n, j] < 0.0025) & (dv[n, j] < tol), dv[n, j]
    best = None
    for scale in np.arange(0.76, 0.94, 0.02):       # the first guess only has to be near
        curve = KNOTS * scale + 0.03
        for tol in (0.06, 0.03, 0.015, 0.008, 0.005, 0.004, 0.004, 0.004):
            j, ok, _d = pair(o, q, curve, tol)
            i = np.clip((o[ok, 1] / KNOTS[1]).astype(int), 0, len(KNOTS) - 2)
            w, m = o[ok, 1] / KNOTS[1] - i, np.zeros((ok.sum(), len(KNOTS)))
            m[np.arange(len(m)), i], m[np.arange(len(m)), i + 1] = 1 - w, w
            stiff = np.diff(np.eye(len(KNOTS)), 2, axis=0) * 0.3
            curve = np.linalg.lstsq(np.vstack([m, stiff]), np.concatenate([q[j[ok], 1], np.zeros(len(stiff))]), rcond=None)[0]
        _j, ok, off = pair(o, q, curve, 0.004)
        if best is None or ok.sum() > best[1].sum():
            best = curve, ok, off
    curve, ok, off = best
    ear_ok, ear_off = pair(ear, ear_q, curve, 0.004)[1:]
    if ok.mean() < 0.85 or (np.diff(curve) <= 0).any():
        raise SystemExit("%s %s: the two heads do not share their vertices" % (race, sex))
    w, h = A.BLOCK_W * A.SUPERSAMPLE, A.BLOCK_H * A.SUPERSAMPLE
    u, v = np.meshgrid((np.arange(w) + 0.5) / w, np.interp((np.arange(h) + 0.5) / h, KNOTS, curve))
    drawn, nil = np.zeros((h, w), bool), np.zeros((2, h, w))
    for t in (tri, ear_tri):
        at = (ours.v["uv"][t] * A.SHEET - [0.0, A.BLOCK_TOP]) * A.SUPERSAMPLE
        A.rasterise(t, at, at, w, h, nil[0], nil[1], drawn)
    u, v = u * drawn, v * drawn
    A.spread(u, v, drawn)           # retail's gaps are white or black: no line of them along the chin in the smaller mips
    sheet = retail_sheet(race, sex)
    small = Image.fromarray(A.sample(sheet, u, v).astype(np.uint8)).resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.BOX)
    mask = np.asarray(Image.fromarray(drawn).resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.NEAREST))
    note = {"proof": float(np.corrcoef((np.asarray(small, np.float64) @ A.LUMA)[mask], (truth @ A.LUMA)[mask])[0, 1]),
            "shared": float(ok.mean()), "off by px": float(np.percentile(off[ok], 90)) * A.SHEET,
            "ears shared": float(ear_ok.mean()), "ears off by px": float(np.median(ear_off)) * A.SHEET, "cover": float(drawn.mean())}
    return u, v, truth, small, note


def one(key):
    rid, sx = key
    try:
        if rid == 6:
            u, v, truth, small, note = stretched(archives(), rid, sx)
            np.savez_compressed("%s/maps/%d_%d.npz" % (HEADS, rid, sx), u=u, v=v)
            pic = Image.new("RGB", (A.BLOCK_W * 2, A.BLOCK_H))
            pic.paste(Image.fromarray(truth.astype(np.uint8)), (0, 0))
            pic.paste(small, (A.BLOCK_W, 0))
            return key, note, pic
        warp, truth, sheet, note = build(archives(), rid, sx)
    except (SystemExit, Exception) as e:
        import traceback
        return key, None, repr(e) + traceback.format_exc()[-300:].replace("\n", " ")
    os.makedirs(HEADS + "/maps", exist_ok=True)
    np.savez_compressed("%s/maps/%d_%d.npz" % (HEADS, rid, sx), u=warp.map_u, v=warp.map_v)
    pic = Image.new("RGB", (A.BLOCK_W * 2, A.BLOCK_H))
    pic.paste(Image.fromarray(truth.astype(np.uint8)), (0, 0))
    if sheet is not None:
        pic.paste(warp.block(sheet), (A.BLOCK_W, 0))
    return key, note, pic


def main():
    from concurrent.futures import ProcessPoolExecutor
    keys = [(r, s) for r in NAMES for s in (0, 1) if len(sys.argv) < 3 or not sys.argv[2].isdigit() or r == int(sys.argv[2])]
    out = Image.new("RGB", (A.BLOCK_W * 2 * 4, A.BLOCK_H * 5))
    with ProcessPoolExecutor(5) as ex:
        for i, (key, note, pic) in enumerate(ex.map(one, keys)):
            print("%-8s %-6s" % (NAMES[key[0]], SEX[key[1]]), {k: round(v, 3) for k, v in note.items()} if note else "FAILED: " + pic)
            if note:
                out.paste(pic, ((i % 4) * A.BLOCK_W * 2, (i // 4) * A.BLOCK_H))
    if "--sheet" in sys.argv:
        out.save(sys.argv[sys.argv.index("--sheet") + 1])


BAKES = STAGE + "/looks/bakes"
AS_IS = {13: "drawn on retail's own naga model (naga_*_hd)", 16: "retail's own vrykul model (vrykulmale_hd)",
         17: "our tuskarr is the old model", 20: "our northrend skeleton is the old model", 27: "retail's own nightborne models"}
# our race 9 and 12 heads have the classic side view, retail's new sheets do not fit it: body from the skin, face from our own rows
OWN_FACE = {9: 9, 22: 12}
SQUARE = {24: 22, 25: 22, 26: 23}       # our pandaren are retail's models with the whole head sheet squeezed into the face block
HEAD_OF = {23: 1, 28: 6}                # composed with the head map of another race: Gilnean -> human, Highmountain tauren -> tauren
SHARED = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "CSV DBC"))


def table(path):
    import csv
    with open(path, encoding="utf-8-sig", errors="replace", newline="") as fh:
        return list(csv.DictReader(fh))


def glow(im, src):
    """a second picture <name>_e.blp holds what shines (the nightborne's tattoos are only there): added on top"""
    path = src[:-4] + "_e.blp"
    if not os.path.exists(path):
        return im
    e = np.asarray(A.decode_rgba(path).convert("RGB").resize(im.size, Image.Resampling.BICUBIC), dtype=np.float64)
    return Image.fromarray(np.clip(np.asarray(im, dtype=np.float64) + e, 0, 255).astype(np.uint8), "RGB")


def own_face(body, look, _arch=[], _rows={}):
    """the face block as the client itself puts it together for this look: skin, face, beard and scalp of our own tables"""
    if not _arch:
        _arch.append(archives())
        for r in table(SHARED + "/CharSections.csv"):
            if int(r["RaceID"]) in OWN_FACE.values():
                key = tuple(int(r[k]) for k in ("RaceID", "SexID", "BaseSection", "VariationIndex", "ColorIndex"))
                _rows.setdefault(key, r)
    race, sex, skin, face, style, colour, beard = look

    def picture(path, size):
        tmp = "%s/client_probe_%d.blp" % (HEADS, os.getpid())
        with open(tmp, "wb") as fh:
            fh.write(A.stage.read(_arch[0], path))
        return A.dark.blp_decode(tmp).convert("RGBA").resize(size, Image.Resampling.BICUBIC)
    top, w, h = A.BLOCK_TOP, A.BLOCK_W, A.BLOCK_H
    plain = picture(_rows[race, sex, 0, 0, skin]["TextureName_1"], (A.SHEET, A.SHEET)).crop((0, top, w, top + h))
    block = plain.copy()
    for part, variant, tone, lower, upper in ((1, face, skin, 1, 2), (2, beard, colour, 1, 2), (3, style, colour, 2, 3)):
        r = _rows.get((race, sex, part, variant, tone)) or {}
        for col, y, size in ((lower, h - 128, (w, 128)), (upper, 0, (w, h - 128))):
            if (r.get("TextureName_%d" % col) or "").strip():
                try:
                    layer = picture(r["TextureName_%d" % col], size)
                except SystemExit:          # stock rows name a few pictures nobody has: the client leaves them out too
                    continue
                block.paste(layer, (0, y), layer)
        if part == 1:                       # goblin face 0 of skin 6 is painted in another green than its body
            a, b = (np.asarray(x.convert("RGB"), dtype=np.float64)[8:-40, 8:200] for x in (plain, block))
            gain = a.mean((0, 1)) / np.maximum(b.mean((0, 1)), 1)
            if np.abs(gain - 1).max() > 0.15:
                x = np.asarray(block.convert("RGB"), dtype=np.float64) * gain
                block = Image.fromarray(np.clip(x, 0, 255).astype(np.uint8), "RGB").convert("RGBA")
    body.paste(block.convert("RGB"), (0, top))
    return body


def compose(job):
    """one 512x512 skin: body from the left half; the face block warped out of the right half, squeezed, or our own"""
    extra, race, sex, src, raw, look = job
    im = glow(A.decode_rgba(src).convert("RGB"), src)
    assert im.width == 2 * im.height, (src, im.size)
    body = im.crop((0, 0, im.height, im.height)).resize((A.SHEET, A.SHEET), Image.Resampling.BICUBIC)
    head = im.crop((im.height, 0, im.width, im.height))
    if race in OWN_FACE:
        own_face(body, (OWN_FACE[race], sex) + look)
    elif race in SQUARE:
        body.paste(head.resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.BICUBIC), (0, A.BLOCK_TOP))
    else:
        m = np.load("%s/maps/%d_%d.npz" % (HEADS, HEAD_OF.get(race, race), sex))
        face = Image.fromarray(A.sample(head, m["u"], m["v"]).astype(np.uint8), "RGB")
        body.paste(face.resize((A.BLOCK_W, A.BLOCK_H), Image.Resampling.BOX), (0, A.BLOCK_TOP))
    with open(raw, "wb") as fh:
        fh.write(body.convert("RGBA").tobytes())
    return extra


def fetch():
    """retail's NPC skins that are not here yet, from the local client (no network)"""
    import glob
    import json
    import subprocess
    we, src, want = "K:/Dark-Chaos/wow.export-main", BAKES + "/src", set()
    ours = {int(r["ID"]) for r in table(SHARED + "/CreatureDisplayInfoExtra.csv")}
    for path in glob.glob(STAGE + "/looks/out/p2_looks_[0-9]*.json"):
        with open(path, encoding="utf-8") as fh:
            for v in json.load(fh)["creature_displays"].values():
                if v["verdict"] == "character" and v["extra"] not in ours:
                    want |= set(v["bake"]) | set(v["hd_bake"])
    want = sorted(x for x in want if not os.path.exists(src + "/" + x))
    if want:
        os.makedirs(src, exist_ok=True)
        with open(BAKES + "/names.txt", "w", encoding="utf-8", newline="\n") as fh:
            fh.write("\n".join(want) + "\n")
        subprocess.run(["node", "tools/casc-extract.js", "extract", "--install", "K:/UntouchedClients/World of Warcraft 12.07", "--product", "wow",
                        "--names-file", BAKES + "/names.txt", "--out", src], cwd=we, check=True, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                       env=dict(os.environ, NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"))
    print("skins asked for", len(want), "not in the client", [x for x in want if not os.path.exists(src + "/" + x)])


def bakes():
    import glob
    import json
    import shutil
    import subprocess
    from collections import Counter
    from concurrent.futures import ProcessPoolExecutor
    stage, raw = BAKES + "/stage/textures/BakedNpcTextures", BAKES + "/raw"
    for d in (BAKES + "/stage", raw):
        shutil.rmtree(d, ignore_errors=True)
    os.makedirs(stage)
    os.makedirs(raw)
    client = set()
    with open(STAGE + "/looks/client_inv.csv", encoding="utf-8", errors="replace") as fh:
        for line in fh:
            if "bakednpctextures" in line.lower():
                client.add(line.split(";")[1].replace("\\", "/").lower().rsplit("/", 1)[-1])
    ours = {int(r["ID"]) for r in table(SHARED + "/CreatureDisplayInfoExtra.csv")}
    looks = {int(r["ID"]): tuple(int(r[k]) for k in ("SkinID", "FaceID", "HairStyleID", "HairColorID", "FacialHairID"))
             for r in table(STAGE + "/looks/db2/CreatureDisplayInfoExtra.csv")}
    extras, jobs, copies, shine, n, bad = {}, [], [], [], Counter(), []
    for path in sorted(glob.glob(STAGE + "/looks/out/p2_looks_[0-9]*.json")):
        with open(path, encoding="utf-8") as fh:
            displays = json.load(fh)["creature_displays"]
        for d, v in sorted(displays.items(), key=lambda kv: int(kv[0])):
            if v["verdict"] != "character":
                continue
            e, race, sex = v["extra"], v["race"], v["sex"]
            if e in extras:
                extras[e]["displays"].append(int(d))
                continue
            name = "creaturedisplayextra-%d.blp" % e
            extras[e] = x = {"race": race, "sex": sex, "file": name, "displays": [int(d)]}
            if e in ours:
                x["route"], x["file"] = "our own row", ""
                n[x["route"], race] += 1
                continue
            if name in client:              # an older skin nobody of ours uses: it stays, ours gets a name of its own
                x["file"] = name = "creaturedisplayextra-%d_hd.blp" % e
                assert name not in client, name
            large, small = ([BAKES + "/src/" + p for p in v[k][:1]] for k in ("hd_bake", "bake"))
            large, small = ([p for p in q if os.path.exists(p)] for q in (large, small))
            if (race in NAMES or race in HEAD_OF) and race not in OWN_FACE and (large or race == 28 and small):
                x["route"] = "composed"
                jobs.append((e, race, sex, (large or small)[0], "%s/%d.rgba" % (raw, e), None))
            elif (race in OWN_FACE or race in SQUARE) and small:
                x["route"] = "own face" if race in OWN_FACE else "squeezed"
                jobs.append((e, race, sex, small[0], "%s/%d.rgba" % (raw, e), looks[e]))
            elif race in AS_IS and small:
                x["route"] = "as it is"
                if os.path.exists(small[0][:-4] + "_e.blp"):
                    x["route"] = "as it is, with its glow"
                    shine.append((e, small[0]))
                else:
                    copies.append((small[0], "%s/%s" % (stage, name)))
            else:
                x["route"], x["file"] = "none", ""
                bad.append((e, "no usable skin: race %d, large %s, small %s" % (race, bool(large), bool(small))))
            n[x["route"], race] += 1
    with ProcessPoolExecutor(7) as ex:
        list(ex.map(compose, jobs, chunksize=8))
    lst, lines = BAKES + "/dxt_list.txt", ["%s;512;%s/%s\n" % (j[4], stage, extras[j[0]]["file"]) for j in jobs]
    for e, src in shine:
        im = glow(A.decode_rgba(src).convert("RGB"), src)
        out = "%s/%d.rgba" % (raw, e)
        with open(out, "wb") as fh:
            fh.write(im.convert("RGBA").tobytes())
        lines.append("%s;%dx%d;%s/%s\n" % (out, im.width, im.height, stage, extras[e]["file"]))
    for a, b in copies:
        shutil.copyfile(a, b)
    with open(lst, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("".join(lines))
    subprocess.run(["node", os.path.join(HERE, "legion_dxt1.js"), lst], check=True, stdin=subprocess.DEVNULL)
    shutil.rmtree(raw)
    with open(BAKES + "/bakes.json", "w", encoding="utf-8") as fh:
        json.dump({"extras": {str(k): v for k, v in sorted(extras.items())}, "problems": bad}, fh, indent=1)
    print("skins", len(extras), "files", len(os.listdir(stage)), {"%s %s" % k: v for k, v in sorted(n.items())})
    print("problems", bad)


if __name__ == "__main__":
    if sys.argv[1] == "bakes":
        fetch()
        bakes()
    else:
        main()
