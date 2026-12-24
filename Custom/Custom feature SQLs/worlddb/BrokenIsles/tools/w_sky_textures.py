#!/usr/bin/env python3
"""Broken Isles, world layer: uncompressed pictures of the baked sky models become DXT1 (no alpha) or DXT5, all mips. STAGE ONLY.

    python w_sky_textures.py [folder]      default K:/tmp/legion_step3/world/sky/baked

Retail stores some clouds as plain BGRA (colour encoding 3). 3.3.5 draws such files wrong (memory note on the black rain), and they are
four times the size. The files are changed in place, the first version is kept in sky/raw. A second run finds nothing to do.
"""
import io
import os
import shutil
import struct
import sys

import numpy as np
from PIL import Image

ROOT = sys.argv[1] if len(sys.argv) > 1 else "K:/tmp/legion_step3/world/sky/baked"
KEEP = "K:/tmp/legion_step3/world/sky/raw"


def dxt(img, kind):
    s = io.BytesIO()
    img.save(s, "DDS", pixel_format=kind)
    return s.getvalue()[128:]


def main():
    n = worst = 0
    for dp, _dn, fn in os.walk(ROOT):
        for f in fn:
            p = os.path.join(dp, f)
            if not f.lower().endswith(".blp"):
                continue
            d = open(p, "rb").read()
            assert d[:4] == b"BLP2", p
            if d[8] == 2:
                continue
            assert d[8] == 3, (p, d[8])
            w, h = struct.unpack_from("<2I", d, 12)
            off, size = struct.unpack_from("<I", d, 20)[0], struct.unpack_from("<I", d, 84)[0]
            assert size == w * h * 4, p
            px = np.frombuffer(d, np.uint8, size, off).reshape(h, w, 4)[..., [2, 1, 0, 3]].copy()
            alpha = d[9] > 0 and px[..., 3].min() < 255
            if not alpha:
                px[..., 3] = 255
            img, kind, mips = Image.fromarray(px, "RGBA"), "DXT5" if alpha else "DXT1", []
            while True:
                mw, mh = max(1, w >> len(mips)), max(1, h >> len(mips))
                m = img if not mips else img.resize((mw, mh), Image.BOX)
                if mw < 4 or mh < 4:                  # a block is 4 x 4: repeat the last pixels
                    m = Image.fromarray(np.pad(np.asarray(m), ((0, max(0, 4 - mh)), (0, max(0, 4 - mw)), (0, 0)), "edge"), "RGBA")
                mips.append(dxt(m, kind))
                if mw == mh == 1 or len(mips) == 16:
                    break
            head, at = bytearray(148 + 1024), 148 + 1024
            struct.pack_into("<4sI4B2I", head, 0, b"BLP2", 1, 2, 8 if alpha else 0, 7 if alpha else 0, 1, w, h)
            for i, m in enumerate(mips):
                struct.pack_into("<I", head, 20 + 4 * i, at)
                struct.pack_into("<I", head, 84 + 4 * i, len(m))
                at += len(m)
            new = bytes(head) + b"".join(mips)
            back = np.asarray(Image.open(io.BytesIO(new)).convert("RGBA")).astype(int)
            off_by = np.abs(back - px).mean()
            worst = max(worst, off_by)
            assert back.shape == px.shape and off_by < 6, (p, off_by)
            q = os.path.join(KEEP, os.path.relpath(p, ROOT))
            os.makedirs(os.path.dirname(q), exist_ok=True)
            shutil.copyfile(p, q)
            with open(p, "wb") as fh:
                fh.write(new)
            n += 1
    print("%d pictures packed, mean difference per colour at most %.2f of 255" % (n, worst))


if __name__ == "__main__":
    main()
