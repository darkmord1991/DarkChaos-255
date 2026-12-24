"""World quests of Highmountain: six zone days, each three field quests, one WANTED, one DANGER. Written by hand; read by q_build.py.

The ids and titles are Blizzard's, the goals are cut out of the weighted bars, the words are ours. The language is in q_common.py.
look = the Legion display we would like and do not have yet (it goes to looks_needed.csv); display = the stand-in until then.
"""
from q_common import bounty, danger, field, kill, one, talk, use

ZONE = "Highmountain"
SCOUT = dict(name="Torvik Pathmarker", near=95688)

DAYS = [
    [
        field(39424, "Everything!", "in the Bloodhunt Highland",
              "I asked the elders what the Feltotem have taken from the mountain. They thought about it for a long time. \"Everything,\" they said.$B$B"
              "Then we take something back. Break the shards that feed them, and break the hands that carry them.",
              "I will tell the elders it is a little less than everything now.",
              kill(10, "Slay", "Feltotem", [95290, 104328]), use(4, "Shatter", "felshards", 243539)),
        field(41095, "Critical Crops", "at Earthmother's Bounty",
              "Thunder Totem eats what grows at Earthmother's Bounty. So do the grubs, and they get up earlier.$B$B"
              "Squash the small ones and dig out the big ones. If the ground moves under you, that is a big one.",
              "The cooks promise you a pumpkin. I have seen the pumpkin. Bring a cart.",
              kill(10, "Crush", "diseased grubs", [94688], minus=True), kill(3, "Slay", "overgrown larvae", [94691], big=True)),
        field(41692, "Shipwreck Scavengers", "in Shipwreck Cove",
              "A ship broke up in the cove last night. By morning the Swamprock had sorted the cargo into two heaps: what they can eat, and what they are "
              "going to try to eat.$B$BGet our supplies back before they start on the second heap.",
              "This crate has been bitten. This one as well. Still, better than nothing. Much better.",
              kill(10, "Slay", "Swamprock murlocs", [97919, 97920]), use(5, "Recover", "crates of supplies", ("Shipwrecked Supplies", 336, 0.8), at="go:248401")),
        bounty(44294, "WANTED: Sekhan", "below Thunder Totem", 101077,
               "The cat Sekhan has hunted under Thunder Totem for three winters. The young ones of the tribe dare each other to touch the tail.$B$B"
               "Last week one of them did. The hunters have stopped laughing.",
               "The child will keep the arm. I thought you would like to know that before you count the gold."),
        danger(41696, "DANGER: Mawat'aki", "on the Snowblind Cliffs", 104517,
               "Mawat'aki is a storm that decided to stay. The snow on the Snowblind Cliffs does not melt any more, not even at the fire.$B$B"
               "Climb together and rope yourselves to each other. Whoever falls behind up there stays behind.",
               "The snow is dripping from the roof. Listen. That is the best sound I have heard this year."),
    ],
    [
        field(40850, "Prisoners of Greystone", "in the Greystone Enclave",
              "The drogbar of Greystone keep prisoners, and they keep basilisks, and they do not keep them in different places.$B$B"
              "Ronir holds the whip and Baggrul holds the leash. Our pathfinders are in there with both of them. Hurry.",
              "Five of ours are home and eating everything in reach. They told me about the basilisks. I did not ask twice.",
              one(102123), one(102107), talk(5, "Free", "Skyhorn pathfinders", [102203], new=dict(name="Skyhorn Pathfinder", base=102203), at="ref:102100",
                                             say="The pathfinder rubs both wrists, looks at the sky and laughs out loud.")),
        field(40978, "Bears Behaving Badly", "in the Fields of An'she",
              "The bears in the Fields of An'she used to run from a loud voice. Now they sit in the grain, open the sacks and throw them at the farmers.$B$B"
              "Something is wrong with them, and somebody has to be louder.",
              "One sack hit me as well. I am not angry. I am surprised at the aim.",
              kill(8, "Slay", "Bristlefur bears", [96146]), use(5, "Gather", "grain sacks", ("Grain Sack", 696, 1.0), at=[96146])),
        field(44892, "Snowfeather Swarm!", "on the Misty Coast",
              "I have nothing against birds. I have something against birds that are taller than I am and come in hundreds.$B$B"
              "The Snowfeathers on the Misty Coast have bred beyond counting. Take the young, the keepers of the nests and the old cocks on top.",
              "You have feathers in your ears. No, the other one.",
              kill(10, "Slay", "Snowfeathers", [115677, 115665]), kill(3, "Slay", "Snowfeather patriarchs", [115669], big=True),
              kill(4, "Crush", "Snowfeather nests", [115679], minus=True, still=True)),
        bounty(43616, "WANTED: Bodash the Hoarder", "on the Rockaway Coast", 98299,
               "A giant called Bodash walks along the Rockaway Coast and picks up what the sea leaves. Driftwood. Anchors. Fishers.$B$B"
               "It is not cruel. It simply does not put things back.",
               "Two of the fishers were still in the heap, alive and very cross. They send their greetings with this purse."),
        danger(41695, "DANGER: Defilia", "by the pond below the Skyhorn cliffs", 104513,
               "Even the other harpies climb out of the way when Defilia comes home. She had a sister once. She had many sisters.$B$B"
               "Do not go alone. She likes that.",
               "Then the nests above will be loud tonight. They will be celebrating, too.",
               new=dict(name="Defilia", base=94983, display=68639), at=(4626, 3686, 578, 0.5)),
    ],
    [
        field(40896, "Threnody of Chieftains", "in the Highmountain Burial Ground",
              "Every chieftain of the mountain lies in the burial ground. The Feltotem have gone down there to wake them, because the living would not "
              "follow.$B$BBreak their engines. And the chieftains who are up already... say you are sorry, and lay them down again.",
              "Which ones did you see? No. Let me keep them as I knew them from the songs.",
              kill(8, "Slay", "Feltotem", [101700, 101794, 101793]), kill(3, "Defeat", "risen chieftains", [101832, 101833], big=True), use(4, "Break", "soul spreaders", 246850)),
        field(41144, "Return to the River", "at the Whitewater Wash",
              "The river belongs to nobody. That is the first thing a Rivermane child learns. The drogbar never had anyone to teach them.$B$B"
              "They have staked the Whitewater Wash from bank to bank, and the worms they use for bait make the water sick. Smash the traps and clear the bank.",
              "The carp are going up again. You should see it. It looks like the river is climbing.",
              kill(8, "Slay", "river drogbar", [96124, 95013, 5395013]), kill(6, "Crush", "infectious worms", [94687], minus=True),
              use(5, "Smash", "fish traps", ("Drogbar Fish Trap", 7759, 1.2), at="go:247105")),
        field(41622, "Crawliac's Legacy", "in Darkfeather Valley",
              "Crawliac is dead and her daughters have her book. They cannot read it, so they do everything in it twice.$B$B"
              "The little totems all over Darkfeather Valley are hexes. Topple them, then see to the harpies. In that order, unless you like being a frog.",
              "You were a frog? For how long? Well. It suits you, not being one.",
              kill(8, "Slay", "Crawliac harpies", [94983, 94984]), kill(4, "Topple", "hexing fetishes", [104531], minus=True, still=True)),
        bounty(43618, "WANTED: Gurbog da Basher", "in the Sunfrost Glade", 96590,
               "Gurbog has two heads, and they argue about whom to hit. While they argue, both hands hit everybody.$B$B"
               "The Sunfrost Glade would like some peace. So would one of the heads, I think.",
               "Did they agree in the end? They never do. Here is your purse."),
        danger(41685, "DANGER: Ala'washte", "in its nest below Nightwatcher's Perch", 104481,
               "There is a nest near the top of the mountain with a wagon in it. Not a part of a wagon. Ala'washte carried it up there for the oxen.$B$B"
               "Bring friends. Heavy ones, if you have a choice.",
               "The Skyhorn will sing about that one, the bird, not you. They are like that. I will sing about you, but I sing badly.",
               new=dict(name="Ala'washte", base=94986, display=65258, scale=1.3, look=68615), at=(4401, 5742, 416.5, 3.5)),
    ],
    [
        field(41414, "Weapons of Deathwing", "in the Deep Roads",
              "The Twilight's Hammer is still digging in the Deep Roads. Nobody told them that Deathwing is dead, or somebody did and they were not "
              "interested.$B$BThey are after the metal that once held a dragon together. Take it from them before they find something to hold together with it.",
              "Heavy. Cold. Put it down over there, please, and do not turn your back on it.",
              kill(8, "Slay", "Twilight drogbar", [103876, 103886]), kill(3, "Destroy", "bound elementals", [104243]),
              use(5, "Take", "bundles of elementium slats", ("Elementium Slats", 10042, 1.0), at="go:247695")),
        field(41706, "Briny Waters", "on the Clackbrine Coast",
              "On the Clackbrine Coast the lobsters have weapons. I have been sober for eleven years, $n. They have weapons.$B$B"
              "Go down there. Come back and tell me I am right.",
              "Ha! I knew it. Would you say that again, a little louder, for the others?",
              kill(10, "Slay", "Clackbrine pincers and snappers", [104589, 104582]), kill(2, "Slay", "Clackbrine matrons", [104590], big=True)),
        field(41789, "Return to the Crag", "at the Screeching Crag",
              "We cleared the Screeching Crag last summer. It did not stay cleared. The Vilewing came back with fetishes, and now the cats and the great elk "
              "up there foam at the mouth.$B$BThe animals cannot be saved. The next ones can.",
              "I buried an elk up there myself once. It took all day. Thank you for doing what I did not want to.",
              kill(8, "Slay", "cursed animals", [94196, 94386]), kill(3, "Slay", "Vilewing harpies", [94152, 94153]),
              kill(4, "Topple", "hexing fetishes", [104531], minus=True, still=True)),
        bounty(43619, "WANTED: Shara Felbreath", "in the Bloodhunt Highland", 97093,
               "Shara Felbreath was the first of the Feltotem to drink. The others wanted to see whether it hurts. Shara said no, and smiled, and passed the cup.$B$B"
               "It did hurt. I would like that smile gone.",
               "Did Shara say anything? No? Good. Too much has been said already. Your purse."),
        danger(41686, "DANGER: Olokk the Shipbreaker", "on the coast below the Misty Coast cliffs", 104484,
               "Captains count the rocks off our coast to know where they are. Lately there is one rock more, and it moves.$B$B"
               "Olokk breaks ships the way we break bread. Go with a company, and leave your own boat at home.",
               "The captains are counting rocks again and getting the right number. They want to buy you a drink. Each of them.",
               new=dict(name="Olokk the Shipbreaker", base=89097, display=66809, scale=1.2, look=67541), at="ref:104484"),
    ],
    [
        field(41026, "Back to the Shadows", "in the Highmountain Burial Ground",
              "First the Feltotem went into the burial ground, and then their masters came to see what takes so long.$B$B"
              "Those are eredar, $n, real ones, standing on the graves of my people with their boots on. Send them back, and everything they brought.",
              "Clean? Truly? Then I can go there again and tell the old ones about you.",
              kill(4, "Slay", "eredar tormentors", [102729]), kill(8, "Slay", "felguards and felborn revenants", [101795, 101808])),
        field(41078, "Munitions Testing", "between the Howling Hills and the Sunfrost Glade",
              "A goblin named Razik sells us a new kind of arrowhead. Razik says it is safe. Razik said that from behind a wall.$B$B"
              "So you will use what you have, and I will tell Razik it went well. The wolves and the hawks up there need thinning in any case.",
              "All your fingers? Let me count. Razik asks me every time, and every time the voice sounds disappointed.",
              kill(5, "Slay", "Icefang packleaders", [97957]), kill(5, "Slay", "bonebeak hawks", [97976, 103592])),
        field(41691, "Sea of Feathers", "in the Witchwood",
              "You can walk across the Witchwood without touching the ground, there are so many feathers. I do not recommend it. Something is under them.$B$B"
              "The hags bewitch the bears, and the bears guard the eggs. Do it the other way round: eggs, bears, hags.",
              "The wind took the feathers over Thunder Totem this morning. The children think it snowed.",
              kill(6, "Slay", "Witchwood hags", [95310]), kill(4, "Slay", "bewitched bears", [95270]), use(4, "Smash", "harpy eggs", 243401)),
        bounty(44291, "WANTED: Crawshuk the Hungry", "above the Haglands", 97345,
               "Crawshuk has eaten since spring and is still thin. The harpies of the Haglands throw it whatever they catch, so that it does not look at them.$B$B"
               "It has begun to look at them. When they are gone it will look at us.",
               "Was there anything in the belly? No, do not say it. I have just eaten. Here."),
        danger(41703, "DANGER: Ormagrogg", "on the Snowblind Mesa", 104524,
               "The drogbar have a word for the strongest of them, and Ormagrogg ate the last one who had it.$B$B"
               "It takes several to bring down a rock like that. Be several.",
               "The mountain shook a little. I put my hand on it and said: it is all right, they are with us.",
               new=dict(name="Ormagrogg", base=102123, display=68663, scale=1.25, look=68613), at="ref:104524"),
    ],
    [
        field(40920, "Stonebinder Bounty", "in the Bitestone Enclave",
              "The Bitestone drogbar talk to the rock, and the rock answers. That would be a fine thing, if they did not always ask it to fall on us.$B$B"
              "Go into their enclave and interrupt the conversation.",
              "Not one stone came down today. I walked under the cliff on purpose, there and back.",
              kill(12, "Slay", "Bitestone drogbar", [94261, 102297, 102591])),
        field(41145, "Water of Life", "in Lifespring Cavern",
              "All the water of Highmountain comes out of one cave. The drogbar sit in it, drink the magic and spit out the rest.$B$B"
              "Turn them out of Lifespring Cavern and smash the idols. And wash your hands before, not after.",
              "Taste it. No? I will. Ah. Stone, snow, and nothing else at all.",
              kill(6, "Slay", "drogbar manathirsters", [95866]), kill(4, "Slay", "violent crageaters", [95916]),
              use(5, "Smash", "drogbar idols", ("Drogbar Idol", 6830, 0.8), at="go:247106")),
        field(41089, "Lords of the Hills", "along the Path of Huln",
              "Huln walked this path to fight the Legion. Today nobody can walk it, because the ettins think it is theirs. Both heads of every single one think "
              "so.$B$BMake the path free. Bring somebody along if you like. They always have one head more than you.",
              "I am going for a walk. Along the Path of Huln, with my hands in my pockets. Join me, if you like.",
              kill(4, "Slay", "hill ettins", [95937, 102886], big=True)),
        bounty(44292, "WANTED: Majestic Elderhorn", "in the Bloodhunt Highland", 96410,
               "The hunters say one does not kill an elderhorn like this one. One waits until it is sick, and then one asks its pardon.$B$B"
               "It is sick, $n. The Feltotem water runs right through its valley. Please ask properly.",
               "You asked? Then it is a good death, and the hide goes to the elders. The gold is yours.", the=True),
        danger(41816, "DANGER: Oubdob da Smasher", "at the head of the Ettinwalk", 95204,
               "The ettins have a king, or two, it depends on how you count. Oubdob sits at the top of the Ettinwalk and throws down whatever the others bring up.$B$B"
               "Take company and keep your heads down. You have fewer to lose.",
               "Both heads? I only paid for one. No, no, I am joking. Mostly.",
               new=dict(name="Oubdob da Smasher", base=95937, display=34706, scale=1.67, look=67881), at="ref:95204"),
    ],
]
