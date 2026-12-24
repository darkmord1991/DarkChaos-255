"""The Nighthold (1530): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
import os

NAME = "The Nighthold"
DIR = "SuramarRaid"          # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5338 (arrival inside), 5807, 5808, 5739 (foot of the stairs behind Trilliax), 5538 (their top), 5809, 5536, 5537;
# argus areatrigger 4350002 (way out); the walkway, the dwelling and Elisande's hall from LegionCore's scripts
POINTS = {"arrival": (-149.189, 3531.72, -253.876, 5.4938), "way out": (-154.295, 3516.37, -249.364, 0.7854), "Skorpyron": (111.399, 3423.64, -250.147, 2.1701),
          "the Anomaly": (271.897, 3023.26, -224.856, 1.646), "foot of the stairs": (419.332, 3369.48, -205.079, 0.465),
          "catacombs": (455.468, 3378.57, 47.498, 3.3772), "courtyard": (557.747, 3410.83, 109.564, 3.8645),
          "Nightspire": (356.364, 3284.64, 142.012, 2.3865), "walkway, bottom": (-20.5, 2843.5, 3.33, 3.665), "walkway, top": (122.2, 2974.0, 109.4, 0.785),
          "Elisande's hall": (362.21, 3056.37, 216.16, 2.4), "dwelling": (332.77, 3084.27, 289.41, 2.23), "the top": (237.734, 3132.1, 465.851, 0.1215)}
OUTSIDE = (1226.82, 4210.8, -66.9462, 5.7341)            # map 1220 (world_safe_locs 5708): the way out leads here, the corpse's place
BOSSES = (102263, 104415, 104288, 104881, 103758, 104528, 101002, 103685, 106643, 104154)
# may hang in the air: Elisande above her well, the Nightwell itself, the star helper, the beam and the fire of Krosus' warlocks, the crystal
FLOATS = (106643, 115683, 104738, 111581, 103725, 114437, 111210,
          101002, 111225, 111226, 111227, 110677, 248513,          # on or beside Krosus' walkway: its floor is objects, not in the vmaps
          253462, 251330, 8149909, 252317, 252322, 252323, 252324, 252325, 252326)      # Gul'dan's platform; the light and the fires of the Nightwell
# Krosus' walkway: Legion marks its four pieces "destroyable", so client and vmaps leave them to the objects 247970 to 247973, which
# break. The navmesh knows no objects: it is made once with the pieces as buildings (NH_WALKWAY=1 d_map.py 1530 client server), its files
# are kept in servermaps/mmaps_walkway, then client and server once more without. work/navmesh.sh does all of it.
SOLID = tuple("7du_suramarraid_doomlordbridge%02d.wmo" % k for k in range(1, 5)) if os.environ.get("NH_WALKWAY") else ()
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
ART_RETAIL = {"": "thenighthold"}     # finder and journal: Blizzard's file names
ART = "SuramarRaid"          # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 764                  # retail's map with the bounds of the row in WorldMapArea: floor 1
# retail calls all nine "The Nighthold"; the names are those of the wings and the areas
FLOORS = {1: (764, "The Arcing Aqueducts"), 2: (765, "The Catacombs"), 3: (766, "The Courtyard"), 4: (767, "Shal'dorei Terrace"),
          5: (768, "The Captain's Quarters"), 6: (769, "Astromancer's Rise"), 7: (770, "The Nightwell"), 8: (771, "The Grand Magistrix's Dwelling"),
          9: (772, "The Font of Night")}
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1232            # WorldMapArea to which the map window zooms out: Suramar
DEFAULT_LIGHT = 7008         # Etraeus' hall; its colours are params 2340, the same as in Legion's ZoneLight 1577 ("Suramar City Inner Ring - Nighthold")
LFG = (1351, 1352)           # group finder: 10 and 25 players (Legion's normal and heroic)
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1849, 0), (1865, 1), (1867, 2), (1871, 3), (1863, 4), (1886, 5), (1842, 6), (1862, 7), (1872, 8), (1866, 9)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). The door on the isles: Legion's portal 253126 stands at
# (1237, 4205, -64) right behind the portcullis 266919 at (1236, 4206), so the box lies before the portcullis
TRIGGERS = {"way out": (1530, -154.295, 3516.37, -249.364, 6.0),
            "way in (on the isles)": (1220, 1235.2, 4206.2, -65.5, (6, 16, 20, 5.7341))}
