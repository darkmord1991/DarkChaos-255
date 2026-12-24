"""Halls of Valor (1477): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Halls of Valor"
DIR = "Valhallas"            # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5098 (arrival inside), 5225 (hall of Hyrja), 5226 (hunting ground), 5289 (crossroads), 5722 (Odyn's hall);
# argus areatrigger 230 (way out)
POINTS = {"arrival": (3801.21, 529.078, 603.332, 3.1311), "way out": (3817.09, 529.08, 603.34, 3.13),
          "after Hymdall": (3251.58, 632.066, 635.399, 5.4629), "hunting ground": (3190.86, 2914.52, 636.65, 2.1118),
          "crossroads": (3193.57, 528.922, 633.183, 3.1416), "Odyn's hall": (2428.96, 522.575, 748.995, 3.1416),
          "Hyrja lands": (3149.01, 324.14, 655.25, 0.78), "Odyn lands": (2399.30, 528.85, 749.0, 0.0),
          "rune white": (2437.73, 497.385, 749.5, 0), "rune red": (2403.48, 509.241, 749.5, 0), "rune yellow": (2403.48, 547.997, 749.5, 0),
          "rune blue": (2437.67, 559.781, 749.5, 0), "rune green": (2461.51, 528.667, 749.5, 0)}
OUTSIDE = (2434.39, 832.011, 252.923, 2.34)              # map 1220: where the way out leads, and the corpse's place (world_safe_locs 5099)
BOSSES = (94960, 95833, 95674, 99868, 95675, 95676)      # Hymdall, Hyrja, Fenryr (first meeting, fight), Skovald, Odyn
FLOATS = ()
ART = "HallsofValor"         # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 704                  # retail's map with the bounds of the row in WorldMapArea: floor 1
# floor 3 is open land without a building group: the client shows it only when somebody picks it in the map window
FLOORS = {1: (704, "The High Gate"), 2: (705, "Halls of Valor"), 3: (703, "Fields of the Eternal Hunt")}
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1228            # WorldMapArea to which the map window zooms out: Stormheim
DEFAULT_LIGHT = 6424         # Legion's own row for the whole map
LFG = (1193, 1194)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script, in the order they are met
ENCOUNTERS = [(1805, 0), (1806, 1), (1807, 2), (1808, 3), (1809, 4)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 230 and 229 (it keeps halves)
TRIGGERS = {"way out": (1477, 3817.09, 529.08, 603.34, (4, 30, 20, 3.13)), "way in (on the isles)": (1220, 2452.15, 814.43, 252.92, (4, 22, 20, 2.33))}
