#!/usr/bin/env python3
"""Broken Isles port: the helpers of the hand-made repairs, zones/fixes_<zone>.py (loaded by legion_fixes.py).

A repair file starts with
    from legion_fix_tools import *  # noqa: F401,F403
    COND, SPAWN, GO_SPAWN, _place = tables(<zone>)
and fills the repair tables of Pandaria's importer (G.SMART_MORE, G.SMART_ADD, ...; their shapes are described in
gen_pandaria_import.py, where they are declared). Tables whose key is a creature or an object count wherever it is written:
the first zone in release order that spawns it writes it.

Guids of hand-made spawns: legion_zones.HAND_GUID gives each zone its own, one row of numbers for creatures and one for
objects (5,716,000-5,716,199 are the spirit healers).
"""
import gen_pandaria_import as G
import legion_zones as LZ
import pandaria_common as PC

__all__ = ["G", "PC", "Q", "PROGRESS", "ITEM", "TRIGGER", "ATTACKABLE", "AZSUNA", "VALSHARAH", "HIGHMOUNTAIN", "STORMHEIM", "SURAMAR",
           "LEVEL", "_sr", "_near", "_option_rows", "_credit", "_chain", "_visible", "_summoned", "_instead_of_spawn", "tables"]
_sr, _near, _option_rows = G._sr, G._near, G._option_rows
Q, PROGRESS, ITEM = 9, 48, 2            # condition types: quest taken, (quest, goal slot, exact count), item carried
TRIGGER = 128                           # flags_extra: only game masters see it
ATTACKABLE = 0x8000
AZSUNA, VALSHARAH, HIGHMOUNTAIN, STORMHEIM, SURAMAR = LZ.ORDER
LEVEL = ("minlevel", "maxlevel")


def _credit(npc, event, ep, entry, what, tgt=7, tp=(), flags=0):
    return _sr(0, event, 33, "%s - Quest Credit '%s'" % (npc, what), ep=ep, ap=(entry,), tgt=tgt, tp=tp, flags=flags)


def _chain(*rows):
    """Rows of one event: the first keeps its event, every further one is linked to the row before it."""
    out = []
    for n, r in enumerate(rows):
        r = dict(r, id=n, link=n + 1 if n + 1 < len(rows) else 0)
        if n:
            r["event_type"] = 61
            for k in [k for k in r if k.startswith("event_param")]:
                r.pop(k)
        out.append(r)
    return out


def _visible(kind, entry, quest, name):
    """The spawn is only shown while the quest is taken (conditions of source type 30: 0 creature, 1 object)."""
    return [30, kind, entry, 0, 0, Q, 0, quest, 0, 0, 0, 0, 0, "", "%s - only visible while quest %d is taken (DC)" % (name, quest)]


def _summoned(zone, entries):
    PC.EXTRA_TEMPLATES.setdefault(zone, {}).update(entries)


def _instead_of_spawn(zone, entries):
    """A quest enemy that Legion shows in a phase of its own: no fixed spawn, the quest's script brings it."""
    PC.SKIP_SPAWN_ENTRIES_ZONE.setdefault(zone, {}).update(entries)
    _summoned(zone, entries)


def tables(zone):
    """The zone's own condition list, creature list and object list, and place(list, entry, area, (x, y, z, o), quest, why),
    which puts a spawn into one of the two and returns its guid."""
    cond, spawn, go = (t.setdefault(zone, []) for t in (G.COND_EXTRA, G.HAND_SPAWNS, G.HAND_GO_SPAWNS))
    lo, hi = LZ.HAND_GUID[zone]

    def place(where, entry, area, at, quest, why, secs=30):
        guid = lo + len(where)
        assert guid <= hi, "zone %d: no hand guid left" % zone
        where.append(dict(guid=guid, id=entry, area=area, at=at, secs=secs, quest=quest, why=why))
        return guid

    return cond, spawn, go, place
