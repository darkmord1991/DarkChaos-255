#!/usr/bin/env python3
"""Broken Isles port: 7.3.5 spell visuals in the layout of the 3.3.5 tables, still with Legion's ids. Reads only.

Legion keeps a visual as events that name kits, and a kit as a list of effects; 3.3.5 has one column per moment and per place.
The rules come from Pandaria (K:/tmp/pandaria_step2/visuals/FINDINGS.md, conv.py), calibrated there on ids both builds have.
Checked again for 7.3.5.26972 against Cataclysm's table (2026-12-23):
  * impact on target type 4 (6,13,4) is the target's impact kit (407 of 465 shared visuals), aura on type 4 (7,8,4) is the state kit;
  * attachment 127 is MoP's -1 (5,008 of 5,008 shared rows), attach flag 12 is MoP's 4 (13,680 rows): bit 4 = the kit's own slot;
  * attachments of missiles are always M2 ids, flag 0x200 is not in the table and has to be set for those 3.3.5 has no number for.
A mark Legion draws at the destination during the cast (1,2,3) becomes the missile targeting kit when the spell has a missile: our client
plays that one at the target position while the missile flies (Missile_C.cpp). Without a missile there is no moment for it.
What 3.3.5 has no place for is counted by the caller through note().
"""
import collections
import csv
import os
import re
import struct

import legion_common as LC

csv.field_size_limit(1 << 30)
W = LC.STAGE + "/visuals/"
EXTRA = W + "wago_735"          # tables step 0 did not fetch: SpellVisualAnim, SpellProceduralEffect, AnimKitSegment ...
CATA = "K:/tmp/cata-dbc/visuals/"
LISTFILE = "K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv"

SLOTS = {1: "Precast", 2: "Cast", 3: "Impact", 4: "State", 5: "StateDone", 6: "Channel", 14: "CasterImpact", 15: "TargetImpact",
         22: "MissileTargeting", 23: "InstantArea", 24: "ImpactArea", 25: "PersistentArea"}
# kits of these moments play once: a looped sound there would never stop
ONE_SHOT = {3, 5, 14, 15, 23, 24}
EVENT = {(1, 2, 1): 1, (3, 13, 1): 2, (6, 13, 1): 14, (6, 13, 2): 15, (6, 13, 4): 15, (7, 8, 1): 4, (7, 8, 2): 4, (7, 8, 4): 4,
         (8, 13, 2): 5, (11, 12, 2): 6, (6, 13, 3): 23, (5, 13, 3): 24, (9, 10, 3): 25, (4, 5, 5): 22}
# the client's own numbers for missile attachments (s_effectAttachmentIds) -> M2 attachment id
MISSILE_ATTACH = [20, 34, 19, 21, 22, 17, 23, 24, 25, 15, 16, 37, 38, -2, 47, 48]
TO_CLIENT = {a: n for n, a in reversed(list(enumerate(MISSILE_ATTACH)))}
TO_CLIENT[-1] = -1
KIT_SLOT = {20: 3, 34: 4, 19: 5, 21: 6, 22: 7, 17: 8, 23: 11, 24: 12, 25: 13, -1: 14}
KIT_SECOND = {21: 9, 22: 10}
V_FLOATS = range(26, 32)
K_FLOATS = range(21, 37)
AREA_RAIN, HELD_ITEM, LAST_PROC = 9, 17, 17


def load(name):
    """rows of a 7.3.5 table with numbers as numbers"""
    path = "%s/%s.csv" % (EXTRA, name)
    if not os.path.exists(path):
        path = "%s/%s.csv" % (LC.WAGO, name)
    out = []
    with open(path, encoding="utf-8-sig", newline="") as fh:
        r = csv.reader(fh)
        head = next(r)
        for row in r:
            d = {}
            for k, v in zip(head, row):
                try:
                    d[k] = int(v)
                except ValueError:
                    try:
                        d[k] = float(v)
                    except ValueError:
                        d[k] = v
            out.append(d)
    return out


def by_id(rows, key="ID"):
    return {r[key]: r for r in rows}


def group(rows, key):
    g = collections.defaultdict(list)
    for r in rows:
        g[r[key]].append(r)
    return g


def norm(path):
    """the way the client reads a model name: lower case, backslashes, .mdx and .mdl mean .m2"""
    p = (path or "").lower().replace("/", "\\")
    return re.sub(r"\.md[xl]$", ".m2", p)


def stem(path):
    return re.sub(r"\.\w+$", "", norm(path).rsplit("\\", 1)[-1])


def f32(x):
    """the value a 4 byte float keeps"""
    return struct.unpack("<f", struct.pack("<f", float(x)))[0]


def same(a, b):
    return abs(float(a) - float(b)) <= 1e-4 * max(1.0, abs(float(a)))


class Dbc:
    """a client table with 4 byte columns"""

    def __init__(self, path):
        d = open(path, "rb").read()
        magic, n, self.fields, size, text = struct.unpack_from("<4s4I", d)
        assert magic == b"WDBC" and size == 4 * self.fields, path
        self.text = d[20 + n * size:20 + n * size + text]
        self.rows = {}
        for i in range(n):
            r = struct.unpack_from("<%di" % self.fields, d, 20 + i * size)
            self.rows[r[0]] = r

    def s(self, off):
        return self.text[off:self.text.index(b"\0", off)].decode("utf-8", "replace") if 0 < off < len(self.text) else ""

    def values(self, i, floats):
        return [struct.unpack("<f", struct.pack("<i", v))[0] if c in floats else v for c, v in enumerate(self.rows[i])]


class Legion:
    def __init__(self):
        self.visuals = by_id(load("SpellVisual"))
        self.events = group(load("SpellVisualEvent"), "SpellVisualID")
        self.missiles = group(load("SpellVisualMissile"), "SpellVisualMissileSetID")
        self.kits = by_id(load("SpellVisualKit"))
        self.effects = group(load("SpellVisualKitEffect"), "ParentSpellVisualKitID")
        self.attach = by_id(load("SpellVisualKitModelAttach"))
        self.names = by_id(load("SpellVisualEffectName"))
        self.anims = by_id(load("SpellVisualAnim"))
        self.procs = by_id(load("SpellProceduralEffect"))
        self.segments = group(load("AnimKitSegment"), "ParentAnimKitID")
        for v in self.segments.values():
            v.sort(key=lambda x: x["OrderIndex"])
        self.areas = by_id(load("SpellVisualKitAreaModel"))
        self.shakes = self._shakes()

    def _shakes(self):
        """camera effect -> shake id of 3.3.5: kits that Cataclysm has too, the shake most of them name"""
        cata, votes = Dbc(CATA + "SpellVisualKit.dbc"), collections.defaultdict(collections.Counter)
        for kid, es in self.effects.items():
            cam = [e["Effect"] for e in es if e["EffectType"] == 3]
            if len(cam) == 1 and kid in cata.rows and cata.rows[kid][17]:
                votes[cam[0]][cata.rows[kid][17]] += 1
        return {i: c.most_common(1)[0][0] for i, c in votes.items()}

    def visual(self, vid, note):
        """-> the 32 values of a SpellVisual row; kits, model, sounds and motion still with Legion's ids"""
        m, o, slot, mark = self.visuals[vid], [0] * 32, {}, 0
        o[0], o[10], o[16], o[18], o[19], o[20] = vid, 1, -1, 300, 750, 4
        for e in sorted(self.events.get(vid, ()), key=lambda e: e["ID"]):
            k = (e["StartEvent"], e["EndEvent"], e["TargetType"])
            c = EVENT.get(k)
            if k == (1, 2, 3):
                mark = mark or e["SpellVisualKitID"]
            elif c is None:
                note("moment without a column in 3.3.5: %s" % (k,))
            elif c in slot and slot[c] != e["SpellVisualKitID"]:
                if k == (7, 8, 2) or k == (6, 13, 2):       # the target's own kit goes before the caster's
                    slot[c] = e["SpellVisualKitID"]
                note("second kit for the %s column dropped" % SLOTS[c])
            else:
                slot[c] = e["SpellVisualKitID"]
        if slot.get(14) and slot.get(14) == slot.get(15):
            slot[3] = slot.pop(14)
            slot.pop(15)
        for c, k in slot.items():
            o[c] = k
        o[12] = m["AnimEventSoundID"]
        o[22] = m["MissileTargetingKit"] or o[22]
        ms = self.missiles.get(m["SpellVisualMissileSetID"], ()) if m["SpellVisualMissileSetID"] else ()
        if ms:
            x = min(ms, key=lambda r: r["ID"])
            if len(ms) > 1:
                note("more than one missile, the first kept")
            o[7], o[8], o[11] = 1, x["SpellVisualEffectNameID"], x["SoundEntriesID"]
            o[17], o[18], o[19] = x["FollowGroundHeight"], x["FollowGroundDropSpeed"], x["FollowGroundApproach"]
            o[20], o[21] = x["Flags"] & 0x1FF, x["SpellMissileMotionID"]
        if mark:
            fits = ms and not o[22]
            o[22] = mark if fits else o[22]
            note("mark at the destination during the cast " + ("shown while the missile flies" if fits else "dropped"))
        a, d = m["MissileAttachment"], m["MissileDestinationAttachment"]
        o[13] = m["Flags"] & 0xFFF & ~0x200
        if a in TO_CLIENT and d in TO_CLIENT and d != -1:
            o[16], o[10] = TO_CLIENT[a], TO_CLIENT[d]
        else:
            o[16], o[10] = a, d
            o[13] |= 0x200
        for n in range(3):
            o[26 + n], o[29 + n] = float(m["MissileCastOffset_%d" % n]), float(m["MissileImpactOffset_%d" % n])
        return o

    def kit(self, kid, note):
        """-> the 38 values of a SpellVisualKit row, the attached models [effect, attachment, offsets and angles, scale, row id],
        and the scale of the models in the kit's own columns"""
        o, more, scale = [0] * 38, [], {}
        o[0], o[1], o[2], o[17:21], o[21:37] = kid, -1, -1, [-1] * 4, [0.0] * 16
        o[37] = self.kits[kid]["Flags"] & 0xFFFFF
        for e in sorted(self.effects.get(kid, ()), key=lambda e: e["ID"]):
            t, i = e["EffectType"], e["Effect"]
            if t == 5:
                if o[15]:
                    note("second sound of a kit dropped")
                else:
                    o[15] = i
            elif t == 3:
                if i in self.shakes:
                    o[16] = o[16] or self.shakes[i]
                else:
                    note("camera effect without a known shake dropped")
            elif t == 6 and i in self.anims:
                a = self.anims[i]
                if o[1] >= 0 or o[2] >= 0:
                    note("second animation of a kit dropped")
                    continue
                o[1], o[2] = a["InitialAnimID"], a["LoopAnimID"]
                if o[1] < 0 and o[2] < 0 and a["AnimKitID"] > 0 and self.segments.get(a["AnimKitID"]):
                    o[2] = self.segments[a["AnimKitID"]][0]["AnimID"]
                    note("animation kit: its first animation taken")
            elif t == 1 and i in self.procs:
                p = self.procs[i]
                j = next((j for j in range(4) if o[17 + j] == -1), None)
                if p["Type"] > LAST_PROC:
                    note("character procedure %d dropped, the client ignores it" % p["Type"])
                elif j is None:
                    note("fifth character procedure dropped")
                else:
                    o[17 + j] = p["Type"]
                    for n, c in enumerate((21, 25, 29, 33)):
                        o[c + j] = float(p["Value_%d" % n])
            elif t == 2 and i in self.attach:
                a = self.attach[i]
                at = -1 if a["AttachmentID"] == 127 else a["AttachmentID"]
                f = [float(a[k]) for k in ("Offset_0", "Offset_1", "Offset_2", "Yaw", "Pitch", "Roll")]
                z = float(a["Scale"]) or 1.0
                c = KIT_SLOT.get(at) if a["Flags"] & 4 else None
                if c and o[c]:
                    c = KIT_SECOND.get(at)
                    if c and o[c]:
                        c = None
                if c and not any(abs(x) > 1e-4 for x in f):
                    o[c], scale[c] = a["SpellVisualEffectNameID"], z
                else:
                    more.append([a["SpellVisualEffectNameID"], at, f, z, i])
            else:
                note("kit effect of type %d has no column in 3.3.5" % t)
        return o, more, scale
