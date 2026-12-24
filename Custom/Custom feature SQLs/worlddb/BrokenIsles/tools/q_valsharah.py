"""World quests of Val'sharah: six zone days, each three field quests, one WANTED, one DANGER. Written by hand; read by q_build.py.

The ids and titles are Blizzard's, the goals are cut out of the weighted bars, the words are ours. The language is in q_common.py.
"""
from q_common import bounty, danger, field, kill, one, talk, use

ZONE = "Valsharah"
SCOUT = dict(name="Orelia Fernlight", near=93447)

DAYS = [
    [
        field(41955, "Bloodline of Stone", "in the Wretched Hollow",
              "Magula, witchmother of the Stoneblood, sings to her eggs at night, and what hatches is harder than what laid it. Give that line two more "
              "summers and no arrow will bite on it.$B$BKill Magula, thin out her daughters and burn the nests.",
              "I could smell the smoke from Lorlathil. It is an ugly thing to be glad about, and I am glad.",
              one(91130), kill(8, "Slay", "Stoneblood harpies", [91121, 91122, 91598]), use(5, "Burn", "harpy nests", 241682)),
        field(41980, "Temple Defense", "in the Garden of the Moon",
              "The satyrs walk in the Garden of the Moon as though they had planted it. The priestesses can hold the temple doors, but nobody can hold a "
              "garden from behind a door.$B$BGo out there for them. And look up now and then, the bats belong to the satyrs too.",
              "The priestesses are singing again. Off key, but you have to begin somewhere.",
              kill(10, "Slay", "Nightmare invaders", [92788, 92789, 93157]), kill(3, "Slay", "terrorfiend bats", [92794])),
        field(43758, "Wherever I May Gloam", "at the Gloaming Reef",
              "The murlocs of the Gloaming Reef have found religion. I do not know which one. There are robes, there is chanting, and there are far fewer "
              "fishing boats than last week.$B$BBreak up the service, $n.",
              "One of our boats came back by itself, full of candles. I have decided not to write that down.",
              kill(14, "Slay", "Underlight murlocs", [111459, 111460, 111461])),
        bounty(43629, "WANTED: Kiranys Duskwhisper", "near Bradensbrook", 94414,
               "Kiranys Duskwhisper knew every back door in Bradensbrook while alive. Being dead has not changed that, only the reason for coming in.$B$B"
               "Two farms were found empty this week. Let there not be a third.",
               "They will sleep in Bradensbrook tonight. Some of them, at least. Here is your payment."),
        danger(41700, "DANGER: Shalas'aman", "in the Tangled Cleft", 104523,
               "Shalas'aman went into the Tangled Cleft to wake those who sleep badly there. That was a long time ago, and it is Shalas'aman who sleeps badly "
               "now, with both eyes open.$B$BThe druids lost four of their own to an old friend. Do not go alone.",
               "Then the dream has let go of one more. It was the only door left, $n. Thank you for walking through it with them."),
    ],
    [
        field(41956, "Petrified Acolytes", "in the Wretched Hollow",
              "The Stoneblood harpies turned the acolytes of Elothir to stone and left them standing where they were. Some were running. Some were not.$B$B"
              "The stone is only skin deep on the fresh ones. A warm hand and a loud voice will do. The harpies you may handle as you like.",
              "One of them asked me what day it is. I said it was a good one.",
              talk(5, "Free", "petrified acolytes", [91149, 91150, 91153, 92874], say="The stone runs off like water. A deep breath, a nod, and the acolyte is gone between the trees."),
              kill(8, "Slay", "Stoneblood harpies", [94207, 94208, 91121, 91122])),
        field(42150, "Kal'delar Naga Incursion", "in Kal'delar",
              "The Murkwater have planted standards all over Kal'delar. Naga do that when they mean to stay.$B$B"
              "Burn the standards where everybody can see it, and silence the oracles. They are the ones who call the rest up from the water.",
              "From the hill it looked like a row of lanterns. The tide can have the ashes.",
              use(5, "Burn", "Murkwater standards", 252340), kill(8, "Slay", "Murkwater naga", [101967, 102088, 102166]),
              kill(3, "Slay", "Murkwater oracles", [102622])),
        field(43336, "Purge of the Nightmare", "in Dreadroot",
              "Dreadroot was a pleasant wood once. Now the roots reach for your ankles and the dragonflies are as long as my arm.$B$B"
              "Cut back what crawls, and pull up the red flowers before they go to seed. Please do not smell them.",
              "You smelled one, did you not? Sit down. It passes.",
              kill(10, "Slay", "creatures of Dreadroot", [92383, 95951]), use(6, "Pluck", "bloodflowers", 251766)),
        bounty(43630, "WANTED: Perrexx", "in Moonclaw Vale", 95318,
               "The satyr Perrexx laughs. That is what everybody remembers who got away from Moonclaw Vale. Not the claws, the laughing.$B$B"
               "I would like it to stop.",
               "Quiet at last. I had not noticed how much I listened for it. Your payment."),
        danger(42870, "DANGER: Kathaw the Savage", "in the Smolderhide Thicket", 109125,
               "The furbolgs of the Smolderhide do not follow Kathaw. They run ahead of Kathaw. There is a difference, and it is about four yards tall.$B$B"
               "Bring others, and something heavy.",
               "The Smolderhide sent me a fish. I think it means thank you."),
    ],
    [
        field(41961, "Black Rook Holdings", "before Black Rook Hold",
              "Lord Ravencrest's soldiers still drill in front of Black Rook Hold. Same hour, same yard, ten thousand years of it. Lieutenant Desdel Stareye "
              "calls the step.$B$BDismiss them, $n. Somebody should have done it long ago.",
              "I served under a captain like that. You did them a kindness, even if it did not feel like one.",
              one(93031), kill(10, "Slay", "of Ravencrest's dead", [92954, 95430, 91860, 95247], done="Ravencrest's dead laid to rest")),
        field(41964, "Poisoned Waters", "in Mistvale",
              "The spring in Mistvale comes up green. Maelisandra Venitox plants mushrooms along the water, and wherever they stand the pools begin to "
              "move by themselves.$B$BCrush the mushrooms and stop the hand that plants them. Boil anything you drink up there.",
              "A deer drank from it this morning and is still a deer. I call that success.",
              one(106340), kill(4, "Slay", "poisonous slimes", [106331]), use(6, "Crush", "poisonous mushrooms", ("Poisonous Mushroom", 6432, 0.6), at="go:249703")),
        field(41996, "Tangled Nightmare", "in Shala'nir",
              "The druids of Shala'nir went to sleep under the World Tree and woke up as something else. They put up totems now, and the totems whisper to "
              "whoever rests nearby.$B$BPull down the totems. The druids will not let you, so you will have to go through them.",
              "I knew two of them. No, do not tell me which ones you met.",
              kill(6, "Slay", "Shala'nir druids", [97548]), kill(5, "Topple", "nightmare totems", [97565], minus=True, still=True)),
        bounty(43631, "WANTED: Skul'vrax", "on the shore of Val'sharah", 93654,
               "Ships that land in the west of Val'sharah meet Skul'vrax before they meet us. The satyr greets them politely and asks who is the captain.$B$B"
               "Say it is you.",
               "So the next ship will be met by me instead. I shall practise being polite. Here."),
        danger(42927, "DANGER: Malisandra", "in the Wretched Hollow", 109281,
               "The other harpies bring Malisandra their dead, and Malisandra does not bury them.$B$B"
               "She has grown very large in the Wretched Hollow, $n. Take friends, and burn whatever is left.",
               "Two of my scouts have asked to be sent somewhere else, and one has asked for your autograph."),
    ],
    [
        field(41992, "Twisted Ash", "in Ash'theran",
              "Varethos kept the grove of Ash'theran for longer than there have been kings. The Nightmare did not break the keeper. It only turned the keeper "
              "around, and the whole grove turned as well.$B$BThere is no way back from that. Give them the other way.",
              "Something green is coming up in Ash'theran, right through the ash. I went to look twice.",
              one(92989), kill(8, "Slay", "twisted dryads and keepers", [93155, 97337]), kill(4, "Cut", "terrorvine lashers", [97338])),
        field(43324, "Rage of the Owlbeasts", "in Lostlight Grotto",
              "The owlbeasts of Lostlight Grotto have always been shy. Yesterday they drove the Sisters of the Moon into a corner of the cave and would not "
              "let them out.$B$BGet the sisters on their feet, and be quick with the owlbeasts. They are sick, not wicked.",
              "All the sisters are back. They asked me whether the beasts suffered. I told them what I hope is true.",
              talk(4, "Free", "Sisters of the Moon", [108600], say="The sister takes your hand, stands, and walks the rest of the way alone."),
              kill(8, "Slay", "moonlost owlbeasts", [108259])),
        field(43738, "Coastal Gloom", "on the Gloomscale Coast",
              "One hydra is a story for the fire. A coast full of them is a famine. The Gloomscales have eaten the seals, the seabirds and most of a pier.$B$B"
              "Drive them back. And break the eggs, all that you find.",
              "I will have the pier repaired. Whether anybody walks on it is another matter.",
              kill(8, "Slay", "Lytheron gloomscales", [111383]), kill(10, "Smash", "gloomscale eggs", [111384], minus=True, still=True)),
        bounty(43633, "WANTED: Thondrax", "in Dreadroot", 93205,
               "Every wound in Dreadroot leads back to Thondrax. The satyr goes from tree to tree with a knife and a little bottle, whistling.$B$B"
               "Take away the knife. The hand may come with it.",
               "And the bottle? Good, do not open it. Your payment, and my thanks from the trees."),
        danger(43101, "DANGER: Witchdoctor Grgl-Brgl", "at the Gloaming Reef", 109648,
               "You may smile at the name. The fishers of the west do not. Whatever Witchdoctor Grgl-Brgl keeps in that kettle, it made a murloc the size of a "
               "house.$B$BGo together, and do not eat anything.",
               "It was the witchdoctor who was the size of a house? I have to correct my report."),
    ],
    [
        field(41995, "Dark Corruption", "in Moonclaw Vale",
              "Moonclaw Vale belongs to the druids of the claw. It says so on every stone. The darkfiends have scratched it out on most of them.$B$B"
              "Go and be the reason they stop. The imps can be stepped on, but wear boots.",
              "They will need new stones. I know a mason who owes me something.",
              kill(8, "Slay", "darkfiend satyrs", [95726, 95727]), kill(8, "Slay", "nightmare imps", [95599])),
        field(42075, "Botanical Backlash", "at Moonrest",
              "I love a garden. I do not love a garden that has eaten two gardeners.$B$B"
              "The blossoms around Moonrest have learned to walk, and the big vines have learned to throw. Weed it, $n. Be thorough.",
              "You have a thorn in your shoulder. Hold still. There. No, you may not keep it.",
              kill(10, "Cut", "corrupted plants", [92326, 92837, 114216, 114219]), kill(2, "Slay", "hulking gnarlvines", [115001], big=True)),
        field(43332, "Grell in a Handbasket", "in the Grizzleweald",
              "The grell of the Grizzleweald steal berries. That is no crime. Then they let the berries sit until they bubble, and what they do afterwards "
              "fills three pages.$B$BSpoil the brew and take care of the one they call Enderkind, who started it.",
              "They are sleeping it off in a heap, you say? Then the wood has one quiet afternoon. I shall use it.",
              one(109073), kill(8, "Slay", "wildeyed undergrell", [109045]), use(5, "Smash", "baskets of grizzleberries", ("Basket of Grizzleberries", 8285, 1.0), at="go:251946")),
        bounty(44302, "WANTED: Seersei", "in the Wretched Hollow", 92180,
               "Seersei tells fortunes. You climb up to her in the Wretched Hollow, she looks at you, and then she makes it come true.$B$B"
               "She has never once foretold a good one. Tell her hers.",
               "Did she see it coming? I have always wanted to know. Your payment."),
        danger(43152, "DANGER: Lytheron", "on the Gloomscale Coast", 109692,
               "All the hydras on the Gloomscale Coast hatched from one clutch, and the clutch was Lytheron's. Three heads, none of them ever asleep at the "
               "same time as the others.$B$BI would send an army. I have you. Bring whoever you trust.",
               "All three? I am sorry, I had to ask. People come back and say they got one."),
    ],
    [
        field(42076, "Shadowfen Village", "in Shadowfen",
              "There was a village in Shadowfen until the Wormtalon came to look at it. They liked the roofs.$B$B"
              "Nobody will move back while the matriarch sits on the chimney. Clear the place, $n, from the top down.",
              "An old couple has already gone to see what is left of the kitchen. They took a broom.",
              one(104646, the=True), kill(10, "Slay", "Wormtalon harpies", [95138, 95152])),
        field(42080, "Bastion of Bradensbrook", "around Bradensbrook",
              "Bradensbrook has a mayor, a wall, a well and forty people who will not leave. Every night the dead of Black Rook come down to see if they have "
              "changed their minds.$B$BMeet the assassins before the wall does. Their hounds and falcons, too.",
              "The mayor wanted to make a speech for you. I said you were in a hurry. You may thank me.",
              kill(6, "Slay", "risen assassins", [94046]), kill(6, "Slay", "hounds and falcons", [91847, 93064, 94009])),
        field(43784, "What a Nightmare", "in Shala'nir",
              "Last night half of Lorlathil had the same dream, and this morning the dream was still standing in Shala'nir.$B$B"
              "I cannot explain it. The druids can, for hours. What it needs is somebody awake with a weapon.",
              "I slept. Did you hear me? I lay down and I slept, and there was nothing in it at all.",
              kill(14, "Slay", "creatures of the Nightmare", [109926, 109927, 109928, 109929, 109930, 109931, 109932, 109960])),
        bounty(44305, "WANTED: Bahagar", "in Marrowden", 110562,
               "The cat Bahagar does not hunt for food. We found the last three where they fell, untouched, laid out in a row.$B$B"
               "I do not want to know what the row is for. End it before it is finished.",
               "Then it stays at three. Take this. And sleep somewhere with a door tonight."),
        danger(43345, "DANGER: Harbinger of Screams", "in the hills by Andu'talah", 110361,
               "You will hear it before you see it. Then you will not hear anything for a while. The Harbinger of Screams has no mouth and does not seem to miss it."
               "$B$BStay close to each other, and agree on hand signs first.",
               "WHAT? Oh. You are whispering. Yes. It stops after a day or two, I am told.", the=True),
    ],
]
