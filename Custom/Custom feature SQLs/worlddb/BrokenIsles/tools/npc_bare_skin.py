#!/usr/bin/env python3
"""The bare skin on an NPC's present body, in retail's paint. Used by npc_faces.py (step `bare`, then `make`).

An NPC that keeps its present body (other clothes in Legion, or a donor's face) has the old, mostly lighter paint of 2004 below
a head in retail's paint. One colour factor per skin colour did not close that: tauren women were 33 steps (Lab) off at the
neck. But a baked skin is Blizzard's plain skin with clothes on top, so bare skin can be found: same colour and same fine
pattern as the plain skin of that colour in Blizzard's own old archives. There retail's plain skin of the same number goes in,
pixel for pixel; both have the same layout. Clothes stay as they are.
"""
import ctypes
import glob
import json
import os
import re
import subprocess

import numpy as np
from PIL import Image, ImageFilter

import legion_heads as H

OUT = "K:/tmp/npc_faces/plain"
STOCK = ("patch-3.MPQ", "patch-2.MPQ", "patch.MPQ", "lichking.MPQ", "expansion.MPQ", "common-2.MPQ", "common.MPQ")
NUMBERS = list(range(46)) + list(range(100, 125))
WINDOW = 9              # pixels of the 256 skin that are compared as one pattern
ENOUGH = 0.02           # share of the skin that must be sure; below, nothing speaks against the colour of the head


def plains(we, install, nocdn):
    """<race>_<sex>.npz: old_<number> 256x256 from Blizzard's archives in the client, new_<number> 1024x512 from retail"""
    os.makedirs(OUT, exist_ok=True)
    names = ["character/%s/%s/%s%sskin00_%02d_hd.blp" % (r.lower(), s, r.lower(), s, i) for r in H.NAMES.values() for s in H.SEX
             for i in NUMBERS]
    names += ["character/nightelf/%s/nightelf_%sskin00_%02d_hd.blp" % (s, s, i) for s in H.SEX for i in NUMBERS]
    with open(OUT + "/names.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(names) + "\n")
    subprocess.run(["node", "tools/casc-extract.js", "extract", "--install", install, "--product", "wow", "--names-file",
                    OUT + "/names.txt", "--out", OUT + "/src"], cwd=we, env=dict(os.environ, NODE_OPTIONS="--require " + nocdn),
                   stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, check=True)
    stage, arch = H.A.stage, []
    for f in STOCK:
        h = ctypes.c_void_p()
        if stage.S.SFileOpenArchive(H.CLIENT + "/" + f, 0, 0x100, ctypes.byref(h)):
            arch.append(h)
    for r, race in H.NAMES.items():
        for s, sex in enumerate(H.SEX):
            out = {}
            for p in glob.glob("%s/src/character/%s/%s/*_hd.blp" % (OUT, race.lower(), sex)):
                im = H.A.decode_rgba(p).convert("RGB")
                if im.width == 2 * im.height:
                    out["new_" + re.search(r"skin00_(\d+)_hd", p.lower()).group(1)] = np.asarray(im.resize((1024, 512), Image.Resampling.BICUBIC))
            for i in NUMBERS:
                try:
                    im = H.client_image(arch, "Character\\%s\\%s\\%s%sSkin00_%02d.blp" % (race, sex.capitalize(), race, sex.capitalize(), i))
                except SystemExit:
                    continue
                out["old_%02d" % i] = np.asarray(im.resize((256, 256), Image.Resampling.BOX))
            np.savez(OUT + "/%d_%d.npz" % (r, s), **out)


def plain(race, sex, _have={}):
    if (race, sex) not in _have:
        z = np.load(OUT + "/%d_%d.npz" % (race, sex))
        _have[race, sex] = {k: z[k] for k in z.files}
    return _have[race, sex]


def box(x, w):
    c = np.cumsum(np.cumsum(np.pad(x.astype(float), ((w // 2 + 1, w // 2), (w // 2 + 1, w // 2)), mode="edge"), 0), 1)
    return (c[w:, w:] - c[:-w, w:] - c[w:, :-w] + c[:-w, :-w]) / (w * w)


def pattern(p):
    g = p @ H.A.LUMA
    m = box(g, WINDOW)
    return g, m, np.sqrt(np.maximum(box(g * g, WINDOW) - m * m, 0))


def sure(t, tp, p, pp):
    """where the skin t surely shows the plain skin p, and the difference of every pixel"""
    d = np.abs(t - p).max(-1)
    (g, m, s), (h, n, q) = tp, pp
    same = (box(g * h, WINDOW) - m * n) / np.maximum(s * q, 1.0)
    return (box(d, WINDOW) < 16) & (same > 0.6) & (q > 1.2), d


def small(im):
    return np.asarray(im.resize((256, 256), Image.Resampling.BOX)).astype(float)


def evidence(job):
    """name -> {number: share of the present skin that surely shows it}, retail's number the head was painted on"""
    name, race, sex, now, head = job
    z, t = plain(race, sex), small(now(name))
    tp, old = pattern(t), {}
    for k, p in z.items():
        if k[:3] == "old":
            p = p.astype(float)
            old[k[4:]] = round(float(sure(t, tp, p, pattern(p))[0].mean()), 4)
    return name, old, number_of(race, sex, head)


def number_of(race, sex, head):
    h = np.asarray(H.decode(head).convert("RGB").resize((512, 256), Image.Resampling.BOX)).astype(int)[:, 256:]
    like = {k[4:]: float((np.abs(h - np.asarray(Image.fromarray(p[:, 512:]).resize((256, 256), Image.Resampling.BOX)).astype(int)).max(-1)
                          < 14).mean()) for k, p in plain(race, sex).items() if k[:3] == "new"}
    return max(like, key=like.get)


def colour(old, head, table):
    """the number of the body's skin; the head's and the table's go first when the picture allows them"""
    best = max(old.values())
    if best < ENOUGH:
        return head
    for k in (head, table):
        if old.get(k, -1) >= 0.8 * best:
            return k
    return max(old, key=old.get)


def far(race, sex, a, b):
    """how different two of retail's plain heads are"""
    z = plain(race, sex)
    x, y = (z["new_" + k][::8, 512::8].astype(float).reshape(-1, 3).mean(0) for k in (a, b))
    return float(np.abs(x - y).max())


def image(a):
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8))


def swap(now, race, sex, old, new, size):
    """the present skin with its bare parts from retail's plain skin, and where that was (0 to 1)"""
    z, pic = plain(race, sex), now.resize((size, size), Image.Resampling.BICUBIC)
    if "old_" + old not in z or "new_" + new not in z:
        return pic, np.zeros((size, size, 1))
    t, p = small(now), z["old_" + old].astype(float)
    m, d = sure(t, pattern(t), p, pattern(p))
    near = (d < 26) & (box(d, 3) < 13)
    m &= near
    while True:             # from the sure places outwards, as long as the colour stays the same
        g = (np.asarray(Image.fromarray(m.astype(np.uint8)).filter(ImageFilter.MaxFilter(3))) > 0) & near
        if (g == m).all():
            break
        m = g
    m |= np.asarray(image(m * 255).filter(ImageFilter.BoxBlur(1))) > 140
    a = np.asarray(image(m * 255).filter(ImageFilter.BoxBlur(0.8)).resize((size, size), Image.Resampling.BICUBIC))[..., None] / 255.0
    n = np.asarray(image(z["new_" + new][:, :512]).resize((size, size), Image.Resampling.BICUBIC)).astype(float)
    return image(np.asarray(pic) * (1 - a) + n * a), a


def recolour(head, race, sex, have, want):
    """a donor's head sheet in another skin colour: one factor per channel, for what has the hue of the skin"""
    z = plain(race, sex)
    if have == want or "new_" + want not in z:
        return head
    x, y = (z["new_" + k][:, 512:].astype(float) for k in (have, want))
    skin = x.min(-1) > 24
    f = np.clip(np.median((y / np.maximum(x, 8))[skin], 0), 0.4, 2.5)
    base = np.asarray(image(x).resize(head.size, Image.Resampling.BICUBIC).filter(ImageFilter.GaussianBlur(head.width / 32))).astype(float)
    h = np.asarray(head).astype(float)

    def hue(q):
        return q / np.maximum(q.sum(-1, keepdims=True), 24)
    like = np.exp(-(np.abs(hue(h) - hue(base)).max(-1) / 0.18) ** 2)[..., None]
    return image(h * (1 + (f - 1) * like))
