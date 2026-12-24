"""World quests of Stormheim: six zone days, each three field quests, one WANTED, one DANGER. Written by hand; read by q_build.py.

The ids and titles are Blizzard's, the goals are cut out of the weighted bars, the words are ours. The language is in q_common.py.
look = the Legion display we would like and do not have yet (it goes to looks_needed.csv); display = the stand-in until then.
"""
from q_common import bounty, danger, field, kill, one, talk, use

ZONE = "Stormheim"
SCOUT = dict(name="Hjordis Farsight", near=98161)

DAYS = [
    [
        field(41451, "Assault on Hrydshal", "in Hrydshal",
              "The Tideskorn catch storm drakes with harpoons, ride them until they break, and catch new ones. Hrydshal smells of it from here.$B$B"
              "Take the launchers apart. Whoever stands beside one will object, and that is what the axe is for.",
              "This morning I saw a drake over Valdisdall with a rope still on its leg. It was flying the right way: away.",
              kill(10, "Slay", "Tideskorn", [91204, 91205, 100446, 91417, 92367]), use(3, "Break", "harpoon launchers", 251257)),
        field(42177, "Reclaiming Morheim", "in Morheim",
              "Morheim was a village of good people. A curse took them, and then the murlocs took their swords. I do not know which would have made them "
              "angrier.$B$BYes, I do. Bring back the weapons.",
              "I knew the hand that made this one. Look, there, at the hilt. The Bilgefin tried to eat it.",
              kill(10, "Slay", "Bilgefin murlocs", [98498, 98500, 98501, 98502]),
              use(4, "Recover", "stolen armaments", ("Stolen Vrykul Armament", 130, 1.0), at=[98516, 98517, 98518])),
        field(41949, "The Drekirjar Return", "on Thorim's Peak",
              "Up on Thorim's Peak the old drakes sleep, and the Felskorn go from one to the next with a long knife. Small green things carry the bags.$B$B"
              "I would go myself. I have a bad knee, a good sword and no wings. Take the sword part and go.",
              "You have scales in your hair. Leave them there. Up here it means somebody likes you.",
              kill(6, "Slay", "Felskorn dragon killers", [91566, 91244]), kill(6, "Slay", "pilfering imps", [92128, 92206])),
        bounty(43620, "WANTED: Egyl the Enduring", "in the Cave of the Undying", 98188,
               "Egyl has been killed eleven times. There is a song about each. The last three are not very good, the singers are getting tired.$B$B"
               "Make it twelve. And make it stay.",
               "Twelve. I shall write that song myself, and it will have only one verse: that was that."),
        danger(42798, "DANGER: Huntress Estrid", "in Hrydshal", 108822,
               "Estrid shot her first drake at nine and her last friend at thirty. Up there nobody hunts with her any more. They carry the arrows and stay "
               "behind her.$B$BSo you should be more than one, and you should not all stand in front.",
               "She would have liked to know who it was. Somebody who came to the front door, I will say.",
               new=dict(name="Huntress Estrid", base=100446, display=68913, scale=1.5, look=70726), at=[100446]),
    ],
    [
        field(41794, "Drakestalker", "in Nastrondir",
              "The brood of Nithogg fights over Nastrondir, mother against daughter, and whatever falls out of the sky lands on somebody's goats.$B$B"
              "We cannot settle a quarrel between dragons. But we can make it a smaller one.",
              "One goat was carried off and set down again, unharmed, on a roof. Nobody can explain it. The goat will not say.",
              kill(10, "Slay", "squallhunters", [99223, 107258, 107469])),
        field(41927, "Ruining the Runewood", "in the Runewood",
              "The Bonespeakers cut runes into the trees, then into the stones, and now the stones get up and walk.$B$B"
              "The carvers first, then the stones. If you do it the other way round, you will be there all week.",
              "A stone followed you here? Tell it to sit. ... Well. That is a stone, then. My mistake.",
              kill(8, "Slay", "Bonespeakers", [93066, 93070]), kill(4, "Destroy", "stonewardens", [93344, 108856])),
        field(43963, "Vampirates!", "around Dreyrgrot",
              "Pirates I can live with. Dead pirates I can live with. These drink, $n, and I do not mean ale.$B$B"
              "Captain Broketooth runs the Red Blade from the bay, and the crew carries grave goods out of Dreyrgrot. Put the captain down, put the crew down, bring the goods.",
              "No bites? Let me see your neck. Humour me. Good. Good. Sit by the fire anyway.",
              one(108032), kill(8, "Slay", "of the Red Blade", [108029, 108030], done="Red Blade crew slain"), use(4, "Recover", "stolen artifacts", ("Stolen Artifacts", 259, 0.8), at=[108029])),
        bounty(43621, "WANTED: Fathnyr", "on Thorim's Peak", 91803,
               "Every storm drake bows to Thorignir. Fathnyr bows to whoever holds the most meat, and lately that is the Felskorn.$B$B"
               "There is no word in our tongue for a drake like that. There is a price.",
               "The others circled over the peak at noon, all of them, and nobody screamed. That is as good as a thank you gets."),
        danger(42864, "DANGER: Captain Dargun", "in the Helmouth Shallows", 109163,
               "Every ship has a captain, and Helya's ships have captains who never went home. Dargun has been collecting a crew in the shallows. It is nearly "
               "complete.$B$BGo together. If you hear your name called from the fog, it is not one of you.",
               "I heard mine, once. I had thick mittens on, over the ears, by pure luck. Sit down, all of you, there is soup.",
               new=dict(name="Captain Dargun", base=98014, display=65144, scale=1.5, look=69849), at=[105746]),
    ],
    [
        field(41926, "Returning Champion", "in the Valley of the Sword",
              "The Valley of the Sword is where you go to show that you are worth something. The Felskorn, the Bloodtotem and the drogbar went there to show "
              "that you are not.$B$BWalk in as though you had won there before. If you have, all the better.",
              "They asked who you were? And what did you say? Ha! I am going to use that one myself.",
              kill(4, "Defeat", "Felskorn challengers", [96129, 96135, 108306]), kill(4, "Defeat", "Bloodtotem challengers", [96229, 100435, 108289]),
              kill(4, "Defeat", "Mightstone challengers", [96236, 100433, 108283])),
        field(41930, "Valor Calls", "at the Gates of Valor",
              "Skovald's followers camp on the steps of the Gates of Valor and have their victory scratched into the stone by imps. The battle has not even been "
              "fought yet.$B$BGarzareth gives the orders. Clean the steps.",
              "There is one drawing left, you say? What is on it? You? Is it good? Then we keep that one.",
              one(97822), kill(10, "Slay", "followers of Skovald", [97906, 95620, 97816, 97821, 97851])),
        field(43786, "Pesty Nests", "in Haustvald",
              "A raven sees everything, that is why Odyn likes them. The ravens of Haustvald see everything and tell the Bonespeakers.$B$B"
              "Push the nests off the walls. While you are there: the bones in Haustvald get up at night and should be told not to.",
              "One raven flew over and said my name. Only my name, nothing else. I am trying not to think about it.",
              use(5, "Crush", "raven nests", ("Raven Nest", 6191, 0.6), at="go:252690"), kill(8, "Slay", "mystics and boneservants", [93071, 108940])),
        bounty(43624, "WANTED: Isel the Hammer", "in Skold-Ashil", 94413,
               "Isel forges the shields of the shieldmaidens. Each shield is tested, and not on the anvil.$B$B"
               "The last three who held one for her came home in the cart. Find Isel in Skold-Ashil and test the smith.",
               "She said it would hold? They all say that. Here, your gold, and it has held for forty years."),
        danger(42963, "DANGER: Rulf Bonesnapper", "in the Helmouth Shallows", 109317,
               "In the shallows under the Helmouth somebody is breaking bones into short, even pieces. Rulf is making something. A fence, we thought. It has "
               "a gate.$B$BDo not go in there as one or two. And do not let anybody close the gate.",
               "Burnt it? Every stick? You are guests here as long as this roof stands.",
               new=dict(name="Rulf Bonesnapper", base=98014, display=66121), at=[105750]),
    ],
    [
        field(42013, "The Helmouth", "in the Helmouth Shallows",
              "At low tide you can walk to the Helmouth. That is not an invitation. The Helarjar walk the same way, in our direction.$B$B"
              "Turn them round. The hounds come first, then the ones with the axes, and if the water rises where no wave is, that is the skrog.",
              "Your boots are full of fog. Pour it out, no, outside, OUTSIDE.",
              kill(8, "Slay", "Helarjar", [105746, 105748, 105750, 105749]), kill(4, "Slay", "Helhounds", [105532]), kill(1, "Slay", "enraged skrog", [105751], big=True)),
        field(43710, "Dark Runes", "at the Inkbinders Rise",
              "Inkbinders Rise is a school, in a way. There they teach young Runeaxes which runes open a door, and to whom.$B$B"
              "Erase the runes. With your foot, with your sleeve, I do not care, but do not read them aloud.",
              "You moved your lips just now. You did. Drink this. All of it.",
              use(6, "Erase", "dark runes", ("Dark Rune", 465, 0.7), at=[98412, 98411]), kill(8, "Slay", "initiates and inkbinders", [98412, 98411])),
        field(43951, "An Overdue Debt", "on the Terrace of the Watchers",
              "When my mother's village starved, tauren came down from Highmountain with sleds. They never said a word about it afterwards. My mother did, "
              "every winter.$B$BNow the Felskorn hold some of their people on the Terrace of the Watchers. You see how it is, $n.",
              "I gave them my sled. It is the same sled, you understand? She kept it. Now it goes back.",
              talk(5, "Free", "Highmountain prisoners", [94980], new=dict(name="Highmountain Prisoner", base=94980), at=[96129],
                   say="The prisoner grips your arm for a moment, hard, and is gone uphill."),
              kill(8, "Slay", "Felskorn", [96129, 96135])),
        bounty(43626, "WANTED: Thane Irglov", "in Hrydshal", 91892,
               "They call him Irglov the Merciless. He chose the name himself, and then he had to live up to it, and he is a hard-working man.$B$B"
               "He sits above Hrydshal and watches others do the work these days. Go up and wake him.",
               "Was he surprised? They always are, the ones who pick their own names. Take your gold."),
        danger(42964, "DANGER: Lagertha", "in Skold-Ashil", 109015,
               "Lagertha wanted to be a val'kyr more than anybody ever did. Eyir looked at her for a long time and said no. Never ask me what Lagertha did to "
               "the next one who was told yes.$B$BSeveral of you, please. She knows how to deal with one.",
               "I drank to her last night, when nobody was looking. It could have gone otherwise. It mostly can.",
               new=dict(name="Lagertha", base=93584, display=70977, scale=1.5, look=70811), at=[93584]),
    ],
    [
        field(41984, "The Creeping Mists", "at Tideskorn Harbor",
              "Fog has rules. It comes in the evening, it goes in the morning, it does not sing. The fog at Tideskorn Harbor sings.$B$B"
              "The mistcallers make it, and in the middle of it their friends walk ashore. I would like to see my own harbour again.",
              "I can see the end of the pier! And there is a hole in it. And there is Olaf, in the hole. Excuse me.",
              kill(6, "Slay", "Helmouth mistcallers", [105748], new=dict(name="Helmouth Mistcaller", base=105748), at="ref:105502"),
              kill(5, "Slay", "Helmouth cursewalkers", [105525])),
        field(43827, "Stormwing the Portals", "at the Gates of Valor",
              "Three portals burn before the Gates of Valor. Odyn could close them with one word, and Odyn wants to see whether we do it ourselves.$B$B"
              "I have opinions about that. Close the portals, and I will keep my opinions.",
              "Then he has seen it. I hope he was sitting comfortably.",
              use(3, "Close", "Felskorn portals", ("Felskorn Portal", 1327, 0.7), at=[97983, 97984, 97985]), kill(8, "Slay", "Felskorn", [97816, 97821, 97851])),
        field(44893, "Direbeak Swarm!", "on Gull Rock",
              "It is called Gull Rock because there were gulls. There are no gulls on it now. There is something that runs like a horse and bites like one, too."
              "$B$BThe Direbeaks breed twice a year and have forgotten to stop. Remind them.",
              "I went out to look and I heard a gull. One. It sounded very smug.",
              kill(10, "Slay", "Direbeaks", [115677], new=dict(name="Young Direbeak", base=115677, display=73923, look=73924), at="ref:115678"),
              kill(4, "Slay", "Direbeak nest-keepers", [115665], new=dict(name="Direbeak Nest-Keeper", base=115665, display=70059, look=70058), at="ref:115663")),
        bounty(43627, "WANTED: Tiptog the Lost", "on the Amberfall Mesa", 93166,
               "Tiptog has two heads and one map. One head cannot read it and the other will not admit it. They have been lost since autumn, and they eat "
               "whoever they ask the way.$B$BGive them directions, $n.",
               "Straight ahead and then down, was it? Good directions. Your gold."),
        danger(42785, "DANGER: Den Mother Ylva", "on the Amberfall Mesa", 108790,
               "Wolves leave our sheep alone if we leave them the sick ones. That was the bargain, my grandfather made it. Then Ylva got her first litter "
               "under a cursed moon, and now she takes the shepherds.$B$BShe has a den full. You bring a den full as well.",
               "Grandfather would have wept. Then he would have gone out and spoken to the next one. So I will do that.",
               new=dict(name="Den Mother Ylva", base=107753, display=70587, scale=2.2, look=70702), at=[107753]),
    ],
    [
        field(44923, "Helarjar Landing: Vrekt", "in Vrekt",
              "Longships in the south, without a sail, against the wind. They landed at Vrekt, and Vaettfang walked ashore as though it were owed to them.$B$B"
              "Helya sends her favourites. We send ours. That is you, in case you wondered.",
              "They are putting to sea again! No, wait. The ships are. There is nobody in them. Oh, well done!",
              one(98014, new=dict(name="Vaettfang", base=98014, display=65144, scale=1.35, look=66181), at=(1823, 754, 82, 3.0)),
              kill(8, "Slay", "Helarjar marauders", [105746], new=dict(name="Helarjar Marauder", base=105746), at="ref:116601"),
              kill(4, "Slay", "cursed sea dogs", [105525], new=dict(name="Cursed Sea Dog", base=105525), at="ref:116600")),
        field(43745, "Culling the Storm", "in Hrydshal",
              "A drake that has worn a Tideskorn saddle for a year does not fly home when you cut the strap. It burns the hand, whichever hand it is.$B$B"
              "I do not ask for this gladly. The tormented ones cannot be calmed. Let them down, $n.",
              "We will not make a song about it. But I will remember, and so should you.",
              kill(8, "Slay", "Stormwing drakes", [91202]),
              kill(2, "Slay", "tormented skysunders", [91202], new=dict(name="Tormented Skysunder", base=91202, display=67203, scale=1.6, look=67129), at=[91202], big=True)),
        field(43721, "The Helarjar Have Surfaced", "on Shield's Rest",
              "On Shield's Rest lie the kings, and round the kings lie their ships. Now something crawls out of the water at night and tries the doors.$B$B"
              "These are not the thin grey ones from the shallows. These were chosen. Take somebody along, if you have somebody.",
              "All the doors shut? All of them? I ask because I counted them last night, in the dark, and I came to one more.",
              kill(5, "Slay", "chosen Helarjar", [105746], new=dict(name="Chosen Helarjar", base=105746), at="ref:111325", big=True)),
        bounty(43438, "WANTED: Nameless King", "in the Field of Fallen Kings", 92763,
               "They took everything from this king: crown, name, even the face on the stone. What did he do? Nobody will say it. That is part of the punishment.$B$B"
               "Now he is up and asks everyone the same question. Answer him with iron.",
               "He asked you as well? And did you tell him? Good. Nobody should know that. Your gold."),
        danger(42806, "DANGER: Fjorlag, the Grave's Chill", "at Tideskorn Harbor", 108827,
               "Fjorlag was buried at sea in full armour, deep, with stones. It took Fjorlag two hundred years to walk back, and along the way it got "
               "cold.$B$BWarm clothes. Many friends. And somebody has to look behind you the whole time.",
               "My beard had ice in it this morning, indoors. It has just now started to drip. I thought: ah. They have done it.",
               new=dict(name="Fjorlag, the Grave's Chill", base=108940, display=70780, scale=1.9, look=60399), at=[105525]),
    ],
]
