"""Legion Assault on Azsuna: five fields, four elites, the wrapper and the closing battle. Written by hand; read by a_build.py.

CAST: who(name, base, ...) one line per kind of enemy. The key is Legion's own creature (its spawns are the places, its look is what we want);
base is a staged creature of the zones that lends its spells and, without display=, its look. Ids and titles are Blizzard's, the words are ours.
"""
from a_words import battle, elite, field, kill, one, talk, use, who, wrapper

ZONE = "Azsuna"

CAST = {
    # The Soul Harvesters
    116205: who("Hellwing Doombringer", 107720),
    116204: who("Savage Dreadstalker", 91645),
    116219: who("Foul Soulkeeper", 114904),
    116282: who("Doomsworn Sorcerer", 107368),
    116281: who("Doomsworn Harbinger", 106150),
    116297: who("Doom Lord Kro'nak", 97642, display=65308),
    # On Unhallowed Grounds
    116566: who("Fel Corruptor", 110025, display=60047, scale=0.45),
    118782: who("Felblade Devastator", 101943),
    118783: who("Dreadflame Corruptor", 92450),
    116521: who("Dreadflame Corruptor", 107368),
    116664: who("Corrupted Brute", 106629, drop=(216847,), casts=((7, 11, 14, 19, 204179, 2, "Rend Flesh"),)),
    118753: who("Corruptor Hel'drath", 100019),
    # The Burning Shores
    116425: who("Burning Fiend", 111766),
    118831: who("Shorefall Infernal", 93619),
    118827: who("Hatefire the Burning", 109630, display=68732),
    # Weaving Fel Webs
    120107: who("Webbed Victim", 105676),
    120017: who("Felcrawler Eggs", 113420, display=42349, scale=0.6),
    120018: who("Felcrawler", 107103),
    # Release the Wardens!
    116027: who("Felhound", 90173),
    116026: who("Wrathguard Doomblade", 90230),
    115558: who("Felwing Terror", 93556),
    117792: who("Qixgor the Hungerer", 97942, display=47189, scale=0.4, arms=False),
    # elites
    117056: who("Felcaller Thalezra", 107217),
    117068: who("Thaz'gul", 92802, drop=(219367,)),
    116955: who("Garthulak the Crusher", 97944, display=65304),
    117061: who("Kozrum", 107521),
    # the battle
    119515: who("Foul Dreadbringer", 114875, display=63143),
    119516: who("Frenzied Dedicant", 90661),
    119517: who("Frenzied Dedicant", 107368),
    119466: who("Dread Captor", 99485, drop=(182217,)),
    119524: who("Shrieking Hellbat", 93556),
    119467: who("Grand Inquisitor", 97942, display=64719),
    119453: who("Felweaver Axtris", 100019, display=71290),
    118975: who("Fel Commander Xeritas", 107521, scale=1.6, casts=(
        (6, 9, 13, 17, 185827, 1, "Blazing Arc"), (18, 22, 26, 32, 223440, 1, "War Stomp"))),
    119574: who("Prince Farondis", 89943, display=60845, scale=1.15, arms=False),
    119573: who("Azurewing Keeper", 89943),
}

FIELDS = [
    field(45134, "The Soul Harvesters", "at Nor'Danil Wellspring",
          "The Legion has found Nor'Danil Wellspring, and the dead who never left it. Soulkeepers walk between the pools and pull them out by the "
          "throat.$B$BKill the harvesters. Kro'nak leads them, a doom lord that keeps count of every soul. End the count.",
          "The pools are still again. Some of those voices are older than Dalaran.",
          "Something still moves at the wellspring, and it is not the water.",
          kill(12, "Slay", "soul harvesters", {116281: 6, 116282: 5, 116204: 6, 116219: 4}),
          kill(2, "Slay", "Hellwing doombringers", {116205: 4}, big=True),
          one(116297)),
    field(46116, "On Unhallowed Grounds", "in Farondale",
          "Farondale buried its dead with care. Now demons drive their corruptors into that same soil, and whatever the fel touches there will not "
          "lie still for long.$B$BBreak the corruptors, $n, and the hands that set them. Hel'drath gives the orders.",
          "The ground will be sour for years. But it is ground again, and not a door.",
          "Leave one corruptor standing and it all begins again.",
          kill(4, "Destroy", "fel corruptors", {116566: 8}, still=True),
          kill(10, "Slay", "demons of Farondale", {118782: 6, 118783: 5, 116521: 4, 116664: 3}),
          one(118753)),
    field(46146, "The Burning Shores", "on the Old Coast Path",
          "They fell out of the sky along the Old Coast Path, and they were burning before they landed. The one called Hatefire has not stopped "
          "since.$B$BPut the fires out. All of them have legs, so you will find them.",
          "I can smell the sea again. An hour ago it was only sulfur.",
          "The coast still smokes. I can see it from here.",
          kill(9, "Slay", "burning fiends", {116425: 16}, minus=True, at=(-366, 6892, 4, 85)),
          kill(5, "Slay", "Shorefall infernals", {118831: 9}, at=(-366, 6888, 4, 80)),
          one(118827)),
    field(46263, "Weaving Fel Webs", "in the Lost Orchard",
          "Somebody let felcrawlers loose in the Lost Orchard. The workers who went to look are still there, wrapped up between the trees, and "
          "alive for now.$B$BCut them out, and crush every egg you see. Spiders of that size need no children.",
          "They came back on their own feet and asked for wine first. They will be fine.",
          "There are people hanging in those trees, $n. Hurry.",
          talk(4, "Free", "webbed victims", {120107: 9}, say="Air... the legs, did you see the legs? Which way is out?"),
          kill(12, "Crush", "felcrawler eggs", {120017: 24}, still=True),
          kill(6, "Slay", "felcrawlers", {120018: 11}, at=120017)),
    field(45058, "Release the Wardens!", "in the hills of Farondale",
          "The Azurewing had wardens in the hills above Farondale. The Legion has the wardens now, in cages, and lets the hounds feed on their "
          "magic.$B$BOpen the cages and kill what stands around them. The one that eats most is called Qixgor.",
          "They flew home, a little thin. Senegos has counted them twice.",
          "Every hour in there costs them more than you and I ever had.",
          use(4, "Open", "wardens' cages", ("Warden's Cage", 26854, 1.0), 8, at=(785, 5857, 118, 95)),
          kill(10, "Slay", "demons that guard the wardens", {116027: 7, 116026: 6, 115558: 4}, at=(785, 5857, 118, 95)),
          one(117792, at=(784, 5851, 118))),
]

ELITES = [
    elite(46161, "Felcaller Thalezra", "on the hill east of Faronaar", 117056,
          "Felcaller Thalezra stands on a hill and calls. Every hour something answers.$B$BThree of you can end it, if one of you "
          "can take a blow.",
          "Silence on the hill. I had forgotten what that sounds like."),
    elite(46163, "Thaz'gul", "between Zarkhenar and the Lost Orchard", 117068,
          "Thaz'gul came through first, before the portals were steady, and lost half a horn on the way. It blames us for the horn.$B$BGo with "
          "others. It hits like a falling gate.",
          "It will not grow back now. My thanks."),
    elite(46166, "Garthulak the Crusher", "in the Greenway", 116955,
          "Garthulak has torn up a mile of the Greenway, for no reason anyone can name. The supply carts can no longer pass.$B$BStop the brute "
          "before it finds the bridge. Take friends along.",
          "The carts roll. The drivers send you half a cheese, which I ate."),
    elite(46167, "Kozrum", "in the Llothien Highlands", 117061,
          "From the highlands Kozrum can see every road in Azsuna, and the Legion's commander sees through Kozrum.$B$BPut out those eyes. It "
          "is a fel lord, so do not go alone.",
          "The commander is blind up there now. Good."),
]

WRAPPER = wrapper(
    45838, "Assault on Azsuna",
    "The Legion has come for Azsuna, $n. This is no patrol. They hold the wellspring, the coast and the graves, and they want the rest by "
    "evening.$B$BBreak four of their footholds, whichever you can reach. Then the one who leads them will have to come down.",
    "Four footholds gone, and their commander has landed to see why. Take this, and get your weapon out again.",
    "Four, $n. Any four. Then we will see who gives the orders.", "ring, trinket")

# where: in the ruins, on open ground 176 yards from the nearest world quest; the scenario's own ground (map 1705)
BATTLE = battle(
    46199, "Battle for Azsuna", "in the Ley-Ruins of Zarkhenar", (1050, 5970, 85.3), "legs",
    "Fel Commander Xeritas has landed in the Ley-Ruins of Zarkhenar, and Prince Farondis is on the way to meet it. The prince cannot win that "
    "alone.$B$BGo to the ruins. As soon as you stand there, the call goes out to everybody in Azsuna, and a minute later the portals open. "
    "Close them, hold against what comes through, and bring Xeritas down.",
    "Azsuna holds. The prince asks me to thank you, and that does not happen often.",
    "Xeritas still stands in the ruins. Do not let the prince wait.",
    portal=[(119517, 1), (119524, 1)],
    waves=[[(119515, 1), (119516, 2), (119524, 2)], [(119466, 2), (119516, 2), (119467, 1)]],
    lieutenants=(119467, 119515), guards=[(119517, 1), (119466, 1)], captain=119453, commander=118975,
    allies=[(119574, 1), (119573, 2)],
    says=dict(muster="Prince Farondis gathers all who can fight in the Ley-Ruins of Zarkhenar! The portals open in one minute.",
              portals="The portals are open! Close them before Azsuna is full of demons!",
              waves="They are through! Hold the ruins!",
              commander="So this is what holds up my army. Dig your graves here, there is room.",
              ally="I lost this land once. Not again.",
              half="More of you? Good. Come to me, my hounds are hungry!",
              won="Xeritas is dead! Azsuna is still ours!",
              lost="The ruins are silent. The Legion holds them, for now."))
