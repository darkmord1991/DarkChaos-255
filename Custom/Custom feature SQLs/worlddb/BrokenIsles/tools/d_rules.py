#!/usr/bin/env python3
"""Broken Isles five-mans: levels, health and damage of an instance's creatures. d_setup.py puts them into the importer.

LEVELS   lo..hi is the instance's band on normal (d_setup.INFO). Normal enemies hi-3..hi-2, elites hi-2..hi-1, rares hi-1, bosses hi
         (never above 255). Heroic and Mythic lift them to 253 / 254 / 255 through dc_dungeon_mythic_profile (d_instance.py).
HEALTH   Legion's Health_mod x HP_K = how many times a player's health (pandaria_band.player_hp). Pandaria's five-mans were built with
         0.76 and their bosses then lasted 19 seconds with five bots; file 37 doubled them. So HP_K is 1.5 from the start. It is the same
         for trash: an elite of 5 gets 7.5 times a player's health, where the zones' rule gives 8.
DAMAGE   share of a player's health per swing: bosses 10.8 %, rares 9 %, elites 7.3 %, normal enemies 3.5 % (Pandaria's five-mans).
FILE     BOSSES {entry: name}; HEALTH {entry: (Health_mod to use instead, why)}; FIGHTS {entry}: creatures that a script makes attackable
         although their flags say they are not; LEVELLED {entry}: helpers that cast damage, they take the boss's level.
"""
HP_K = 1.5
SWING = {"boss": 0.108, 2: 0.09, 4: 0.09, 1: 0.073, 0: 0.035}


class OneTier(dict):
    """An instance has one tier: every area is tier 0."""

    def get(self, _area, _default=None):
        return 0


def apply(S, LS):
    PB, data = LS.PB, S.data
    bosses, health = set(data.get("BOSSES", {})), data.get("HEALTH", {})
    fights = set(data.get("FIGHTS", ())) | bosses
    helpers = set(data.get("LEVELLED", ()))
    hi = min(S.hi, 255)
    PB.BAND, PB.TIER_BASE, PB.AREA_TIER, PB.WORLD_BOSS = {S.zone: (S.lo, S.hi)}, {S.zone: (S.lo,)}, {S.zone: OneTier()}, {}

    def creature_levels(t, _zone, _tier):
        e, rank = t["entry"], t["rank"]
        if e in bosses or e in helpers:
            return hi, hi
        if t["type"] == 8 or t["maxlevel"] < 80 and e not in fights and rank == 0:
            return None
        if t["type"] == 10:
            return hi, hi
        if rank in (2, 4):
            return hi - 1, hi - 1
        if rank in (1, 3):
            return hi - 2, hi - 1
        return hi - 3, hi - 2

    def ratios(t, _lv, _exp, hm, _dm, _cls):
        e = t["entry"]
        if e not in fights and (t["type"] in (8, 10, 11, 12) or t["flags_extra"] & 128 or t["unit_flags"] & 0x2000002):
            return None
        hm = health[e][0] if e in health else hm
        return HP_K * hm, SWING["boss"] if e in bosses else SWING.get(t["rank"], SWING[0]), False

    PB.creature_levels, PB.ratios = creature_levels, ratios
