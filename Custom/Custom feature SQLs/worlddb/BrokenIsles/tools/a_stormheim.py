"""Legion Assault on Stormheim: five fields, four elites, the wrapper and the closing battle. Shapes and rules: a_azsuna.py, a_words.py.

CAST keys below 100 are kinds of our own: Legion has no such creature, their places are given or those of the other enemies of the goal.
"""
from a_words import battle, elite, field, kill, one, use, who, wrapper

ZONE = "Stormheim"

SHORE, MESA = (2996, 228, 4, 90), (3105, 2395, 233, 60)

CAST = {
    # Feast of the Hounds
    118280: who("Hound of the Legion", 90173),
    118410: who("Felguard Defender", 101943),
    118415: who("Doomflame Cabalist", 92450),
    117850: who("Simone the Seductress", 102729, display=20535, arms=False),
    # Crushing the Legion
    116580: who("Felguard Sentry", 92445),
    118985: who("Fel Corruptor", 110025, display=60047, scale=0.45),
    # Congealed Corruption
    119143: who("Filthy Scavenger", 99765),
    1: who("Pool of Corruption", 99882),
    119123: who("Amorphius", 106331, scale=2.0, drop=(34969,), casts=((4, 7, 8, 12, 215667, 2, "Sludge Spew"),)),
    # An Invasion of... Murlocs?
    116980: who("Felbound Neophyte", 98500, type=7),
    116981: who("Felbound Tidehunter", 98498, type=7),
    117018: who("Demonic Instructor", 107368),
    117032: who("Zemorath", 93622),
    # Their Eyes Are Upon Us
    2: who("Prying Eye", 107352, casts=((3, 6, 9, 13, 188513, 2, "Searing Gaze"),)),
    119192: who("Legion Portal", 110025, display=28287, scale=1.5),
    # elites
    117065: who("Arkuthaz", 92802),
    117959: who("Bonecrusher Korgolath", 97944, display=65304),
    117038: who("Magdrezoth", 112399),
    118002: who("Thel'draz", 93622, display=67758),
    # the battle
    118056: who("Tricky Hellion", 111766, display=65890),
    118570: who("Shrieking Hellbat", 93556, display=67569),
    118807: who("Felskorn Footsoldier", 97816, type=7),
    118808: who("Felskorn Runeworker", 97821, type=7, drop=(191192,), casts=((1, 3, 6, 9, 35913, 2, "Fel Fireball"),)),
    118800: who("Felskorn Gladiator", 91566, scale=1.2, type=7),
    118915: who("Brutish Destroyer", 103176),
    118838: who("Eredar Soul-Summoner", 107368),
    118840: who("Lord Commander Alexius", 100019, scale=1.4, casts=(
        (6, 9, 13, 17, 185827, 1, "Blazing Arc"), (18, 22, 26, 32, 223440, 1, "War Stomp"))),
    118789: who("Aleifir", 97028, scale=1.1, casts=((4, 6, 7, 10, 192017, 2, "Spear of Light"),)),
    3: who("Valkyra Aspirant", 92764),
}

FIELDS = [
    field(45786, "Feast of the Hounds", "at Felscale Cavern",
          "The Legion is feeding its hounds at Felscale Cavern. The hounds eat magic, and somebody has to be the meal. Until yesterday that was a party "
          "from Dalaran.$B$BThey belong to one called Simone, who gives each of them a pet name. Kill the pack, and then its mistress.",
          "The names were on the collars. Precious. Sweetling. I have burned them.",
          "You can count the hounds by the howling. There are still too many.",
          kill(10, "Slay", "hounds of the Legion", {118280: 17}),
          kill(6, "Slay", "demons that feed the hounds", {118410: 4, 118415: 8}),
          one(117850)),
    field(46179, "Crushing the Legion", "on the Gloomshore",
          "Felguards have dug in along the Gloomshore and set up corruptors where the tide cannot reach them. It is a plain little camp. They mean "
          "to make it a large one.$B$BBreak the corruptors and thin out the sentries, and there will be no camp at all.",
          "Plain work, plainly done. I like that.",
          "The corruptors are still running. The sand has started to glow.",
          kill(5, "Destroy", "fel corruptors", {118985: 9}, still=True),
          kill(10, "Slay", "felguard sentries", {116580: 18})),
    field(46216, "Congealed Corruption", "at Blackbeak Overlook",
          "Something has leaked out up at Blackbeak Overlook, and the wyrmtongues are scooping it into sacks. They eat it, or they sell it. I have not "
          "asked which.$B$BPurge the pools and chase off the scavengers. The biggest pool has a name, Amorphius, and does not want to be purged.",
          "Wash your boots before you go inside. No, twice.",
          "It drips down the cliff now. Nobody wants to stand below it.",
          kill(6, "Purge", "pools of corruption", {1: 11}, minus=True, still=True, at=119143),
          kill(8, "Slay", "filthy scavengers", {119143: 14}),
          one(119123)),
    field(45439, "An Invasion of... Murlocs?", "on Bilgefin Shore",
          "I had the scout repeat it twice. The Legion is training murlocs on Bilgefin Shore. There are instructors. There are cauldrons that the "
          "murlocs have to drink from, and what comes out at the end is green and very sure of itself.$B$BTip over the cauldrons and close the school.",
          "Murlocs with teachers. I shall leave that part out of my report.",
          "Mrgl, they shout, and then something in demonic. It must stop.",
          use(4, "Topple", "fel blood cauldrons", ("Fel Blood Cauldron", 4331, 1.0), 8, at=SHORE),
          kill(12, "Slay", "felbound murlocs", {116980: 7, 116981: 9}, at=SHORE),
          kill(2, "Slay", "demonic instructors", {117018: 4}, big=True, at=SHORE),
          one(117032, at=(2996, 228, 4))),
    field(46264, "Their Eyes Are Upon Us", "at the edge of Amberfall Mesa",
          "We thought somebody here was talking. Nobody was. The Legion has hung eyes over the edge of Amberfall Mesa, and they look right into the "
          "camps of both sides.$B$BPut the eyes out and close the portals they come from. Then we can make plans again.",
          "Strange, to talk without whispering. One gets used to it.",
          "Speak softly. They can still see your lips move.",
          kill(3, "Close", "Legion portals", {119192: 6}, still=True, at=MESA),
          kill(10, "Slay", "prying eyes", {2: 14}, minus=True, at=MESA)),
]

ELITES = [
    elite(46006, "Arkuthaz", "in the Stony Highlands", 117065,
          "Arkuthaz walks up and down in the Stony Highlands and curses everything it sees. By now that includes most of the stones.$B$BThe curses "
          "are real, and so is the blade. Go there as a group.",
          "I am told it cursed you with its last breath. Do you feel anything? No? Good."),
    elite(46010, "Bonecrusher Korgolath", "on Hafr Fjall", 117959,
          "The name is not a boast. Korgolath stands on Hafr Fjall, and the hermits up there have been hearing it all morning.$B$BGo with friends who "
          "have strong bones.",
          "All bones still where they belong? Then it went well."),
    elite(46016, "Magdrezoth", "on the ridge above Felscale Cavern", 117038,
          "Magdrezoth has crawled up on the ridge above the cavern, where it can see the coast and the coast can see it. That is the idea. It wants to "
          "be seen.$B$BA pit lord takes a whole group, $n. Let the coast see that, too.",
          "They saw it fall as far away as Valdisdall. I heard the horns."),
    elite(46021, "Thel'draz", "in the Field of Fallen Kings", 118002,
          "The kings of the vrykul lie in that field, and Thel'draz walks among them and makes offers. An army of dead kings would suit a "
          "dreadlord.$B$BKeep them dead. Do not go alone.",
          "The kings sleep on. They would thank you, but better not."),
]

WRAPPER = wrapper(
    45839, "Assault on Stormheim",
    "The Legion has come for Stormheim, $n. They hold the caverns and both shores, and half of the Felskorn have run to them with open arms.$B$B"
    "Break four of their footholds, whichever you can reach. Then their lord commander will come out to see who is doing it.",
    "Four footholds gone, and the lord commander has called out the Felskorn. Take this, and go and meet them.",
    "Four, $n. Any four. The vrykul are taking bets on you already.", "ranged, shield")

BATTLE = battle(
    46110, "Battle for Stormheim", "on the plain south of Valdisdall", (3050, 1500, 164.4), "feet",
    "Lord Commander Alexius is marching on Valdisdall, and the storm drake Aleifir has come down from the peaks to stop that army on the plain in front "
    "of it. A drake is good. A drake with you beside it is better.$B$BGo to the plain. As soon as you stand there, the call goes out to everybody in Stormheim, and a minute "
    "later the portals open. Close them, hold against what comes through, and bring Alexius down.",
    "The vrykul are singing about it, and they gave you a horned helmet in the third verse. Do not correct them.",
    "Alexius still stands before Valdisdall. The drake will not leave, and it cannot win alone.",
    portal=[(118056, 1), (118570, 1)],
    waves=[[(118807, 3), (118808, 1), (118915, 1)], [(118838, 1), (118807, 2), (118808, 1), (118915, 1)]],
    lieutenants=(118915, 118838), guards=[(118808, 1), (118807, 1)], captain=118800, commander=118840,
    allies=[(118789, 1), (3, 2)],
    says=dict(muster="Aleifir gathers all who can fight on the plain south of Valdisdall! The portals open in one minute.",
              portals="The portals are open! Close them before Stormheim is full of demons!",
              waves="They are through! Hold the plain!",
              commander="Kneel, and I will let you serve beside the Felskorn. No? Then lie down.",
              ally="The storm is with you! Strike where my lightning falls!",
              half="Felskorn! Earn what I gave you!",
              won="Alexius is dead! Valdisdall still stands!",
              lost="The plain is silent. The Legion holds the road to Valdisdall, for now."))
