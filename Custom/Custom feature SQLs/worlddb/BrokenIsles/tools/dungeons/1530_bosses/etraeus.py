"""Star Augur Etraeus (103758), boss_star_augur_etraeus_dc.cpp: what the tools have to know. Plain names, as BOSS_BRIEF.md says.

The balls of his ejections are marks of the script with the look of 205563; creature 103790 is not summoned."""

SUMMONED = (104880, 104688)                 # Thing That Should Not Be, Voidling

WORN = {169040: "a pool of Felflame, 3 yards: his own spell 206399 has a visual without any event, so it would show nothing"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_NOTHING = dict(_SELF, Effect=3, EffectAura=0, EffectTriggerSpell=0)
_DUMMY_AURA = {"EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectBasePoints": 0, "EffectMiscValue_0": 0,
               "EffectMiscValue_1": 0}
_ONE = {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_FALLS = {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}
_BAR = "only the cast bar and the nova's look; the script deals the damage and reads the amount from the dummy (LegionAmount)"
_METEOR = "only the look of what comes down in one second from 40 yards above (MarkTarget): Speed is the time of flight in seconds"
_SIGN = "aura 395 does not exist: the sign is a mark with its look, the script checks who meets whom"
SPELL_FIX = {
    205554: {"why": "only the missile: the script sets the ball", "effects": {0: dict(_ONE, Effect=3, EffectTriggerSpell=0)}},
    206921: {"why": "hits its target only; the script hurts those within 6 yards and spares bots", "all_difficulties": True,
             "effects": {0: _ONE}},
    206949: {"why": _BAR + ": the amount is in 206953", "effects": {0: _NOTHING}},
    206517: {"why": _BAR, "all_difficulties": True, "effects": {0: _NOTHING, 1: None, 2: None}},
    207439: {"why": _BAR, "all_difficulties": True, "effects": {0: _NOTHING}},
    207720: {"why": _BAR + "; the fear is stock 19408, only for players who look", "all_difficulties": True,
             "effects": {0: _NOTHING, 1: None, 2: None}},
    222761: {"why": "300 yards: the script kills those on the platform", "effects": {0: _NOTHING}},
    205408: {"why": "only the cast bar: the script picks the pairs", "effects": {0: _NOTHING}},
    207831: {"why": "+200% damage taken for two minutes would end the fight: 30% (the script holds it for 20 seconds)",
             "effects": {1: {"EffectBasePoints": 30}}},
    206585: {"why": "aura 395 does not exist: the script looks who stands near", "effects": {0: _DUMMY_AURA}},
    206628: {"why": _METEOR, "effects": {0: _FALLS, 1: None}, "SpellMisc": {"Speed": 1}},
    208426: {"why": _METEOR, "effects": {0: _FALLS}, "SpellMisc": {"Speed": 1}},
    207768: {"why": _METEOR, "effects": {0: _FALLS}, "SpellMisc": {"Speed": 1}},
    207813: {"why": "the script summons the Thing", "effects": {1: None}},
    214486: {"why": "the script gives the debuff when the bolt hits", "effects": {1: None}},
    169040: {"why": "only the look of a pool", "all_difficulties": True, "effects": {0: None}},
    205429: {"why": _SIGN, "effects": {0: _DUMMY_AURA}}, 205445: {"why": _SIGN, "effects": {0: _DUMMY_AURA}},
    216344: {"why": _SIGN, "effects": {0: _DUMMY_AURA}}, 216345: {"why": _SIGN, "effects": {0: _DUMMY_AURA}},
}

_FOE = {"faction": (16, "an enemy: the dump holds faction 35")}
TEMPLATE = {104880: _FOE, 104688: _FOE}

RAID_STATES = (205984, 206464, 206936, 206585, 206589, 206603, 206388, 205649, 206398, 206965, 207143, 207831,
               205429, 205445, 216344, 216345)

SECONDS = {103758: (330, "nine seconds of travel between the phases; the last 30 percent have to fall in three minutes")}
ADD_SHARE = {104880: (25, "one at a time (two or three with 25); every ten seconds it gets stronger"),
             104688: (8, "one or two at a time, three waves a minute")}

BOT_NOTES = """The raid fights on his platform, 32 yards round (607, 3187, 196); the door is behind it at (587, 3167).
He is defensive: he stands with his stars until somebody attacks him. He never moves and has no melee, his bolts reach the tank anywhere.
Two tanks: RelieveTank changes them at a Gravitational Pull and, in the fel phase, at eight stacks of Felburst.
Nothing of him can be interrupted. Kill order in the last phase: Thing That Should Not Be, Voidlings, then him.
Heroic: stand together for the Frigid Nova, run to the edge for the Fel Nova. Bots do neither: they lose at most 15 percent.
What kills bots: three ejections in a row (each 12 percent, then 5 percent every two seconds), a Thing that lives longer than 30 seconds,
less than 30 percent of his health in 4.5 minutes after the last travel (Big Bang; three minutes for a raid of players)."""
