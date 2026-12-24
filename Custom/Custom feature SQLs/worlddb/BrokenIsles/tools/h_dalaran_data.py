#!/usr/bin/env python3
"""Dalaran hub (map 1220, area 7502): who does what, own places, texts, quests. Used by h_dalaran.py, which has the rows."""
import collections
import json
import math
import os

FOLDERS = ["Dalaran", "Dalaran_Valsharah", "Dalaran_Highmountain", "Dalaran_Stormheim", "Dalaran_Suramar"]
TITLES = {"02": "creature and object templates", "04": "spawns and patrols", "05": "quests, givers and enders",
          "07": "gossip, map points, vendors", "08": "SmartAI", "09": "conditions", "10": "teleporter row, least level of map 1220"}
HEADS = {
    ("Dalaran", "02"): ["", "City people of map 1413 use their live template (level 80, like the service people of the hub on map 745).",
                        "Own ones, level 255: people of the two side rooms (faction 1732 Alliance, 1735 Horde), trainers, guards and city",
                        "guides (their menu shows places of this map), quest givers, Legion's people that map 1413 lacks."],
    ("Dalaran", "04"): ["", "From the live rows of map 1413 by the inverse formula of tools/h_dalaran.py. Guids 5880000+ creatures, 5885000+",
                        "objects; a patrol's path id = guid * 10. Spirit healers and the graveyard come with the world helper's W04 file."],
    ("Dalaran", "05"): ["", "Needs sql/Azsuna (41220, 40794, 42244 and their other ends)."],
    ("Dalaran", "10"): ["", "NEEDS THE NEW BINARY (dalaran/cpp/dc_teleporter.patch: the teleporter asks for the least level of the target map). With an older",
                        "binary the teleporter sends everybody there: then leave this file out."],
    ("Dalaran_Valsharah", "05"): ["", "Needs sql/Dalaran and sql/Valsharah."],
    ("Dalaran_Highmountain", "05"): ["", "Needs sql/Dalaran and sql/Highmountain."],
    ("Dalaran_Stormheim", "05"): ["", "Needs sql/Dalaran and sql/Stormheim."],
    ("Dalaran_Suramar", "05"): ["", "Needs sql/Dalaran and sql/Suramar."],
}

# ---- who does not come over -----------------------------------------------------------------------------------------
c = lambda *a: {3500000 + x for x in a}  # noqa: E731
GUILD_HOUSE = {95103, 95104, 95105, 800028, 800030, 800031, 800032, 800033, 800050, 24792, 3500901}
KEEP_ANYWAY = c(144)                    # Amisi Azuregaze: the innkeeper of the Legerdemain Lounge, for both sides
INVISIBLE = {169, 1126, 11686, 15435, 16925, 21072}
STORY = c(1, 2, 32, 39, 40, 44, 45, 52, 53, 84, 87, 88, 95, 99, 105, 113, 236, 254, 263, 265, 270, 287, 289, 330, 339, 343, 344, 345, 354, 356, 364,
          426, 468, 497, 526, 545, 546, 562, 568)
STORY_AREAS = {8011, 8012, 8284, 8045, 8075, 8260, 8270, 7597, 7598}
LEFT_OUT = c(414, 440, 467, 471, 4, 12, 13, 14, 17, 18, 19, 20, 21, 22, 29, 31, 33, 42, 54, 91, 288, 370, 413, 419, 420, 450, 496, 530, 542, 569, 570, 575, 576, 577, 578, 580, 581, 582,
             584, 587) | {28697, 28701, 29513}
CITIZEN_FACTIONS = {35, 2007, 2027, 2123, 1732, 1735}
GO_TYPES = {0, 5, 7, 8, 10, 19, 32, 34}
GO_LEFT_OUT = {4100007, 4100123, 4100196, 4100197, 4100198, 4100491, 4101814}
GO_WORDS = ("Rocket", "Firework", "Gateway", "Launcher", "Wormhole", "Lightforged")

# ---- jobs -----------------------------------------------------------------------------------------------------------
# live entry -> (trainer id, gossip menu; None = the one the live template has). Only 95001-95014 teach DC's ranks.
TRAIN = {3500572: (95002, None), 28693: (95003, None), 3500573: (95004, None), 28704: (95005, None), 28702: (95006, None), 3500574: (95007, None),
         28705: (95012, None), 29631: (95012, None), 28706: (95013, None), 28742: (95014, None),
         3500179: (33, 4606), 3500180: (7, 4474), 3500181: (3, 4471), 3500182: (11, 4466), 3500183: (9, 4502), 3500184: (14, 4104),
         3500185: (31, 4503), 3500186: (1, 4475), 3500187: (33, 4606), 3500188: (7, 4474), 3500189: (11, 4466), 3500190: (9, 4502),
         3500191: (14, 4528), 3500192: (31, 4503), 3500193: (1, 4475), 3500114: (3, 4471), 28958: (16, 9990), 29195: (13, 8008051)}
NEW_TRAINERS = {92458: 95001, 92464: 95005, 93189: 95009, 93525: 95011, 93542: 95011, 93541: 95010, 98931: 95008, 106655: 95002}
FIELDS = {3500114: {"subname": "Paladin Trainer"}}
GUARDS = c(340, 588, 589)
GUIDES = c(*range(161, 179), 148)
GUIDE_FROM, GUIDE_TO, POI_TO, TEXT_TO = 20506, 8008000, 5200, 8010000
TEXTS = {3500333: 8008050}              # Griftah talks about a rogue's coins on 1413
NO_SCRIPT = {28705, 28706}              # walks of the old city

# shared service people of DC's other hubs: entry -> places (x, y, z, o); z is taken from the floor
SERVICES = [
    (800002, "teleporter", [(-826.9, 4366.3, 738.4, 1.97), (-930.2, 4362.6, 740.0, 0.91), (-979.0, 4509.6, 739.2, 5.81), (-738.0, 4449.0, 734.0, 0.88),
                            (-832.0, 4334.0, 745.0, 4.64)]),
    (55002, "services", [(-833.5, 4330.0, 745.0, 2.9)]),
    (95026, "flying instructor", [(-868.0, 4287.0, 745.0, 6.05)]),
    (100050, "great vault", [(-935.0, 4374.0, 740.0, 0.02)]),
    (100100, "keystones", [(-921.0, 4360.0, 740.0, 1.7)]),
    (100101, "dungeon portals", [(-918.0, 4360.0, 740.0, 1.67)]),
    (190004, "currency exchange", [(-918.0, 4337.0, 735.0, 1.6)]),
    (100051, "season quartermaster", [(-913.0, 4338.0, 735.0, 2.04)]),
    (900001, "battlemaster", [(-814.0, 4328.0, 745.0, 2.02)]),
    (800064, "primer", [(-825.0, 4319.0, 745.0, 6.0)]),
    (3461020, "mounts", [(-812.0, 4307.0, 745.0, 3.08)]),
    (3461229, "pets", [(-812.0, 4310.0, 745.0, 3.06)]),
    (3461021, "toys", [(-812.0, 4313.0, 745.0, 3.11)]),
    (3461022, "cosmetics", [(-812.0, 4316.0, 745.0, 3.05)]),
    (360014, "crafting orders", [(-770.0, 4546.0, 731.0, 2.51)]),
]
BESIDE = {100052: 100051}               # stands beside
# recipe sellers beside the trainer of the craft: trainer (live or new entry) -> sellers
SELLERS = {92458: (360007, 360015), 3500572: (360005, 360011, 360019), 28693: (360003, 360010, 360018), 3500573: (360022,),
           3500574: (360002, 360009, 360017), 98931: (360006, 360012, 360020), 93542: (360004, 360013, 360021),
           28705: (360001, 360008, 360016), 93189: (360000,)}

# ---- people of Legion that map 1413 does not have --------------------------------------------------------------------
# entry -> (live template to copy, name, line below, flags, look (None = the template's), stand-in for look, place)
P = collections.namedtuple("P", "src name sub flag look real at")
NEW = {
    92458: P(28702, "Deucus Valdera", "Alchemy Trainer", 81, 4111, 63050, (-766.5, 4533.2, 730.8, 5.1)),
    92464: P(28702, "Kuhuine Tenderstride", "Herbalism Trainer", 81, 501338, 63051, (-766.3, 4519.2, 732.3, 5.4)),
    93189: P(28702, "Mama Diggs", "Mining Trainer", 81, 35280, 35280, (-729.5, 4494.0, 739.0, 5.0)),
    93525: P(28702, "Ainderu Summerleaf", "Tailoring Trainer", 81, 26376, 26376, (-771.7, 4572.9, 728.0, 0.5)),
    93541: P(28702, "Kondal Huntsworn", "Skinning Trainer", 81, 501427, 59303, (-736.6, 4576.5, 728.7, 3.0)),
    93542: P(28702, "Tanithria", "Tailoring Trainer", 81, 15505, 15505, (-773.1, 4585.3, 728.0, 5.1)),
    98931: P(28702, "Thanid Glowergold", "Leatherworking Trainer", 81, 25644, 25644, (-740.5, 4591.0, 728.7, 4.8)),
    106655: P(28702, "Arcanomancer Vridiel", "Blacksmithing Trainer", 81, 28156, 69682, (-742.9, 4501.2, 731.0, 2.2)),
    96788: P(28958, "Jessa Weaver", "Mage Trainer", 49, None, 25807, (-848.0, 4417.0, 740.3, 5.5)),
    97003: P(29703, "Sheddle Glossgleam", "Cobbler", 4224, None, 26437, (-840.7, 4502.1, 745.6, 2.3)),
    97435: P(3500025, "Evan O'Shivers", None, 0, 25650, 65207, (-748.0, 4552.0, 727.5, 3.5)),
    97491: P(3500025, "Moon Priestess Nici", None, 0, 501422, 65229, (-689.5, 4521.9, 728.7, 4.4)),
    97492: P(3500025, "Dak'hal the Black", None, 0, 501503, 65230, (-741.1, 4461.2, 733.5, 2.7)),
    97514: P(3500025, "Danric the Bold", None, 0, 1595, 65244, (-824.5, 4566.3, 728.6, 3.5)),
    97515: P(3500025, "Sorrow", None, 0, 503722, 65250, (-873.8, 4490.8, 733.5, 2.5)),
    107273: P(3500025, "Eve Fredrickson", "Memory of the Council of Tirisfal", 0, 27287, 69910, (-676.2, 4477.9, 729.7, 2.4)),
    107622: P(3500025, "Glutonia", "The Greedy Baroness", 0, 501329, 70201, (-676.5, 4458.3, 738.1, 4.4)),
    108925: P(3500025, "Lord Adder", None, 0, 501356, 70773, (-742.7, 4503.5, 731.2, 5.5)),
    125261: P(3500025, "Brandon Buckbeard", None, 0, 501419, 78398, (-793.1, 4471.8, 735.1, 0.5)),
}
SURTEES_LOOK = 501386, 69780            # stand-in, real
# pets and pieces of the city: they come by themselves as soon as the looks part has their look: entry -> (name, look, place)
PETS = {
    53623: ("Cenarion Hatchling", 16943, (-701.8, 4611.2, 723.7, 5.0)), 56042: ("Mule", 39287, (-752.7, 4565.3, 727.2, 5.4)),
    65313: ("Thundering Serpent Hatchling", 43865, (-704.9, 4610.4, 720.7, 1.8)), 80101: ("Royal Peachick", 53878, (-702.4, 4611.2, 720.8, 4.6)),
    91823: ("Fel Pup", 61986, (-709.9, 4608.2, 720.6, 0.2)), 117448: ("Cinnamon", 74532, (-890.5, 4479.7, 751.4, 4.7)),
    68232: ("Carousel Gryphon", 46694, (-841.4, 4510.3, 734.6, 2.0)), 68238: ("Carousel Rocket", 46696, (-840.8, 4521.4, 734.6, 0.6)),
    68239: ("Carousel Wyvern", 46697, (-835.4, 4508.9, 734.6, 1.1)), 86062: ("Command Table", 56503, (-847.9, 4257.7, 746.3, 0.9)),
}
READY = {39287}                       # looks that the client has under their own number, not named by any zone
LOOKS = "K:/tmp/legion_step1/out/p2_looks_map.json"     # Legion's look -> ours, written by the looks part
KHADGAR, AULD, FLIGHT, DEATH_KNIGHT, ENVOY, SURTEES, STILLWATER = 86563, 111109, 3505000, 3505001, 3505002, 106930, 106951
KHADGAR_UP, MUNINN, GAZRIX = 90417, 114496, 110018
LANDING = (-840.785, 4276.08, 746.0, 1.57)
STAND = (-80.68, 6848.75, 30.5, 2.0)            # Illidari Stand, before Khadgar 93337
TO_DALARAN, TO_AZSUNA, VALE_A, VALE_H, TO_CHAMBER, FROM_CHAMBER = range(4102000, 4102006)
TEARS = 246466
BLUE, DALARAN_LOOK, VALE_LOOK = 9383, 8111, 101019      # looks: blue portal, portal to Dalaran, portal to the Vale
CENTRE, CHAMBER = (-850.0, 4473.0, 735.3, 5.0), (-844.0, 4470.0, 588.5, 5.0)
# portals of the side rooms: (entry, x, y, z)
PORTALS_A = [(190960, -930.1, 4547.7, 729.2), (191008, -936.7, 4553.0, 729.2), (191006, -943.1, 4558.2, 729.2), (191007, -949.7, 4563.4, 729.3),
             (VALE_A, -951.2, 4572.5, 729.2)]
PORTALS_H = [(191009, -714.8, 4418.4, 728.1), (191012, -708.0, 4413.0, 728.1), (191011, -703.7, 4404.9, 728.1), (191010, -702.6, 4396.3, 728.1),
             (VALE_H, -723.7, 4420.7, 728.1)]
A_ROOM, H_ROOM = (-940.0, 4561.0, 729.2), (-722.0, 4402.0, 727.4)
# the envoys: map, zone, area, the place beside which they stand, where they look
ENVOYS = [(870, 5840, 6142, (820.6, 208.2, 519.93), 4.43, "Shrine of Seven Stars"), (870, 5840, 6141, (1746.0, 904.0, 487.28), 4.9, "Shrine of Two Moons"),
          (745, 0, 0, (868.8, -2638.8, 184.4), 6.06, "hub of map 745")]
VALE_TO = {VALE_A: (870, (820.6, 208.2, 519.93), 4.43), VALE_H: (870, (1746.0, 904.0, 487.28), 4.9)}

T_LANDING = "Dalaran now holds its place above the Broken Isles. Below us lie Azsuna, Val'sharah, Highmountain, Stormheim and Suramar, and the " \
            "Legion is on every shore.$B$BIf you are strong enough, step through."
GUIDE_MORE = {20521: [("Auction House", 3500005)],
              20522: [("Cooking Trainer (Alliance)", 28705), ("Cooking Trainer (Horde)", 29631), ("Fishing Trainer", 28742), ("Mage Trainer", 28958),
                      ("Death Knight Trainer", 29195), ("Other Class Trainers (Alliance)", 3500181), ("Other Class Trainers (Horde)", 3500193),
                      ("Portal Trainer", 3500127), ("Flying Instructor", 95026)]}
GUIDE_DROP = {"Archaeology Trainer"}

# ---- quests ---------------------------------------------------------------------------------------------------------
QUESTS = {
    44663: ("Dalaran", 7502, 230, 2, 39718, 39718, "In the Blink of an Eye", "Speak with Emissary Auldbridge at Krasus' Landing in Dalaran.",
            "<The image speaks with the familiar voice of Archmage Khadgar.>$b$bAzeroth needs you, $n!$B$BWe know the key to defeating the Legion: five "
            "ancient artifacts called the Pillars of Creation. To find them, the Kirin Tor have moved Dalaran to the Broken Isles.$b$bI can bring you "
            "there. Emissary Auldbridge will be waiting for you. Hurry!",
            "Ah, $n, it's good to see you on your feet! The journey can be disorienting. At least you didn't find yourself stuck in a wall!$b$b"
            "From here, we will spearhead the effort to acquire the Pillars of Creation and drive the Legion from Azeroth once and for all!", (1, 1), (1, 1)),
    39718: ("Dalaran", 7334, 230, 1, 41220, 41220, "Paradise Lost", "Speak with Archmage Khadgar at Krasus' Landing in Dalaran.",
            "Archmage Khadgar was planning an expedition to Azsuna - you should seek him out at Krasus' Landing in Dalaran immediately.",
            "Perfect. Up for a little trip down to Azsuna?", (1, 0), (6, 0)),
    39731: ("Dalaran_Valsharah", 7558, 232, 1, 39861, 39861, "The Tranquil Forest", "Speak to Archmage Khadgar on Krasus' Landing in Dalaran.",
            "Archmage Khadgar sent word about Val'sharah not long ago. It sounds like he has good news.$B$BYou should meet him on Krasus' Landing in "
            "Dalaran as soon as you are able.", "<Archmage Khadgar smiles.>$B$BI rarely get to say this, but I have good news for you, $n.", (1, 0), (2, 0)),
    39733: ("Dalaran_Highmountain", 7503, 236, 1, 38907, 38907, "The Lone Mountain", "Speak to Warbrave Oro at Krasus' Landing in Dalaran.",
            "Our sources tell us that a Highmountain tauren emissary has recently arrived in Dalaran. We don't know his intentions, but his people could "
            "be an invaluable contact in the region.$B$BKhadgar is greeting the emissary at Krasus' Landing in Dalaran - you should seek him out.",
            "Greetings champion. I am Warbrave Oro of the Highmountain tauren. I come on the winds of war to find you.", (1, 0), (2, 0)),
}
MONEY = 19400                           # as "Tying Up Loose Ends", the same kind of errand
# (folder, quest, start or end, creature or object, entry): on top of what the zone files bring
LINKS = [("Dalaran", 44663, "s", ENVOY), ("Dalaran", 44663, "e", AULD), ("Dalaran", 39718, "s", AULD), ("Dalaran", 39718, "e", KHADGAR),
         ("Dalaran", 41220, "s", KHADGAR), ("Dalaran", 40794, "e", SURTEES), ("Dalaran", 42244, "e", STILLWATER),
         ("Dalaran_Valsharah", 39731, "s", AULD), ("Dalaran_Valsharah", 39731, "e", KHADGAR), ("Dalaran_Valsharah", 39861, "s", KHADGAR),
         ("Dalaran_Valsharah", 40890, "e", -TEARS),
         ("Dalaran_Highmountain", 39733, "s", AULD), ("Dalaran_Highmountain", 39733, "e", 97666),
         ("Dalaran_Stormheim", 44700, "s", AULD), ("Dalaran_Stormheim", 44701, "s", AULD),   # 44720 (MUNINN) comes with the raid Trial of Valor (1648): before it the quest leads nowhere
         ("Dalaran_Stormheim", 43331, "s", GAZRIX),
         ("Dalaran_Suramar", 39985, "s", AULD), ("Dalaran_Suramar", 39985, "e", KHADGAR_UP), ("Dalaran_Suramar", 39986, "s", KHADGAR_UP),
         ("Dalaran_Suramar", 39986, "e", KHADGAR_UP), ("Dalaran_Suramar", 39987, "s", KHADGAR_UP)]


class Hub:
    """the hub's own rows, built with h_dalaran.py's helpers (`g`)"""
    BASE = {"Dalaran": 0, "Dalaran_Valsharah": 700, "Dalaran_Highmountain": 750, "Dalaran_Stormheim": 800, "Dalaran_Suramar": 850}

    def __init__(self, g, spawns):
        self.g, self.spawns = g, spawns
        self.creatures, self.objects = ({f: [] for f in FOLDERS} for _ in range(2))
        self.people = {f: [] for f in FOLDERS}
        self.scripts, self.menus, self.options, self.texts, self.conds, self.gos, self.gadd = (collections.defaultdict(list) for _ in range(7))
        self.log, self.at, self.next_text = [], {}, TEXT_TO
        for s in spawns:
            self.at.setdefault(s.entry, s.p)

    # -- small helpers
    def npc(self, folder, entry, at, note, map_id=1220, zone=7502, ar=None, floor=True):
        g, base = self.g, self.BASE[folder]
        p = at[:3]
        if floor:
            z = g.SPOT.ground(map_id, *p)
            if z is None:
                raise SystemExit("no floor under %s at %s" % (note, p))
            p = (p[0], p[1], round(z, 3))
        guid = g.X_GUID + base + len(self.creatures[folder])
        self.creatures[folder].append(g.creature_row(guid, entry, p, round(at[3] % (2 * math.pi), 4), note, map_id, zone,
                                                     g.area(p) if ar is None else ar))
        g.SPOT.block(map_id, p)
        self.at.setdefault(entry, p)
        return p

    def obj(self, folder, entry, at, note, map_id=1220, zone=7502, ar=None, floor=True):
        g, base = self.g, self.BASE[folder]
        p = at[:3]
        if floor:
            z = g.SPOT.ground(map_id, *p)
            p = (p[0], p[1], round(z if z is not None else p[2], 3))
        guid = g.P_GUID + base + len(self.objects[folder])
        self.objects[folder].append(g.object_row(guid, entry, p, round(at[3] % (2 * math.pi), 4), note, None, map_id, zone,
                                                 g.area(p) if ar is None else ar, 60))
        g.SPOT.block(map_id, p, 1.6)
        return p

    def person(self, folder, new, src, side, look=None, **more):
        self.people[folder].append((new, src, side, more, look))

    def say(self, menu, a, folder="Dalaran", b=None):
        """a menu with one text of its own"""
        self.texts[folder].append(self.g.text(self.next_text, a, b))
        if menu:
            self.menus[folder].append({"MenuID": menu, "TextID": self.next_text})
        self.next_text += 1
        return self.next_text - 1

    def level(self, folder, entry, row, neg=0):
        self.conds[folder].append(self.g.cond(22, row + 1, entry, 27, 230, 3, neg, 1, note="Portal %d: level 230 and up%s" % (entry, ", not" if neg else "")))

    def portal(self, folder, entry, name, look, to, faction=0, level=True, credit=0):
        """an object that a click brings somewhere"""
        g = self.g
        r = dict(g.GT[191164])
        r.update(entry=entry, name=name, displayId=look, size=1, AIName="SmartGameObjectAI", ScriptName="", VerifiedBuild=0)
        r.update({"Data%d" % k: 0 for k in range(24)})
        r["Data3"] = 1
        self.gos[folder].append(r)
        if faction:
            self.gadd[folder].append(dict.fromkeys(g.COLS["gameobject_template_addon"], 0) | {"entry": entry, "faction": faction})
        hello = (64, 1)
        rows = [g.ss(entry, 0, hello, (62, to[0]), kind=1, note=name + " - On Gossip Hello - Teleport", xyzo=to[1:])]
        if credit:
            rows = [g.ss(entry, 0, hello, (33, credit), link=1, kind=1, note=name + " - On Gossip Hello - Quest Credit"),
                    g.ss(entry, 1, (61,), (62, to[0]), kind=1, note=name + " - Linked - Teleport", xyzo=to[1:])]
        if level:
            t = self.say(0, "The portal stays closed for you. The Broken Isles are no place for adventurers below level 230.", folder)
            rows.append(g.ss(entry, 2, hello, (98, 0, t), kind=1, note=name + " - On Gossip Hello below 230 - Say so"))
            self.level(folder, entry, 0)
            self.level(folder, entry, 2, 1)
        self.scripts[folder, 1] += rows

    # -- the parts
    def build(self):
        self.guide()
        self.newcomers()
        self.quest_people()
        self.ways()
        self.services()
        self.later()
        self.quests()
        self.pets()

    def guide(self):
        """the city guide of 1413 with the places of this map"""
        g = self.g
        tree = g.guide_tree()
        new = {m: GUIDE_TO + k for k, m in enumerate(tree)}
        texts, pois, poi_new = {}, [], {}
        old = {r["ID"]: r for r in g.q("SELECT * FROM points_of_interest")}

        def poi(name, x, y, icon=7, flags=99):
            key = name, round(x), round(y)
            if key not in poi_new:
                poi_new[key] = POI_TO + len(poi_new)
                pois.append({"ID": poi_new[key], "PositionX": x, "PositionY": y, "Icon": icon, "Flags": flags, "Importance": 0, "Name": name})
            return poi_new[key]
        for m in tree:
            t = [r["TextID"] for r in g.q("SELECT TextID FROM gossip_menu WHERE MenuID = ? ORDER BY TextID", m)][0]
            a = g.q("SELECT text0_0 a, text0_1 b FROM npc_text WHERE ID = ?", t)[0]
            if t not in texts:
                texts[t] = self.next_text
                self.texts["Dalaran"].append(g.text(self.next_text, a["a"], a["b"]))
                self.next_text += 1
            self.menus["Dalaran"].append({"MenuID": new[m], "TextID": texts[t]})
            k = 0
            for r in g.q("SELECT * FROM gossip_menu_option WHERE MenuID = ? ORDER BY OptionID", m):
                if r["OptionText"] in GUIDE_DROP:
                    continue
                p = old.get(r["ActionPoiID"])
                i = 0
                if p:
                    x, y, _z = g.inv(p["PositionX"], p["PositionY"], 0)
                    i = poi(p["Name"], x, y, p["Icon"], p["Flags"])
                self.options["Dalaran"].append(g.option(new[m], k, r["OptionText"], icon=r["OptionIcon"], to=new.get(r["ActionMenuID"], 0), poi=i))
                k += 1
            self.more = getattr(self, "more", [])
            self.more += [(new[m], k + j, s, e) for j, (s, e) in enumerate(GUIDE_MORE.get(m, []))]
        self.poi, self.pois = poi, pois

    @staticmethod
    def looks():
        with open(LOOKS, encoding="utf-8") as fh:
            return {int(k): v for k, v in json.load(fh)["creature_display"].items()}

    def pets(self):
        have = self.looks()
        for e, (name, look, at) in PETS.items():
            if look in have or look in READY:
                self.person("Dalaran", e, 3500009, "N", have.get(look, look), name=name, subname=None, npcflag=0, unit_flags=768, AIName="")
                self.npc("Dalaran", e, at, name, floor=False)

    def newcomers(self):
        have = self.looks()
        for e, p in NEW.items():
            if p.look and p.real in have:
                p = p._replace(look=have[p.real])
            side = "N"
            if self.g.T[p.src]["faction"] and p.flag & 1 and p.src == 28702:
                self.person("Dalaran", e, p.src, side, p.look, name=p.name, subname=p.sub, npcflag=p.flag, gossip_menu_id=0)
            elif p.look is None:
                self.person("Dalaran", e, p.src, side, None, name=p.name, subname=p.sub, npcflag=p.flag)
            else:
                self.person("Dalaran", e, p.src, side, p.look, name=p.name, subname=p.sub, npcflag=p.flag, gossip_menu_id=0, unit_flags=768)
            self.npc("Dalaran", e, p.at, p.name)
        self.at[28958] = self.at[96788]
        self.person("Dalaran", DEATH_KNIGHT, 29195, "N", None, subname="Death Knight Trainer", npcflag=49, gossip_menu_id=8008051)
        q = self.g.SPOT.near(1220, self.at[96788], 5.5, 3, 9, 1.8)
        self.npc("Dalaran", DEATH_KNIGHT, (*q, 5.5), "Lady Alistra, death knight trainer")
        self.at[29195] = q
        self.say(8008051, "The Ebon Blade stands watch here as well, $n.$B$BIf you are one of us, I can teach you. If not, keep walking.")
        for k, (s, kind, flag, icon, to) in enumerate((("I seek training, Lady Alistra.", 5, 16, 3, 0), ("I wish to unlearn my talents.", 16, 16, 0, 4461),
                                                       ("Learn about Dual Talent Specialization.", 20, 1, 0, 10371))):
            self.options["Dalaran"].append(self.g.option(8008051, k, s, kind, flag, icon, to))
            self.conds["Dalaran"].append(self.g.cond(15, 8008051, k, 15, 32, note="Lady Alistra: death knights only"))
        self.say(8008050, "Greetin's, mon! Da finest charms in all da isles, and every one of dem works. Would Griftah lie to ya?")
        self.options["Dalaran"].append(self.g.option(8008050, 0, "Show me your products!", 3, 128, 1))

    def quest_people(self):
        f = "Dalaran"
        self.person(f, AULD, 3500477, "N", None, npcflag=3, gossip_menu_id=8008110)
        self.say(8008110, "Welcome to Dalaran, $n. Archmage Khadgar commands the search for the Pillars of Creation from this landing.$B$BThe flight master is "
                          "behind me, to the west. The portals to your cities are in the quarters of the Alliance and the Horde.")
        self.npc(f, AULD, (-847.27, 4275.66, 746.27, 6.1), "Emissary Auldbridge")
        self.person(f, KHADGAR, 3500043, "N", None, npcflag=3, gossip_menu_id=8008111, AIName="own")
        self.say(8008111, "Together, we will reseal the Tomb of Sargeras and defeat the Burning Legion.$B$BThe blue portal on this landing leads down to the "
                          "Illidari in Azsuna, whenever you need it.")
        self.npc(f, KHADGAR, (-840.7, 4257.7, 746.0, 1.57), "Archmage Khadgar")
        g = self.g
        self.scripts[f, 0] += [g.ss(KHADGAR, 0, (19, 41220), (33, 103607), link=1, note="Archmage Khadgar - On Quest 'Down to Azsuna' Taken - Quest Credit"),
                               g.ss(KHADGAR, 1, (61,), (62, 1220), xyzo=STAND, note="Archmage Khadgar - Linked - Teleport to the Illidari Stand")]
        self.person(f, SURTEES, 3500442, "A", self.looks().get(SURTEES_LOOK[1], SURTEES_LOOK[0]), name="Lieutenant Surtees", subname=None, npcflag=2)
        self.npc(f, SURTEES, (-994.0, 4637.6, 741.3, 4.2), "Lieutenant Surtees")
        self.person(f, STILLWATER, 3500426, "H", None, npcflag=2)
        self.npc(f, STILLWATER, (-676.5, 4370.1, 748.7, 0.88), "Advisor Stillwater")
        self.person(f, FLIGHT, 3500151, "N", None, npcflag=8193, gossip_menu_id=8008100, AIName="own")
        self.npc(f, FLIGHT, (-863.9, 4298.4, 745.4, 5.7), "Aludane Whitecloud, flight master")
        self.say(8008100, "Are you ready to fly? You'll have our fastest mount.")
        self.options[f] += [g.option(8008100, 0, "I need a ride.", 4, 8192, 2), g.option(8008100, 1, "Take me down to the Illidari Stand in Azsuna.", icon=2)]
        self.ride(f, 0, 1, "the Illidari Stand", STAND)

    def ride(self, folder, row, opt, name, to, credit=0):
        """an answer of the flight master that brings the player there"""
        g, w = self.g, "Aludane Whitecloud - "
        l = [g.ss(FLIGHT, row, (62, 8008100, opt), (72,), link=row + 1, note=w + "On Gossip Option %d Selected - Close Gossip" % opt)]
        if credit:
            l.append(g.ss(FLIGHT, row + 1, (61,), (33, credit), link=row + 2, note=w + "Linked - Quest Credit"))
        l.append(g.ss(FLIGHT, row + len(l), (61,), (62, 1220), xyzo=to, note=w + "Linked - Teleport to " + name))
        self.scripts[folder, 0] += l

    def ways(self):
        g, f = self.g, "Dalaran"
        self.portal(f, TO_DALARAN, "Portal to Dalaran", DALARAN_LOOK, (1220, *LANDING))
        self.portal(f, TO_AZSUNA, "Portal to Azsuna", BLUE, (1220, *STAND), level=False)
        for e in (VALE_A, VALE_H):
            m, p, o = VALE_TO[e]
            g.SPOT.block(m, p, 2.5)
            q = g.SPOT.near(m, p, o, 4, 9, 1.8)
            self.portal(f, e, "Portal to Vale of Eternal Blossoms", VALE_LOOK, (m, *q, o), 1732 if e == VALE_A else 1735, level=False)
        self.obj(f, TO_AZSUNA, (-820.0, 4266.0, 746.0, 2.4), "portal to Azsuna")
        q = g.SPOT.near(1220, STAND[:3], STAND[3], 7, 14, 3.0)
        self.obj(f, TO_DALARAN, (*q, STAND[3] + math.pi), "portal to Dalaran at the Illidari Stand", zone=7334, ar=g.area(q) if g.area(q) != 7502 else 7334)
        for room, l in ((A_ROOM, PORTALS_A), (H_ROOM, PORTALS_H)):
            for e, x, y, z in l:
                self.obj(f, e, (x, y, z, math.atan2(room[1] - y, room[0] - x)), g.GT[e]["name"] if e in g.GT else "Portal to Vale of Eternal Blossoms")
        self.obj(f, 193772, (-732.1, 4416.7, 727.4, math.atan2(4402 - 4416.7, -722 + 732.1)), "Portal to Wintergrasp")
        self.person(f, ENVOY, 3500043, "N", None, name="Image of Archmage Khadgar", npcflag=3, gossip_menu_id=8008112, AIName="own", unit_flags=768)
        self.say(8008112, T_LANDING)
        self.scripts[f, 0].append(g.ss(ENVOY, 0, (19, 44663), (62, 1220), xyzo=LANDING,
                                       note="Image of Archmage Khadgar - On Quest 'In the Blink of an Eye' Taken - Teleport to Dalaran"))
        for m, zone, ar, at, o, note in ENVOYS:
            for t in ("creature", "gameobject"):
                for r in g.q("SELECT position_x x, position_y y, position_z z FROM `%s` WHERE map = ? AND abs(position_x - ?) < 25 AND "
                             "abs(position_y - ?) < 25" % t, m, at[0], at[1]):
                    g.SPOT.block(m, (r["x"], r["y"], r["z"]), 1.8 if t == "gameobject" else 1.4)
            p = g.SPOT.near(m, at, o, 3, 9, 1.8)
            self.npc(f, ENVOY, (*p, o), "Image of Archmage Khadgar, " + note, m, zone, ar)
            p = g.SPOT.near(m, p, o, 3, 9, 2.4)
            self.obj(f, TO_DALARAN, (*p, o), "portal to Dalaran, " + note, m, zone, ar)

    def services(self):
        g, f = self.g, "Dalaran"
        for e, note, places in SERVICES:
            for p in places:
                self.npc(f, e, p, note)
        for e, by in BESIDE.items():
            o = next(p[0][3] for x, _n, p in SERVICES if x == by)
            self.npc(f, e, (*g.SPOT.near(1220, self.at[by], o), o), "beside " + str(by))
        for by, l in SELLERS.items():
            s = next((s for s in self.spawns if s.entry == by), None)
            at, o = (s.p, s.o) if s else (self.at[by], NEW[by].at[3])
            for e in l:
                self.npc(f, e, (*g.SPOT.near(1220, at, o), o), "recipes, beside " + (NEW[by].name if by in NEW else g.T[by]["name"]))
        for menu, k, s, e in self.more:
            p = self.at.get(e)
            if not p:
                raise SystemExit("no place for the guide: %d" % e)
            self.options[f].append(g.option(menu, k, s, poi=self.poi("Dalaran " + s, p[0], p[1])))

    def later(self):
        """what comes with the four later zones"""
        g = self.g
        f = "Dalaran_Valsharah"
        self.options[f].append(g.option(8008100, 2, "Khadgar sent me. I need a flight to Val'sharah.", icon=2))
        self.conds[f].append(g.cond(15, 8008100, 2, 9, 39861, note="Aludane Whitecloud: while 'Tying Up Loose Ends' is taken"))
        self.ride(f, 10, 2, "Lorlathil", (2300.1, 6575.72, 142.0, 2.5), 97545)
        self.portal(f, TO_CHAMBER, "Chamber of the Guardian", BLUE, (1220, *CHAMBER), level=False, credit=109750)
        self.portal(f, FROM_CHAMBER, "Portal to the city", BLUE, (1220, *CENTRE), level=False)
        self.obj(f, TO_CHAMBER, (CENTRE[0] + 3.5, CENTRE[1] - 3.5, CENTRE[2], 2.3), "way down to the Chamber of the Guardian")
        self.obj(f, FROM_CHAMBER, (CHAMBER[0] + 3.5, CHAMBER[1] + 3.5, CHAMBER[2], 3.9), "way up to the city")
        r = dict(g.GT.get(4100198) or {})
        r.update(entry=TEARS, VerifiedBuild=0)
        self.gos[f].append(r)
        self.obj(f, TEARS, (-859.7, 4466.1, 591.7, 0.0), "Tears of Elune", floor=False)
        f = "Dalaran_Highmountain"
        self.options[f].append(g.option(8008100, 3, "Warbrave Oro sent me. I need a flight to Thunder Totem.", icon=2))
        self.conds[f].append(g.cond(15, 8008100, 3, 9, 38907, note="Aludane Whitecloud: while 'Keepers of the Hammer' is taken"))
        q = g.SPOT.near(1220, (4083.1, 4385.5, 670.7), 3.01, 4, 9, 1.8)
        self.ride(f, 20, 3, "Thunder Totem", (*q, 0.0))
        self.npc(f, 97666, (-827.3, 4292.5, 746.4, 3.1), "Warbrave Oro")
        f = "Dalaran_Stormheim"
        self.npc(f, 96644, (-838.9, 4621.7, 749.6, 4.2), "Sky Admiral Rogers")
        self.npc(f, 96683, (-847.0, 4635.0, 749.4, 3.35), "Nathanos Blightcaller")
        self.person(f, MUNINN, 3500526, "N", None, npcflag=2)
        self.npc(f, MUNINN, (-811.4, 4265.7, 749.2, 2.09), "Muninn", floor=False)
        f = "Dalaran_Suramar"
        self.person(f, KHADGAR_UP, 3500043, "N", None, npcflag=3, gossip_menu_id=8006023, AIName="own")
        self.npc(f, KHADGAR_UP, (-848.5, 4638.9, 749.6, 4.54), "Archmage Khadgar in the Violet Citadel")
        q = g.SPOT.near(1220, (1471.6, 4454.3, 122.5), 0.23, 8, 16, 2.0)
        self.scripts[f, 0].append(g.ss(KHADGAR_UP, 0, (19, 39987), (62, 1220), xyzo=(*q, 0.0),
                                       note="Archmage Khadgar - On Quest 'Trail of Echoes' Taken - Teleport to Suramar"))
        self.npc(f, 98266, (-851.2, 4631.8, 749.7, 1.48), "Arcane Anomaly")

    def quests(self):
        g = self.g
        zone = {f: f.split("_")[1] if "_" in f else "Azsuna" for f in FOLDERS}
        text = {}
        self.staged = {}
        for z in zone.values():
            for n in ("02_templates", "04_spawns", "05_quests"):
                p = "%s/%s/%s.sql" % (g.SQL, z, n)
                text[z, n] = open(p, encoding="utf-8").read() if os.path.exists(p) else ""
            self.staged[z] = {r["ID"]: r for r in g.table_rows(text[z, "05_quests"], "quest_template")}
        base = self.staged["Azsuna"][41220]
        rows = collections.defaultdict(lambda: collections.defaultdict(list))
        for i, (f, sort, lv, xp, nxt, crumb, title, log, body, done, e1, e2) in QUESTS.items():
            r = dict(base)
            r.update(ID=i, MinLevel=lv, QuestSortID=sort, RewardXPDifficulty=xp, RewardNextQuest=nxt, RewardMoney=MONEY, LogTitle=title,
                     LogDescription=log, QuestDescription=body, RequiredNpcOrGo1=0, RequiredNpcOrGoCount1=0, ObjectiveText1="", VerifiedBuild=0)
            t = rows[f]
            t["quest_template"].append(r)
            t["quest_template_addon"].append(dict.fromkeys(g.COLS["quest_template_addon"], 0) | {"ID": i, "BreadcrumbForQuestId": crumb})
            t["quest_details"].append(dict.fromkeys(g.COLS["quest_details"], 0) | {"ID": i, "Emote1": e1[0], "Emote2": e1[1]})
            t["quest_offer_reward"].append(dict.fromkeys(g.COLS["quest_offer_reward"], 0) | {"ID": i, "Emote1": e2[0], "Emote2": e2[1], "RewardText": done})
            end = next(e for _f, x, k, e in LINKS if x == i and k == "e")
            x, y = (self.at.get(end) or (-827.3, 4292.5))[:2]
            t["quest_poi"].append(dict.fromkeys(g.COLS["quest_poi"], 0) | {"QuestID": i, "ObjectiveIndex": -1, "MapID": 1220, "WorldMapAreaId": 1226,
                                                                           "Floor": 1})
            t["quest_poi_points"].append(dict.fromkeys(g.COLS["quest_poi_points"], 0) | {"QuestID": i, "X": round(x), "Y": round(y)})
        spawned = {f: {r["id"] for r in self.creatures[f]} | {-r["id"] for r in self.objects[f]} for f in FOLDERS}
        for f, i, k, e in LINKS:
            z = self.staged[zone[f]]
            why = "the quest is not staged" if i not in z and i not in QUESTS else \
                  "nobody of that number stands there" if e not in spawned[f] | spawned["Dalaran"] else ""
            if not why and k == "s" and i not in QUESTS:
                tabs = [r for n in ("creature_questender", "gameobject_questender") for r in g.table_rows(text[zone[f], "05_quests"], n)]
                if not any(r["quest"] == i for r in tabs) and not any(x == i and y == "e" for _f, x, y, _e in LINKS):
                    why = "the zone has no ender for it"
            if why:
                self.log.append("quest %d %s at %d: left out, %s" % (i, "starts" if k == "s" else "ends", e, why))
                continue
            tab = ("creature" if e > 0 else "gameobject") + ("_queststarter" if k == "s" else "_questender")
            rows[f][tab].append({"id": abs(e), "quest": i})
        for f in FOLDERS:
            for t in ("quest_template", "quest_template_addon", "quest_details", "quest_offer_reward"):
                g.put(f, "05_quests.sql", t, "ID", rows[f][t])
            for t in ("quest_poi", "quest_poi_points"):
                g.put(f, "05_quests.sql", t, "QuestID", rows[f][t])
            for t in ("creature_queststarter", "creature_questender", "gameobject_queststarter", "gameobject_questender"):
                g.put(f, "05_quests.sql", t, ("id", "quest"), rows[f][t])

    def finish(self):
        g = self.g
        for f in FOLDERS:
            g.put(f, "02_templates.sql", "gameobject_template", "entry", self.gos[f])
            g.put(f, "02_templates.sql", "gameobject_template_addon", "entry", self.gadd[f])
            g.put(f, "07_gossip_texts_vendors.sql", "npc_text", "ID", self.texts[f])
            g.put(f, "07_gossip_texts_vendors.sql", "gossip_menu", "MenuID", self.menus[f])
            if f == "Dalaran":
                g.put(f, "07_gossip_texts_vendors.sql", "points_of_interest", "ID", self.pois, "places of the city guide")
            g.put(f, "07_gossip_texts_vendors.sql", "gossip_menu_option", ("MenuID", "OptionID"), self.options[f])
            for kind in (0, 1):
                g.put(f, "08_smartai.sql", "smart_scripts", ("entryorguid", "id"), self.scripts[f, kind], where="`source_type` = %d AND " % kind)
            for src, key in ((15, ("SourceGroup", "SourceEntry")), (22, ("SourceGroup", "SourceEntry", "SourceId"))):
                g.put(f, "09_conditions.sql", "conditions", key, [r for r in self.conds[f] if r["SourceTypeOrReferenceId"] == src],
                      where="`SourceTypeOrReferenceId` = %d AND " % src)
        g.put("Dalaran", "10_teleporter.sql", "dungeon_access_template", "id", [
            dict.fromkeys(g.COLS["dungeon_access_template"], 0) | {"id": 1220, "map_id": 1220, "min_level": 230, "comment": "Broken Isles: teleporter, summons"}])
        g.put("Dalaran", "10_teleporter.sql", "dc_teleporter", "id", [
            {"id": 512, "parent": 500, "type": 2, "faction": -1, "security_level": 0, "comment": "Krasus' Landing; least level from dungeon_access_template",
             "icon": 2, "name": "Dalaran over the Broken Isles (230+)", "map": 1220, "x": LANDING[0], "y": LANDING[1], "z": LANDING[2], "o": LANDING[3]}])

    def report(self, stat):
        print("\n".join("%6d  %s" % (n, k) for k, n in sorted(stat.items(), key=lambda t: -t[1])))
        for f in FOLDERS:
            print("%-22s own creatures %d, own objects %d, own creature templates %d" % (
                f, len(self.creatures[f]), len(self.objects[f]), len(self.people[f]) + (len(self.g.CLONES) if f == "Dalaran" else 0)))
        print("\n".join(self.log))
