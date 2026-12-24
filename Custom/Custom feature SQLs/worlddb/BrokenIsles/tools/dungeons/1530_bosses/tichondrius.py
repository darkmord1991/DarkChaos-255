"""Tichondrius (103685): what the tools have to know besides boss_tichondrius_dc.cpp."""
SUMMONED = (104326, 108591, 108593, 108625, 108739, 108934)

WORN = {206462: "Essence of Night: lies where a bat died until somebody takes it",
        216026: "Nether Zone: lies where a Volatile Wound ran out, 30 seconds",
        216723: "Ring of Shadows: goes along with the watcher (aura 395)"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
_ENEMY = {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}
_DUMMY = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}
_ALL = {"all_difficulties": True}
SPELL_FIX = {
    206480: dict(_ALL, why="Carrion Plague: aura 227 with the damage in it; as a periodic damage the amount is brought down like the others",
                 effects={1: {"EffectAura": 3, "EffectTriggerSpell": 0}}),
    206311: dict(_ALL, why="Illusionary Night on the players: only its picture, never Legion's phase (aura 261 with phase 0)",
                 effects={0: dict(_DUMMY, **_SELF)}),
    212794: dict(_ALL, why="Brand of Argus: the script looks who stands near, the aura is its look",
                 effects={0: dict(_DUMMY, **_ENEMY), 1: _ENEMY}),
    212795: dict(_ALL, why="Brand of Argus, the blow: a helper casts it on itself for the picture, the script takes the amount", effects={0: _SELF}),
    216041: dict(_ALL, why="Burning Soul, the blow: the same", effects={0: _SELF}),
    216040: dict(_ALL, why="Burning Soul: the script picks one healer and drains the mana", effects={0: _ENEMY, 1: _ENEMY, 2: None},
                 SpellMisc={"RangeIndex": 181}),        # 200 yards; its own is "self only"
    215988: dict(_ALL, why="Carrion Nightmare: the script picks who stands in the line (target 129)", effects={0: _SELF, 1: _SELF}),
    215668: dict(_ALL, why="Fel Spire: only its look, the script makes the spire (aura 428 does not exist)", effects={0: _DUMMY, 1: None}),
}

TEMPLATE = {
    108593: {"faction": (16, "Sightless Watcher: 35 in the dump, it fights")},
    108625: {"flags_extra": (0, "Fel Spire: with the trigger flag players do not see it")},
}
LEFT_OUT = {}
HAND = []

RAID_STATES = (206311, 206466, 206480, 208230, 212794, 213534, 215413, 215879, 215988, 216024, 216027, 216040, 216726)
ADD_SHARE = {108934: (4, "Tainted Blood: three every 25 seconds"),
             104326: (3, "Phantasmal Bloodfang: ten in the thirty seconds of a night (a raid of ten)"),
             108591: (10, "Felsworn Spellguard: two every 52 seconds"),
             108593: (12, "Sightless Watcher: one every 52 seconds after the second night")}
SECONDS = 340

BOT_NOTES = """Tichondrius: he waits until he is attacked (his servants stand around him, clear them first); a raid of bots alone starts after 30 s near him.
Raid spread 15 to 25 yards around him, tank swap at 2 stacks of Feast of Blood, the other tank or the damage dealers kill the three Tainted Bloods.
Nothing to interrupt; dispel Burning Soul (magic) with nobody within 8 yards.
At 2:05 and 4:37 he is gone for 30 s: kill the bats, step out of the shadow's line. 24 s after each night two guards come, after the second a watcher too.
Bots do not hide from the Echoes (every 65 s, 8 s long): 2 % of their health per half second, healers have to be ready.
What kills a raid of bots: the plague together with the Echoes; at most a quarter of them has the plague at once.
Enrage 8:43, heroic 7:43, half as long again for bots.
The way: up the Nightspire; the hall at (241, 3399, 172), doors shut during the fight."""
