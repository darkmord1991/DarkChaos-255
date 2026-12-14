-- DarkChaos: teleporter entries and .tele points for Uldum (map 752, levels 160-170). Uldum step 6. Re-runnable.
--
-- dc_teleporter (read by src/server/scripts/DC/Teleporters/dc_teleporter.cpp, cached at startup; reload in game
-- with `.dc teleporter reload`): a third submenu under "Level Areas" (400), after
--   410 The Sundered Wilds 80 - 130 (map 750)   420 The Fallen Kingdom 130 - 160 (map 751)
--   430 Uldum 160 - 170 (map 752)                type 1 = submenu, parent 400
--   431 Adarrah's Caravan (160+)                 where Uldum's quests start: Adarrah 46873 and her caravan
--   432 Ramkahen (165+)                          the Ramkahen hub
-- Both factions (faction -1): Uldum has no faction hubs. Labels follow the "(N+)" rule of 410/420; the numbers are
-- the areas' exploration levels from step 5 (caravan camp 160, Ramkahen 165).
-- Points: the owner's in-game picks of 12-13 (.gps on map 752), replacing the first step-6 points
-- (-10994.42, -1253.13 next to Adarrah and Cata game_tele 1471 at -9448.21, -962.083). The caravan point stands on
-- the ground (floor 13.54, ground 13.24); the Ramkahen point stands on a floor 2.75 yd above the terrain (113.76
-- against 111.01), so the z is the floor's.
-- Ids 430-432 were free. The DELETE covers the names as well, as the loader refuses duplicate labels under the
-- same parent.
DELETE FROM `dc_teleporter` WHERE `parent` = 400 AND `name` = 'Uldum 160 - 170';
DELETE FROM `dc_teleporter` WHERE `parent` = 430 AND `name` IN ('Adarrah''s Caravan (160+)', 'Ramkahen (165+)');
DELETE FROM `dc_teleporter` WHERE `id` IN (430, 431, 432);
INSERT INTO `dc_teleporter`
    (`id`, `parent`, `type`, `faction`, `security_level`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`, `comment`) VALUES
(430, 400, 1, -1, 0, 2, 'Uldum 160 - 170', NULL, NULL, NULL, NULL, NULL, 'Uldum, map 752'),
(431, 430, 2, -1, 0, 2, 'Adarrah''s Caravan (160+)', 752, -11019.163, -1260.185, 13.535, 4.594,
    'Uldum quest start, Adarrah 46873'),
(432, 430, 2, -1, 0, 2, 'Ramkahen (165+)', 752, -9389.254, -958.546, 113.764, 2.998,
    'Ramkahen hub');

-- GM .tele points. Stock 1259 "Uldum" is the 3.3.5 gate in Tanaris (map 1) and stays as it is.
-- DCUldum and Ramkahen use the teleporter points above. The last two are Cata's own game_tele points (1470, 1501),
-- on the ground of map 752 as well (23.39, 151.57).
DELETE FROM `game_tele` WHERE `name` IN ('DCUldum', 'Ramkahen', 'SchnottzsLanding', 'OasisOfVirsar');
DELETE FROM `game_tele` WHERE `id` IN (10910, 10911, 10912, 10913);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(10910, -11019.163, -1260.185, 13.535, 4.594, 752, 'DCUldum'),
(10911, -9389.254, -958.546, 113.764, 2.998, 752, 'Ramkahen'),
(10912, -10679.1, 1049.4, 23.3868, 0.157086, 752, 'SchnottzsLanding'),
(10913, -8342.68, 795.983, 151.57, 5.97209, 752, 'OasisOfVirsar');

-- Report (CAST: `name` is latin1 in dc_teleporter, literals take the connection collation)
SELECT 'Uldum teleporter rows 430-432 (want 3)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `dc_teleporter` WHERE `id` IN (430, 431, 432)
UNION ALL SELECT 'destinations under 430 (want 2)', CAST(COUNT(*) AS CHAR)
    FROM `dc_teleporter` WHERE `parent` = 430 AND `type` = 2 AND `map` = 752
UNION ALL SELECT 'duplicate labels under any parent (want 0)', CAST(COUNT(*) AS CHAR)
    FROM (SELECT `parent`, `faction`, `security_level`, `name` FROM `dc_teleporter`
          GROUP BY `parent`, `faction`, `security_level`, `name` HAVING COUNT(*) > 1) `d`
UNION ALL SELECT 'map 752 .tele points (want 4)', CAST(COUNT(*) AS CHAR) FROM `game_tele` WHERE `map` = 752;
