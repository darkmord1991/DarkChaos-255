"""Gul'dan (104154): what the tools have to know besides boss_guldan_dc.cpp."""
SUMMONED = (104537, 104536, 104534, 105295, 107232, 107233, 105630, 106545, 106986, 104569, 110688, 114437,
            104157)                 # 104157: only its body, for the aura 206509

WORN = {206514: "Fel Efflux: the ray in front of him, six seconds", 217771: "Gaze of Vethriz: the ray of an eye that turns round",
        206354: "Bonds of Fel: the circle round the place a player is bound to", 209086: "Bonds of Fel, empowered: the same in red"}
# pools that lie still: the core does the damage and bots step out
GROUND = {206581: (8, 209191),      # empowered Liquid Hellfire; the script takes them away with the second phase
          206939: (14, 208536),     # the Well of Souls; the script counts who stands in it for a zone of the same size
          221605: (5, 221781),      # Flames of Sargeras: the burning places
          206885: (8, 0)}           # Soul Vortex: only shown, the script does the rest

# "Picture": the damage becomes a dummy effect with the same number. The spell then only shows its blow, the script reads the number
# (HitOf), works out targets, shares and distances and strikes by itself.
_NONE = {"EffectAura": 0, "EffectAuraPeriod": 0, "EffectTriggerSpell": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}
_PLACE = dict(_NONE, Effect=3, ImplicitTarget_0=87, ImplicitTarget_1=0)
_HERE = dict(_NONE, Effect=3, ImplicitTarget_0=18, ImplicitTarget_1=0)
_SELF = dict(_NONE, Effect=3, ImplicitTarget_0=1, ImplicitTarget_1=0)
_TARGET = dict(_NONE, Effect=3, ImplicitTarget_0=25, ImplicitTarget_1=0)
_LOOK = {"Effect": 6, "EffectAura": 4, "EffectAuraPeriod": 0, "EffectTriggerSpell": 0, "ImplicitTarget_0": 1, "ImplicitTarget_1": 0,
         "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}


def _fix(why, effects):
    return {"why": why, "all_difficulties": True, "effects": effects}


SPELL_FIX = {
    206555: _fix("Liquid Hellfire, the blow: picture; it grows weaker with the distance", {0: _PLACE}),
    206340: _fix("Bonds of Fel, the burst: picture; the raid shares it", {0: _PLACE}),
    206370: _fix("Bonds of Fel, the empowered burst: picture; the raid shares it", {0: _PLACE}),
    209518: _fix("Eye of Gul'dan, the blow: picture", {0: _PLACE, 1: None}),
    211132: _fix("Empowered Eye of Gul'dan, the blow: picture", {0: _PLACE}),
    212262: _fix("Hand of Gul'dan, the blow: picture", {0: _PLACE}),
    221807: _fix("Black Harvest, the blow: picture", {0: _PLACE}),
    209087: _fix("Black Harvest, a soul: picture", {0: _PLACE}),
    206503: _fix("Flames of Sargeras, round the target: picture (target 31 are its friends)", {0: _PLACE, 1: None}),
    208546: _fix("Anguished Spirits, the blow: picture", {0: _PLACE}),
    208671: _fix("Carrion Wave, the blow: picture; the sleep stays", {0: _PLACE}),
    206675: _fix("Shatter Essence: picture; the script takes a part of the target's health", {0: _TARGET}),
    227550: _fix("Fel Scythe: picture; those beside the target share it", {0: _TARGET}),
    167819: _fix("Storm of the Destroyer 1: picture; the script casts the next one, no force casts", {0: _HERE, 1: None, 2: None}),
    167935: _fix("Storm of the Destroyer 2: as the first", {0: _HERE, 1: None, 2: None}),
    177380: _fix("Storm of the Destroyer 3: as the first", {0: _HERE, 1: None, 2: None}),
    152987: _fix("Storm of the Destroyer 4: as the first", {0: _HERE}),
    # missiles whose second spell does not exist
    206554: _fix("Liquid Hellfire, the missile: its spell 52477 does not exist", {0: _PLACE}),
    212258: _fix("Hand of Gul'dan, the missile: the script does the blow", {0: _PLACE}),
    206884: _fix("Soul Vortex, the missile: the script sets the cage", {0: _PLACE}),
    212140: _fix("Soul Corrosion, the missile: its spell does not exist", {0: _TARGET}),
    # casts: the script does what follows
    206222: _fix("Bonds of Fel, the cast", {0: _SELF}),
    206221: _fix("Empowered Bonds of Fel, the cast", {0: _SELF}),
    209270: _fix("Eye of Gul'dan, the cast: effect 203 does not exist", {0: _SELF}),
    211152: _fix("Empowered Eye of Gul'dan, the cast: effect 203 does not exist", {0: _SELF}),
    209291: _fix("Duplicate, the cast", {0: _SELF}),
    206840: _fix("Gaze of Vethriz, the cast", {0: _SELF, 1: None}),
    208545: _fix("Anguished Spirits, the cast", {0: _SELF, 1: None}),
    206744: _fix("Black Harvest, the cast: the script does the two blows", {0: _LOOK, 1: None}),
    217766: _fix("Soul Siphon, the cast: its second spell does not exist", {0: _LOOK}),
    206883: _fix("Soul Vortex, the cast: the script does the ticks; the other body does not exist", {1: None, 2: None}),
    206514: _fix("Fel Efflux, the cast: 237690 does not exist, the script does the ticks", {1: None}),
    227674: _fix("Khadgar's cast: his target (38) needs a condition", {0: _LOOK, 1: None}),
    212568: _fix("Drain: on one enemy the script names", {0: {"ImplicitTarget_0": 6, "ImplicitTarget_1": 0}, 1: None, 2: None}),
    # auras and looks without what does not exist
    206516: _fix("Eye of Aman'thul, the shield: without the push, which throws players off the platform", {0: None, 2: None}),
    227427: _fix("Eye of Aman'thul, the end of the second phase: only the shield", {0: None, 2: None}),
    227743: _fix("his look before the fight: without the events", {1: None, 2: None}),
    209011: _fix("Bonds of Fel, on the player: the script sets the circle", {2: None}),
    206384: _fix("Empowered Bonds of Fel, on the player: the script throws and binds", {2: None}),
    206354: _fix("Bonds of Fel, the circle: 206377 and 206378 do not exist", {1: None, 2: None}),
    209086: _fix("Empowered Bonds of Fel, the circle: 206377 and 206378 do not exist", {1: None, 2: None}),
    206581: _fix("empowered Liquid Hellfire: the script does the blow (206555), this is the pool", {0: None}),
    206939: _fix("Well of Souls: without its creature, the script counts the souls", {1: None}),
    206885: _fix("Soul Vortex, the cage: cast on a place, not on a target; 237670 does not exist",
                 {0: {"EffectTriggerSpell": 0, "ImplicitTarget_0": 87}}),
    207718: _fix("Eye of Gul'dan, the look: 45313 sets a new home", {2: None}),
    211107: _fix("Empowered Eye of Gul'dan, the look: 45313 sets a new home", {2: None}),
    211133: _fix("Eye of Gul'dan, it appears", {0: _SELF}),
    207938: _fix("Shadowblink: the script moves him", {0: None, 1: None}),
    217771: _fix("Gaze of Vethriz, the ray: without the effect of a new spawn", {1: None}),
    229951: _fix("Fel Obelisk, impaled: without the seat on a vehicle", {0: None}),
    208802: _fix("Soul Corrosion: damage every second (20,000 on normal, 10,000 on heroic, where it lasts six times as long)",
                 {0: {"EffectAura": 3, "EffectBasePoints": 15000, "EffectTriggerSpell": 0, "ImplicitTarget_0": 25,
                      "ImplicitTarget_1": 0, "EffectRadiusIndex_0": 0, "EffectRadiusIndex_1": 0}}),
}

_FOE = {"faction": (16, "35 in the dump, players have to fight it")}
_SEEN = {"faction": (16, "35 in the dump, belongs to Gul'dan"),
         "flags_extra": (0, "no body: with the trigger flag players do not see what it carries")}
TEMPLATE = {e: dict(_FOE) for e in (104537, 104536, 104534, 105295, 107232, 107233)}
TEMPLATE.update({e: dict(_SEEN) for e in (106986, 110688, 104569)})
TEMPLATE[110688]["flags_extra"] = (0x200, "a soul floats into the well: without NO_MOVE_FLAGS_UPDATE the core takes the floating off at its first step")

LEFT_OUT = {}
HAND = []

RAID_STATES = (209011, 206384, 206896, 208671, 208802, 212568, 221603, 221606, 221728, 221891, 229951)
ADD_SHARE = {
    104537: (25, "Fel Lord Kuraz'mal: comes 9 seconds after the pull"),
    104536: (20, "Inquisitor Vethriz: 24 seconds after the pull, stands still and casts"),
    104534: (25, "D'zorykx the Trapper: 34 seconds after the pull"),
    105295: (15, "Azagrim: heroic, once in the second phase"),
    107232: (15, "Beltheris: heroic, once in the second phase"),
    107233: (15, "Dalvengyr: heroic, once in the second phase"),
    105630: (8, "Eye of Gul'dan: two to four at a time, doubles itself after 40 seconds"),
    106545: (12, "Empowered Eye of Gul'dan: one or two at a time, doubles itself after 40 seconds"),
}
SECONDS = 240                       # on Gul'dan alone; with the demons and the two breaks seven to eight minutes

BOT_NOTES = """Gul'dan: comes up at (237.7, 3132.1, 465.9); he stands in the middle of the platform (282, 3135). All fight on the same height, corners at 54 yards.
From the pull he is shielded and cannot be attacked for about 100 seconds: the raid kills Kuraz'mal (9 s), Vethriz (24 s) and D'zorykx (34 s). 13 seconds later he comes himself.
Interrupt D'zorykx' Carrion Wave; dispel Drain (heroic, magic). Off-tank on Kuraz'mal: Shatter Essence takes a third of a bot's health.
Second phase, the danger: eyes. Each doubles itself after 40 seconds (at most 4 with mostly bots). Kill them before Gul'dan. Below 55 % they are empowered and roll after their target.
Bonds of Fel: his target and one to three others; a bot is free after 6 to 15 seconds, the burst takes up to 35 % of its health, less if others stand within 5 yards.
Fel Scythe every ten seconds: shared by all within 5 yards of the tank, 30 % for a tank alone. Below 70 % the Liquid Hellfire leaves pools of 8 yards.
At 40 %: 14 seconds shielded, then the Well of Souls (14 yards, 3 % a second) beside the middle; one bot takes a soul out of it every 9 seconds by itself.
Black Harvest: 2 x 10 % on everybody and 4 % for every soul left. Storm of the Destroyer: 8, 10, 10 and 15 % within 10, 20, 30 and 38 yards of him; healers need mana for it.
Flames of Sargeras: 8 yards round the target; the fire of a bot falls 30 to 36 yards from the middle.
Berserk after 12 minutes (18 with mostly bots). Heroic: a dreadlord at 33, 81 and 220 seconds of the second phase; every interrupt makes him stronger (at most 4 times)."""
