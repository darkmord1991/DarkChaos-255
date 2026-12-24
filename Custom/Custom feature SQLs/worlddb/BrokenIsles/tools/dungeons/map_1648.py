"""Trial of Valor (1648): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Trial of Valor"
DIR = "Helhiem2"             # Blizzard's folder below World/Maps (their spelling)
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5775 (arrival inside), 5827 (Odyn's way leads here); the rest from the scripts
POINTS = {"arrival": (3207.87, 529.281, 633.148, 3.1416), "way out": (3250.24, 528.172, 640.0, 0.0), "Odyn's hall": (2428.96, 522.575, 748.995, 3.1416),
          "Odyn lands": (2399.30, 528.85, 749.0, 0.0), "first shore": (3338.23, 5878.86, 116.887, 5.4), "Guarm's shore": (3633.73, 5581.62, 0.492938, 2.4),
          "throne's shore": (340.863, 355.214, 30.4864, 0.72), "Helya's isle": (498.6, 640.2, 1.84, 1.17)}
OUTSIDE = (2370.78, 895.832, 252.924, 5.4856)            # map 1220: where the way out leads, and the corpse's place (world_safe_locs 5779)
BOSSES = (114263, 114361, 114360, 114323, 114537)
# may hang in the air or lie deep: Helya on her throne in the water, watchers on the galleries, two tentacles far below, the gate, light rays, a portal
FLOATS = (114537, 96574, 97087, 117783, 117784, 245884, 266889, 266890, 241755)
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
ART_RETAIL = {"": "trialofvalor"}     # finder and journal: Blizzard's file names
ART = "HelheimRaid"          # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 806                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (806, "Helheim"), 2: (807, "Halls of Valor"), 3: (808, "Helya's Throne")}
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1228            # WorldMapArea to which the map window zooms out: Stormheim
DEFAULT_LIGHT = 7512         # Legion has none for the whole map; the hall of Odyn lies outside of all others: that of the high gate before it
LFG = (1437, 1439)           # group finder: 10 and 25 players (Legion's normal and heroic)
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1958, 0), (1962, 1), (2008, 2)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Places: bfa areatrigger 30 and 29, argus 4350005. The
# door on the isles is the gate across the court from that of the Halls of Valor: the same shape as there (map_1477.py)
TRIGGERS = {"way out": (1648, 3250.24, 528.172, 640.0, (4, 30, 20, 3.1416)),
            "way in (on the isles)": (1220, 2356.12, 910.2, 252.93, (4, 22, 20, 2.33))}
