#!/usr/bin/env python3
"""World quests: where the copies stand. For q_build.py: spot(room, original, distance) -> a place a few yards beside the original.

A place counts when the floor there is level with the original's, no wall lies between the two, a creature of 0.6 yards has room, and it is
not in deeper water. An original that swims or flies (no floor within 4 yards) keeps its height. Reads the staged server maps only.
"""
import copy
import functools
import math

import q_common as Q  # noqa: F401  (sets the paths)
import h_floor as H

H.F.model = functools.lru_cache(400)(H.F.model)


class Places:
    def __init__(self, center, radius):
        self.room = H.Room(Q.MAP, (center[0], center[1], center[2]), radius, H.STAGED)
        self.used = []

    def water(self, x, y):
        k = int(32 - x / H.F.GRID), int(32 - y / H.F.GRID)
        self.room.terrain(x, y)
        t = self.room.tiles.get(k)
        return t.at(x, y)[1] if t else None

    def area(self, x, y):
        self.room.terrain(x, y)
        t = self.room.tiles.get((int(32 - x / H.F.GRID), int(32 - y / H.F.GRID)))
        return t.at(x, y)[2] if t else 0

    def near(self, x, y, r=45.0):
        """the room with only the triangles around one place: fifty times faster"""
        t, room = self.room.t, copy.copy(self.room)
        k = (t[..., 0].min(1) < x + r) & (t[..., 0].max(1) > x - r) & (t[..., 1].min(1) < y + r) & (t[..., 1].max(1) > y - r)
        room.t, room.flat = t[k], self.room.flat[k]
        return room

    def clear(self, x, y, z, gap):
        return all(math.dist((x, y), (u, v)) >= gap or abs(z - w) > 6 for u, v, w in self.used)

    def spot(self, p, far=4.0, gap=3.0, take=True, ground=False):
        """(x, y, z, how) beside p = (x, y, z); how: ok, air (flies), swim, same (no room beside it: the original's own place).
        ground: under a flying original the place is on the ground"""
        r, (x, y, z) = self.near(p[0], p[1]), p
        f0 = r.floor(x, y, z, 2.0, 4.0)
        if f0 is None and ground:
            f0 = max((f for f in r.floors(x, y) if z - 60 < f < z), default=None)
        start = int(abs(x * 7 + y * 13)) % 12
        for tight in (True, False):
            for d in (far, far * 0.75, far * 1.3, far * 0.55, far * 1.7, far * 2.2):
                for k in range(12):
                    a = (start + k) * math.pi / 6
                    u, v = x + d * math.cos(a), y + d * math.sin(a)
                    if f0 is None:
                        if self.clear(u, v, z, gap) and not r.hits((x, y, z + 1), (u, v, z + 1)) and self.above(r, u, v, z):
                            w = self.water(u, v)
                            return self.put(u, v, z, "swim" if w is not None and z < w + 1.0 else "air", take)
                        continue
                    f1 = r.floor(u, v, f0, 0.35 * d + 0.4, 0.35 * d + 0.4)
                    if f1 is None or not self.clear(u, v, f1, gap):
                        continue
                    w0, w1 = self.water(x, y), self.water(u, v)
                    if w1 is not None and w1 - f1 > 1.0 and (w0 is None or w0 - f0 < 0.6 * (w1 - f1)):
                        continue
                    if r.hits((x, y, f0 + 1.3), (u, v, f1 + 1.3)):
                        continue
                    if tight and not r.free(u, v, f1, 0.6):
                        continue
                    return self.put(u, v, f1 + 0.05, "ok", take)
        return self.put(x, y, z if f0 is None else f0 + 0.05, "same", take)

    def above(self, r, x, y, z):
        """a swimmer or flyer is not put under the ground"""
        t = self.room.terrain(x, y)
        return t is None or t < z + 0.5 or bool([q for q in r.floors(x, y) if z - 25 < q < z])

    def put(self, x, y, z, how, take):
        if take:
            self.used.append((x, y, z))
        return round(x, 3), round(y, 3), round(z, 3), how
