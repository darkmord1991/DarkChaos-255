"""Legion Assault on Val'sharah: five fields, four elites, the wrapper and the closing battle. Shapes and rules: a_azsuna.py, a_words.py.

CAST keys below 100 are kinds of our own: Legion has no such creature, their places are given or those of the other enemies of the goal.
"""
from a_words import battle, elite, field, kill, one, talk, who, wrapper

ZONE = "Valsharah"

CAST = {
    # Ravaged Dreams
    115119: who("Injured Dreamrunner", 109819),
    115015: who("Eredar Blood Mage", 92450),
    115008: who("Legion Vanguard", 107362, display=880132),
    1: who("Fel Energy Crystal", 110025, display=60047, scale=0.6),
    # The Vale of Dread
    115333: who("Spire of Dread", 110025, display=60047),
    115379: who("Felclaw Fiend", 111766, display=68034),
    115389: who("Doomcaller Noromonde", 101434),
    # Impvasion!
    118077: who("Fiendish Imp", 106375),
    118078: who("Burning Trickster", 111767),
    118066: who("Mischief-Maker Ix'blat", 91185, scale=1.5),
    # The Fel and the Fawns
    120277: who("Confinement Crystal", 110025, display=60047, scale=0.7),
    120303: who("Wrathguard Chaosblade", 90230),
    # Defense of Emerald Bay
    115790: who("Fel Spreader", 110025, display=60047, scale=0.45),
    115891: who("Eredar Soulflayer", 107368),
    115841: who("Mo'arg Obliterator", 103176),
    # elites
    118016: who("Thal'xur", 112389),
    117069: who("Nez'val", 107720),
    120304: who("Drol'maz", 93622, display=67758),
    120310: who("Ulgthax", 91100),
    # the battle
    118056: who("Tricky Hellion", 111766, display=65890),
    118570: who("Shrieking Hellbat", 93556, display=67569),
    117908: who("Dread Houndmaster", 101943),
    117909: who("Ravenous Felhunter", 91645),
    2: who("Eredar Riftcaller", 106150),
    117833: who("Wrath-Lord Akrazar", 90164, drop=(214183, 214500)),
    118180: who("Dread Vizier Gra'tork", 97942, display=64719, arms=False, casts=(
        (6, 9, 13, 17, 205660, 2, "Shadowfrost Shard"), (15, 19, 21, 27, 202277, 5, "Fel Flamestrike"), (24, 28, 30, 36, 186620, 2, "Crippling Gloom"))),
    3: who("Commander Jarod Shadowsong", 95042, scale=1.1, casts=((4, 6, 8, 11, 231381, 2, "Sentinel Strike"),)),
    4: who("Darnassus Sentinel", 114897),
}

FIELDS = [
    field(44730, "Ravaged Dreams", "in the Field of Dreamers",
          "The dreamrunners came to the Field of Dreamers because it was the last quiet place. The Legion came after them and drove crystals into "
          "the ground. Some of the herd are down and cannot get up.$B$BHelp them to their feet, break the crystals, and make the demons regret the "
          "walk.",
          "Three of them passed me at the edge of the trees. One limped. All three were running.",
          "They will not last the night on that ground, $n.",
          talk(4, "Heal", "injured dreamrunners", {115119: 9}, say="%s gets up, shakes its mane and trots into the trees.", emote=True),
          kill(3, "Shatter", "fel energy crystals", {1: 6}, still=True, at=(2082, 6532, 115, 85)),
          kill(10, "Slay", "demons in the field", {115015: 7, 115008: 9}, at=(2082, 6532, 115, 90))),
    field(44759, "The Vale of Dread", "in Moonclaw Vale",
          "Spires are growing in Moonclaw Vale, and nobody planted them. A doomcaller named Noromonde feeds them, and small fiends carry the "
          "fodder.$B$BBreak the spires, and then the one who tends them.",
          "The vale is full of holes now. Holes fill up again. Spires do not.",
          "From here I can still see the tips of the spires.",
          kill(4, "Destroy", "spires of dread", {115333: 8}, still=True),
          kill(8, "Slay", "felclaw fiends", {115379: 15}, minus=True),
          kill(5, "Slay", "Legion vanguards", {115008: 8}),
          one(115389)),
    field(45804, "Impvasion!", "in the Field of Dreamers",
          "Imps, $n. I counted up to sixty, and then one of them set fire to my list. They dance between the trees in the Field of Dreamers and burn "
          "whatever holds still.$B$BThey follow one called Ix'blat, who thinks all this is funny. Show Ix'blat what I think is funny.",
          "Quiet. Real quiet, not the kind that comes before a bang. Thank you.",
          "I can still hear giggling.",
          kill(14, "Slay", "fiendish imps", {118077: 24}, minus=True),
          kill(4, "Slay", "burning tricksters", {118078: 8}),
          one(118066)),
    field(46265, "The Fel and the Fawns", "in Sylvan Vale",
          "Wrathguards hold Sylvan Vale. They have shut the fawns up in crystals, one by one, and now they wait for the mothers to come looking. "
          "The mothers always come.$B$BShatter the crystals and kill the hunters. A trap needs both.",
          "The vale is full of small hoofprints, and none of them go in a circle any more.",
          "A fawn can stand still for a long time. Not this long.",
          kill(6, "Shatter", "confinement crystals", {120277: 11}, still=True),
          kill(10, "Slay", "wrathguard chaosblades", {120303: 15})),
    field(44884, "Defense of Emerald Bay", "at Emerald Bay",
          "Emerald Bay has a flat beach and deep water, and the Legion likes it for the same reason we do: you can land there. They have brought "
          "spreaders that pump fel into the sand.$B$BDestroy the spreaders and push the landing party back into the sea.",
          "The tide has taken most of it already. The sea is good at that.",
          "One more spreader and we can call it Emerald Swamp.",
          kill(4, "Destroy", "fel spreaders", {115790: 8}, still=True, at=(3470, 6885, 49, 90)),
          kill(8, "Slay", "demons at the bay", {115891: 6, 115008: 7}, at=(3470, 6885, 49, 90)),
          kill(2, "Slay", "mo'arg obliterators", {115841: 4}, big=True, at=(3470, 6885, 49, 90))),
]

ELITES = [
    elite(45921, "Thal'xur", "on the northern edge of the Field of Dreamers", 118016,
          "Thal'xur stands where the Field of Dreamers begins, and has not moved since the portals opened. It is waiting for Lorlathil to send "
          "somebody.$B$BSo we send somebody. Three of you, better five.",
          "I hope the wait was worth it."),
    elite(45925, "Nez'val", "in the Howling Dale", 117069,
          "Nez'val has taken the Howling Dale and reads curses over it, hour after hour, in a loud voice. The farmers in Bradensbrook cannot "
          "sleep.$B$BGo there with others and close the book.",
          "They tell me the whole village slept past noon."),
    elite(46763, "Drol'maz", "in Sundersong Glade", 120304,
          "A dreadlord sits in Sundersong Glade. Drol'maz does not fight, it talks, and whoever listens walks off with it.$B$BDo not listen. "
          "Bring friends who are bad listeners, too.",
          "What did it say to you? No, better not tell me."),
    elite(46766, "Ulgthax", "at Kal'delar", 120310,
          "Ulgthax has waded ashore at Kal'delar. The naga there are fighting it, and I never thought I would say this: I wish them luck.$B$BThey will "
          "not manage. You might, with friends, if nobody stands in front of it for long.",
          "The naga have gone back to hating us. All is as it should be."),
]

WRAPPER = wrapper(
    45812, "Assault on Val'sharah",
    "The Legion has come for Val'sharah, $n. The land here has only just stopped having nightmares, and now this. They stand in the Field of "
    "Dreamers, in the vales and on the beach.$B$BBreak four of their footholds, whichever you can reach. Then their commander will want to know "
    "who you are.",
    "Four footholds gone, and their vizier has asked for your name. Take this, and go and introduce yourself.",
    "Four, $n. Any four. The forest does not care which ones.", "neck, cloak")

BATTLE = battle(
    45856, "Battle for Val'sharah", "at Starstalker's Point", (3415, 7780, 33), "shoulder",
    "Dread Vizier Gra'tork is on the way to Starstalker's Point, and Jarod Shadowsong means to be there first, with every sentinel who can still "
    "stand.$B$BGo there. As soon as you arrive, the call goes out to everybody in Val'sharah, and a minute later the portals open. Close them, "
    "hold against what comes through, and bring Gra'tork down.",
    "Val'sharah sleeps tonight, and it dreams of nothing. That is how it should be.",
    "Gra'tork still floats over Starstalker's Point. Jarod does not like to be kept waiting.",
    portal=[(118056, 1), (118570, 1)],
    waves=[[(117908, 1), (117909, 2), (118056, 2)], [(2, 2), (117909, 2), (115841, 1)]],
    lieutenants=(117908, 115841), guards=[(2, 1), (117909, 1)], captain=117833, commander=118180,
    allies=[(3, 1), (4, 2)],
    says=dict(muster="Jarod Shadowsong gathers all who can fight at Starstalker's Point! The portals open in one minute.",
              portals="The portals are open! Close them before Val'sharah is full of demons!",
              waves="They are through! Hold Starstalker's Point!",
              commander="I see roots, and leaves, and small things that hide between them. I see all of you.",
              ally="Sentinels, to me! Nobody passes this place tonight!",
              half="Look at me while you die! Servants, hold them still!",
              won="Gra'tork is dead! The forest is still ours!",
              lost="Starstalker's Point has gone dark. The Legion holds it, for now."))
