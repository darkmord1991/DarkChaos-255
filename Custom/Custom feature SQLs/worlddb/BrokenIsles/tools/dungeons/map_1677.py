"""Cathedral of Eternal Night (1677): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Cathedral of Eternal Night"
DIR = "TombofSargerasDeungeon"      # Blizzard's folder below World/Maps (the slip in the name is theirs)
LIMIT = 3.0                         # yards a spawn may be away from the floor
# bfa world_safe_locs 5950 (arrival inside), 5951, 5952, 5953 (where the dead wake after each of the first three bosses);
# argus areatrigger 211 (way out)
POINTS = {"arrival": (-684.246, 2527.91, 331.799, 6.2700), "way out": (-713.39, 2528.68, 332.09, 6.22),
          "after Agronox": (-525.04, 2469.82, 389.0, 1.366), "after Thrashbite": (-502.79, 2525.02, 439.85, 6.28),
          "after Domatrax": (-476.76, 2523.76, 483.85, 3.08)}
OUTSIDE = (-425.364, 2428.47, 108.398, 0.6890)           # map 1220 (world_safe_locs 5892): the way out leads here, the corpse's place
BOSSES = (117193, 117194, 118804, 116944)                # Agronox, Thrashbite, Domatrax, Mephistroth
# may hang in the air: the portal's picture, the Dreadwings and Illidan above the last fight, the fel on the walls of the
# stairs, the egg sacs, Mephistroth in the pit he jumps out of, the soldiers' dead at the foot of the tower
FLOATS = (252245, 121231, 120405, 121982, 120257, 122085, 120793, 118884, 120556, 119930)
ART = "CathedralofEternalNight"     # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 845                         # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (845, "Hall of the Moon"), 2: (846, "Twilight Grove"), 3: (847, "The Emerald Archives"), 4: (848, "Path of Illumination"),
          5: (849, "Sacristy of Elune")}
WMO_SCALE = True                    # buildings placed with a size of their own: the server files take it (d_map.py)
OFFMESH = []                        # links of the navmesh over gaps: (from), (to), radius; both ways
# ---- d_map_rows.py ----
NO_AREA = ()                        # Legion's areas of this map without a row
PARENT_MAP = 1230                   # WorldMapArea to which the map window zooms out: the Broken Shore
DEFAULT_LIGHT = 7846                # Legion's Light row whose colours the whole map takes: its own default
LFG = (1487, 1488)                  # group finder: normal (ours, Legion had none and leaves the number free), heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script, in the order they are met
ENCOUNTERS = [(2055, 0), (2057, 1), (2053, 2), (2039, 3)]
LIFTS = ()
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 211 and 210 (it keeps halves)
TRIGGERS = {"way out": (1677, -713.39, 2528.68, 332.09, (2, 6, 20, 6.22)),
            "way in (on the isles)": (1220, -433.67, 2421.66, 108.37, (6, 9, 24, 0.78))}
