"""World quests of Azsuna: six zone days, each three field quests, one WANTED, one DANGER. Written by hand; read by q_build.py.

field(id, title, place, offer, reward text, goals...)      goals: kill, one, use, talk (q_common.py)
The ids and titles are Blizzard's, the goals are cut out of the weighted bars, the words are ours.
"""
from q_common import bounty, danger, field, kill, one, talk, use

ZONE = "Azsuna"
SCOUT = dict(name="Calwen Dusktrace", near=88110, look="Kirin Tor")

DAYS = [
    [
        field(42018, "Those Beyond Redemption", "in the Ley-Ruins of Zarkhenar",
              "The nightfallen of Zarkhenar drank until nothing of them was left but the thirst. We tried words. We tried wine. They bit the envoy.$B$B"
              "Thin them out, and break the siphons they have set into the ley line before they drain it dry.",
              "Then Zarkhenar is quiet for a night. That is more than it has had in weeks.",
              kill(10, "Slay", "withered and nightfallen", [90616, 109826, 90318, 89801, 90005]),
              use(4, "Break", "ley siphons", ("Ley Siphon", 2650, 0.6), at=[90616, 109826])),
        field(43801, "Shell Out Some Pain", "on the shore by the Eye of Azshara",
              "Something has the crabs in a rage. Whole stretches of beach are theirs now, and the siltwalkers of Mak'rana walk behind them like herders.$B$B"
              "Clear me a landing place, $n. Mind the claws.",
              "A beach one can stand on again. My boots thank you.",
              kill(12, "Slay", "seaspray crabs", [111647]),
              kill(3, "Slay", "Mak'rana siltwalkers", [111648], big=True)),
        field(42123, "Reclaiming Llothien", "in Llothien",
              "The old pride of Llothien has forgotten that anyone else ever walked there. Pridelord Meowl leads it, and the name is the only funny thing "
              "about that cat.$B$BKill the pridelord and enough prowlers that the rest look for another hill.",
              "Llothien belongs to the living again, at least until the next litter.",
              one(90901), kill(10, "Slay", "Llothien prowlers", [90313])),
        bounty(43606, "WANTED: Arcavellus", "in the Ley-Ruins of Zarkhenar", 90244,
               "Leave a ley line open long enough and something gathers in it. In Zarkhenar it gathered a name, Arcavellus, and a temper.$B$B"
               "The Kirin Tor pay for proof that it has come apart again.",
               "Scattered? Good. Give it a century before it remembers itself. Your payment, as promised."),
        danger(43027, "DANGER: Mortiferous", "in Faronaar", 93622,
               "A dreadlord called Mortiferous holds the road into Faronaar. It does not patrol. It waits, and it lets the brave ones come close.$B$B"
               "Do not go alone.",
               "Three patrols were lost to that thing. There will not be a fourth."),
    ],
    [
        field(42019, "Tip the Scales", "in the Hatecoil warcamp",
              "The Hatecoil arm for a march inland. Their tridents are stacked, their skrog are fed, and nobody has told them no yet.$B$B"
              "Tell them. Bring back a few of the tridents, too; our smiths want to know what coral holds an edge like that.",
              "Good steel, for something that grew in the sea. And the march is off, I hear.",
              kill(10, "Slay", "Hatecoil naga", [89024, 89025]),
              kill(2, "Slay", "Hatecoil skrog", [89802], big=True),
              use(4, "Take", "coral tridents", 239774, at=[89024, 89025])),
        field(42026, "Faronaar in Ruin", "in Faronaar",
              "The Legion keeps Illidari in cages at Faronaar and calls it study. Our sentries hear the screams when the wind turns.$B$B"
              "Open what cages you can reach and leave the jailers no reason to fill them again.",
              "They walked back on their own feet. They would not let anybody carry them.",
              kill(12, "Slay", "demons of Faronaar", [90230, 90241, 90661, 103162, 103231, 101943]),
              use(4, "Open", "jailers' cages", ("Jailer's Cage", 676, 1.0), at=[103363, 103231])),
        field(42172, "Leyhollow Infestation", "in the Leyhollow",
              "Leyworms have eaten their way into the Leyhollow and grown fat on what flows there. Every tunnel they dig bleeds a little more power out of the "
              "rock.$B$BKill the diggers and bring the tunnels down.",
              "The hollow hums the right note again. You cannot hear it? Pity.",
              kill(10, "Slay", "burrowing leyworms", [106630]),
              use(4, "Collapse", "leyworm tunnels", ("Leyworm Tunnel", 5091, 0.7), at=[106625])),
        bounty(43609, "WANTED: Doomlord Kazrok", "in the Llothien Highlands", 91579,
               "Doomlord Kazrok commands the demons between here and the coast. Orders come from Kazrok, supplies go to Kazrok, and blame goes to somebody else.$B$B"
               "Take the head and the body will stumble.",
               "They are already quarrelling over who follows. Well done."),
        danger(43063, "DANGER: Stormfeather", "at Forever Rise", 109594,
               "The hippogryph the locals call Stormfeather was hunted for sport once. It remembers.$B$BNow it hunts, and it does not stop at one rider. "
               "Bring friends and keep your feet on the ground.",
               "Magnificent and mad. I wish it had ended another way, but it had to end."),
    ],
    [
        field(42021, "Investigation at Mak'rana", "at Mak'rana",
              "Two peoples of the sea fight over Mak'rana, and something called Oublion set them on each other. While they bleed, the dead crawl out of the "
              "wreck below.$B$BPut down Oublion, and take the fight out of both sides while you are there.",
              "Peace by exhaustion. I have seen worse treaties.",
              one(89350), kill(6, "Slay", "Bitterbrine gilblins", [89283, 89284]), kill(6, "Slay", "Mak'rana makrura", [89053, 89286])),
        field(42160, "Unwelcome Visitors", "at the Felblaze Ingress",
              "Two demons slipped past our wards: Blargemal and Arkethrax. They have begun to open doors for the rest.$B$B"
              "Close the portals, then see to the doormen.",
              "Doors shut, doormen gone. The wards hold again.",
              one(106582), one(106583), use(4, "Close", "felblaze portals", ("Felblaze Portal", 1327, 0.6), at=[106582, 106583])),
        field(42711, "The Eternal Mages", "in the Temple of a Thousand Lights",
              "The mages of the temple refused to die and then refused to stop working. A thousand years of the same three spells, $n, and no one to correct them.$B$B"
              "Send them to rest. They will not thank you.",
              "Even the temple sounds relieved.",
              kill(12, "Lay", "eternal mages to rest", [108334, 108335, 108337, 108338, 108339, 108340], done="Eternal mages laid to rest")),
        bounty(43615, "WANTED: Warbringer Mox'na", "on the Old Coast Path", 90164,
               "Warbringer Mox'na sells safe passage to the coast villages and burns the ones that pay late.$B$BClose the account.",
               "Paid in full. The villages send their regards."),
        danger(43098, "DANGER: Marblub the Massive", "at the Grey Shoals", 109653,
               "I know how it sounds. A seal. But this one is as tall as a lighthouse, it is named Marblub, and it sat on our boat.$B$BWe have no boat now. Take company.",
               "I will tell people it was a sea giant, if you do not mind."),
    ],
    [
        field(42112, "The Withered Return", "in the Azurewing Whelplands",
              "Withered are drawn to the young dragons of Azurewing like moths. They drain the whelplings and leave them lying in the grass.$B$B"
              "Drive the withered off and share a little of your warmth with the small ones. It takes less than you fear.",
              "I counted them as they flew over. All of them, $n.",
              kill(10, "Slay", "withered", [90379, 90380]),
              talk(5, "Revive", "mana-starved whelplings", new=dict(name="Mana-Starved Whelpling", base=89393, display=62638), at=[90379, 90380],
                   say="The whelpling shakes itself, sneezes a blue spark and flutters off.")),
        field(42276, "Disgusting, but Useful", "in the Felsurge Nest",
              "Spiders that feed on fel spin a silk no blade can cut, and the alchemists of Dalaran want the eggs. Fresh. Do not ask me what for; I asked.$B$B"
              "The mothers will object.",
              "Hold them further away, please. Yes. Further. Thank you.",
              kill(8, "Slay", "felsurge spiders", [107103, 107102]),
              use(6, "Collect", "felsurge eggs", ("Felsurge Egg", 378, 0.8), at=[107103])),
        field(42623, "Piracy Doesn't Pay", "in Dead Man's Bay",
              "The Blacksail strip every wreck on this coast, including the ones that were not wrecks when they found them.$B$B"
              "Smash their grog and break their crew. A pirate without grog is only a person in a wet coat.",
              "No grog, no crew, no piracy. I like how your sums work.",
              kill(10, "Slay", "Blacksail pirates", [108133, 108146, 108153]),
              use(5, "Smash", "kegs of spicy grog", ("Keg of Spicy Grog", 1727, 1.0), at=[108133, 108153])),
        bounty(43611, "WANTED: Inquisitor Tivos", "at the Altar of End Times", 107269,
               "Inquisitor Tivos asks one question of every prisoner, and nobody has ever learned what the right answer is.$B$BGo and be the wrong one.",
               "No more questions, then."),
        danger(43175, "DANGER: Deepclaw", "on the beach below the Temple of a Thousand Lights", 109702,
               "Fishers cut their nets when Deepclaw rises, and those who do not are dragged down with them. The shell turns arrows. It may even turn yours.$B$B"
               "Go as a group, and do not follow it into deep water.",
               "They have already mended the nets. I saw them singing."),
    ],
    [
        field(42211, "Leodrath's Kin", "in the Ruined Sanctum",
              "The Nightborne have come for the old constructs. They wake them, turn them, and march them off as slaves.$B$B"
              "Stop the animators, destroy what they have already turned, and wake a few of the sleepers for our side first.",
              "They stand guard over the ruins now. One of them bowed to me.",
              kill(8, "Destroy", "animators and turned constructs", [106695, 106782, 106788]),
              talk(4, "Wake", "inactive constructs", [106689], say="Stone grinds. Two pale lights open and look at you.")),
        field(42511, "Twisted Souls", "in Nor'Danil",
              "Lord Tash'irel swore to serve the kingdom beyond death, and dragged a whole household along to keep the oath.$B$B"
              "Free the servants, $n. Then free the lord, whether the lord agrees or not.",
              "An oath like that should die with the one who swears it.",
              one(107696), kill(10, "Free", "vengeful souls", [107624, 107625, 107628])),
        field(43803, "A Giant Murloc Problem", "on the shore by the Eye of Azshara",
              "Saltscale lurkers by the dozen, and skrog big enough to use them as bait. Whatever drives them out of the water, it is not hunger.$B$B"
              "I would like fewer of both before the tide turns.",
              "Quieter already. You have scales on your shoulder.",
              kill(10, "Slay", "Saltscale lurkers", [111645]), kill(2, "Slay", "skrog wavecrashers", [111646], big=True)),
        bounty(43607, "WANTED: Brogozog", "in the Olivian Veil", 91100,
               "Brogozog is loud, burning and convinced of its own importance. It is right about the first two.$B$BA purse for whoever proves the third one wrong.",
               "I had the purse ready. I had a feeling about you."),
        danger(43121, "DANGER: Chief Treasurer Jabrill", "in Dead Man's Bay", 109677,
               "Every crew has somebody who counts the coins. The Blacksail have Jabrill, who has never once counted wrong and has buried everybody who said so.$B$B"
               "Go in numbers. Not even Jabrill counts that fast.",
               "And the chest? No, do not tell me. I have to write a report."),
    ],
    [
        field(42027, "Faronaar in Chaos", "in Faronaar",
              "Somebody in Faronaar is teaching. We found pages: summoning circles, names, prices. Hellions guard the books and crushers guard the hellions.$B$B"
              "Burn the library. I never thought I would say that.",
              "Not one page left? Good. I kept nothing either. Do not look at me like that.",
              kill(8, "Slay", "burning hellions", [90660]), kill(3, "Slay", "mo'arg crushers", [103176], big=True),
              use(4, "Burn", "librams of fel knowledge", ("Libram of Fel Knowledge", 2530, 1.2), at=[103231, 90660])),
        field(42274, "Won't Anyone Think of the Whelps?", "in Upper Faronaar",
              "They took the whelplings. Not to eat, that would at least be nature. The Legion wants dragons of its own.$B$B"
              "The cages are open at the top and guarded at the bottom. Get the small ones out.",
              "Azurewing has asked for your name. I spelled it for them twice.",
              kill(6, "Slay", "Legion keepers", [107362, 107363, 107368]),
              talk(6, "Free", "azure whelplings", new=dict(name="Azure Whelpling", base=89393, display=62638), at="ref:107171",
                   say="The whelpling slips past your hand and is gone over the cliff.")),
        field(44894, "Bloodgazer Swarm!", "in Alluvanon's Delta",
              "The bloodgazers have a year of plenty, which means that everybody else has not. Sheep, dogs, one tent.$B$B"
              "Bring the flock down to size: the young, the patriarchs, and the nests.",
              "Feathers everywhere. My report will simply say: done.",
              kill(10, "Slay", "young bloodgazers", [115675]), kill(3, "Slay", "bloodgazer patriarchs", [115670], big=True),
              use(4, "Crush", "bloodgazer nests", ("Bloodgazer Nest", 6191, 0.5), at=[115675])),
        bounty(43605, "WANTED: Arcanist Shal'iman", "in Nor'Danil", 107657,
               "Arcanist Shal'iman has been dead for ages and still will not leave the books alone. The other ghosts of Nor'Danil are what the arcanist practises on.$B$B"
               "Close the book, $n.",
               "Closed at last. The others will sleep better. Here is your share."),
        danger(43059, "DANGER: Fjordun", "on the shore below the Hatecoil warcamp", 109584,
               "The sea giant Fjordun breaks ships over one knee and lets the pieces drift ashore as a warning.$B$BWe are warned. Now go and warn it back, all of you "
               "together.",
               "They felt the fall in Illidari Stand. Someone thought it was an attack."),
    ],
]
