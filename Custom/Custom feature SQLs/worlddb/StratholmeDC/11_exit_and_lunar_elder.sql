-- Stratholme (map 821): a way out in heroic and Mythic, Elder Farwhisper only during the Lunar Festival
--
-- 1. The exit (5520003) and the teleporter stood in normal mode only.
-- 2. The import did not copy the event links. Elder Farwhisper (5500058) stood there all year; in the stock dungeon he belongs to
--    event 7, the Lunar Festival.
-- Can be run again. Works from the next server start. Undo: 11_exit_and_lunar_elder_undo.sql.

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16741003 AND `id` = 5520003 AND `map` = 821;
UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16741006 AND `id` = 800002 AND `map` = 821;

DELETE FROM `game_event_creature` WHERE `guid` = 16740461;
INSERT INTO `game_event_creature` (`eventEntry`, `guid`) VALUES
(7, 16740461);
