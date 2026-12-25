"""Shared by the journal generator: paths, table readers, the list of instances and brackets."""
import csv
import os

csv.field_size_limit(10 ** 9)

REPO = "K:/Dark-Chaos/DarkChaos-255-Master/"
WORK = "K:/tmp/dc-journal/"                 # tables of the 8.3.7 client (bfa/) and the database answers (raw*.txt)
CSV_DBC = REPO + "Custom/CSV DBC/"
ADDON = REPO + "Custom/Client addons needed/DC-Journal/Interface/FrameXML/Custom_EncounterJournal/"
ART = REPO + "Custom/Client patches needed/Interface/"
LISTFILE = "K:/Dark-Chaos/wow.export-main/tools/.casc-cache/community-listfile.csv"

# Levelling brackets = tiers of the journal: id, name, colour theme (1 Classic .. 7 Legion of EJ_TIER_DATA)
SUNDERED, FALLEN, ULDUM, TWILIGHT, PANDARIA, BROKEN = 80, 81, 82, 83, 84, 85
CLASSIC, OUTLAND, NORTHREND = 68, 70, 72

# map id -> bracket. Only maps whose pages this generator makes; hand-made pages name their bracket themselves.
MAPS = {
    269: OUTLAND, 560: OUTLAND, 585: OUTLAND, 534: OUTLAND, 564: OUTLAND, 580: OUTLAND,
    595: NORTHREND, 650: NORTHREND,
    725: SUNDERED,
    657: ULDUM, 755: ULDUM, 644: ULDUM, 754: ULDUM,
    670: TWILIGHT, 645: TWILIGHT, 671: TWILIGHT,
    960: PANDARIA, 961: PANDARIA, 1001: PANDARIA, 959: PANDARIA, 1004: PANDARIA, 1011: PANDARIA, 1007: PANDARIA,
    962: PANDARIA, 994: PANDARIA, 996: PANDARIA, 1008: PANDARIA, 1009: PANDARIA, 1098: PANDARIA, 1136: PANDARIA,
    1456: BROKEN, 1493: BROKEN, 1466: BROKEN, 1501: BROKEN, 1544: BROKEN, 1458: BROKEN, 1477: BROKEN, 1492: BROKEN,
    1516: BROKEN, 1571: BROKEN, 1651: BROKEN, 1677: BROKEN, 1753: BROKEN,
    1520: BROKEN, 1648: BROKEN, 1530: BROKEN, 1676: BROKEN, 1712: BROKEN,
}
RAIDS = {534, 564, 580, 754, 671, 996, 1008, 1009, 1098, 1136, 1520, 1648, 1530, 1676, 1712}
WORLD_BOSSES = {322: "Pandaria", 822: "Broken Isles"}      # journal instances of the open world

# Journal name -> name in our DungeonEncounter.csv, where they differ
ALIAS = {
    "Isiset, Construct of Magic": "Isiset", "Ammunae, Construct of Life": "Ammunae",
    "Setesh, Construct of Destruction": "Setesh", "Rajh, Construct of Sun": "Rajh",
    "Asaad, Caliph of Zephyrs": "Asaad", "Erudax, the Duke of Below": "Erudax", "Twin Empyreans": "Twin Consorts",
    "Illysanna Ravencrest": "Ilysanna Ravencrest",
    "Il'gynoth, Heart of Corruption": "Il'gynoth, The Heart of Corruption",
    "Opera Hall: Wikket": "Opera Hall", "Opera Hall: Westfall Story": "Opera Hall",
    "Opera Hall: Beautiful Beast": "Opera Hall", "Eonar the Life-Binder": "The Defense of Eonar",
    "Salramm the Fleshcrafter": "Salram the Fleshcrafter", "Eadric the Pure": "Argent Champion",
    "Argent Confessor Paletress": "Argent Champion",
}


def rows(table):
    with open(WORK + "bfa/" + table + ".csv", encoding="utf-8-sig", newline="") as fh:
        yield from csv.DictReader(fh)


def dbc(table):
    with open(CSV_DBC + table + ".csv", encoding="utf-8-sig", newline="") as fh:
        yield from csv.DictReader(fh)


def answers(*names):
    """The tab separated answers of ej_fetch.sh: '@@table' lines start a table, the first line below names the columns."""
    out, cur, head = {}, None, None
    for name in names:
        path = WORK + name
        if not os.path.exists(path):
            raise SystemExit("missing " + path + ": run ej_fetch.py first")
        with open(path, encoding="utf-8", newline="") as fh:
            for line in fh.read().split("\n"):
                if line.startswith("@@"):
                    cur, head = line[2:].strip(), None
                    out[cur] = []
                elif line and cur is not None:
                    cells = line.split("\t")
                    if head is None:
                        head = cells
                    elif len(cells) == len(head):
                        out[cur].append(dict(zip(head, cells)))
    return out
