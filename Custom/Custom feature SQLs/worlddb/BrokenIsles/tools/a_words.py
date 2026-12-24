#!/usr/bin/env python3
"""Legion Assaults: the language of the zone files a_<zone>.py. No work here, only shapes. (Idea and verbs from q_common.py.)"""
PAST = {"Slay": "slain", "Destroy": "destroyed", "Break": "broken", "Take": "taken", "Open": "opened", "Collapse": "collapsed", "Close": "closed",
        "Revive": "revived", "Collect": "collected", "Smash": "smashed", "Free": "freed", "Burn": "burned", "Crush": "crushed", "Defeat": "defeated",
        "Shatter": "shattered", "Cut": "cut", "Topple": "toppled", "Recover": "recovered", "Erase": "erased", "Heal": "healed", "Purge": "purged"}


def who(name, base, display=None, scale=1.0, arms=True, kit=None, casts=(), drop=(), type=None):
    """an enemy or helper: our name for it, the staged creature that lends spells and look; display/scale: another look; arms=False: no weapons;
    casts = more spells: (first from, to, then from, to in seconds, spell, target 1 self 2 victim 5 anybody, words); drop: spells of the base we
    do not want; type: of the creature, without it demons stay demons and people of the Legion become demons"""
    return dict(name=name, base=base, display=display, scale=scale, arms=arms, kit=kit, casts=casts, drop=drop, type=type)


def kill(n, verb, what, entries, **o):
    """n of these in any mix; entries = {cast key: how many stand there}. big: elites, minus: little health, still: things that only stand.
    at = another cast key (its places) or (x, y, z, radius): places made round a point"""
    return dict(o, kind="kill", n=n, verb=verb, what=what, entries=entries)


def one(entry, **o):
    """one enemy with a name; at = (x, y, z) if Legion's data has no spawn"""
    return dict(o, kind="one", n=1, entries={entry: 1})


def use(n, verb, what, look, copies, **o):
    """n objects to click: look = (name, display, size)"""
    return dict(o, kind="use", n=n, verb=verb, what=what, look=look, entries={0: copies})


def talk(n, verb, what, entries, **o):
    """n friendly ones to speak to; say = what they answer; emote=True: a beast, say = what it does, %s is its name"""
    return dict(o, kind="talk", n=n, verb=verb, what=what, entries=entries)


def field(i, title, place, offer, reward, progress, *goals):
    return dict(id=i, title=title, place=place, offer=offer, reward=reward, progress=progress, goals=list(goals), kind="field")


def elite(i, title, place, entry, offer, reward, **o):
    return dict(id=i, title=title, place=place, offer=offer, reward=reward, progress="It is still out there. Do not go alone.",
                goals=[one(entry, tier="danger", **o)], kind="elite")


def wrapper(i, title, offer, reward, progress, gear):
    return dict(id=i, title=title, offer=offer, reward=reward, progress=progress, gear=gear, goals=[], kind="wrapper")


def battle(i, title, place, at, gear, offer, reward, progress, **o):
    return dict(o, id=i, title=title, place=place, at=at, gear=gear, offer=offer, reward=reward, progress=progress, goals=[], kind="battle")
