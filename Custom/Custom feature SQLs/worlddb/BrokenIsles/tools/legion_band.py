#!/usr/bin/env python3
"""Broken Isles level bands 230-255: the values Pandaria's band module (pandaria_band.py) is run with.

The rules stay Pandaria's: the level comes from WHERE a creature lives (its subzone's place in the story), not from its
Legion level, which scales with the player and says nothing.

TIERS    TIER_BASE per zone; tier i covers TIER_BASE[i] .. TIER_BASE[i + 1] - 1. AREA_TIER: subzone -> tier, by hand in
         zones/tiers_<zone>.py from the order of Blizzard's quest lines (wago QuestLineXQuest) and the quest XP per tier.
LEVELS   255 is the highest level the core knows (Creature.cpp clips there), so every level is cut at 255: at the top tier
         normals are 251-253, elites 252-254, bosses 255.
HEALTH   Pandaria's targets (a multiple of a player's health) x health_factor(level): 1.0 at 230, 1.09 at 234, 1.69 at 255
         (owner, 2026-12-23: "build the zones with the extra monster health"). Damage grows faster than health above 230,
         and without it a fight at 255 would last 0.59 of one at 230. HIT is the melee column of the balance reference
         (dc_balance_reference, foundations/sql/01, item level 805 at 255): after a change there, copy it again.
         HEALTH_FIXES of a zone are final values: multiply by health_factor(level) by hand. Damage is not changed.
GEAR     green 610 + 3 per level (730 at 230, 805 at 255), as the ladder of 190-230 goes on.
"""
import legion_zones as LZ

TIER_BASE = {
    7334: (230, 232),               # Azsuna 230-234
    7558: (234, 236),               # Val'sharah 234-238
    7503: (238, 241),               # Highmountain 238-244
    7541: (244, 246),               # Stormheim 244-248
    7637: (248, 250, 252),          # Suramar 248-255
}
ENDGAME_BASE, ENDGAME_HIGH, WORLD_BOSS_LEVEL, TOP = 253, 255, 255, 255
AREA_TIER = {z: LZ.module("tiers", z)["AREA_TIER"] for z, _p in LZ.files("tiers", "py")}
WORLD_BOSS = {}
BANDS = (230, 235, 240, 245, 250, 255)
HIT = (                             # melee hit against level 80, levels 230 .. 255
    53.0536, 54.4535, 55.8917, 57.3692, 58.8872, 60.4467, 62.049, 63.6953, 65.3866, 67.1244, 68.9099, 70.7444,
    72.6293, 74.5661, 76.556, 78.6007, 80.7016, 82.8604, 85.0786, 87.3579, 89.6999, 92.1065, 94.5795, 97.1206,
    99.7318, 102.4151,
)


def health_factor(level):
    """What keeps the length of a fight at the one of level 230."""
    k = min(max(level, 230), 255)
    return HIT[k - 230] / HIT[0] * (13134 + 150 * 515) / (13134 + (k - 80) * 515)


def apply(PB):
    """Put the values above into the imported pandaria_band module and cut its levels at 255."""
    pc = PB.pc
    PB.BAND = {z: (lo, hi) for z, _n, _d, lo, hi in pc.ZONES}
    PB.TIER_BASE, PB.AREA_TIER, PB.WORLD_BOSS = TIER_BASE, AREA_TIER, WORLD_BOSS
    PB.ENDGAME_BASE, PB.ENDGAME_HIGH, PB.WORLD_BOSS_LEVEL = ENDGAME_BASE, ENDGAME_HIGH, WORLD_BOSS_LEVEL
    PB.ARRIVAL_LEVEL = 230
    PB.BANDS = BANDS
    PB.GREEN = {b: 610 + 3 * (b - 190) for b in BANDS}
    PB.LADDER_REF = {b: 880000 + b for b in BANDS}
    PB.EPIC_REF = {b: 880500 + b for b in BANDS}
    PB.LEGION_TOP = 0                # every tier takes the Kul Tiran profession set (no rank 14)
    PB.DISENCHANT = {b: (3623, 3624, 3625, 825) for b in BANDS}
    levels = PB.creature_levels

    def creature_levels(t, zone, tier):
        lv = levels(t, zone, tier)
        if lv is None or lv[1] <= TOP:
            return lv
        return max(1, lv[0] - (lv[1] - TOP)) if lv[0] != lv[1] else TOP, TOP

    PB.creature_levels = creature_levels
    if getattr(PB, "legion_health", False):
        return                       # the factor goes on once
    PB.legion_health, plain = True, PB.modifiers

    def modifiers(level, unit_class, hp_ratio, dmg_ratio, cls):
        return plain(level, unit_class, hp_ratio * health_factor(level), dmg_ratio, cls)

    PB.modifiers = modifiers
