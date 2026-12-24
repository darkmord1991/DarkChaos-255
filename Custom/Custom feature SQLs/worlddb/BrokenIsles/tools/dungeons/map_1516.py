"""The Arcway (1516): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "The Arcway"
DIR = "SuramarCatacombsDungeon"  # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5194 (arrival inside), 5878, 5877, 5876, 5875 (where the dead wake after each of the first four bosses);
# argus areatrigger 215 (way out)
POINTS = {"arrival": (3515.74, 4805.38, 590.072, 3.0951), "way out": (3534.61, 4805.37, 591.1, 3.14),
          "after Ivanyr": (3152.18, 5108.11, 623.203, 5.2009), "after Corstilax": (3135.02, 4891.93, 617.765, 5.9010),
          "after Nal'tira": (3145.03, 4662.82, 574.185, 0.8348), "after Xakal": (3319.45, 4512.89, 570.789, 1.5458)}
OUTSIDE = (1168.69, 4372.91, 8.35964, 5.7427)            # map 1220 (world_safe_locs 5472): the way out leads here, the corpse's place
BOSSES = (98203, 98205, 98206, 98207, 98208)             # Ivanyr, Corstilax, Xakal, Nal'tira, Vandros
FLOATS = (252247, 98207, 99446)   # may hang in the air: the portal's picture, Nal'tira on her thread, Corstilax' pipe
ART = "TheArcway"            # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 749                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (749, "The Arcway")}
# buildings with a size of their own: the server's files have to show them as the client does
WMO_SCALE = True
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1232            # WorldMapArea to which the map window zooms out: Suramar
DEFAULT_LIGHT = 7118         # Legion's Light row whose colours the whole map takes: the only one there is
LFG = (1189, 1190)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script; the first four in any order
ENCOUNTERS = [(1827, 2), (1825, 0), (1828, 3), (1826, 1), (1829, 4)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 215 and 214 (it keeps halves)
TRIGGERS = {"way out": (1516, 3534.61, 4805.37, 591.1, (4, 20, 20, 3.14)),
            "way in (on the isles)": (1220, 1155.96, 4379.83, 11.68, (4, 16, 20, 5.75))}
