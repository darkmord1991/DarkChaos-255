#!/usr/bin/env python3
"""Legion Assaults: places on the staged server maps. For a_build.py: own(point) -> Legion's own spawn point when it is good, else a place beside it.

Copy of q_places.py (world quests) with three changes: a spawn of an assault is Legion's own, so it keeps its place when the floor is there and
nobody stands on it; around(...) makes places where Legion's data has none; and creatures of the zone and of the world quests count as "used".
Reads the staged server maps only.
"""
import copy
import functools
import math

import a_common as A
import h_floor as H

H.F.model = functools.lru_cache(400)(H.F.model)


class Places:
    def __init__(self, center, radius, used=()):
        self.room = H.Room(A.MAP, (center[0], center[1], center[2]), radius, H.STAGED)
        self.used = [u for u in used if math.dist(u[:2], center[:2]) < radius + 60]

    def tile(self, x, y):
        self.room.terrain(x, y)
        t = self.room.tiles.get((int(32 - x / H.F.GRID), int(32 - y / H.F.GRID)))
        return t.at(x, y) if t else (None, None, 0)

    def water(self, x, y):
        return self.tile(x, y)[1]

    def area(self, x, y):
        return self.tile(x, y)[2]

    def near(self, x, y, r=45.0):
        """the room with only the triangles around one place: fifty times faster"""
        t, room = self.room.t, copy.copy(self.room)
        k = (t[..., 0].min(1) < x + r) & (t[..., 0].max(1) > x - r) & (t[..., 1].min(1) < y + r) & (t[..., 1].max(1) > y - r)
        room.t, room.flat = t[k], self.room.flat[k]
        return room

    def clear(self, x, y, z, gap):
        return all(math.dist((x, y), (u, v)) >= gap or abs(z - w) > 6 for u, v, w in self.used)

    def wet(self, x, y, f):
        w = self.water(x, y)
        return w is not None and w - f > 1.0

    def own(self, p, size=0.6, gap=3.0, ground=False):
        """(x, y, z, how) for Legion's spawn p: "own" its place, "ok" a few yards beside it, "air" it flies there"""
        x, y, z = p
        r = self.near(x, y)
        f = r.floor(x, y, z, 2.0, 4.0)
        if f is not None and not self.wet(x, y, f) and self.clear(x, y, f, gap) and r.free(x, y, f, size):
            return self.put(x, y, f + 0.05, "own")
        return self.spot(p, 5.0, gap, ground=ground)

    def around(self, center, radius, n, gap=9.0, step=0.3, good=None):
        """n places on the ground around a point, from inside to outside, all in one walkable piece with the middle"""
        x0, y0, z0 = center
        out, k = [], 0
        while len(out) < n and k < 900:
            d = radius * math.sqrt((k + 0.5) / 300.0)
            a = k * 2.399963
            k += 1
            if d > radius:
                break
            x, y = x0 + d * math.cos(a), y0 + d * math.sin(a)
            r = self.near(x, y, 12.0)
            f = r.floor(x, y, z0, step * d + 2.0, step * d + 2.0)
            if f is None or self.wet(x, y, f) or not self.clear(x, y, f, gap) or not r.free(x, y, f, 0.8) or good and not good((x, y, f)):
                continue
            out.append(self.put(x, y, f + 0.05, "made"))
        return out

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
                    if self.wet(u, v, f1) and not self.wet(x, y, f0):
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

    def put(self, x, y, z, how, take=True):
        if take:
            self.used.append((x, y, z))
        return round(x, 3), round(y, 3), round(z, 3), how
