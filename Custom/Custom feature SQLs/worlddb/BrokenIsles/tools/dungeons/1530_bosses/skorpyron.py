"""Skorpyron (102263), boss_skorpyron_dc.cpp: what the tools have to know."""
SUMMONED = (103217, 103224, 103209)          # Crystalline and Volatile Scorpid, Crystalline Shard

_SELF = {"ImplicitTarget_0": 1, "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_NOTHING = dict(_SELF, Effect=3, EffectTriggerSpell=0, EffectMiscValue_0=0, EffectMiscValue_1=0)
_BAR = "only his cast bar: the script does the rest when the cast is done"
SPELL_FIX = {
    204471: {"why": _BAR, "all_difficulties": True, "effects": {0: _NOTHING}},
    204316: {"why": _BAR + "; its throw reached everybody within 200 yards, also behind a shard", "all_difficulties": True,
             "effects": {0: _NOTHING, 1: None, 2: None}},
    204483: {"why": "the forced cast (205886) is a look of the player's model", "all_difficulties": True, "effects": {2: None}},
    204448: {"why": "the script counts the stacks", "all_difficulties": True, "effects": {2: None}},
    204459: {"why": "the script lets the shell grow again", "all_difficulties": True, "effects": {0: None, 2: None}},
    204306: {"why": "a missile to nowhere", "all_difficulties": True, "effects": {1: None}},
    204732: {"why": "the trigger digs a second hole", "all_difficulties": True, "effects": {1: None}},
}

_FOE = {"faction": (16, "an enemy: the dump holds faction 35")}
TEMPLATE = {e: _FOE for e in (102263, 103217, 103224, 108359, 108360, 108361)}

ADD_SHARE = {103217: (6, "Crystalline Scorpid: two to five every 20 seconds"), 103224: (8, "Volatile Scorpid: heroic, every eighth"),
             108361: (10, "Crystalline Scorpid of the way in, in packs"), 108360: (18, "Acidmaw Scorpid, one or two in a pack"),
             108359: (18, "Volatile Scorpid, one in a pack")}

BOT_NOTES = """Skorpyron stands at (96, 3438, -250) in a round room of 50 yards; he pulls whoever comes within 60 yards.
Tank him where he stands; every slash (10 s) tethers the tank to the ground, the tank steps 10 yards aside. A bot's tether breaks after 12 s.
Every 2.5 percent of health a shard falls beside somebody. After 84 seconds the Shockwave: 10 yards behind a shard is safe; bots take a third.
At 75, 50 and 25 percent the shell breaks: 15 seconds of double damage.
Nothing to interrupt but Focused Blast's direction: step out of the 14 yard wide line (bots take a quarter of their health).
What kills bots: scorpids left alive (they get stronger every ten seconds). The way in: from (-149, 3531) down the hall past scorpid packs."""
