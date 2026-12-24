"""High Botanist Tel'arn (104528): what the tools have to know besides boss_high_botanist_telarn_dc.cpp."""
SUMMONED = (112973, 109038, 109041, 109075, 109804, 110125,
            109040, 109042)                             # his looks in the third and second phase (aura 56 reads their model)

WORN = {218927: "Grace of Nature: the healing pool; the Naturalist casts it too, the script takes the aura off again"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
_ENEMY = {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}
_PLACE = {"ImplicitTarget_0": 87, "ImplicitTarget_1": 0}
_NOTHING = dict(_SELF, Effect=3, EffectTriggerSpell=0, EffectMiscValue_0=0, EffectMiscValue_1=0)
_DUMMY = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}
_ALL = {"all_difficulties": True}
_BAR = dict(_ALL, why="only his cast bar: the script picks the targets when the cast is done", effects={0: _NOTHING})
_STEP = dict(_ALL, why="stepping out: the script summons the part of him, not the spell", effects={0: _NOTHING})
_CHAOS = dict(_ALL, why="Controlled Chaos: a helper casts it on itself for the picture, the script takes the amount", effects={1: _SELF})
SPELL_FIX = {
    218148: _BAR, 218424: _BAR, 218438: _BAR, 218807: _BAR, 219049: _BAR,
    216830: _STEP, 216877: _STEP,
    218463: _CHAOS, 218466: _CHAOS, 218470: _CHAOS,
    218152: dict(_ALL, why="Solar Collapse, one sun: falls in a second from twenty yards above (40 yards : Speed) and bursts there (218155)", effects={0: _PLACE},
                 SpellMisc={"Speed": 2}),
    218155: dict(_ALL, why="Solar Collapse, the explosion: only a place, the script takes the amount", effects={0: _PLACE}),
    218304: dict(_ALL, why="Parasitic Fetter: aura 227 with the damage in it; as a periodic damage the amount is brought down like the others",
                 effects={1: {"EffectAura": 3, "EffectTriggerSpell": 0}}),
    219340: dict(_ALL, why="Parasitic Fetter, the roots: a periodic trigger without a spell writes an error with every tick", effects={0: None}),
    218342: dict(_ALL, why="Parasitic Fixate: only its picture over the player (auras 128 and 296 would hand the player over)",
                 effects={0: dict(_DUMMY, **_ENEMY), 1: None, 2: None}),
    219248: dict(_ALL, why="Rampant Growth: the size is the fourth effect, it goes where the empty third one was",
                 effects={1: None, 2: {"EffectAura": 61, "EffectBasePoints": 15}}),
    218809: dict(_ALL, why="Call of Night: the script looks who stands near, the aura is its look", effects={0: dict(_DUMMY, **_ENEMY)}),
    218838: dict(_ALL, why="Arcane Eclipse: a helper casts it for the picture at its feet, the script takes the amount",
                 effects={0: {"ImplicitTarget_0": 18, "ImplicitTarget_1": 0}}),
    218780: dict(_ALL, why="Plasma Explosion: a helper shows it, the script takes the amount and gives the aura; marked as harmful (0x04000000)",
                 effects={0: _SELF, 1: _SELF}, SpellMisc={"Attributes_0": 159383552 | 0x04000000}),
    219233: dict(_ALL, why="Toxic Spores, the missile: only its look, the script lays the spores", effects={0: dict(_NOTHING, **_PLACE), 1: None}),
}

_FOE = {"faction": (16, "one of the three Tel'arns: 35 in the dump, players fight it")}
TEMPLATE = {109038: _FOE, 109041: _FOE}
LEFT_OUT = {}
# The nine who feed the orb in the middle of his room. dungeons/1530.py leaves them out as summons of the fight; Legion's script sets
# them there once, before the pull, so here they are normal spawns that stay dead.
HAND = [("creature", dict(id=112973, x=x, y=y, z=125.40, o=o)) for x, y, o in (
    (651.15, 2788.29, 2.74), (653.66, 2795.79, 3.21), (635.13, 2776.43, 1.50), (632.93, 2809.71, 5.01), (627.40, 2777.16, 1.09),
    (625.17, 2808.27, 5.46), (623.03, 2783.73, 0.68), (621.46, 2801.45, 5.91), (649.50, 2802.33, 3.67))]

RAID_STATES = (218304, 218342, 218503, 218780, 218809, 218821, 219235, 219340)
ADD_SHARE = {109075: (8, "Parasitic Lasher: one to eight at a time, each that is not killed comes back as two"),
             109804: (5, "Plasma Sphere: three every 40 seconds, burns down by itself in 12 seconds"),
             109038: (330, "Solarist Tel'arn: has the boss's health, the script sets it"),
             109041: (330, "Naturalist Tel'arn: has the boss's health, the script sets it")}
SECONDS = 330

BOT_NOTES = """Tel'arn: kill the nine weavers in the middle of the room (636, 2793, 125) first, they are caster elites; he stands behind them at (678, 2757).
Fight between him and the orb. Tank swap at 5 marks of Recursive Strikes (every 8 s); the other tank takes the Solarist at 75 %, the Naturalist at 50 %.
All three have the same health: hit two or three at once.
Nothing to interrupt. Dispel Parasitic Fetter (magic), then kill the lashers before they reach anybody.
Plasma Spheres: a raid of bots can leave them alone, they burn down by themselves (three times 10 % at most).
Grace of Nature: with mostly bots the pool heals 3 % in all, nobody has to move the bosses.
Call of Night: bots do not look for company, they take 1 % a second beside a marked one who stands wrong.
What kills a raid of bots: explosions of Controlled Chaos and the spheres together (up to half of the health within ten seconds) in the last phase.
Enrage 15 minutes, half as long again for bots.
The way: the terrace off the courtyard; both doors, (611, 2762) and (675, 2829), shut during the fight."""
