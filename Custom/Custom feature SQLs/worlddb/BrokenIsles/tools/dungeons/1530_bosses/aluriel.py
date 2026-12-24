"""Spellblade Aluriel (104881), boss_spellblade_aluriel_dc.cpp: what the tools have to know. Plain names, as BOSS_BRIEF.md says.

THE ROUND BEFORE THE PULL: not used. She stands at her spawn (383.9, 3200.3, 142.1, 5.47). Legion's round is Reforged's
waypoint_data_script 9100417, 13 points once around the courtyard: (341.8, 3253.5) (353.0, 3235.4) (372.5, 3212.6) (394.0, 3200.2)
(419.1, 3201.7) (433.7, 3218.3) (437.6, 3239.1) (428.5, 3259.8) (410.3, 3277.7) (390.6, 3291.3) (367.5, 3292.4) (351.2, 3278.8)
(342.7, 3257.7), all at z 142.0. It passes 9 yards from the teleporter of the Nightspire (356.4, 3284.6) and 25 yards from the pack at
(403, 3176): a raid of bots would meet her in the middle of another fight. The script does nothing to her before the pull, so a data
path (creature_addon) can be given to her later without a change of the C++."""

SUMMONED = (107237, 107285, 107287, 107592, 107510, 107980,     # the enchantments, ice shards, arcane orb, her image
            108467, 107699)                                     # her looks of the fire and arcane phase (aura 56 reads their model)

WORN = {212734: "Pool of Frost", 213276: "Burning Ground", 213328: "Arcane Fog", 213377: "the mark where an orb will come down",
        213083: "the dome of the Frozen Tempest, worn by the Icy Enchantment that channels it"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_NOTHING = dict(_SELF, Effect=3, EffectTriggerSpell=0)
_DUMMY_AURA = {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectBasePoints": 0}
_BAR = "only her cast bar: the script picks the targets when the cast is done"
_PHASE = "the script runs the time of the phase, the spell must not burn her power"
_BURST = "500 yards: every player of the raid's map; 100 reach over the courtyard"
SPELL_FIX = {
    213864: {"why": _PHASE, "effects": {2: None}}, 213867: {"why": _PHASE, "effects": {2: None}},
    213869: {"why": _PHASE, "effects": {2: None}},
    212492: {"why": "the script deals the blows (cone 104, two targets, shared damage)", "effects": {0: _DUMMY_AURA}},
    212530: {"why": _BAR, "effects": {0: _NOTHING, 1: None}}, 212735: {"why": _BAR, "effects": {0: _SELF}},
    213853: {"why": _BAR, "effects": {0: _SELF}}, 213182: {"why": _BAR, "effects": {0: _NOTHING}},
    213275: {"why": _BAR, "effects": {0: _SELF}}, 213567: {"why": _BAR, "effects": {0: _SELF}},
    213852: {"why": _BAR, "effects": {0: _NOTHING}}, 213390: {"why": _BAR, "effects": {0: _SELF, 2: None}},
    213564: {"why": _BAR, "effects": {0: _SELF}},
    212587: {"why": "ticks as a player's cast on his own raid; the script deals them", "effects": {0: _DUMMY_AURA, 1: None}},
    213519: {"why": "only the look of the orb: its zone deals the damage and spares bots", "effects": {0: _DUMMY_AURA}},
    213328: {"why": "the transform (64367) would hide the mark that wears the fog", "effects": {2: None}},
    213807: {"why": _BURST, "all_difficulties": True, "effects": {0: {"EffectRadiusIndex_1": 12}}},
    213761: {"why": _BURST, "all_difficulties": True, "effects": {0: {"EffectRadiusIndex_1": 12}}},
    213809: {"why": _BURST, "all_difficulties": True, "effects": {0: {"EffectRadiusIndex_1": 12}}},
    216256: {"why": "+200% for each brother near by: one Pyroblast would kill; 25% and 50% faster",
             "effects": {0: {"EffectBasePoints": 25}, 2: {"EffectBasePoints": 50}}},
}

_FOE = {"faction": (16, "an enemy: the dump holds faction 35")}
TEMPLATE = {e: _FOE for e in (107237, 107285, 107287, 107592)}
TEMPLATE[107510] = {"flags_extra": (0x200, "the script lets it rise and dive: without NO_MOVE_FLAGS_UPDATE the core takes the floating off at its first step")}

RAID_STATES = (212531, 212587, 212647, 213148, 213166, 213504, 213621, 213622, 215458)

SECONDS = {104881: (330, "two to four enchantments of every phase come on top")}
ADD_SHARE = {107237: (12, "two to four at a time beside her"), 107285: (12, "two to four at a time beside her"),
             107287: (12, "on heroic all of them have to die within 30 seconds"),
             107592: (3, "a player lies caught in it for ten seconds at most")}

BOT_NOTES = """The raid fights where she stands, (383, 3200, 142); the courtyard is flat, 47 yards round (391, 3246).
Tanks change after every Annihilate (every 45 seconds, debuff 90 seconds): RelieveTank does it for bots.
Interrupt: only Pyroblast of the Fiery Enchantments (heroic). Kill order: enchantments first, always.
Marks of Frost of two bots pass on by themselves after ten seconds, with a blow of 6 percent on everybody.
What kills bots: enchantments left alive over two phases (each bursts for 1.5 to 2 percent every three seconds on everybody),
the Searing Brand (a fifth at once, then 4 percent every two seconds) on two to five of them.
Arcane: orbs fall 9 to 15 yards beside a player, away from her. Fog and orbs take 5 percent a second off a bot.
The way: from the gate (549, 3208) or the courtyard's teleporter into the palace; she needs Trilliax dead."""
