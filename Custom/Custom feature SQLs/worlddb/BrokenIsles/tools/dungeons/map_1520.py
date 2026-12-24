"""The Emerald Nightmare (1520): hand-made data of the map part (d_map.py, d_map_rows.py). Points: x, y, z, facing."""
NAME = "The Emerald Nightmare"
DIR = "NightmareRaid"        # Blizzard's folder below World/Maps
LIMIT = 3.0                  # yards a spawn may be away from the floor
# bfa world_safe_locs 5533 (arrival inside), 5461, 5688-5691 (where the hub's portals lead), 5677-5681 (where the ways back lead);
# argus areatrigger 1520001 (way out) and 1520201-204 (the hub's portals); the rest from Legion's scripts
POINTS = {"arrival": (1810.12, 1424.19, 355.169, 5.9325), "way out": (1791.78, 1424.36, 348.35, 0.0),
          "Un'Goro": (-13148.0, 12096.9, -256.34, 0.2883), "Thunder Bluff": (11316.6, 11054.4, 8.0592, 1.2135),
          "Dreamway": (454.288, -12743.7, 28.2387, 5.248), "Grizzly Hills": (-12372.2, -12957.0, 328.909, 3.9607),
          "Moonglade": (11199.8, -12619.2, 548.719, 0.1339), "Rift": (-2990.4, -5026.2, 147.706, 3.9404),
          "hub, Un'Goro": (1831.6, 1328.8, 597.472, 0.025), "hub, Thunder Bluff": (1852.9, 1280.65, 598.474, 1.0367),
          "hub, Dreamway": (1905.5, 1303.79, 601.91, 2.2675), "hub, Grizzly Hills": (1947.98, 1350.2, 581.019, 3.0744),
          "hub, Moonglade": (1871.01, 1350.11, 597.949, 4.8711)}
OUTSIDE = (3588.27, 6483.4, 177.97, 3.8202)              # map 1220 (world_safe_locs 5687): the way out leads here, the corpse's place
BOSSES = (102672, 106087, 105393, 105906, 100497, 102679, 104636, 103769)
# may hang in the air (or stand in the ground): scenery of the Nightmare, drakes, birds and spirits; doors and portals by their middle
FLOATS = (109249, 111412, 111567, 112201, 112303, 113040, 113103, 113520, 113575,
          251555, 251995, 251997, 252003, 252004, 252006, 252043, 254270, 254271, 254272, 254273, 255000)
OFFMESH = []                 # links of the navmesh over gaps: (from), (to), radius; both ways
# the finder's rows 1348 and 1349 name the Rift's pictures in Legion too, there is none of the whole raid; 3.3.5 shows the icon in the calendar
ART_RETAIL = {"": "theemeraldnightmare", "lfgicon": "theemeraldnightmareriftofaln", "ui-lfg-background": "theemeraldnightmareriftofaln"}
ART = "TheEmeraldNightmare"  # AreaName of WorldMapArea = folder below Interface/WorldMap, and the pictures of finder and journal
UIMAP = 777                  # retail's map with the bounds of the row in WorldMapArea: floor 1
# Legion's floors 6-9 (Duskwood, Hinterlands, Feralas, Ashenvale behind the Dreamway) and 13 (the healed Dream) are not used
FLOORS = {1: (777, "Clutch of Corruption"), 2: (778, "Core of the Nightmare"), 3: (779, "Mulgore"), 4: (780, "Un'Goro Crater"),
          5: (781, "The Emerald Dreamway"), 6: (786, "Grizzly Hills"), 7: (787, "Moonglade"), 8: (788, "Rift of Aln")}
# ---- d_map_rows.py ----
NO_AREA = (8123,)            # "NightmareDragonNexus [PH]"
PARENT_MAP = 1229            # WorldMapArea to which the map window zooms out: Val'sharah
DEFAULT_LIGHT = 6989         # Legion's Light row whose colours the whole map takes: "Nightmare Nexus"
LFG = (1348, 1349)           # group finder: 10 and 25 players (Legion's normal and heroic)
# Legion's DungeonEncounter id, bit = number of the boss in the instance script
ENCOUNTERS = [(1853, 0), (1876, 1), (1873, 2), (1841, 3), (1854, 4), (1877, 5), (1864, 6)]
LIFTS = ()
# area triggers: map, x, y, z, radius
TRIGGERS = {"way out": (1520, 1791.78, 1424.36, 348.35, 4.0), "way in (on the isles)": (1220, 3614.35, 6506.34, 183.478, 4.0)}
