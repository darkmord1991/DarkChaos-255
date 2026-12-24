"""Black Rook Hold (1501): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Black Rook Hold"
DIR = "BlackRookHoldDungeon"  # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5352 (arrival inside), 5353 (outside, Val'sharah), 5484-5486 (where the dead wake after bosses 1-3);
# argus areatrigger 221 (way out)
POINTS = {"arrival": (3484.26, 7645.71, -9.67725, 3.3462), "way out": (3505.64, 7649.18, -7.02, 0.16),
          "after boss 1": (3251.91, 7580.01, 12.7008, 4.0886), "after boss 2": (3086.44, 7295.18, 103.527, 0.9388),
          "after boss 3": (3277.9, 7280.13, 231.48, 2.3463)}
OUTSIDE = (3105.25, 7543.43, 31.9751, 3.8715)            # map 1220: where the way out leads, and the corpse's place
# area triggers: map, x, y, z, (length, width, height, facing). Shapes: argus areatrigger 221 and 220 (it keeps halves)
TRIGGERS = {"way out": (1501, 3505.64, 7649.18, -7.02, (6, 16, 20, 3.3)), "way in (on the isles)": (1220, 3122.23, 7561.73, 32.33, (4, 12, 20, 3.97))}
BOSSES = (98542, 98696, 98949, 98965, 98970)             # Amalgam, Illysanna, Smashspite, Kur'talos, Latosius
FLOATS = (252247,)                                       # may hang in the air: the portal's picture
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = (8583,)            # Legion's areas of this map without a row: a second Black Rook Hold (its scenario)
PARENT_MAP = 1229            # WorldMapArea to which the map window zooms out: Val'sharah
DEFAULT_LIGHT = 7343         # Legion's Light row whose colours the whole map takes
LFG = (1204, 1205)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1832, 0), (1833, 1), (1834, 2), (1835, 3)]
LIFTS = ()
ART = "BlackRookHold"        # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 751                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (751, "The Ravenscrypt"), 2: (752, "The Grand Hall"), 3: (753, "Ravenshold"), 4: (754, "The Rook's Roost"),
          5: (755, "Lord Ravencrest's Chamber"), 6: (756, "The Raven's Crown")}
