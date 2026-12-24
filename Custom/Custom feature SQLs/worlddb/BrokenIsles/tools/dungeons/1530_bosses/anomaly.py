"""Chronomatic Anomaly (104415), boss_chronomatic_anomaly_dc.cpp: what the tools have to know."""
SUMMONED = (104676, 114671)

WORN = {209881: "a bubble of slow time, on a mark that walks", 209882: "a bubble of fast time, on a mark that walks",
        212874: "a Temporal Orb, on a mark that walks"}

_ANY = {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0}
_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
_DUMMY = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}
# The number stays in the row (LegionAmount in the script), the picture comes to everybody within 100 yards
_LOOK = {"Effect": 3, "EffectRadiusIndex_1": 12}
_THROW = {"why": "Burst of Time: only the missile, the script lets it burst when it has arrived",
          "effects": {0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}}
_ENTRY = "its target (38 or 46, a creature near by) needs a condition"
SPELL_FIX = {
    207011: {"why": "the flow of time as an aura: attacks and casts (193) and the feet (33) 30% slower; the script removes the other two",
             "effects": {0: {"EffectAura": 193, "EffectBasePoints": -30},
                         1: dict(_DUMMY, **_SELF, EffectAura=33, EffectBasePoints=-30), 2: None}},
    207012: {"why": "the script removes the other two", "effects": {1: None, 2: None}},
    207013: {"why": "the flow of time as an aura: attacks and casts (193) and the feet (31) 30% faster",
             "effects": {0: {"EffectAura": 193, "EffectBasePoints": 30},
                         1: dict(_DUMMY, **_SELF, EffectAura=31, EffectBasePoints=30), 2: None}},
    206613: _THROW, 214049: _THROW, 214050: _THROW,
    206610: {"why": "Time Release: the missile to one player; the script takes the number", "all_difficulties": True, "effects": {0: _ANY}},
    206608: {"why": "Time Release: the ring at the end, the script does the damage", "all_difficulties": True, "effects": {0: {"Effect": 3}}},
    206618: {"why": "Time Bomb: the missile to one player", "all_difficulties": True, "effects": {0: _ANY}},
    206617: {"why": "Time Bomb: its script effect does nothing here", "all_difficulties": True, "effects": {1: None}},
    206615: {"why": "Time Bomb: the burst; the damage falls with the distance, so the script does it", "all_difficulties": True,
             "effects": {0: {"Effect": 3, "ImplicitTarget_0": 63, "ImplicitTarget_1": 16}, 1: None}},
    207491: {"why": "Chronometric Overload: the room, not the raid instance", "all_difficulties": True,
             "effects": {1: {"EffectRadiusIndex_1": 12}}},
    219815: {"why": _ENTRY + "; the script sends the orbs", "all_difficulties": True, "effects": {0: dict(_DUMMY, **_ANY), 1: None}},
    211927: {"why": _ENTRY + "; the script does the pulses", "all_difficulties": True, "effects": {0: dict(_DUMMY, **_ANY)}},
    219823: {"why": "Power Overwhelming: the script does the damage of a pulse, it grows and spares bots", "all_difficulties": True,
             "effects": {0: None, 1: _LOOK}},
    207228: {"why": "Warp Nightwell: the script does the damage, it grows", "all_difficulties": True, "effects": {0: None, 1: _LOOK}},
    228335: {"why": "Warp Nightwell: the script does the damage, it grows", "all_difficulties": True, "effects": {0: None, 1: _LOOK}},
    212090: {"why": "Temporal Rift: only the look", "effects": {0: None}},
    212099: {"why": "Temporal Charge: the forced cast (226845) gave Legion's extra button", "all_difficulties": True, "effects": {0: None}},
    212115: {"why": _ENTRY + "; the script takes the charge away", "all_difficulties": True, "effects": {0: _ANY, 1: None, 2: None}},
    222283: {"why": _ENTRY, "all_difficulties": True, "effects": {0: _SELF}},
}

TEMPLATE = {
    104415: {"faction": (16, "Chronomatic Anomaly: 35 in the dump")},
    104676: {"faction": (16, "Waning Time Particle: 35 in the dump, players have to kill it")},
    114671: {"faction": (16, "Fragmented Time Particle: 35 in the dump, players have to kill it")},
}

RAID_STATES = (207011, 207012, 207013, 206607, 206609, 206617, 212099)
ADD_SHARE = {104676: (20, "Waning Time Particle: one at a time, a blow on the whole raid every nine seconds"),
             114671: (7, "Fragmented Time Particle: two to four at once after every Waning one")}
SECONDS = 330

BOT_NOTES = """Chronomatic Anomaly: it stands at (232, 3157, -237) and attacks nobody by itself. The room is flat, 55 yards round the Nightwell (276, 3136).
Tank swap at 4 stacks of Chronometric Particles (RelieveTank does it for bots); at 9 a player bursts, a bot never gets more than 5.
Kick (the script lets every kick break its cast) and kill the Waning Time Particle (one per flow, 25-60 yards away); it and its fragments hit the whole raid until they are dead.
Heal Time Release away: it absorbs an eighth (heroic a sixth) of a player's health in healing; in the slow flow everybody has it.
After 60 seconds (heroic 53) Power Overwhelming: no melee, a pulse every 5 seconds. A raid of bots breaks it after the first pulse if a particle
has died before, else after the sixth. With a player in the raid somebody has to carry the rift to the boss.
What kills bots: particles left alive, bursts of time (they do not move away: 7% each, heroic 10%), 7% from each of the two rings of orbs.
Ten minutes, fifteen with mostly bots, then it goes berserk.
The way: from (272, 3023, -225) through the door behind Torm (115914), who has to be dead."""
