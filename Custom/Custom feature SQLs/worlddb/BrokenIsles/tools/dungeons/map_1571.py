"""Court of Stars (1571): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Court of Stars"
DIR = "SuramarCityDungeon"   # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5432 (arrival inside), 5502 (where the dead wake after Gerdo), 5483 (after Talixae); argus areatrigger 213
# (way out); the landing on the other side of the canal is where Legion's boat ends
POINTS = {"arrival": (1016.07, 3819.52, 4.81693, 4.5080), "way out": (1017.84, 3828.85, 8.49, 4.52),
          "landing": (966.0, 3467.0, 2.0, 4.7), "after boss 1": (1056.41, 3454.71, 21.7748, 0.9558),
          "after boss 2": (1111.09, 3480.81, 19.8382, 4.4823)}
OUTSIDE = (1022.01, 3848.59, 7.82669, 1.4067)           # map 1220 (world_safe_locs 5607): the way out leads here, the corpse's place
BOSSES = (104215, 104217, 104218)                        # Gerdo, Talixae, Melandrus
FLOATS = (252245, 104245)    # may hang in the air: the portal's picture, the beacons
ART = "CourtofStars"         # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 761                  # retail's map with the bounds of the outdoor map
FLOORS = {}                  # floor -> (retail UiMap, name); retail's two pictures of the Jeweled Estate (762, 763) are left out
# Links of the navmesh over gaps: (from), (to), radius; both ways. The canal between the entrance and the landing: the lantern's
# script takes everybody across, so there is none.
# buildings with a size of their own: the server's files have to show them as the client does
WMO_SCALE = True
OFFMESH = []
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1232            # WorldMapArea to which the map window zooms out: Suramar
DEFAULT_LIGHT = 7488         # Legion's Light row whose colours the whole map takes: the plaza at night
LFG = (1319, 1318)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1868, 0), (1869, 1), (1870, 2)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 213 and 212 (it keeps halves)
TRIGGERS = {"way out": (1571, 1017.84, 3828.85, 8.49, (5.4, 10, 20, 4.52)),
            "way in (on the isles)": (1220, 1017.84, 3828.85, 8.49, (5.4, 10, 20, 4.52))}
