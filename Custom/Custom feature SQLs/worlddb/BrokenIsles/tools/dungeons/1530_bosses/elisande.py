"""Grand Magistrix Elisande (106643), boss_elisande_dc.cpp: what the tools have to know. Plain names, as BOSS_BRIEF.md says.

She DIES at the end of the third pass (LegionCore: JustDied, SAY_DEATH), she does not yield: creature_loot 106643 on her corpse, the kill
gives the credit. No chest, no YieldFight."""

SUMMONED = (105299, 105301,                         # the two elementals
            105315, 107754,                         # an orb of a ring, the Epocheric Orb
            105364, 105622, 106680)                 # her echoes of ring, singularity and orbs (105624, the beam's, is Mythic only)

WORN = {209500: "Spanning Singularity, on a mark that shrinks", 208666: "an orb of an Arcanetic Ring, on 105315",
        209881: "field of slow time", 209882: "field of fast time", 213956: "where an Epocheric Orb comes down",
        229889: "Terminate, around her"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_DUMMY_AURA = dict(_SELF, Effect=6, EffectAura=4, EffectBasePoints=0, EffectAuraPeriod=0, EffectTriggerSpell=0, EffectMiscValue_0=0,
                   EffectMiscValue_1=0)
_TO_PLACE = {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}
_ONE = {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_COUNT = {"EffectAura": 4, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}
_FLIGHT = "only the picture of the flight: the script lets happen what comes at its end"
_MIDDLE = "hits the player in the middle with its picture; the script works out what the others get"
_STACK = "only the stacks: the script makes the next cast stronger by their number"


def _time(rate, move):
    return {0: {"EffectAura": move, "EffectBasePoints": rate, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0},
            1: {"EffectAura": 193, "EffectBasePoints": rate, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}, 2: None}


SPELL_FIX = {
    208866: {"why": _FLIGHT, "effects": {0: _TO_PLACE, 1: None}},
    209005: {"why": _FLIGHT, "effects": {0: _TO_PLACE}}, 209007: {"why": _FLIGHT, "effects": {0: _TO_PLACE}},
    233010: {"why": _FLIGHT, "effects": {0: _TO_PLACE}}, 210588: {"why": _FLIGHT, "effects": {0: _TO_PLACE}},
    208944: {"why": "only her cast and her look: the script freezes the players (209136) and cleans the room",
             "effects": {0: _DUMMY_AURA, 1: None, 2: None}},
    209136: {"why": "the stun stays; the time rate (399) and its companions do not exist in 3.3.5", "effects": {1: None, 2: None}},
    209165: {"why": "slow time as movement (33) and as attack and cast speed (193)", "effects": _time(-30, 33)},
    209166: {"why": "fast time as movement (31) and as attack and cast speed (193)", "effects": _time(30, 31)},
    229886: {"why": "she channels on herself; the script hurts the players", "effects": {0: _SELF, 1: None}},
    229738: {"why": "the script picks whom the star strikes next", "effects": {1: None}},
    210022: {"why": "225700 does not exist in 7.3.5", "effects": {1: None}},
    213955: {"why": "the mark on the ground (213956) is a creature of its own", "effects": {1: None, 2: None}},
    210546: {"why": "only the picture: LegionCore too takes the damage from 210024", "effects": {0: _TO_PLACE}},
    209248: {"why": _MIDDLE, "all_difficulties": True, "effects": {0: _ONE}},
    211799: {"why": _MIDDLE, "all_difficulties": True, "effects": {0: _ONE}},
    209599: {"why": _MIDDLE, "all_difficulties": True, "effects": {0: _ONE}},
    211887: {"why": _STACK, "effects": {0: _COUNT}},
    221864: {"why": _STACK, "effects": {1: _COUNT}}, 209568: {"why": _STACK, "effects": {1: _COUNT}},
}

_PROP = (0x2000302, "a prop: nobody can pick or fight it")
_SEEN = (0, "players have to see it: no trigger")
_AIR = (0x200, "NO_MOVE_FLAGS_UPDATE: the script says when it flies, or the core takes the flying away")
_FOE = {"faction": (16, "an enemy: the dump holds faction 35"), "unit_flags": (0, "has to be killed"), "flags_extra": _SEEN}
TEMPLATE = {
    106643: {"CreatureImmunitiesId": (-286, "Ablative Pulse has to be interrupted: the immunities of a boss without that one"),
             "flags_extra": (0x201, "1: her death locks the raid for the week; 0x200 as _AIR"), "unit_flags": (0x300, "the script takes this off as soon as her guards are dead; without the high bit of Legion"),
             "VehicleId": (0, "nobody rides her")},
    107754: {"flags_extra": _AIR, "unit_flags": _PROP},
    105315: {"flags_extra": _SEEN, "unit_flags": _PROP},
    105364: {"flags_extra": _SEEN, "unit_flags": _PROP}, 105622: {"flags_extra": _SEEN, "unit_flags": _PROP},
    106680: {"flags_extra": _SEEN, "unit_flags": _PROP},
    105299: _FOE, 105301: _FOE,
}

RAID_STATES = (209030, 209136, 209165, 209166, 209244, 209598, 209615, 209973, 211261, 211887)

# One of three passes! She has all her health again twice and is beaten down to 10 percent each time: 0.9 + 0.9 + 1.0 of this health.
# 130 seconds here are about 365 seconds of damage and 30 seconds in which nobody can hurt her.
SECONDS = {106643: (130, "one of three passes, see above")}
ADD_SHARE = {105299: (15, "one a minute; its blast hits the tank"),
             105301: (15, "one every 70 to 100 seconds; hurts the whole raid every 4.5 seconds, a little more each time")}

BOT_NOTES = """Before the pull: the nine guards of her room (111151, 111164, 111166, 111170) have to die. 15 seconds later she can be attacked; whoever
comes within 15 yards of the middle (282, 3135, 227) pulls her. All bosses before her have to be dead.
The raid fights in the middle, she comes down on one of them. Room: 57 yards round the middle, flat. The other way in is (362, 3056, 216).
Three passes: at 10 percent she is out of reach for 14 seconds and has all her health again. Nothing is wrong with her then.
Tanks change by themselves (RelieveTank): first pass at three Ablations, third pass at four stacks of Ablated. Two tanks are needed.
Kill first: Expedient Elemental (hurts everybody), then Recursive Elemental (stands still, hits the tank).
Interrupt: only Ablative Pulse in the third pass (3 seconds, every 6 seconds).
What kills bots: an elemental that nobody kills, two orbs that nobody catches, burst and beams in the third pass, no second tank.
Per pass 388 seconds (heroic 343) for a raid of bots, then Terminate takes a fifth of everybody's health every two seconds."""
