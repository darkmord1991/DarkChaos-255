#!/usr/bin/env python3
"""Floors and free standing room from the server's collision files, for places the hub of map 1220 adds itself.

    from h_floor import Room;  r = Room(1413, (x, y, z), 40);  r.floor(x, y, z) -> height or None;  r.free(x, y, z) -> bool

The city of map 1220 is the building of map 1413 (h_dalaran.py has the formula), so 1413's files answer for it until the
server maps of 1220 have the tiles. Works for the terrain + buildings of any map in <data>/{maps,vmaps}. Reads only.
"""
import glob
import os


import numpy as np

import p1_floor_check as F

DATA = "K:/Dark-Chaos/Server/data"
STAGED = "K:/tmp/legion_step1/servermaps/server"        # the tiles of map 1220 that are staged


class Room:
    """every collision triangle within `r` yards of a point"""
    def __init__(self, map_id, at, r=40, data=DATA):
        self.map, self.data, self.tiles = map_id, data, {}
        F.SRV, F.MAP = data, map_id
        got = []
        for (_uid, name), v in self.instances(at, r).items():
            t = F.model("%s/vmaps/%s" % (data, name))
            if not len(t):
                continue
            w = t @ F.rotation(*v[3:6]).T * v[6] + np.array(v[:3])
            w[..., 0], w[..., 1] = F.MID - w[..., 0], F.MID - w[..., 1]
            lo, hi = w.min(1), w.max(1)
            p = np.array(at, float)
            k = ((lo <= p + r) & (hi >= p - r)).all(1)
            if k.any():
                got.append(w[k])
        self.t = np.concatenate(got) if got else np.zeros((0, 3, 3))
        n = np.cross(self.t[:, 1] - self.t[:, 0], self.t[:, 2] - self.t[:, 0])
        ln = np.maximum(np.sqrt((n ** 2).sum(1)), 1e-9)
        self.flat = np.abs(n[:, 2]) > F.MIN_NZ * ln

    def instances(self, at, r):
        tx, ty = (int(32 - at[k] / F.GRID) for k in (0, 1))
        out = {}
        keep = F.glob.glob
        near = [f for f in glob.glob("%s/vmaps/%03d_*.vmtile" % (self.data, self.map))
                if self.close(os.path.basename(f), tx, ty)]
        F.glob.glob = lambda _p: near
        try:
            out = F.instances()
        finally:
            F.glob.glob = keep
        return out

    @staticmethod
    def close(name, tx, ty):
        _m, a, b = name.split(".")[0].split("_")
        a, b = int(a), int(b)
        return min(max(abs(a - tx), abs(b - ty)), max(abs(a - ty), abs(b - tx))) <= 1

    def terrain(self, x, y):
        k = int(32 - x / F.GRID), int(32 - y / F.GRID)
        if k not in self.tiles:
            f = "%s/maps/%03d%02d%02d.map" % (self.data, self.map, *k)
            self.tiles[k] = F.Tile(f) if os.path.exists(f) else None
        t = self.tiles[k]
        return t.at(x, y)[0] if t else None

    def floors(self, x, y):
        t = self.t[self.flat]
        a, b, c = t[:, 0], t[:, 1], t[:, 2]
        d = (b[:, 1] - c[:, 1]) * (a[:, 0] - c[:, 0]) + (c[:, 0] - b[:, 0]) * (a[:, 1] - c[:, 1])
        ok = np.abs(d) > 1e-6
        a, b, c, d = a[ok], b[ok], c[ok], d[ok]
        u = ((b[:, 1] - c[:, 1]) * (x - c[:, 0]) + (c[:, 0] - b[:, 0]) * (y - c[:, 1])) / d
        v = ((c[:, 1] - a[:, 1]) * (x - c[:, 0]) + (a[:, 0] - c[:, 0]) * (y - c[:, 1])) / d
        k = (u >= -1e-4) & (v >= -1e-4) & (u + v <= 1.0001)
        z = list((u * a[:, 2] + v * b[:, 2] + (1 - u - v) * c[:, 2])[k])
        g = self.terrain(x, y)
        return sorted(float(q) for q in z + ([g] if g is not None else []))

    def floor(self, x, y, z, up=1.5, down=3.0):
        """the highest floor a creature at height z stands on, None without one"""
        f = [q for q in self.floors(x, y) if z - down <= q <= z + up]
        return max(f) if f else None

    def hits(self, p, q):
        """does the line from p to q cross a triangle?"""
        p, q = np.array(p, float), np.array(q, float)
        e1, e2 = self.t[:, 1] - self.t[:, 0], self.t[:, 2] - self.t[:, 0]
        d = q - p
        h = np.cross(d, e2)
        a = (e1 * h).sum(1)
        ok = np.abs(a) > 1e-9
        inv = np.where(ok, 1 / np.where(ok, a, 1), 0)
        s = p - self.t[:, 0]
        u = inv * (s * h).sum(1)
        qv = np.cross(s, e1)
        v = inv * (qv @ d)
        t = inv * (e2 * qv).sum(1)
        return bool((ok & (u >= 0) & (v >= 0) & (u + v <= 1) & (t > 1e-3) & (t < 1)).any())

    def free(self, x, y, z, r=0.7):
        """room to stand: nothing within r at knee and chest height, 2.2 yards of head room, level ground around"""
        for h in (0.6, 1.4):
            for k in range(8):
                a = k * np.pi / 4
                if self.hits((x, y, z + h), (x + r * np.cos(a), y + r * np.sin(a), z + h)):
                    return False
        if self.hits((x, y, z + 0.4), (x, y, z + 2.2)):
            return False
        near = [self.floor(x + r * np.cos(k * np.pi / 2), y + r * np.sin(k * np.pi / 2), z) for k in range(4)]
        return all(f is not None and abs(f - z) < 0.5 for f in near)
