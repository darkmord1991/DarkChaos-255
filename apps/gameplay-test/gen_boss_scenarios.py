"""Boss tour: gameplay-test scenarios for every boss of our added dungeons and raids, dc-boss-tour-*.json.

    python gen_boss_scenarios.py --query | ssh <server> "mysql -N -B acore_world" > bosses.tsv
    python gen_boss_scenarios.py bosses.tsv [--out scenarios]

bosses.tsv holds every boss spawn of the instances. An actor of the bosses' level stands on each boss's spot in its own copy, the
harness's `fight` step starts the fight, holds 100, 70, 40 and 15 % of the health for a while each, kills the boss and reports what
it cast, what hit the actor and how hard, who joined, and whether the encounter got its credit and loot. The actor cannot die for
long and does not count as a player, so this is no balance test of a group. A boss that needs an event first (words, waves, a
lever) fails with "could not be attacked" or "no fight": that is a finding to read, not always a fault.

At the end it names every boss spawn that is neither in TOUR nor in LEFT_OUT, and every instance without an entry: after an import
add it here. The dungeons and raids of Classic, Burning Crusade and Wrath are not in the tour, the normal bot runs play them.
"""
import json
import sys
from collections import namedtuple
from pathlib import Path

QUERY = """SELECT c.map, c.id, ct.name, c.position_x, c.position_y, c.position_z, c.orientation, c.spawnMask, ct.maxlevel
FROM creature c JOIN instance_template it ON it.map = c.map JOIN creature_template ct ON ct.entry = c.id
WHERE ct.ScriptName LIKE 'boss%' OR ct.ScriptName = 'npc_megaera_head'
OR c.id IN (SELECT creditEntry FROM instance_encounters WHERE creditType = 0) ORDER BY c.map, c.id, c.guid;"""

Boss = namedtuple("Boss", "label entries nr at wait")
Spawn = namedtuple("Spawn", "name x y z o mask level")


def boss(label, *entries, nr=0, at=0, wait=2):
    """entries: who fights together. nr: his number in an instance that refuses him while the ones before him are not done.
    at: the spawn where the actor waits, if the fighters themselves are only summoned. wait: seconds there before the fight; a
    script resets its creature once after the room has loaded, and a fight that began before that would be undone."""
    return Boss(label, entries, nr, at or entries[0], wait)


# file (a raid in parts: -1, -2), map, raid difficulty, bosses. Seven ordinary fights fit into the ten minutes of a test.
TOUR = [
    # Mists of Pandaria
    ("temple-of-the-jade-serpent", 960, 0, [
        boss("Wise Mari", 56448), boss("Lorewalker Stonestep", 56843), boss("Sha of Doubt", 56439)]),
    ("stormstout-brewery", 961, 0, [boss("Ook-Ook", 56637), boss("Hoptallus", 56717)]),
    ("shado-pan-monastery", 959, 0, [
        boss("Gu Cloudstrike", 56747), boss("Master Snowdrift", 56541), boss("Sha of Violence", 56719), boss("Taran Zhu", 56884)]),
    ("siege-of-niuzao", 1011, 0, [
        boss("Vizier Jin'bak", 61567), boss("General Pa'valak", 61485), boss("Wing Leader Ner'onok", 62205)]),
    ("gate-of-the-setting-sun", 962, 0, [
        boss("Saboteur Kip'tilak", 56906), boss("Striker Ga'dok", 56589), boss("Commander Ri'mok", 56636), boss("Raigonn", 56877)]),
    ("mogushan-palace", 994, 0, [
        boss("Kuai the Brute", 61442), boss("Ming the Cunning", 61444), boss("Haiyan the Unstoppable", 61445),
        boss("Gekkan", 61243), boss("Xin the Weaponmaster", 61398)]),
    ("scarlet-halls", 1001, 0, [
        boss("Houndmaster Braun", 59303), boss("Armsmaster Harlan", 58632), boss("Flameweaver Koegler", 59150)]),
    ("scarlet-monastery", 1004, 0, [
        boss("Thalnos", 59789), boss("Brother Korloff", 59223), boss("Durand and Whitemane", 60040)]),
    ("scholomance", 1007, 0, [
        boss("Instructor Chillheart", 58633), boss("Jandice Barov", 59184), boss("Rattlegore", 59153), boss("Lilian Voss", 59200),
        boss("Darkmaster Gandling", 59080)]),
    ("mogushan-vaults", 1008, 0, [
        boss("Stone Guard", 60051, 60043, 60047, 59915), boss("Feng", 2360009, nr=1), boss("Gara'jal", 60143, nr=2),
        boss("Spirit Kings", 60709, nr=3), boss("Elegon", 60410, nr=4), boss("Will of the Emperor", 60399, 60400, nr=5)]),
    ("heart-of-fear", 1009, 0, [
        boss("Zor'lok", 62980), boss("Ta'yak", 62543, nr=1), boss("Garalon", 62164, nr=2), boss("Mel'jarak", 62397, nr=3),
        boss("Un'sok", 62511, nr=4), boss("Shek'zeer", 62837, nr=5)]),
    ("terrace-of-endless-spring", 996, 0, [
        boss("Protectors", 2360583, 60585, 60586), boss("Tsulong", 62442, nr=1), boss("Lei Shi", 62983, nr=2),
        boss("Sha of Fear", 60999, nr=3)]),
    ("throne-of-thunder-1", 1098, 0, [
        boss("Jin'rokh", 69465), boss("Horridon", 68476, nr=1), boss("Council of Elders", 69078, 69131, 69132, 69134, nr=2),
        boss("Tortos", 67977, nr=3), boss("Megaera", 70212, nr=4), boss("Ji-Kun", 69712, nr=5)]),
    ("throne-of-thunder-2", 1098, 0, [
        boss("Durumu", 68036, nr=6), boss("Primordius", 69017, nr=7), boss("Dark Animus", 69427, nr=8),
        boss("Iron Qon", 68078, nr=9), boss("Twin Consorts", 68905, 68904, nr=10), boss("Lei Shen", 68397, nr=11)]),
    ("throne-of-thunder-3", 1098, 2, [boss("Ra-den", 69473, nr=12)]),
    # Norushen, number 2, comes with an event and is not in the tour
    ("siege-of-orgrimmar-1", 1136, 0, [
        boss("Immerseus", 71543), boss("Fallen Protectors", 71475, 71479, 71480, nr=1), boss("Sha of Pride", 71734, nr=3),
        boss("Galakras", 72249, nr=4), boss("Iron Juggernaut", 71466, nr=5), boss("Dark Shaman", 71859, 71858, nr=6)]),
    ("siege-of-orgrimmar-2", 1136, 0, [
        boss("General Nazgrim", 71515, nr=7), boss("Malkorok", 71454, nr=8), boss("Spoils of Pandaria", 71889, nr=9),
        boss("Thok", 71529, nr=10), boss("Siegecrafter Blackfuse", 71504, nr=11), boss("Paragons", 71592, nr=12),
        boss("Garrosh Hellscream", 71865, nr=13)]),

    # Cataclysm
    ("throne-of-the-tides", 643, 0, [boss("Lady Naz'jar", 40586), boss("Mindbender Ghur'sha", 40825)]),
    ("halls-of-origination", 644, 0, [
        boss("Temple Guardian Anhuur", 39425), boss("Earthrager Ptah", 39428), boss("Isiset", 39587), boss("Ammunae", 39731),
        boss("Setesh", 39732), boss("Rajh", 39378)]),
    ("blackrock-caverns", 645, 0, [
        boss("Rom'ogg Bonecrusher", 39665), boss("Corla", 39679), boss("Karsh Steelbender", 39698), boss("Beauty", 39700),
        boss("Ascendant Lord Obsidius", 39705)]),
    ("vortex-pinnacle", 657, 0, [boss("Grand Vizier Ertan", 43878), boss("Altairus", 43873), boss("Asaad", 43875)]),
    # The golems of Omnotron and the councillors are summoned when the room loads
    ("blackwing-descent", 669, 0, [
        boss("Omnotron Defense System", 42178, 42166, 42180, 42179, at=42186, wait=15), boss("Magmaw", 41570),
        boss("Maloriak", 41378), boss("Chimaeron", 43296)]),
    ("grim-batol", 670, 0, [
        boss("General Umbriss", 39625), boss("Forgemaster Throngus", 40177), boss("Drahga Shadowburner", 40319),
        boss("Erudax", 40484)]),
    ("bastion-of-twilight-1", 671, 0, [
        boss("Halfus Wyrmbreaker", 44600), boss("Valiona and Theralion", 45992, 45993),
        boss("Ascendant Council", 43687, 43686, at=43691, wait=5), boss("Cho'gall", 43324)]),
    ("bastion-of-twilight-2", 671, 2, [boss("Sinestra", 45213, nr=4, wait=20)]),
    ("firelands", 720, 0, [
        boss("Beth'tilac", 52498), boss("Lord Rhyolith", 52558, nr=1), boss("Baleroc", 53494, nr=4), boss("Ragnaros", 52409, nr=6)]),
    ("stonecore", 725, 0, [boss("Ozruk", 42188), boss("High Priestess Azil", 42333)]),
    ("throne-of-the-four-winds", 754, 0, [boss("Al'Akir", 46753)]),
    ("lost-city-of-the-tolvir", 755, 0, [
        boss("General Husam", 44577), boss("High Prophet Barim", 43612), boss("Lockmaw", 43614), boss("Siamat", 44819)]),
    ("shadowfang-keep-silverpine", 825, 0, [
        boss("Baron Ashbury", 5046962), boss("Baron Silverlaine", 5003887), boss("Commander Springvale", 5004278),
        boss("Lord Walden", 5046963), boss("Lord Godfrey", 5046964)]),
    ("zulaman-cataclysm", 826, 0, [
        boss("Akil'zon", 7423574), boss("Nalorakk", 7423576, nr=1), boss("Jan'alai", 7423578, nr=2), boss("Halazzi", 7423577, nr=3),
        boss("Hex Lord Malacrass", 7424239, nr=4), boss("Daakara", 7423863, nr=5)]),
    # Number 2 is the Cache of Madness, four bosses of whom a ritual calls one
    ("zulgurub-cataclysm", 859, 0, [
        boss("High Priest Venoxis", 52155), boss("Bloodlord Mandokir", 52151, nr=1), boss("High Priestess Kilnara", 52059, nr=3),
        boss("Zanzil", 52053, nr=4), boss("Jin'do the Godbreaker", 52148, nr=5)]),
    ("well-of-eternity", 939, 0, [boss("Peroth'arn", 55085), boss("Queen Azshara", 54853), boss("Mannoroth", 54969)]),
    ("hour-of-twilight", 940, 0, [
        boss("Arcurion", 54590), boss("Asira Dawnslayer", 54968), boss("Archbishop Benedictus", 54938)]),

    # Our own dungeons and raids
    ("gilneas-city-1", 815, 0, [
        boss("Matthias Holtz", 5840003), boss("Packmaster Ragetooth", 5840004), boss("Judge Sutherland", 5840005),
        boss("Dustivan Blackcowl", 5840006)]),
    ("gilneas-city-2", 815, 0, [
        boss("Marshal Magnus Greystone", 5840007), boss("Regent-Lady Celia Harlow", 5840001),
        boss("Regent-Lord Mortimer Harlow", 5840002), boss("Genn Greymane", 5840000)]),
    ("scarlet-citadel", 816, 0, [
        boss("Sacred Fist Daelus", 5842000), boss("Darkcaller Rayn", 5842001), boss("Grand Sorcerer Ardaeus", 5842002),
        boss("High Inquisitor Mariella", 5842003), boss("High General Abbendis", 5842004)]),
    ("timbermaw-hold-1", 819, 0, [
        boss("Karrsh the Sentinel", 4010001), boss("Rotgrowl and Kodiak", 4010002, 4010003), boss("Loktanag the Vile", 4010005),
        boss("Ormanos the Cracked", 4010004), boss("Chieftain Partath", 4010011)]),
    ("timbermaw-hold-2", 819, 0, [
        boss("Archdruid Kronn", 4010009), boss("Selenaxx Foulheart", 4010006), boss("Trioch the Devourer", 4010010),
        boss("Ursol", 4010007)]),
    ("blackfathom-deeps-ashenvale", 820, 0, [
        boss("Ghamoo-ra", 3904887), boss("Lady Sarevess", 3904831), boss("Gelihast", 3906243), boss("Old Serra'kis", 3904830),
        boss("Twilight Lord Kelris", 3904832), boss("Aku'mai", 3904829)]),
    ("stratholme-darkchaos-1", 821, 0, [
        boss("Hearthsinger Forresten", 5500045), boss("Timmy the Cruel", 5500046), boss("Cannon Master Willey", 5500051),
        boss("Malor the Zealous", 5500053), boss("Archivist Galford", 5500048), boss("The Unforgiven", 5500043)]),
    ("stratholme-darkchaos-2", 821, 0, [
        boss("Baroness Anastari", 5500034), boss("Nerub'enkan", 5500035), boss("Maleki the Pallid", 5500036),
        boss("Magistrate Barthilas", 5500033), boss("Baron Rivendare", 5500038)]),
    ("scholomance-darkchaos-1", 822, 0, [
        boss("Jandice Barov", 5700026), boss("Rattlegore", 5700040), boss("Marduk Blackpool", 5700004), boss("Vectus", 5700003),
        boss("Ras Frostwhisper", 5700031), boss("Instructor Malicia", 5700028)]),
    ("scholomance-darkchaos-2", 822, 0, [
        boss("Doctor Theolen Krastinov", 5700035), boss("Lorekeeper Polkelt", 5700033), boss("The Ravenian", 5700030),
        boss("Lord Alexei Barov", 5700027), boss("Lady Illucia Barov", 5700025), boss("Darkmaster Gandling", 5700000)]),
    ("crescent-grove", 823, 0, [
        boss("Keeper Ranathos", 4020001), boss("Grovetender Engryss", 4020002), boss("High Priestess A'lathea", 4020005),
        boss("Fenektis the Deceiver", 4020006), boss("Master Raxxieth", 4020007)]),
    # One of the four dragons is there, a different one each time
    ("emerald-sanctum", 824, 0, [boss("Erennius", 4030001), boss("The Wakener", 4030002, 4030003, 4030004, 4030005)]),

    # The Broken Isles
    ("eye-of-azshara", 1456, 0, [
        boss("Warlord Parjesh", 91784), boss("Lady Hatecoil", 91789), boss("King Deepbeard", 91797), boss("Serpentrix", 91808),
        boss("Wrath of Azshara", 96028)]),
    ("neltharions-lair", 1458, 0, [
        boss("Rokmora", 91003), boss("Ularogg Cragshaper", 91004), boss("Naraxas", 91005), boss("Dargrul", 91007)]),
    ("darkheart-thicket", 1466, 0, [
        boss("Archdruid Glaidalis", 96512), boss("Oakheart", 103344), boss("Dresaron", 99200), boss("Shade of Xavius", 99192)]),
    ("halls-of-valor", 1477, 0, [
        boss("Hymdall", 94960), boss("Hyrja", 95833), boss("Fenryr", 99868), boss("God-King Skovald", 95675), boss("Odyn", 95676)]),
    ("maw-of-souls", 1492, 0, [boss("Ymiron", 96756), boss("Harbaron", 96754), boss("Helya", 96759)]),
    ("vault-of-the-wardens", 1493, 0, [
        boss("Tirathon Saltheril", 95885), boss("Inquisitor Tormentorum", 96015), boss("Ash'Golm", 95886), boss("Glazer", 95887),
        boss("Cordana Felsong", 95888)]),
    ("black-rook-hold", 1501, 0, [
        boss("Amalgam of Souls", 98542), boss("Illysanna Ravencrest", 98696), boss("Smashspite the Hateful", 98949),
        boss("Lord Kur'talos Ravencrest", 98970)]),
    ("the-arcway", 1516, 0, [
        boss("Ivanyr", 98203), boss("Corstilax", 98205), boss("General Xakal", 98206), boss("Nal'tira", 98207),
        boss("Advisor Vandros", 98208)]),
    ("court-of-stars", 1571, 0, [
        boss("Patrol Captain Gerdo", 104215), boss("Talixae Flamewreath", 104217), boss("Advisor Melandrus", 104218)]),
    ("return-to-karazhan-1", 1651, 0, [
        boss("Maiden of Virtue", 113971), boss("Attumen the Huntsman", 114262), boss("Moroes", 114312), boss("The Curator", 114247)]),
    ("return-to-karazhan-2", 1651, 0, [
        boss("Mana Devourer", 114252), boss("Shade of Medivh", 114350), boss("Viz'aduum the Watcher", 114790)]),
    ("cathedral-of-eternal-night", 1677, 0, [
        boss("Agronox", 117193), boss("Thrashbite the Scornful", 117194), boss("Domatrax", 118804), boss("Mephistroth", 116944)]),
    ("seat-of-the-triumvirate", 1753, 0, [
        boss("Zuraal the Ascended", 122313), boss("Saprish", 122316), boss("Viceroy Nezhar", 122056), boss("L'ura", 124729)]),
    ("emerald-nightmare-1", 1520, 0, [
        boss("Nythendra", 102672), boss("Elerethe Renferal", 106087, nr=1), boss("Il'gynoth", 105393, nr=2),
        boss("Ursoc", 100497, nr=3)]),
    ("emerald-nightmare-2", 1520, 0, [
        boss("Dragons of Nightmare", 102679, nr=4), boss("Cenarius", 104636, nr=5), boss("Xavius", 103769, nr=6)]),
    ("trial-of-valor", 1648, 0, [boss("Odyn", 114263), boss("Guarm", 114323, nr=1), boss("Helya", 114537, nr=2)]),
    ("nighthold-1", 1530, 0, [
        boss("Skorpyron", 102263), boss("Chronomatic Anomaly", 104415, nr=1), boss("Trilliax", 104288, nr=2),
        boss("Spellblade Aluriel", 104881, nr=3), boss("Star Augur Etraeus", 103758, nr=4)]),
    ("nighthold-2", 1530, 0, [
        boss("High Botanist Tel'arn", 104528, nr=5), boss("Krosus", 101002, nr=6), boss("Tichondrius", 103685, nr=7),
        boss("Elisande", 106643, nr=8), boss("Gul'dan", 104154, nr=9)]),
    # The three sisters and the three commanders take turns; whoever waits cannot be hit, which makes these fights long
    ("tomb-of-sargeras-1", 1676, 0, [
        boss("Goroth", 115844), boss("Demonic Inquisition", 116689, 116691, nr=1), boss("Harjatan", 116407, nr=2),
        boss("Sisters of the Moon", 118523, 118374, 118518, nr=3)]),
    ("tomb-of-sargeras-2", 1676, 0, [
        boss("Mistress Sassz'ine", 115767, nr=4), boss("The Desolate Host", 118460, 118462, nr=5),
        boss("Maiden of Vigilance", 118289, nr=6), boss("Fallen Avatar", 116939, nr=7), boss("Kil'jaeden", 117269, nr=8)]),
    ("antorus-1", 1712, 0, [
        boss("Garothi Worldbreaker", 122450), boss("Felhounds of Sargeras", 122477, 122135, nr=1),
        boss("Antoran High Command", 122367, 122369, 122333, nr=2, at=122637), boss("Portal Keeper Hasabel", 122104, nr=3)]),
    ("antorus-2", 1712, 0, [
        boss("Imonar the Soulhunter", 124158, nr=5), boss("Kin'garoth", 122578, nr=6), boss("Varimathras", 122366, nr=7),
        boss("The Coven of Shivarra", 122467, 122468, 122469, nr=8, at=128311)]),
    ("antorus-3", 1712, 0, [boss("Aggramar", 121975, nr=9), boss("Argus the Unmaker", 124828, nr=10)]),

    # Castle Nathria and Naxxramas of level 160, which has only the third difficulty
    ("castle-nathria-1", 2296, 0, [
        boss("Shriekwing", 164406), boss("Huntsman Altimor", 165066), boss("Hungering Destroyer", 164261),
        boss("Artificer Xy'mox", 166644), boss("Lady Inerva Darkvein", 165521)]),
    ("castle-nathria-2", 2296, 0, [
        boss("Council of Blood", 166969, 166970, 166971), boss("Sludgefist", 164407),
        boss("Stone Legion Generals", 168112, 168113), boss("Sire Denathrius", 167406)]),
    ("naxxramas-1", 2921, 2, [
        boss("Anub'Rekhan", 351009), boss("Grand Widow Faerlina", 351007), boss("Maexxna", 351006),
        boss("Noth the Plaguebringer", 351008), boss("Heigan the Unclean", 351005), boss("Loatheb", 351020)]),
    ("naxxramas-2", 2921, 2, [
        boss("Instructor Razuvious", 351036), boss("Gothik the Harvester", 351035),
        boss("The Four Horsemen", 351039, 351037, 351038, 351040), boss("Patchwerk", 351028), boss("Grobbulus", 351003)]),
    ("naxxramas-3", 2921, 2, [
        boss("Gluth", 351004), boss("Thaddius", 351000), boss("Sapphiron", 351018), boss("Kel'Thuzad", 351019)]),
]

# Spawns that the query finds and the tour does not fight, and why
LEFT_OUT = {
    2303977: "comes into the fight of Durand", 60089: "helper of the Stone Guard", 60984: "helper of the Will of the Emperor",
    60701: "one of the Spirit Kings", 60708: "one of the Spirit Kings", 60710: "one of the Spirit Kings",
    60957: "helper of the Sha of Fear", 69135: "helper of the Council of Elders",
    68065: "the body of Megaera, her heads fight", 70235: "a later head of Megaera", 70247: "a later head of Megaera",
    70252: "a later head of Megaera",
    45870: "Conclave of Wind", 45871: "Conclave of Wind", 45872: "Conclave of Wind",
    114339: "Opera Hall: Barnes starts a play when a player talks to him",
    122500: "Defense of Eonar: waves that must not reach her, she is no enemy",
    165759: "Sun King's Salvation: the raid heals him",
    351090: "the eye stalks in front of Heigan",
}
LEFT_OUT_MAPS = {
    938: "End Time: the echoes and Murozond appear only in the course of the dungeon",
    1544: "Assault on Violet Hold: all eight sit in their cells until the event lets two of them out",
}
STAGES = [70, 40, 15, 0]
STAGE_MS = 15000
OPENING = "{}: the bosses before ({})"      # boss_tour.py marks them as done in this pause, sweep_report.py reads the number
OPENING_MS = 6000
# These refuse a boss while the ones before him are not done
IN_ORDER = {720, 826, 859, 996, 1008, 1009, 1098, 1136, 1520, 1530, 1648, 1676, 1712}


def stock(map_id):
    """Dungeons and raids of the client we started with."""
    return map_id < 643 or map_id in (649, 650, 658, 668, 724)


def read_spawns(path):
    """{(map, entry): first spawn}"""
    spawns = {}
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        cols = line.split("\t")
        spawns.setdefault((int(cols[0]), int(cols[1])), Spawn(cols[2], *map(float, cols[3:7]), int(cols[7]), int(cols[8])))
    return spawns


def scenario(name, map_id, raid, bosses, spawns):
    steps = [{"action": "clear_instances"}, {"action": "set_difficulty", "dungeon": 0, "raid": raid}, {"action": "world_phase"}]
    for label, entries, nr, at, wait in bosses:
        spot = spawns[map_id, at]
        steps.append({"action": "teleport", "label": f"{label}: to the spot", "map": map_id, "x": round(spot.x, 2),
                      "y": round(spot.y, 2), "z": round(spot.z + 0.5, 2), "o": round(spot.o, 2), "force": True})
        if nr:
            steps.append({"action": "wait", "label": OPENING.format(label, nr), "ms": max(OPENING_MS, wait * 1000),
                          "before": nr})
        else:
            steps.append({"action": "wait", "label": f"{label}: the room wakes up", "ms": wait * 1000})
        steps.append({"action": "fight", "label": label, "entries": list(entries), "stages": STAGES, "stage_ms": STAGE_MS})
    steps.append({"action": "wait", "ms": 1000})
    return {
        "schema": 1,
        "name": f"Boss tour: {name}",
        "description": "Generated by gen_boss_scenarios.py. Every boss once, alone, started and killed by the harness.",
        "timeout_ms": 600000,
        "stop_on_failure": False,
        "log_capture": "error",
        "actors": [{"id": "hero", "name": "Gtwarrior", "create": {"race": 1, "class": 1},
                    "level": max(spawns[map_id, b.at].level for b in bosses)}],
        "cleanup": {"restore_level": True},
        "steps": steps,
    }


def problems(spawns):
    """What is wrong with TOUR, and what it forgets."""
    found, used = [], set()
    for name, map_id, raid, bosses in TOUR:
        for b in bosses:
            used.update((map_id, entry) for entry in (*b.entries, b.at))
            if (map_id, b.at) not in spawns:
                found.append(f"{name}: {b.label} ({b.at}) is not spawned on map {map_id}")
            elif not spawns[map_id, b.at].mask & 1 << raid:
                found.append(f"{name}: {b.label} does not exist in difficulty {raid}")
    toured = {map_id for _, map_id, _, _ in TOUR}
    for map_id in IN_ORDER:
        firsts = [b.label for _, where, _, bosses in TOUR if where == map_id for b in bosses if not b.nr]
        if len(firsts) > 1:
            found.append(f"map {map_id}: a number is missing, {', '.join(firsts)}")
    for (map_id, entry), spawn in spawns.items():
        if map_id in toured and (map_id, entry) not in used and entry not in LEFT_OUT:
            found.append(f"no fight for {spawn.name} ({entry}) on map {map_id}")
    for map_id in sorted({map_id for map_id, _ in spawns} - toured - set(LEFT_OUT_MAPS)):
        if not stock(map_id):
            found.append(f"no scenario for map {map_id}")
    return found


def main():
    if "--query" in sys.argv:
        print(QUERY)
        return 0
    out = Path(sys.argv[sys.argv.index("--out") + 1]) if "--out" in sys.argv else Path(__file__).resolve().parent / "scenarios"
    spawns = read_spawns(sys.argv[1])
    wrong = problems(spawns)
    print(*wrong, sep="\n", end="\n" if wrong else "")
    if any("is not spawned" in line or "does not exist" in line for line in wrong):
        return 1
    out.mkdir(parents=True, exist_ok=True)
    for name, map_id, raid, bosses in TOUR:
        content = json.dumps(scenario(name, map_id, raid, bosses, spawns), indent=1, ensure_ascii=False)
        (out / f"dc-boss-tour-{name}.json").write_text(content + "\n", encoding="utf-8", newline="\n")
    total = sum(len(bosses) for _, _, _, bosses in TOUR)
    print(len(TOUR), "files,", total, "fights, at most", round(total * (len(STAGES) * STAGE_MS / 1000 + 10) / 60), "minutes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
