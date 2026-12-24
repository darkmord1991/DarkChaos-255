#!/usr/bin/env python3
"""Broken Isles: Legion's item stats in 3.3.5 terms, and the second versions of items that fit two kinds of players.

Legion's armour changes its primary stat with the wearer's specialization: 71 any of the three, 72 strength or agility,
73 agility or intellect (leather, mail), 74 strength or intellect (plate, shields). 3.3.5 has one fixed stat, so:
  * a quest shows both versions side by side: the item itself has the first stat, a second item (a "variant", ids
    447,200-449,999 behind the gear ladder, kept in zones/variants_<zone>.json so they never move) the other one;
  * loot has room for one: the item id decides which one it is, so both kinds drop.
Mastery (49) and versatility (40) become the first of critical strike, haste and hit the item does not have yet. An item
with a random suffix in Legion ("of the Feverflare") has only its main stats in the client table: it gets two of the
three secondary stats by its id, in the usual proportion.
"""
import csv
import functools
import json
import os

import legion_common as LC
import legion_zones as LZ

STR, AGI, INT, STA, CRIT, HASTE, HIT = 4, 3, 5, 7, 32, 36, 31
HYBRID = {71: (STR, AGI, INT), 72: (STR, AGI), 73: (AGI, INT), 74: (STR, INT)}
SUFFIX = {STR: "of the Champion", AGI: "of the Hunt", INT: "of the Seer"}
SPREAD = {49: (HASTE, CRIT, HIT), 40: (CRIT, HASTE, HIT)}
WEIGHT = {"primary": 5259, "stamina": 7889, "second": (4200, 2800)}      # Legion's own proportions


@functools.lru_cache(None)
def sparse():
    """{item: [(stat, share)]} of every item with stats."""
    out = {}
    with open(LC.WAGO + "/ItemSparse.csv", encoding="utf-8-sig", newline="") as fh:
        for r in csv.DictReader(fh):
            st = [(int(r["StatModifier_bonusStat_%d" % k]), int(r["StatPercentEditor_%d" % k])) for k in range(10)]
            st = [(t, v) for t, v in st if t > 0 and v > 0]
            if st:
                out[int(r["ID"])] = st
    return out


def choices(item):
    """The primary stats Legion lets the item have: () for a ring, (3,) for a bow, (3, 5) for leather."""
    for t, _v in sparse().get(item, ()):
        if t in HYBRID:
            return HYBRID[t]
        if t in (STR, AGI, INT):
            return (t,)
    return ()


def stats(item, primary=None):
    """[(3.3.5 stat, share)]; primary picks the version of a hybrid item (default: by the item id)."""
    out, two = {}, choices(item)
    if primary is None and len(two) > 1:
        primary = two[item % len(two)]
    for t, v in sparse().get(item, ()):
        if t in HYBRID:
            t = primary
        elif t in SPREAD:
            taken = set(out) | {x for x, _v in sparse()[item]}
            t = next((x for x in SPREAD[t] if x not in taken), SPREAD[t][0])
        out[t] = out.get(t, 0) + v
    main = next((out[t] for t in (STR, AGI, INT) if t in out), 0)
    if main and STA in out and len(out) == 2:
        pair = ((CRIT, HASTE), (HASTE, HIT), (HIT, CRIT))[item // 2 % 3]
        out.update({t: round(main * w / WEIGHT["primary"]) for t, w in zip(pair, WEIGHT["second"])})
    return list(out.items())


def with_stats(row, st):
    """An item_template row with these stats in it."""
    row = dict(row)
    for k in range(10):
        t, v = st[k] if k < len(st) else (0, 0)
        row["stat_type%d" % (k + 1)], row["stat_value%d" % (k + 1)] = t, v
    return row


def add_stats(rows):
    """{item: row} from the converted database -> the same with stats (the loot step's items)."""
    return {i: with_stats(r, stats(i)) for i, r in rows.items()}


class Variants:
    """Our own ids for the other versions: "<base>:<stat>" or "quest<id>:<n>" -> id. An id another zone gave stays; a new one
    comes from the zone's own numbers (legion_zones.VARIANT) and goes into its variants_<zone>.json."""

    def __init__(self, zone):
        self.file, (self.lo, self.hi) = LZ.path("variants", zone, "json"), LZ.VARIANT[zone]
        self.ids = LZ.load(self.file) if os.path.exists(self.file) else {}
        self.others = {k: v for z, d in LZ.jsons("variants").items() if z != zone for k, v in d.items()}

    def get(self, key):
        if key in self.others and key not in self.ids:
            return self.others[key]
        if key not in self.ids:
            i = max(self.ids.values(), default=self.lo - 1) + 1
            assert i <= self.hi, "the zone's block of item variants is full"
            self.ids[key] = i
        return self.ids[key]

    def save(self):
        with open(self.file, "w", encoding="utf-8", newline="\n") as fh:
            json.dump(dict(sorted(self.ids.items(), key=lambda x: x[1])), fh, indent=0)
            fh.write("\n")
