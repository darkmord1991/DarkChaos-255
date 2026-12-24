#!/usr/bin/env python3
"""Broken Isles: the hand-made files of each zone, folder zones/. One zone, one set of files, so that two zones can be worked on
at the same time. Every tool reads the files of ALL zones: what is said about a creature there counts wherever it stands.

    tiers_<zone>.py       AREA_TIER = {area: tier}                                    read by legion_band.py
    fixes_<zone>.py       quest repairs for the importer (helpers: legion_fix_tools)  read by legion_fixes.py
    source_<zone>.py      SOURCE_SLIPS, NO_CLICK: wrong rows of the sources           read by build_legion548.py
    goals_<zone>.json     quests with more goals than 3.3.5 holds: which ones stay    read by build_legion548.py
    floor_<zone>.json     spawns off the ground, creatures in the wrong element       read by build_legion548.py
    weapons_<zone>.json   weapons instead of artifact relics as quest rewards         read by legion_rewards.py
    scripts_<zone>.json   bindings of ported C++ scripts                              read by legion_setup.py
    variants_<zone>.json  written by legion_rewards.py: ids of our own item versions
"""
import json
import os
import runpy
import time

HERE = os.path.dirname(os.path.abspath(__file__))
DIR = os.path.join(HERE, "zones")
ORDER = (7334, 7558, 7503, 7541, 7637)       # the order in which the zones go live
FOLDER = {7334: "Azsuna", 7558: "Valsharah", 7503: "Highmountain", 7541: "Stormheim", 7637: "Suramar"}
# numbers of a zone's own, so that zones made side by side never take the same one
HAND_GUID = {z: (5716200 + 700 * n, 5716899 + 700 * n if n < 4 else 5719999) for n, z in enumerate(ORDER)}
VARIANT = {z: (447200 + 560 * n, 447759 + 560 * n) for n, z in enumerate(ORDER)}


def path(kind, zone, ext):
    return os.path.join(DIR, "%s_%d.%s" % (kind, zone, ext))


def files(kind, ext):
    """[(zone, path)] of the files there are, in release order."""
    return [(z, path(kind, z, ext)) for z in ORDER if os.path.exists(path(kind, z, ext))]


def load(p):
    with open(p, encoding="utf-8") as fh:
        return json.load(fh)


def jsons(kind):
    """{zone: content}"""
    return {z: load(p) for z, p in files(kind, "json")}


def join(kind):
    """All zones' entries of a flat file as one dict; two zones with the same key must say the same."""
    out = {}
    for z, d in jsons(kind).items():
        for k, v in d.items():
            if k.startswith("_"):
                continue
            assert out.get(k, v) == v, "%s_%d.json: %s is in another zone's file with another value" % (kind, z, k)
            out[k] = v
    return out


def module(kind, zone):
    """The names a zone's Python file defines."""
    return runpy.run_path(path(kind, zone, "py"))


def merge(a, b, where=""):
    """Deep union of two JSON values: dicts by key, lists one after the other."""
    if isinstance(a, dict) and isinstance(b, dict):
        out = dict(a)
        for k, v in b.items():
            out[k] = merge(a[k], v, where + "/" + k) if k in a else v
        return out
    if isinstance(a, list) and isinstance(b, list):
        return a + [x for x in b if x not in a]
    assert a == b or where.endswith("_note"), "two zones differ at %s: %r, %r" % (where, a, b)
    return a


def scripts(out):
    """All scripts_<zone>.json as the one file Pandaria's tools read; written only when it changes."""
    data = {}
    for _z, d in jsons("scripts").items():
        data = merge(data, d) if data else d
    text = json.dumps(data, indent=1, sort_keys=True, ensure_ascii=False) + "\n"
    for _n in range(20):                     # several tools may start at the same moment and all find it missing
        if os.path.exists(out):
            with open(out, encoding="utf-8") as fh:
                if fh.read() == text:
                    return out
        tmp = "%s.%d" % (out, os.getpid())
        with open(tmp, "w", encoding="utf-8", newline="\n") as fh:
            fh.write(text)
        try:
            os.replace(tmp, out)
            return out
        except PermissionError:              # another one has it open right now
            os.remove(tmp)
            time.sleep(0.1)
    raise SystemExit("cannot write %s" % out)
