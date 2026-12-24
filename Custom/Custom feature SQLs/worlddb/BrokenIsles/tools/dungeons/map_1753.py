"""Seat of the Triumvirate (1753): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Seat of the Triumvirate"
DIR = "ArgusDungeon"                # Blizzard's folder below World/Maps
LIMIT = 3.0                         # yards a spawn may be away from the floor
# bfa world_safe_locs 6048 (arrival inside), 6114, 6115 (where the dead wake after Saprish and Nezhar); argus areatrigger 205 (way out)
POINTS = {"arrival": (5424.53, 10818.1, 20.152, 6.0836), "way out": (5416.08, 10821.3, 20.24, 2.79),
          "after Saprish": (5687.51, 10757.8, 23.46, 6.039), "after Nezhar": (6114.86, 10360.4, 19.85, 3.988)}
# Map 1220. In Legion the door is on Argus, which is not part of the port. The way there started at the Lightforged Beacon
# on Krasus' Landing in Dalaran (121014 at -853.7, 4262.1, 746.4), so the door stands there; bfa world_safe_locs 5227.
OUTSIDE = (-847.273, 4275.66, 746.266, 1.1100)
BOSSES = (122313, 122316, 122056, 124729)                # Zuraal, Saprish, Nezhar, L'ura
# may hang in the air: the portal's picture, L'ura, Zuraal (his script lets him hang and land), the flying Skyfins, the channel of the
# Void high above the court, the seal of the armory
FLOATS = (252145, 124729, 122313, 122410, 126211, 272954)
ART = "SeatoftheTriumvirate"        # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 903                         # retail's map with the bounds of the outdoor map
FLOORS = {}                         # floor -> (retail UiMap, name)
WMO_SCALE = True                    # buildings placed with a size of their own: the server files take it (d_map.py)
OFFMESH = []                        # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                        # Legion's areas of this map without a row
PARENT_MAP = 1225                   # WorldMapArea to which the map window zooms out: the Broken Isles (retail: Mac'Aree, not ported)
DEFAULT_LIGHT = 8040                # Legion's Light row whose colours the whole map takes: the only one there is
LFG = (1536, 1535)                  # group finder: normal (ours, Legion had none and leaves the number free), heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script, in the order they are met
ENCOUNTERS = [(2065, 0), (2066, 1), (2067, 2), (2068, 3)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shape: argus areatrigger 205 (it keeps halves)
TRIGGERS = {"way out": (1753, 5416.08, 10821.3, 20.24, (6, 20, 30, 2.79)),
            "way in (Krasus' Landing, Dalaran)": (1220, -853.705, 4262.12, 746.364, 2.5)}
