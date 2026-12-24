"""Antorus, the Burning Throne (1712): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Antorus, the Burning Throne"
DIR = "ArgusRaid"            # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 6161 (arrival inside), 6165, 6288, 6290-6293, 6295 (where the dead wake); the rest are the places the
# scripts bring players to or stand creatures on (cpp/BrokenIsles/Antorus)
POINTS = {"arrival": (-3412.46, 9527.83, 7.556, 0.2274), "way out": (-3429.7, 9523.5, 8.0, 0.2274),
          "Garothi": (-3300.2, 9772.24, -63.35, 1.57), "beacon, entrance": (-3437.5, 10156.9, -150.02, 0.0),
          "Felhounds": (-3248.99, 10396.73, -155.46, 0.0), "far side": (-3086.26, 10495.8, -113.32, 0.9),
          "beacon, bridge": (-3186.41, 10345.27, -113.0, 0.8), "top of the lift": (-2853.8, 10820.3, 139.5, 0.95),
          "High Command": (-2828.15, 10857.0, 139.62, 0.0), "hub": (-3703.09, -1587.67, 634.63, 1.57), "Hasabel": (-3703.84, -1351.38, 624.5, 0.0),
          "before Eonar": (-4299.96, -11165.0, 770.48, 0.2), "beacon, Eonar": (-4311.26, -11160.0, 772.1, 6.17),
          "Eonar's garden": (-3909.02, -10842.39, 706.56, 2.5), "Eonar's chest": (-3968.91, -10754.7, 696.66, 5.58),
          "Imonar": (-10574.47, 8772.07, 1871.46, 4.68), "Imonar's bridge": (-10575.0, 8630.0, 1871.6, 4.71),
          "beacon, Kin'garoth": (-10575.16, 8199.96, 1871.29, 4.71), "Kin'garoth": (-10574.7, 8098.39, 1873.73, 4.71),
          "throne": (-12633.91, -3369.47, 2513.82, 1.57), "Varimathras": (-12634.28, -2819.34, 2438.99, 1.57),
          "door of the Coven": (-12580.0, -2819.8, 2476.0, 3.14), "Coven": (-12634.5, -2819.86, 2475.45, 0.0),
          "behind the Coven": (-12634.0, -2588.5, 2498.62, 1.57), "Aggramar": (-12634.27, -2254.4, 2514.26, 4.71),
          "Argus": (2867.12, -4567.54, 292.0, 3.14), "arrival, Argus": (2825.47, -4567.23, 291.94, 0.0), "Argus' tree": (2893.73, -4545.36, 292.02, 3.77)}
# Map 1220. In Legion the raid is entered from Argus, which is not part of the port. The door stands on Krasus' Landing in
# Dalaran, eight yards beside that of the Seat of the Triumvirate (map_1753.py), whose way out is five yards from this one.
OUTSIDE = (-852.0, 4274.0, 746.273, 0.74)
BOSSES = (122450, 122477, 122135, 122367, 122369, 122333, 122104, 122500, 124158, 122578, 122366, 122467, 122468, 122469, 121975, 124828)
# May hang in the air: Garothi in his crater, Kin'garoth over the hole of his forge, the Vindicaar's cannon, the orbs in
# Eonar's trees; barrier, portals, conductors, the Paraxis with its doors, the souls of the Titans
FLOATS = (122450, 122578, 126678, 127717, 249386, 253128, 272683, 272759, 273016, 273017, 276474, 276475, 276476, 276477, 276916, 276917,
          277132, 277133, 277477, 278828, 278829, 278830, 278831)
OFFMESH = [((-12634.0, -2348.0, 2513.8), (-12634.0, -2290.0, 2514.2), 3.0),     # the bridge of light to Aggramar is an object
           ((-3323.4, 9705.3, -44.0), (-3331.3, 9702.2, -49.2), 1.0),           # the way down to Garothi: a ledge of five yards
           ((-3343.1, 9760.2, -62.7), (-3340.5, 9760.1, -62.5), 0.8)]           # and the seam at the edge of his field
WMO_SCALE = True             # buildings placed with a size of their own: the server files take it (d_map.py)
SOLID = ()
ART = "Antorus"              # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 909                  # retail's map with the bounds of the row in WorldMapArea: floor 1
# retail calls all twelve "Antorus, the Burning Throne"; 919 and 920 (a second platform of Argus) are not used
FLOORS = {1: (909, "The Burning Throne"), 2: (910, "The War Room"), 3: (911, "The Gateway Nexus"), 4: (912, "Elunaria"), 5: (913, "Eonar's Sanctuary"),
          6: (914, "The Exhaust"), 7: (915, "Throne of the Pantheon"), 8: (916, "Chamber of the Coven"), 9: (917, "The World Soul's Threshold"),
          10: (918, "The Seat of the Pantheon")}
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1225            # WorldMapArea to which the map window zooms out: the Broken Isles
DEFAULT_LIGHT = 9023         # Legion's Light row whose colours the whole map takes: the widest one of the Burning Throne
LFG = (1640, 1641)           # group finder: 10 and 25 players (Legion's normal and heroic)
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(2076, 0), (2074, 1), (2070, 2), (2064, 3), (2075, 4), (2082, 5), (2088, 6), (2069, 7), (2073, 8), (2063, 9), (2092, 10)]
LIFTS = (278815,)            # to the High Command
# area triggers: map, x, y, z, radius
TRIGGERS = {"way out": (1712, -3429.7, 9523.5, 9.0, 6.0), "way in (Krasus' Landing, Dalaran)": (1220, -859.0, 4268.8, 746.283, 2.5)}
