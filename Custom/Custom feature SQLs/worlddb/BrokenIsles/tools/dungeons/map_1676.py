"""Tomb of Sargeras (1676): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Tomb of Sargeras"
DIR = "TombofSargerasRaid"   # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5889 (arrival inside), 6014-6020, 6210 (where the dead wake), 6017 (the ship over Argus, Kil'jaeden)
POINTS = {"arrival": (5859.02, -795.786, 2953.09, 0.0), "Goroth's hall": (6100.68, -795.798, 2971.72, 0.0),
          "before the Inquisition": (6297.8, -795.804, 2997.49, 0.0), "before the Maiden": (6265.35, -795.886, 2894.26, 0.0),
          "before Harjatan": (5914.08, -904.37, 2919.36, 0.0), "before the Sisters": (6148.18, -1004.8, 2899.22, 0.0),
          "foot of the shaft": (6378.93, -795.064, 1650.39, 0.0), "before the Avatar": (6502.62, -795.02, 1663.58, 0.0),
          "under the Avatar": (6557.89, -872.24, 1508.68, 0.92), "behind the Avatar": (6692.12, -802.504, 1511.14, 0.0),
          "lower floor": (6600.41, -794.17, 1510.0, 0.0), "upper floor": (6590.0, -795.0, 1663.6, 0.0),
          "ship": (4495.58, -1097.95, 5335.97, 0.0), "Kil'jaeden's place": (4500.0, -1510.0, 5385.7, 0.0)}
OUTSIDE = (-557.716, 2459.14, 103.04, 2.1869)            # map 1220 (world_safe_locs 5890): the way out leads here, the corpse's place
BOSSES = (115844, 116689, 116691, 116407, 118518, 118523, 118374, 115767, 118460, 118462, 118289, 116939, 117269)
FLOATS = (120196, 120516, 120851, 120988, 121105, 121111, 121494, 121495, 121496, 121630, 116939, 120867)      # may hang in the air
# links of the navmesh over gaps: (from), (to), radius; both ways. The step under the altar; the two bridges to Kil'jaeden (objects)
OFFMESH = [((6209.0, -796.0, 2973.7), (6216.0, -796.0, 2972.9), 1.5), ((4469.4, -1439.5, 5385.6), (4469.4, -1467.0, 5385.6), 2.0),
           ((4534.0, -1439.5, 5385.6), (4534.0, -1467.0, 5385.6), 2.0)]
WMO_SCALE = True             # buildings placed with a size of their own: the server files take it (d_map.py)
# The Avatar's two floors are objects of the server in Legion (it breaks them). Here they are buildings: bots have no
# navmesh on objects. The script sets the raid down on the lower floor when the upper one would break.
SOLID = ("7du_tombofsargeras_upperavatarfloor01.wmo",) + tuple("7du_tombofsargeras_avatarfloor%02d.wmo" % k for k in range(1, 26))
ART_RETAIL = {"": "tombofsargeras", "lfgicon": "tombofsargeraschamberoftheavatar"}     # finder and journal: Blizzard's file names
ART = "TombRaid"             # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 850                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (850, "The Wailing Halls"), 2: (851, "The Sunken Caverns"), 3: (852, "Font and Halls of Souls"), 4: (853, "Chamber of the Maiden"),
          5: (854, "Foot of the Shaft"), 6: (855, "Chamber of the Avatar"), 7: (856, "The Twisting Nether")}
# ---- d_map_rows.py ----
NO_AREA = (4050,)            # "Derelict Strand": Legion's leftover of another map
# nine tiles far from the raid (19_31 to 21_33, a leftover of Azsuna, nobody stands there) name the isles' area "Tomb of Sargeras"
ISLES_AREAS = (8720,)
PARENT_MAP = 1230            # WorldMapArea to which the map window zooms out: the Broken Shore
DEFAULT_LIGHT = 8941         # Legion's Light row whose colours the whole map takes
LFG = (1525, 1526)           # group finder: 10 and 25 players (Legion's normal and heroic)
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(2032, 0), (2048, 1), (2036, 2), (2050, 3), (2037, 4), (2054, 5), (2052, 6), (2038, 7), (2051, 8)]
LIFTS = ()
# area triggers: map, x, y, z, radius
# Both at Legion's portals (areatrigger 34 and 35 of bfa_world), with the middle nearer to the floor. The way out leads 34 yards away from the way in.
TRIGGERS = {"way out": (1676, 5830.0, -795.95, 2955.0, 5.0), "way in (on the isles)": (1220, -538.5, 2432.0, 109.0, 6.0)}
