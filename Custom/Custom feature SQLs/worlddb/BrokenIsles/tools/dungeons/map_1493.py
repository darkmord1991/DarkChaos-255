"""Vault of the Wardens (1493): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "Vault of the Wardens"
DIR = "WardenPrisonDungeon"  # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5105 (arrival inside), 5104 (outside), 5106-5108 and 5112 (where the dead wake after a boss);
# argus areatrigger 217 (way out)
POINTS = {"arrival": (4184.48, -762.404, 269.472, 1.5798), "way out": (4185.09, -785.71, 281.78, 1.65),
          "after boss 1": (4188.7, -452.007, 269.677, 6.2738), "after boss 2 or 3": (4450.92, -425.92, 120.102, 4.7069),
          "after bosses 2 and 3": (4450.65, -467.836, 119.211, 1.5519), "after boss 4 was fought": (4193.17, -297.503, -281.421, 3.1270)}
OUTSIDE = (-1811.73, 6670.42, 146.691, 2.5854)          # map 1220: where the way out leads, and the corpse's place
BOSSES = (95885, 99198, 96015, 95886, 95887, 95888)      # Tirathon (two forms), Tormentorum, Ash'Golm, Glazer, Cordana
# may hang in the air: helpers of the light puzzle (98118, 103093), the statues below the ice (99277), webs, spirits, the
# referee of the fight on the bridge, the lift's second object (244644), a floating light (243907)
FLOATS = (98118, 103093, 99277, 97689, 104341, 100894, 244644, 243907)
SETZ = {98177: 255.49}       # Glayvianna hangs 13 yards above the hall's floor in the source; bots cannot reach that
ART = "VaultoftheWardens"    # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 710                  # retail's map with the bounds of the row in WorldMapArea: floor 1
FLOORS = {1: (710, "The Warden's Court"), 2: (711, "Vault of the Wardens"), 3: (712, "Vault of the Betrayer")}
# Links of the navmesh over gaps: (from), (to), radius; both ways. The two bridges are objects (246057, 246727) that slide out;
# the pool under Tirathon has a rim of 1.6 yards, over which nobody walks by himself.
OFFMESH = [((4272.5, -451.2, 105.9), (4294.0, -451.2, 105.6), 2.0), ((4450.8, -612.5, 117.2), (4450.8, -627.5, 117.1), 2.0),
           ((4292.5, -451.2, 259.7), (4299.5, -451.2, 260.2), 1.5), ((4312.8, -451.2, 259.7), (4305.8, -451.2, 260.2), 1.5),
           ((4302.7, -441.5, 259.7), (4302.7, -448.0, 260.2), 1.5), ((4302.7, -461.0, 259.7), (4302.7, -454.5, 260.2), 1.5)]
# ---- d_map_rows.py ----
NO_AREA = ()                 # Legion's areas of this map without a row
PARENT_MAP = 1227            # WorldMapArea to which the map window zooms out: Azsuna
DEFAULT_LIGHT = None         # Legion has no light row for this map
LFG = (1043, 1044)           # group finder: normal, heroic
# Legion's DungeonEncounter id, bit = number of the boss in the instance script, in the order they are met
ENCOUNTERS = [(1815, 0), (1850, 1), (1816, 2), (1817, 3), (1818, 5)]
LIFTS = (246047, 246048)     # objects of type 11: from Tirathon's hall down to the vault, and on down to the tomb
# area triggers: map, x, y, z, radius or (length, width, height, facing). Shapes: argus areatrigger 217 and 216 (it keeps halves)
TRIGGERS = {"way out": (1493, 4185.09, -785.71, 281.78, (4, 12, 21, 1.65)), "way in (on the isles)": (1220, -1714.11, 6648.94, 124.83, (6, 16, 20, 3.15))}
