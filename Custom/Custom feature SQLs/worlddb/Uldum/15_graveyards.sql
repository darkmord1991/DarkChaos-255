-- DarkChaos: Uldum (map 752, zone 16875) graveyards, Uldum step 6. Re-runnable.
-- Zone 16875 had no graveyard: a character releasing there stayed where it died, and the server logged
-- "graveyard_zone incomplete". These are the seven ground graveyards of Cata 4.3.4 (WorldSafeLocs.dbc 1818-1824, zone 5034 in
-- cata_world.graveyard_zone, all for both factions), with the same ids: none of them exists in acore
-- (game_graveyard is AC's copy of WorldSafeLocs; ids 1818-1824 were free, max id 15330). Each one has a spirit
-- healer (6491, 04_spawns.sql) within 35 yd, except 1819 (118 yd).
--
-- Heights: in the Cata data four of them (1821-1824) lie 9-12 yd under the ground, while their spirit healers
-- stand on it. RepopAtGraveyard teleports to the stored point as it is, so a ghost would land under the terrain.
-- Those four use the terrain height of the server's map 752 files + 0.5 (tools/map_terrain_z.py in Deepholm);
-- the other three keep the Cata height, which is already on the ground.
--   id    Cata z     terrain z   used
--   1818   28.638     27.36       28.638
--   1819  103.638    101.78      103.638
--   1820    1.915      1.94        2.44
--   1821  110.270    121.98      122.48   (Ramkahen)
--   1822  131.178    140.58      141.08
--   1823   27.654     37.38       37.88
--   1824   35.463     45.33       45.83
-- Not taken: 1856 "Uldum - Vortex Pinnacle GY" on the floating dungeon platform (z 493.7, ground below -63.7).
-- The nearest graveyard is chosen by 3D distance, so characters dying on the ground near the Vortex Pinnacle
-- would be sent up there, and below the flying licence level they could not get down. It belongs to the
-- Vortex Pinnacle port, with the dungeon's entrance triggers.
DELETE FROM `game_graveyard` WHERE `ID` IN (1818, 1819, 1820, 1821, 1822, 1823, 1824);
INSERT INTO `game_graveyard` (`ID`, `Map`, `x`, `y`, `z`, `Comment`) VALUES
(1818, 752, -10000.1, 417.073, 28.638, 'DCUldum - Uldum Graveyard 000 (Cata WorldSafeLocs 1818)'),
(1819, 752, -8800.29, -1615.96, 103.638, 'DCUldum - Uldum Graveyard 001 (Cata WorldSafeLocs 1819)'),
(1820, 752, -10720, -1550.27, 2.44, 'DCUldum - Uldum Graveyard 002 (Cata WorldSafeLocs 1820)'),
(1821, 752, -9338.98, -1066.89, 122.48, 'DCUldum - Uldum Graveyard 003, Ramkahen (Cata WorldSafeLocs 1821)'),
(1822, 752, -8814.3, 90.3212, 141.08, 'DCUldum - Uldum Graveyard 004 (Cata WorldSafeLocs 1822)'),
(1823, 752, -10249, -2112.89, 37.88, 'DCUldum - Uldum Graveyard 005 (Cata WorldSafeLocs 1823)'),
(1824, 752, -11195.9, -592.602, 45.83, 'DCUldum - Uldum Graveyard 006 (Cata WorldSafeLocs 1824)');

DELETE FROM `graveyard_zone` WHERE `GhostZone` = 16875 OR `ID` IN (1818, 1819, 1820, 1821, 1822, 1823, 1824);
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(1818, 16875, 0, 'DCUldum - Uldum Graveyard 000'),
(1819, 16875, 0, 'DCUldum - Uldum Graveyard 001'),
(1820, 16875, 0, 'DCUldum - Uldum Graveyard 002'),
(1821, 16875, 0, 'DCUldum - Uldum Graveyard 003, Ramkahen'),
(1822, 16875, 0, 'DCUldum - Uldum Graveyard 004'),
(1823, 16875, 0, 'DCUldum - Uldum Graveyard 005'),
(1824, 16875, 0, 'DCUldum - Uldum Graveyard 006');

-- Report
SELECT 'map 752 graveyards (want 7)' AS `check`, COUNT(*) AS `result` FROM `game_graveyard` WHERE `Map` = 752
UNION ALL SELECT 'zone 16875 links to a map 752 graveyard (want 7)', COUNT(*)
    FROM `graveyard_zone` `z` JOIN `game_graveyard` `g` ON `g`.`ID` = `z`.`ID`
    WHERE `z`.`GhostZone` = 16875 AND `g`.`Map` = 752
UNION ALL SELECT 'spirit healers on map 752 (want 10)', COUNT(*) FROM `creature` WHERE `map` = 752 AND `id` = 6491;
