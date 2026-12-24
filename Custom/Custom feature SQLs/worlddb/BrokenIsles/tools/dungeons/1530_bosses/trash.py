"""The trash of the ways to the Anomaly and to Trilliax, trash_the_nighthold_dc.cpp: what the tools have to know.
Sludgerax (112255) is in boss_trilliax_dc.cpp and data_trilliax.py."""

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
_NOTHING = dict(_SELF, Effect=3, EffectTriggerSpell=0)
_DOOR = {"why": "Torm hits the door: at the place the script names (target 46 needs a condition)", "all_difficulties": True,
         "effects": {0: {"Effect": 3, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}}
SPELL_FIX = {
    230873: _DOOR, 230880: _DOOR,
    230438: {"why": "Devastating Strike: the script shares the damage and pushes; the number stays in the row", "all_difficulties": True,
             "effects": {0: {"Effect": 3, "ImplicitTarget_0": 24, "ImplicitTarget_1": 0}, 1: None}},
    231086: {"why": "Boulder Strike: only the boulder, the script does the blow when it lands", "all_difficulties": True,
             "effects": {0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 53, "ImplicitTarget_1": 0}}},
    231124: {"why": "Boulder Strike, the blow: percent of health (effect 165) by the script", "all_difficulties": True,
             "effects": {0: {"Effect": 3, "EffectBasePoints": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}},
    230482: {"why": "Rumbling Blow: 100 yards in the data, 8 by the script; the number stays in the row", "all_difficulties": True,
             "effects": {0: None, 1: {"Effect": 3, "ImplicitTarget_0": 18, "ImplicitTarget_1": 0}, 2: None}},
    221172: {"why": "Scatter: the script does the shared second blow", "all_difficulties": True, "effects": {1: None}},
    221164: {"why": "Fulminate: the script does the damage, it spares bots; the number stays in the row", "all_difficulties": True,
             "effects": {0: {"Effect": 3}, 1: None}},
    221153: {"why": "Beam: a line (target 129) does not exist in 3.3.5; the number stays in the row", "all_difficulties": True,
             "effects": {0: _NOTHING}},
    205647: {"why": "Shield: 200% parry would make it untouchable from the front; the script takes three quarters of the damage", "all_difficulties": True,
             "effects": {2: None}},
    221160: {"why": "Compress the Void: the script pulls; the forced cast would fire Pulsauron's beam", "all_difficulties": True,
             "effects": {0: _NOTHING, 1: None, 2: None}},
    223539: {"why": "Vile Sludge: a screen effect 3.3.5 does not have", "all_difficulties": True, "effects": {1: None}},
    # Legion says with a condition who is meant (targets 7, 8, 38 "by entry"); without one everybody is
    225583: {"why": "Arcanic Release (112595): every marked player would hurt and stun all around it, ten bots at a time; here each only itself, 3 s, not 8",
             "all_difficulties": True, "effects": {0: _SELF, 1: _SELF}, "SpellMisc": {"DurationIndex": 27}},
    225509: {"why": "Hungering Frenzy (113321): bites in front of it, once a second", "all_difficulties": True, "effects": {0: _SELF}},
    223601: {"why": "Slime Pool: the script lays the pool", "all_difficulties": True,
             "effects": {0: dict(_NOTHING, EffectMiscValue_0=0, EffectMiscValue_1=0)}},
}

_FOE = {"faction": (16, "an enemy: the dump holds faction 35")}
# Ariadne and her soul stalkers as well. The Searing Infernal (111210) stays a friend: it hangs in the air beside the jump to the walkway.
TEMPLATE = {e: _FOE for e in (115914, 111071, 111081, 112251, 113512, 115847, 115850)}

LEFT_OUT = {("creature", 111073): "Pulsauron's second body, which only carries the shield: the script puts the shield on 111071"}

RAID_STATES = (223539,)
# In the ratio of their health in Legion to that of the bosses
ADD_SHARE = {115914: (90, "Torm the Brute, alone with two Fulminants"), 112255: (50, "Sludgerax, alone, before Trilliax"),
             111081: (25, "Fulminant, one to three in a pack"), 111071: (20, "Pulsauron, never moves"),
             111075: (12, "Chaotoid, one to three in a pack"),
             112251: (6, "Putrid Sludge, eight in Trilliax's room"), 113512: (6, "Putrid Sludge, in groups on the way")}

BOT_NOTES = """The way to the Anomaly: Chaotoids and a Pulsauron at (15, 3368, -239), then (73, 3309, -223) and (87, 3267, -225), Torm at (121, 3262, -226) before the
Nightwell Door, which opens when he is dead; behind it Pulsaurons at (188, 3163, -237) and (202, 3206, -237) with Fulminants and Chaotoids.
The way to Trilliax: (326, 3208, -237) and (353, 3178, -237), then the slimes 113512 from (353, 3256, -226) to (409, 3218, -226).
Torm: his strike is shared by everybody in the 14 yards before him (at least three should stand there); the boulder takes a quarter of a bot's health.
Kick: only Slop Burst (slimes). Legion's data forbids it for Fulminate (Fulminant at 100 energy, 5 s cast, 15 yards) and Release the Void (Chaotoid)."""
