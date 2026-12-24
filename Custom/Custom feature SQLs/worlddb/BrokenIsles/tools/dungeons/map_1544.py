"""Assault on Violet Hold (1544): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Assault on Violet Hold"
DIR = "LegionVioletHoldDungeon"  # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5293 (arrival inside, also where the dead wake), 5446 (outside, in front of the door in Dalaran);
# argus areatrigger 209 (way out)
POINTS = {"arrival": (4581.61, 3993.07, 83.4876, 1.1311), "way out": (4549.37, 4015.25, 83.67, 6.26)}
OUTSIDE = (-953.057, 4333.46, 740.184, 0.9283)          # map 1220: where the way out leads, and the corpse's place
BOSSES = (101950, 101951, 101976, 101995, 102246, 102387, 102431, 102446)   # Kaahrj .. Betrug
FLOATS = (252248, 193611, 193615, 246992, 246993, 246994, 246995, 246996, 246997, 246998, 246999, 247000, 247385)  # cells: a door's origin is not its foot
#                             # may hang in the air: the portal's picture, the crystals
ART = "LegionVioletHoldDungeon"  # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 732                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (732, "The Violet Hold")}   # floor -> (retail UiMap, name)
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1226            # WorldMapArea to which the map window zooms out: Dalaran
DEFAULT_LIGHT = None         # Legion has no light row for this map
LFG = (1208, 1209)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script: Shivermaw, Kaahrj, Millificent, Festerface,
# Sael'orn, Anub'esset, Thal'ena, Betrug
ENCOUNTERS = [(1845, 0), (1846, 1), (1847, 2), (1848, 3), (1851, 4), (1852, 5), (1855, 6), (1856, 7)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 209 and 208 (it keeps halves)
TRIGGERS = {"way out": (1544, 4549.37, 4015.25, 83.67, (8, 14, 60, 6.26)),
            "way in (in Dalaran)": (1220, -968.47, 4315.12, 739.92, (4, 10, 70, 0.89))}
