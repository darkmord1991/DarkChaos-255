"""Maw of Souls (1492): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Maw of Souls"
DIR = "Helheim"              # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5102 (arrival inside), 5101 (the ship's hold), 5508 (top of the ship), 6889 (before Helya); argus areatrigger 228 (way out)
POINTS = {"arrival": (7184.29, 7318.97, 23.273, 6.054), "way out": (7162.33, 7317.96, 20.86, 0.2), "ship, hold": (2930.76, 874.246, 514.95, 4.765),
          "ship, top": (2933.0, 675.413, 553.506, 1.5708), "ship, before Helya": (2933.91, 917.534, 512.332, 1.548),
          "the horn sends to": (2931.86, 870.70, 517.5, 4.73), "horn": (7420.50, 7245.05, 53.57, 0)}
OUTSIDE = (3419.01, 1988.64, 15.536, 2.965)              # map 1220: where the way out leads, and the corpse's place (world_safe_locs 5123)
BOSSES = (96756, 96754, 99307, 96759)                    # Ymiron, Harbaron, Skjal, Helya
FLOATS = ()
ART = "MawofSouls"           # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 706                  # retail's map with the bounds of the row in WorldMapArea: floor 1
# floor 1 is open land without a building group: the client shows it only when somebody picks it in the map window
FLOORS = {1: (706, "Helmouth Cliffs"), 2: (707, "The Hold"), 3: (708, "The Naglfar")}
# links of the navmesh over gaps: (from), (to), radius; both ways. The two leaps from the upper deck over the roof of the foredeck to Helya's deck
OFFMESH = [((2933.0, 896.5, 538.0), (2933.0, 908.5, 523.42), 2.0), ((2929.0, 911.5, 522.69), (2929.0, 916.0, 512.66), 2.0)]
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1228            # WorldMapArea to which the map window zooms out: Stormheim
DEFAULT_LIGHT = 6843         # Legion's own row for the whole map
LFG = (1191, 1192)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script, in the order they are met
ENCOUNTERS = [(1822, 0), (1823, 1), (1824, 2)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 228 and 227 (it keeps halves)
TRIGGERS = {"way out": (1492, 7162.33, 7317.96, 20.86, (6, 28, 20, 0.2)), "way in (on the isles)": (1220, 3431.08, 1985.1, 20.37, (6, 24, 120, 3.27))}
SOLID = ("7du_helheim_ghostship.wmo",)   # the Naglfar: Legion's server owns it as an object; here it is a building that stands still
# a model that keeps a picture less than retail (d_map.py, check)
PICTURES_LOST = {"environments/stars/helheim_oceanenviroment.m2": "the sea around the ship: its second conversion has another number of triangles, so the first one stays"}
