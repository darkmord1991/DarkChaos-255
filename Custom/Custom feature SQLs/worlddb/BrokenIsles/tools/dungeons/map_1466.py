"""Darkheart Thicket (1466): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Darkheart Thicket"
DIR = "Emerald_Nightmare_ValSharah_exterior"  # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5334 (arrival inside), 5343 (in front of the portal in Val'sharah), 5874 (where the dead wake after
# Glaidalis); argus areatrigger 223 (way out)
POINTS = {"arrival": (3247.98, 1828.7, 236.767, 3.1738), "way out": (3265.62, 1831.14, 240.0, 0.18),
          "after boss 1": (2883.94, 1960.45, 189.709, 3.5500)}
OUTSIDE = (3812.91, 6347.59, 185.299, 3.8149)            # map 1220: where the way out leads, and the corpse's place
# area triggers: map, x, y, z, (length, width, height, facing). Shapes: argus areatrigger 223 and 222 (it keeps halves)
TRIGGERS = {"way out": (1466, 3265.62, 1831.14, 240.0, (4, 10, 20, 0.18)), "way in (on the isles)": (1220, 3821.27, 6353.83, 185.53, (4, 18, 44, 3.8))}
BOSSES = (96512, 103344, 99200, 99192)                   # Glaidalis, Oakheart, Dresaron, Shade of Xavius
FLOATS = (252248,)                                       # may hang in the air: the portal's picture
# Links of the navmesh over gaps: (from), (to), radius; both ways. Behind Dresaron the way ends on the trunk of the World Tree, and
# everybody jumps into the hollow below it (13 to 16 yards). Without the links Xavius stands on an island for bots.
OFFMESH = [((2936.0, 1611.5, 110.5), (2936.0, 1606.5, 94.2), 1.5), ((2924.0, 1611.5, 114.0), (2924.0, 1606.5, 97.2), 1.5)]
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1229            # WorldMapArea to which the map window zooms out: Val'sharah
DEFAULT_LIGHT = None         # Legion's own row for the whole map (6288) comes with the lights
LFG = (1201, 1202)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1836, 0), (1837, 1), (1838, 2), (1839, 3)]
LIFTS = ()
ART = "DarkheartThicket"     # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 733                  # retail's map with the bounds of the outdoor map
FLOORS = {}                  # floor -> (retail UiMap, name)
