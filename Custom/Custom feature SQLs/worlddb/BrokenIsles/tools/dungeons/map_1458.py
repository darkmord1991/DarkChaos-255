"""Neltharion's Lair (1458): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Neltharion's Lair"
DIR = "7_DungeonExteriorNeltharionsLair"  # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5355 (arrival inside), 5103 (outside, Highmountain), 5737, 5357, 5738 (where the dead wake after Rokmora,
# Ularogg, Naraxas); argus areatriggers 225 and 226 (way out at the entrance and behind Dargrul)
POINTS = {"arrival": (2973.28, 987.988, 372.969, 2.6760), "way out": (2985.58, 982.99, 379.38, 6.1214),
          "way out 2": (2831.18, 2124.47, -178.6, 5.04), "after boss 1": (2559.02, 1451.57, -56.3433, 1.3221),
          "after boss 2": (2793.01, 1669.81, -39.9529, 0.0), "after boss 3": (3015.01, 1802.78, -61.2578, 2.2441)}
OUTSIDE = (3735.32, 4182.46, 892.069, 6.1273)           # map 1220: where the way out leads, and the corpse's place
BOSSES = (91003, 91004, 91005, 91007)                   # Rokmora, Ularogg, Naraxas, Dargrul
FLOATS = (252248,)                                      # may hang in the air: the portal's picture
WMO_SCALE = True             # Legion places half of the rock pieces here at a size of their own
ART = "NeltharionsLair"      # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 731                  # retail's map with the bounds of the outdoor map
FLOORS = {}                  # floor -> (retail UiMap, name)
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1231            # WorldMapArea to which the map window zooms out: Highmountain
DEFAULT_LIGHT = None         # Legion's row 6102 is the row for the whole map
LFG = (1206, 1207)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1790, 0), (1791, 1), (1792, 2), (1793, 3)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 225, 226 and 224 (halves)
TRIGGERS = {"way out": (1458, 2985.58, 982.99, 379.38, (4, 10, 20, 6.1214)),
            "way out behind Dargrul": (1458, 2831.18, 2124.47, -178.6, (4, 12, 20, 5.04)),
            "way in (on the isles)": (1220, 3720.53, 4184.47, 894.24, (8, 12, 24, 0.14))}
