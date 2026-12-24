"""Krosus (101002): what the tools have to know besides boss_krosus_dc.cpp."""
SUMMONED = (103725, 104262)

WORN = {205880: "Slam: the circle under his right fist, 3 seconds", 205881: "Slam: the circle under his left fist, 3 seconds"}

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0}
_DUMMY = {"Effect": 6, "EffectAura": 4, "EffectTriggerSpell": 0, "EffectAuraPeriod": 0, "EffectMiscValue_0": 0, "EffectMiscValue_1": 0}
SPELL_FIX = {
    205344: {"why": "Orb of Destruction: the script does the blow after 5 seconds, the aura is only its look (and speed)",
             "all_difficulties": True, "effects": {0: _DUMMY}},
    205348: {"why": "Orb of Destruction, the blow: a helper casts it on itself for the picture, the script takes the amount",
             "all_difficulties": True, "effects": {0: _SELF, 1: None}},
    205391: {"why": "Fel Beam, the blow: a helper casts it on itself for the picture (target 130 does not exist), the script takes the amount",
             "all_difficulties": True, "effects": {0: _SELF}},
    205420: {"why": "Burning Pitch, the cast: its target (38) needs a condition", "all_difficulties": True, "effects": {0: _SELF}},
}

TEMPLATE = {
    104262: {"faction": (16, "Burning Ember: 35 in the dump, players have to kill it"),
             "flags_extra": (0, "Burning Ember: no trigger, it can be attacked")},
    103725: {"flags_extra": (0, "carrier of the fel beam: with the trigger flag players do not see what it casts")},
}

LEFT_OUT = {("creature", 103725): "the carriers of Krosus' fel beam: the script sets them beside him, wherever he stands"}
HAND = []

RAID_STATES = (205344, 206677)
ADD_SHARE = {104262: (10, "Burning Ember: one to four at a time, each a bolt every four seconds")}
SECONDS = 290

BOT_NOTES = """Krosus: the raid stands on the bridge in front of him, melee at its edge (he reaches 27 yards), the others 15 to 30 yards behind.
He never runs after anybody. After every third Slam (90 s; 135 s with mostly bots) the foremost quarter of the bridge breaks and he comes 30 yards on;
bots that stood there fall, come back at (-20, 2843, 3.3) with half their health, and are set back to the edge if they walk out into the air.
The bridge consists of four gameobjects (247970-247973): mmaps need their floor, or bots have no path there.
Tank swap at 3 stacks of Searing Brand. Nobody in melee range = Isolated Rage on the whole raid every 0.8 s.
Interrupt and kill the Burning Embers (Felblast). Bots near by catch fists and lumps of pitch by themselves.
End of the time: the last section breaks after 6 minutes (9 with mostly bots) and everybody is dead.
The way: down from the courtyard at (-20, 2843, 3.3); the three warlocks 111225-111227 first, then he rises. The chest is at the end of the bridge."""
