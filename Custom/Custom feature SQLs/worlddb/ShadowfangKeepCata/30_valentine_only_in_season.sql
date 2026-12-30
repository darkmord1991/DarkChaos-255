-- Shadowfang Keep (map 825): the Valentine's decoration and its boss only during "Love is in the Air"
--
-- The import did not copy the event links, so Apothecary Hummel, his helpers, 55 hostile marker creatures and 93 objects (perfume, cages,
-- tables, wagons) stood in the dungeon all year. In the stock dungeon (map 33) all of them belong to event 8.
-- Can be run again. Works from the next server start. Undo: 30_valentine_only_in_season_undo.sql.

DELETE FROM `game_event_creature` WHERE `guid` IN (SELECT `guid` FROM `creature` WHERE `map` = 825 AND `id` IN (5023033, 5036296, 5036530, 5036885));
INSERT INTO `game_event_creature` (`eventEntry`, `guid`)
SELECT 8, `guid` FROM `creature` WHERE `map` = 825 AND `id` IN (5023033, 5036296, 5036530, 5036885);

DELETE FROM `game_event_gameobject` WHERE `guid` IN (SELECT `guid` FROM `gameobject` WHERE `map` = 825 AND `spawnMask` = 1);
INSERT INTO `game_event_gameobject` (`eventEntry`, `guid`)
SELECT 8, `guid` FROM `gameobject` WHERE `map` = 825 AND `spawnMask` = 1
AND (`id` BETWEEN 5400020 AND 5400022 OR `id` BETWEEN 5400024 AND 5400037);
