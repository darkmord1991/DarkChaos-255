"""Legion Assault on Highmountain: five fields, four elites, the wrapper and the closing battle. Shapes and rules: a_azsuna.py, a_words.py.

CAST keys below 100 are kinds of our own: Legion has no such creature, their places are given or those of the other enemies of the goal.
"""
from a_words import battle, elite, field, kill, one, talk, who, wrapper

ZONE = "Highmountain"

CAST = {
    # Wolves of the Legion
    119211: who("Captured Icefang Pup", 106869),
    119189: who("Felcorrupted Alpha", 97957, scale=1.4),
    1: who("Felcorrupted Icefang", 94098, casts=((3, 6, 9, 13, 196255, 2, "Bite"),)),
    # Swarming Skies
    119186: who("Skyhorn Interceptor", 95722, type=7),
    119199: who("Eredar Portal-Keeper", 107368),
    119858: who("Felwing Terror", 90659),
    2: who("Legion Portal", 110025, display=28287, scale=1.5),
    # Class Dismissed
    118051: who("Novice Warbull", 95290, type=7),
    119449: who("Demonic Tome", 101987),
    119450: who("Portal", 110025, display=28287),
    119503: who("Pedagogue Gandorak", 107720, display=66410),
    # From the Skies They Fel
    119489: who("Felsiege Infernal", 93619),
    119496: who("Frozen Infernal", 93619),
    119490: who("Skycaller Drez'mal", 100019),
    # Borne of Fel
    3: who("Feltotem Fiendcaller", 96307, type=7),
    4: who("Feltotem Bloodguard", 95290, type=7),
    5: who("Captive Drogbar", 96453, type=7),
    119140: who("Ritualist An'xa", 107217),
    # elites
    117993: who("Zar'vok", 114875),
    117040: who("Gelgothar", 112399),
    117053: who("Orgrokk", 97944),
    117074: who("Shel'zuul", 112385),
    # the battle
    120097: who("Twisted Nether-Mage", 92450),
    120060: who("Felstone Wrathguard", 90230, display=64006),
    120102: who("Infernal Crusher", 93619),
    119860: who("Fel-touched Pyromage", 106150),
    117827: who("Grand Inquisitor", 97942, display=64719),
    120080: who("Garadrath", 116257, display=880029, scale=0.8, kit="brute", drop=(224548,)),
    119579: who("Fel Commander Erixtol", 97642, display=65308, scale=1.3, casts=((8, 11, 15, 19, 185827, 1, "Blazing Arc"),)),
    119850: who("Mayla Highmountain", 93826, scale=1.1, casts=((4, 6, 9, 12, 11971, 2, "Sunder Armor"),)),
    119854: who("Highmountain Protector", 99708, drop=(8078,)),
}

FIELDS = [
    field(46194, "Wolves of the Legion", "in the Howling Hills",
          "The Icefangs of the Howling Hills never bothered anybody who left them alone. The Legion did not leave them alone. The old wolves drink "
          "fel now, and the pups are tied up beside them and wait their turn.$B$BCut the pups loose, $n. For the old ones it is too late. Make it "
          "quick.",
          "The pups have found the den by themselves. They howl very badly. It is a start.",
          "You can hear the pups from the road, if the wind is right.",
          talk(4, "Free", "captured Icefang pups", {119211: 8}, say="%s sniffs at your hand and bolts for the den.", emote=True, at=(4497, 3622, 853, 100)),
          kill(8, "Slay", "felcorrupted Icefangs", {1: 11}, at=(4497, 3622, 853, 100)),
          kill(2, "Slay", "felcorrupted alphas", {119189: 4}, big=True, at=(4497, 3622, 853, 100))),
    field(46195, "Swarming Skies", "in Darkfeather Valley",
          "Three riders of the Skyhorn went up over Darkfeather Valley, and three eagles came down. The sky there belongs to felbats now, and more "
          "of them come out of the portals.$B$BClose the portals, clear the valley, and get our people on their feet.",
          "They are up in the air again and already complain about the wind.",
          "No eagle flies over that valley while a portal stands in it.",
          talk(3, "Revive", "wounded Skyhorn interceptors", {119186: 7}, say="My eagle first. No? Fine. Give me your arm, then."),
          kill(3, "Close", "Legion portals", {2: 6}, still=True, at=119191),
          kill(9, "Slay", "demons in the valley", {119199: 5, 119858: 9})),
    field(46196, "Class Dismissed", "in the Feltotem Caverns",
          "The Feltotem run a school down there. The young bulls learn to call demons, a dreadful teacher corrects their pronunciation, and the best "
          "of the class may walk through the portal.$B$BBurn the books, shut the portals and end the lesson. Gandorak is the one with the pointer.",
          "No school today. I knew a few children who would have paid you for that.",
          "Class is still in session, $n.",
          kill(4, "Burn", "demonic tomes", {119449: 8}, still=True),
          kill(10, "Slay", "novice warbulls", {118051: 18}),
          kill(2, "Close", "portals", {119450: 5}, still=True),
          one(119503)),
    field(46197, "From the Skies They Fel", "on Snowblind Mesa",
          "It has been raining infernals on Snowblind Mesa. Some of them hit the ice so hard that they are stuck in it. Those will not stay stuck.$B$B"
          "Shatter them while they are cold, fight the ones that are not, and stop the skycaller who throws them. Drez'mal is the name.",
          "Only snow comes down now. I never thought I would be glad of snow.",
          "Look up from time to time while you are out there.",
          kill(4, "Shatter", "frozen infernals", {119496: 7}, still=True, at=119489),
          kill(6, "Slay", "felsiege infernals", {119489: 9}),
          one(119490)),
    field(46193, "Borne of Fel", "in the village of the Feltotem",
          "The Feltotem took prisoners from the Stonedark, and a ritualist named An'xa is teaching them what fel tastes like. The drogbar are "
          "strong. That only means it takes longer.$B$BOpen their bonds and break up the ritual.",
          "The Stonedark carried two of their own home and sang all the way. Badly, but all the way.",
          "The drums are still going. That means the ritual is, too.",
          talk(4, "Free", "captive drogbar", {5: 8}, say="You good. An'xa bad. Where is my hammer?", at=(5560, 5545, 26, 90)),
          kill(10, "Slay", "Feltotem", {3: 8, 4: 9}, at=(5560, 5545, 26, 95), done="Feltotem slain"),
          one(119140)),
]

ELITES = [
    elite(46192, "Zar'vok", "at Stonehoof Watch", 117993,
          "The watch at Stonehoof has nobody left who keeps watch. Zar'vok stands there now and looks down on the whole valley.$B$BIt is a doomguard, and it "
          "sees you coming. So come as three, from three sides.",
          "There are eyes on the valley again, and they are ours."),
    elite(46184, "Gelgothar", "at the Sepulcher of the Sky", 117040,
          "The Skyhorn lay their dead to rest up there, close to the wind. Now Gelgothar is trampling between the graves.$B$BThe tribe wants the pit "
          "lord gone before the next funeral. Go with others.",
          "The Skyhorn have put your name into a song. I am told that this is binding."),
    elite(46188, "Orgrokk", "on Windripper Peak", 117053,
          "Orgrokk climbed Windripper Peak and throws rocks from the top. It is a simple plan. It works.$B$BGo up there, all of you at the same "
          "time, so that it has to choose.",
          "Good. The last rock landed in my soup."),
    elite(46189, "Shel'zuul", "in Pinerock Basin", 117074,
          "Hunters from the basin come home and do not remember where they were. Shel'zuul remembers. A dreadlord never wastes a hunter.$B$BFind it "
          "in Pinerock Basin, and do not go there alone.",
          "Two of the hunters remembered their names this morning. It is getting better."),
]

WRAPPER = wrapper(
    45840, "Assault on Highmountain",
    "The Legion has come for Highmountain, $n. They come through portals in the valleys and out of the sky over the mesa, and the Feltotem hold the "
    "door open for them.$B$BBreak four of their footholds, whichever you can reach. Then their commander will have to climb the mountain in person.",
    "Four footholds gone, and their commander is climbing, in a very bad mood. Take this. You will need it at the top.",
    "Four, $n. Any four. The mountain is patient, but not that patient.", "one hand")

BATTLE = battle(
    46182, "Battle for Highmountain", "at Thunder Totem", (4010, 4590, 665.6), "hands",
    "Fel Commander Erixtol wants Thunder Totem, and Mayla Highmountain has sent back one word: come. She means it.$B$BGo to her. As soon as you "
    "stand there, the call goes out to everybody in Highmountain, and a minute later the portals open. Close them, hold against what comes through, "
    "and bring Erixtol down.",
    "The drums have not stopped since. Mayla says it is for you. My ears say it is enough.",
    "Erixtol still stands below the totem. Do not let the tribes do this alone.",
    portal=[(120097, 1), (119858, 1)],
    waves=[[(120102, 1), (120060, 2), (119858, 2)], [(119860, 2), (120060, 2), (117827, 1)]],
    lieutenants=(120102, 117827), guards=[(120097, 1), (120060, 1)], captain=120080, commander=119579,
    allies=[(119850, 1), (119854, 2)],
    says=dict(muster="Mayla Highmountain gathers all who can fight at Thunder Totem! The portals open in one minute.",
              portals="The portals are open! Close them before the mountain is full of demons!",
              waves="They are through! Hold Thunder Totem!",
              commander="A mountain full of cattle. My hounds will eat for a year.",
              ally="The tribes stand together! Come and see what that means, demon!",
              half="You climb well, for meat. Guards! Throw them off my mountain!",
              won="Erixtol is dead! The mountain stands!",
              lost="The drums have fallen silent. The Legion holds the foot of the totem, for now."))
