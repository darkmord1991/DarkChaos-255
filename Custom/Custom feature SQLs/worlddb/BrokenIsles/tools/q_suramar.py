"""World quests of Suramar: six zone days, each three field quests, one WANTED, one DANGER. Written by hand; read by q_build.py.

The ids and titles are Blizzard's, the goals are cut out of the weighted bars, the words are ours. The language is in q_common.py.
The zone's own enemies are level 249-253 here and still attack a player of 255, so the copies have less health and damage (EASE in q_build.py).
"""
from q_common import bounty, danger, field, kill, one, talk, use

ZONE = "Suramar"
SCOUT = dict(name="Thaleon Softstep", near=111675)

DAYS = [
    [
        field(42071, "Honoring the Past", "in Tel'anor",
              "Tel'anor was a school before the shield, and a graveyard after it. Ten thousand years we sat behind that shield and never once sent flowers.$B$B"
              "Set the monuments upright again. The dead will not know you and will fight you for it. Be gentle, but be quick.",
              "I found the name of my teacher on one of them. Spelled wrong. She would have been furious.",
              use(5, "Restore", "ancient monuments", 253095), kill(6, "Defeat", "disturbed spirits", [97729, 97732, 111614])),
        field(42111, "Aggressive Reconnaisance", "in Felsoul Hold",
              "I can walk through a locked door without a sound. In Felsoul Hold that is no use, there are no doors, and everybody there smells better than "
              "a hound.$B$BSo we do it your way: loudly. Take the plans from the artificers while they are looking at the hole in the wall.",
              "Burnt at the edges, blood on the back, and all of it legible. You have a talent.",
              kill(10, "Slay", "demons of Felsoul Hold", [99762, 99765, 106339, 108314]), use(3, "Take", "war plans", ("Felsoul War Plans", 210, 1.0), at=[106339])),
        field(43932, "Forces of Oppression", "in the Evermoon Commons",
              "In the Evermoon Commons they check your papers when you buy bread. If the papers are good, they check your bread.$B$B"
              "The Duskwatch does it, and the Legion looks over its shoulder. People down there have forgotten that anyone can say no. Say it for them, $n.",
              "Someone has written \"no\" on a wall in the Commons. Only that. By noon it was on nine walls.",
              kill(8, "Slay", "Duskwatch soldiers", [114472, 114474, 114468, 114470]), kill(2, "Slay", "Legion overseers", [107521, 113633], at=[114474, 114472, 114470], big=True)),
        bounty(42795, "WANTED: Sanaar", "in the Falanaar Arcway", 105739,
               "Sanaar was one of us and is now half of something else. The spider half is the friendlier one.$B$B"
               "It hunts along the arcway at Falanaar, close to the teleporter we need. I am sorry to put it like that.",
               "I knew the voice, you know. We sang together. Take the gold, please, before I say any more."),
        danger(42799, "DANGER: Oglok the Furious", "at the Felborne Outpost", 105899,
               "The Felborne have an ettin on a chain. Every day they feed it something green, and every day the chain is a little shorter, because it "
               "swallows a link.$B$BGo before it gets to the end. Go together.",
               "They are asking for a new chain in the city, the Felborne. A smaller one. I had to laugh, quietly, in a cupboard."),
    ],
    [
        field(42082, "The Shattered Locus", "at the Shattered Locus",
              "When the locus broke, the magic ran down into the cave and the crystals drank it. Now some of them have faces and others have legs.$B$B"
              "We need the shards that still hum. Whatever tries to keep them from you has more than enough.",
              "Listen, it hums in the third octave. That is a week of life for somebody at Shal'Aran. Thank you.",
              kill(6, "Slay", "shardmaidens", [105554]), kill(4, "Slay", "shardback skitterers", [105613]),
              use(4, "Gather", "energetic shards", ("Energetic Shard", 1667, 0.6), at=[105554])),
        field(42209, "Freeing the Taken", "on the Terrace of Order",
              "They call it the Terrace of Order. They bring people there who asked for a second cup of arcwine, or who asked why there is no second cup.$B$B"
              "Whoever is judged on that terrace is not seen again. So be there before the judge is.",
              "They came in through the cellar, one by one, and each of them asked for you. I said: tall, short, I do not know, it was dark.",
              talk(4, "Free", "accused citizens", [108068, 108070], say="A look over the shoulder, a whispered word of thanks, and the citizen melts into the crowd."),
              kill(6, "Slay", "Duskwatch guards", [108096, 111446])),
        field(44817, "Stirring the Swarm", "in the Twilight Vineyards",
              "The mana wyrms above the vineyards are lazy, fat and very beautiful. They are also blind with hunger the moment something pulses.$B$B"
              "I have set beacons between the vines. Light them. Then deal with the guards who come to see what is glowing, while the wyrms deal with the wine.",
              "An entire press house, empty! They drank the barrels! Elisande will have to serve water.",
              use(3, "Light", "leypulse beacons", ("Leypulse Beacon", 3080, 0.4), at=[116554, 116555]), kill(8, "Slay", "Duskwatch guards", [116554, 116555])),
        bounty(44010, "WANTED: Oreth the Vile", "in Ambervale", 110577,
               "A withered remembers nothing. That is what is so sad about them. Oreth remembers. That is what is so bad about Oreth.$B$B"
               "Our people gather in Ambervale when they feel it coming, and Oreth waits there for them.",
               "Two of ours came back from Ambervale last night. They say it was only quiet, and birds. Your payment."),
        danger(42797, "DANGER: Scythemaster Cil'raman", "in the Falanaar Arcway", 105728,
               "Among the fal'dorei one alone still carries a weapon, and carries it well. Cil'raman trained the guard of Falanaar, and then ate it.$B$B"
               "Several of you, $n, and stand apart from each other. One stroke is said to be enough for three.",
               "The last scythe of Falanaar. I will hang it up somewhere high, with the blade to the wall."),
    ],
    [
        field(42089, "The Fallen Ones", "in the Falanaar Arcway",
              "The people of Falanaar shut themselves in to be safe. What they became in there you will see for yourself. Bring fire, if you have any.$B$B"
              "Some things in the webs still move. If it has two legs, let it out.",
              "Four? You found four, alive? I had written down none. I am very fond of being wrong.",
              kill(8, "Slay", "fal'dorei", [105623, 105625]), talk(4, "Free", "webbed victims", [105676], say="The web tears. Somebody inside gasps, coughs, and runs for the light.")),
        field(45307, "Claws for Alarm!", "in the Sashj'tar Ruins",
              "A lobster came to see me. I do not drink, I have given it up. It stood there, it had a hat on, and it was most upset.$B$B"
              "The naga at the Sashj'tar Ruins have a new cook, and the cook has a big pot. I gave my word, $n. To a lobster. Please help me keep it.",
              "The lobster was here again. It has left you this money. I do not ask questions any more.",
              one(116489, the=True), kill(8, "Slay", "Sashj'tar naga", [100998, 100999]), kill(2, "Slay", "Sashj'tar enforcers", [102913], big=True)),
        field(43814, "Unspeakable Collaborators", "at the Midnight Court",
              "At the Midnight Court they drink to the Legion's health. The Legion has given them wings, horns, a second youth. It looks dreadful, by the way.$B$B"
              "They are strong now, and there is always a friend standing beside them. You could do with one, too.",
              "They are not laughing at the court this evening. I went past on purpose. It was wonderfully dull.",
              kill(5, "Slay", "felborne nobles", [111730, 111747, 111749, 111750], big=True)),
        bounty(44015, "WANTED: Mal'Dreth the Corruptor", "in the hills of Meredil", 110024,
               "An eredar sits in the hills behind Meredil and talks to our people. Only talks. In the evening they come home, and by the next morning they have packed.$B$B"
               "I listened for a moment myself. It was a very good offer. Hurry.",
               "Gone? Then I can unpack my bag. No, it is nothing. A few shirts. Here is your money."),
        danger(44113, "DANGER: Achronos", "above the city of Suramar", 112705,
               "Achronos was built to guard one door for one night. That was eight thousand years ago. Nobody could find the word that turns it off.$B$B"
               "I have looked for that word for half my life. Forget the word. Take four friends.",
               "It was \"please\"? You are joking. Tell me you are joking."),
    ],
    [
        field(42169, "Left for Dead", "in Felsoul Hold",
              "The Legion does not waste walls on prisoners. In Felsoul Hold they shackle them to the floor and forget them. Some have been forgotten for months.$B$B"
              "Get the shackles off. Then make sure that nobody follows them out.",
              "One of them would not let go of my hand. So I wrote this with the other one. Excuse the scrawl.",
              talk(5, "Free", "captives", [102442, 102713, 102750, 102751, 102752], say="The shackle springs open. The captive stares at it, then at you, then at the way out."),
              kill(6, "Slay", "jailers", [99581, 101878])),
        field(43930, "Fiends of Tel'anor", "in Tel'anor",
              "Tel'anor has two kinds of tenant: the ones who died there and the ones who nest there. They cannot stand each other, and between them stands "
              "a library I would very much like to see.$B$BBoth, please. In whatever order they come.",
              "I read for an hour! Someone threw a stone at me from above, but only one, and with no real conviction.",
              kill(5, "Defeat", "restless spirits", [97729, 97732, 111614]), kill(6, "Slay", "Cliffclutch harpies", [98306, 113573])),
        field(44805, "In the Thick of It", "in the Crimson Thicket",
              "Whoever flees from the city flees through the Crimson Thicket, and Captain Fiora knows it. She has people behind every third tree, with nets.$B$B"
              "Do me a favour and be the first one today that they should not have caught.",
              "Eleven came through tonight, with children. One of them asked why there was nobody in the wood. I said: somebody was.",
              one(116223), kill(8, "Slay", "Felborne hunters", [116218, 100778, 117412])),
        bounty(44022, "WANTED: Shal'an", "in Ambervale", 109054,
               "On the papers it says Subject 12. The magisters wanted to know how long one can go without. They stopped writing at day 90, and the last page has "
               "been chewed.$B$BIts name was Shal'an. Please use it, when you do it.",
               "Did you say the name? Good. Then somebody has said it. Your payment, and I would like to be alone for a while."),
        danger(44119, "DANGER: Volshax, Breaker of Will", "in the city of Suramar", 112760,
               "Volshax never touches anyone. It asks you what you are most afraid of, and you hear yourself answer.$B$B"
               "Go as a group, and tell each other beforehand. Then it has nothing left to ask.",
               "And? What did you... No. That is exactly the kind of question. Forgive me. Here, sit, drink something."),
    ],
    [
        field(43435, "The Battle Rages On", "in the Athenaeum of the Moon Guard",
              "The Moon Guard kept a library for ten thousand years, and nobody outside knew that it was the better one. Elisande knows it now.$B$B"
              "Her soldiers are carrying it off by the shelf. I ask you as somebody who can read: stop them.",
              "They saved the star charts, the poems and a book on soup. The Moon Guard say the soup was the most important.",
              kill(10, "Slay", "Nightborne invaders", [111599, 111527, 111530]), kill(2, "Slay", "Nightborne siegecasters", [101783])),
        field(44857, "Not There, Not Then, Not Forever", "in the Dappled Hollow",
              "The Dappled Hollow is the last place near the city with proper moss. The satyrs have found it, and put up their ugly little totems.$B$B"
              "I learned to walk quietly on that moss. I want nobody to have to learn it on ash.",
              "There was a doe there this morning. She did not hear me. You see, I can still do it.",
              kill(6, "Slay", "darkfiend despoilers", [106764]), kill(4, "Topple", "darkfiend totems", [106765], minus=True, still=True)),
        field(44815, "Sick of the Sycophants", "between the Moonlit Landing and the Gilded Market",
              "They hang out banners. They inform on their neighbours. When a demon tells a joke they laugh until they have to sit down.$B$B"
              "I bow to them on the street every day, $n. I have done so for years, and my back hurts. Go down to the water once and do not bow.",
              "I walked home upright. Nobody noticed. My back is so much better, you would not believe it.",
              kill(14, "Slay", "Loyalist sycophants", [111489, 111490])),
        bounty(44021, "WANTED: Hertha Grimdottir", "in the Crimson Thicket", 103223,
               "A vrykul has moved into the Crimson Thicket. She came for the hunting, she says. We thought she meant the deer.$B$B"
               "She has a string of ears. They are long ears. I will not say more than that.",
               "I gave the string back to the families. They could tell. Do not ask me how. Your payment."),
        danger(44121, "DANGER: Az'jatar", "in Azuregale Bay", 112759,
               "Every tide the naga of Sashj'tar push something forward out of the water to see whether anyone is still awake. This time it is Az'jatar.$B$B"
               "Show that you are awake. All of you, at the same time, if you can.",
               "The tide has come in empty twice now. I think they have understood."),
    ],
    [
        field(42830, "Pest Management", "in the Twilight Vineyards",
              "Once a year the silkwings hatch in the vineyards, and the vintners sweep them up with brooms. This year the vintners are all in the cellars, "
              "hiding from the tax.$B$BThe wine is poison to us, but the grapes are not. Smoke the moths out and save me a basket.",
              "Sour! Oh, they are perfectly sour. I have not made that face for a hundred years.",
              kill(8, "Slay", "tattered silkwings", [109180]), use(4, "Light", "smoke pots", ("Smoke Pot", 759, 0.5), at=[109180])),
        field(44867, "Contain their Advance", "at the Felborne Outpost",
              "There is a new camp on the road, tents in straight rows, and each morning there is one row more. Those are Felborne. They used to be bakers and "
              "dancers. Now they march.$B$BI want their orders, and I want them to be short of a few officers. And of dogs.",
              "Here it says where they wanted to go next. Oh. Here, to us. Tonight. ... Well. Not any more, then.",
              kill(6, "Slay", "Felborne soldiers", [115724, 115691]), kill(4, "Slay", "scathing felbeasts", [115755]), kill(1, "Slay", "Felblade protector", [115738], big=True),
              use(3, "Take", "marching orders", ("Marching Orders", 210, 1.0), at=[115724, 115691])),
        field(44067, "Consolidating Power", "at the Midnight Court",
              "Three names on one piece of paper: Callus, Garion, Leleyna. Three houses that hated each other for an age and now dine together every evening.$B$B"
              "If they stay friends, the lower city will starve. I can spread rumours, but that takes years. You are quicker.",
              "The three houses are blaming one another. Loudly, with thrown plates. I could not have done it better with a hundred letters.",
              one(112489), one(112530), one(112531)),
        bounty(42796, "WANTED: Broodmother Shu'malis", "in the Falanaar Arcway", 105632,
               "Every spider down in Falanaar calls the same one mother. She was an actress once, I have seen her on stage. She was marvellous.$B$B"
               "The arcway will never be free while she sits there and spins. Go and end the run.",
               "I would have liked to give her flowers. Instead I give you money. That is what the world is like at the moment."),
        danger(44122, "DANGER: Sorallus", "deep below Felsoul Hold", 112756,
               "Below Felsoul Hold there is a pit, and in the pit sits Sorallus, who counts souls. When one is missing, he comes up and gets another.$B$B"
               "We have stolen quite a few from him lately, you and I. He will be in a bad mood. Do not go alone.",
               "So who counts them now? Nobody. Say that again, please. Slowly. Nobody."),
    ],
]
