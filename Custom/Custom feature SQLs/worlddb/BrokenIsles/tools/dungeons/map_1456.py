"""Eye of Azshara (1456): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Eye of Azshara"
DIR = "NagaDungeon"          # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5100 (arrival inside), 5114 (in front of the door on the isles); argus areatrigger 219 (way out)
POINTS = {"arrival": (-3914.34, 4540.62, 86.5838, 5.7732), "way out": (-3926.83, 4548.55, 88.65, 5.18)}
OUTSIDE = (0.782986, 5783.04, 4.20466, 4.8418)          # map 1220: where the way out leads, and the corpse's place
BOSSES = (91784, 91789, 91797, 91808, 96028)             # Parjesh, Hatecoil, Deepbeard, Serpentrix, Wrath of Azshara
FLOATS = (252247,)           # may hang in the air: the portal's picture
ART = "EyeofAzshara"         # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 713                  # retail's map with the bounds of the outdoor map
FLOORS = {}                  # floor -> (retail UiMap, name)
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1227            # WorldMapArea to which the map window zooms out: Azsuna
DEFAULT_LIGHT = 7152         # Legion's Light row whose colours the whole map takes
LFG = (1174, 1175)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1810, 0), (1811, 1), (1812, 2), (1813, 3), (1814, 4)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 219 and 218
TRIGGERS = {"way out": (1456, -3926.83, 4548.55, 88.65, 6), "way in (on the isles)": (1220, 0.54, 5811.24, 2.62, 6)}
