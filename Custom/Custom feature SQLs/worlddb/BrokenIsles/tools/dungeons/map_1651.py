"""Return to Karazhan (1651): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Return to Karazhan"
DIR = "Karazahn1"            # Blizzard's folder below World/Maps (their spelling)
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5818 (arrival inside), 5905, 5906 (where the dead wake below), 5820 (the Curator), 5819 (library behind
# him), 5824 (the small room after the Mana Devourer). The big room below the Shade: Legion's 5844 is a ledge a hundred yards
# above the floor, for people who float down; ours is on the floor
POINTS = {"arrival": (-11049.8, -1980.71, 101.89, 2.1125), "way out": (-11036.1, -2001.56, 93.46, 5.25),
          "lower half": (-11055.9, -1977.38, 101.35, 0.8488), "after Moroes": (-11066.3, -2019.7, 115.19, 0.4203),
          "upper half": (-11144.8, -1887.55, 165.77, 0.6444), "library": (-4509.2, -2236.95, 2926.0, 3.1433),
          "big room": (-4560.0, -2610.0, 153.4, 6.24), "small room": (4144.47, -2031.66, 730.56, 4.7192)}
# map 0, Karazhan in Deadwind Pass: the terrace beside the walk to the side door. The door itself (4135) belongs to the raid
OUTSIDE = (-11019.0, -2045.0, 89.6, 3.7)
OUTSIDE_MAP = 0
BOSSES = (114262, 114264, 113971, 114312, 114247, 114350, 114252, 114790, 114895)
FLOATS = (115484, 116551, 116864, 116865)       # fel bats and flying tomes
# Links of the navmesh over gaps: (from), (to), radius; both ways. The library is broken stairs and shelves in the air: people
# jump down, bots need the links. The last one: a door sill between the small room and the hall of the chess game.
OFFMESH = [((-4541.2, -2236.9, 2918.7), (-4556.0, -2240.7, 2902.4), 1.5), ((-4598.1, -2301.0, 2877.1), (-4597.3, -2303.5, 2870.1), 1.5),
           ((-4583.2, -2325.3, 2869.9), (-4585.5, -2325.3, 2868.3), 1.5), ((-4596.3, -2355.8, 2881.1), (-4596.0, -2358.3, 2880.3), 1.5),
           ((-4585.0, -2196.5, 2890.0), (-4584.8, -2201.0, 2884.7), 1.5), ((-4590.7, -2200.3, 2880.3), (-4589.6, -2202.7, 2878.1), 1.0),
           ((-4601.2, -2198.3, 2871.6), (-4603.5, -2196.9, 2871.7), 1.0), ((-4635.0, -2185.0, 2852.7), (-4638.5, -2186.3, 2855.6), 1.5),
           ((-4689.6, -2133.8, 2861.3), (-4689.1, -2123.0, 2871.4), 1.5), ((-4678.4, -2229.7, 2857.9), (-4678.1, -2237.5, 2858.4), 1.5),
           ((-4616.0, -2315.5, 2869.9), (-4621.8, -2315.2, 2870.9), 1.5), ((4144.8, -2221.5, 728.8), (4144.8, -2225.5, 728.9), 1.5)]
ART = "ReturntoKarazhan"     # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 809                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (809, "The Gatehouse"), 2: (810, "Livery Stables"), 3: (811, "The Grand Ballroom"), 4: (812, "The Guest Chambers"),
          5: (813, "Opera Hall Balcony"), 6: (814, "Master's Terrace"), 7: (815, "Lower Broken Stair"), 8: (816, "Upper Broken Stair"),
          9: (817, "The Menagerie"), 10: (818, "Guardian's Library"), 11: (819, "The Library Floor"), 12: (820, "Guardian's Study"),
          13: (821, "Gamesman's Hall"), 14: (822, "Netherspace")}
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 32              # WorldMapArea to which the map window zooms out: Deadwind Pass
DEFAULT_LIGHT = None         # Legion's row 7668 is the row for the whole map
LFG = (1475, 1476)
# group finder: both halves, normal and heroic. Legion's ids for the normal ones; 1476 and 1477 are free in Legion's table and ours
LFG_PARTS = ((1475, "Return to Karazhan: Lower", 0), (1474, "Return to Karazhan: Upper", 0),
             (1476, "Return to Karazhan: Lower", 1), (1477, "Return to Karazhan: Upper", 1))
# Legion's DungeonEncounter id, bit = number of the boss in the instance script, in the order they are met
ENCOUNTERS = [(1957, 0), (1954, 1), (1960, 2), (1961, 3), (2031, 8), (1964, 4), (1965, 6), (1959, 5), (2017, 7)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Inside: the raid's own box of the side door (4520)
TRIGGERS = {"way out": (1651, -11036.5, -2001.65, 93.468, (5.944, 6.833, 10.67, 5.411)),
            "way in (terrace below the side door, Deadwind Pass)": (0, -11026.0, -2050.0, 89.55, 3.0)}
