"""Trilliax (104288), Sludgerax and the scrubbers, boss_trilliax_dc.cpp: what the tools have to know.
The trash of the two ways (trash_the_nighthold_dc.cpp) has a file of its own: data_trash.py."""
SUMMONED = (104596,                 # Scrubber
            104325, 104327)         # his looks as Maniac and Caretaker (aura 56 reads their model); nobody summons them

WORN = {175047: "Arcane Residue: the look of a pool of Arcane Seepage (his own, 206487, is a decal without a model)",
        206796: "a slice of poisoned cake on the floor", 206835: "a feast on the floor",
        207630: "the beam of Annihilation, on himself"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
_ANY = {"ImplicitTarget_0": 25, "ImplicitTarget_1": 0}
_NOTHING = dict(_SELF, Effect=3, EffectTriggerSpell=0)
_DUMMY = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0}
_BAR = "only his cast bar: the script picks the targets when the cast is done"
_THROW = {"why": "only the missile: the script does what comes of it when it has arrived", "all_difficulties": True,
          "effects": {0: {"Effect": 3, "EffectTriggerSpell": 0, "ImplicitTarget_0": 87, "ImplicitTarget_1": 0}}}
SPELL_FIX = {
    206559: {"why": "The Caretaker: its stun would keep him from serving", "all_difficulties": True, "effects": {1: None}},
    206488: {"why": "Arcane Seepage: a screen effect 3.3.5 does not have", "all_difficulties": True, "effects": {1: None}},
    206641: {"why": "Arcane Slash: the script shares the damage between two; its number stays in the row, the debuff comes from the spell",
             "all_difficulties": True, "effects": {0: {"Effect": 3}}},
    206789: _THROW, 207503: _THROW,
    206792: {"why": "Toxic Slice: the script lays the slice down", "all_difficulties": True, "effects": {0: None}},
    206798: {"why": "Toxic Slice, eaten: its script effect does nothing here", "all_difficulties": True, "effects": {1: None}},
    206838: {"why": "Succulent Feast, eaten: its script effect does nothing here", "all_difficulties": True, "effects": {1: None}},
    206820: {"why": _BAR, "all_difficulties": True, "effects": {0: _NOTHING}},
    206824: {"why": "Cleansing Rage: only the missile, the script does the blow on the raid", "all_difficulties": True,
             "effects": {0: dict(_ANY, Effect=3, EffectTriggerSpell=0)}},
    208506: {"why": _BAR, "all_difficulties": True, "effects": {0: _NOTHING}},
    211615: {"why": "Sterilize, the warning: only its look", "all_difficulties": True, "effects": {0: _DUMMY}},
    208499: {"why": "Sterilize: the script hurts those who stand close", "all_difficulties": True, "effects": {0: _DUMMY}},
    214583: {"why": "Sterilize on a scrubber: the script takes its energy, the speed stays", "all_difficulties": True,
             "effects": {0: None, 1: None}},
    206645: {"why": "Mana Rupture: the script picks the targets", "all_difficulties": True, "effects": {0: _DUMMY}},
    208924: {"why": _BAR, "all_difficulties": True, "effects": {0: _NOTHING}},
    208910: {"why": "Arcing Bonds: the script does the ticks", "all_difficulties": True, "effects": {0: _DUMMY}},
    207620: {"why": "Annihilation, the jump: only its look, the script moves him", "all_difficulties": True, "effects": {0: _NOTHING}},
    207625: {"why": "Annihilation, the landing: the script pushes, bots less far", "all_difficulties": True, "effects": {0: _NOTHING}},
    207631: {"why": "Annihilation: a screen effect 3.3.5 does not have", "all_difficulties": True, "effects": {1: None}},
    207531: {"why": "Tidy Up: the script calls the scrubber", "all_difficulties": True,
             "effects": {0: {"Effect": 3, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}}},
    211897: {"why": "Scrubbing: the script fills it up", "all_difficulties": True, "effects": {0: _NOTHING}},
    211907: {"why": "Scrubbing: the script fills it up", "all_difficulties": True, "effects": {0: _NOTHING}},
    207327: {"why": "Cleansing Destruction: the script does the explosion", "all_difficulties": True, "effects": {0: _DUMMY, 1: None}},
    207141: {"why": "Cleansing Destruction, the explosion: the scrubber casts it on itself for the picture (target 7 needs a condition), "
                    "the script takes the amount", "all_difficulties": True, "effects": {0: _SELF}},
    207328: {"why": "Cleansing Destruction, caught: the script throws the player up", "all_difficulties": True, "effects": {1: None}},
}

TEMPLATE = {
    104288: {"faction": (16, "Trilliax: 35 in the dump")},
    112255: {"faction": (16, "Sludgerax: 35 in the dump, players have to kill him")},
}

RAID_STATES = (206488, 206838, 206641, 206798, 214573, 211615, 208499, 208910)
SECONDS = 330

BOT_NOTES = """Trilliax: first the eight Putrid Sludges (112251) in his room, then Sludgerax (112255) gets up in its middle, then Trilliax at (489, 3341).
He attacks nobody by himself. The room is flat, 52 yards round (458, 3310, -226). Sludgerax and he look every two seconds if it is their turn.
Tank swap at 2 stacks of Arcane Slash (+35% damage taken each); a second player within 8 yards of the tank takes half of the blow.
Nothing to interrupt. A raid of bots eats the slices one after the other (a slice costs a third of a bot's health in 20 seconds, heroic half);
slices left when the Cleaner comes back hit everybody for 17% each (heroic 24%), a bot for 10% at most.
The beam (69 seconds after the pull, then every 100) turns once round the middle of the room: 2% per quarter second for a bot, death for a player.
Scrubbers: a full one hits everybody for 11% (heroic 28%, bots 12% at most) unless somebody touches it in 8 seconds; a bot does after five.
The way: from the Anomaly's exit (door 252348) past the slimes 113512 at (353, 3256) and (409, 3218), into the room from the south west."""
