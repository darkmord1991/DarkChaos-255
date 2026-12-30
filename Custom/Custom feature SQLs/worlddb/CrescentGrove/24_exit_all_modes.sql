-- Crescent Grove (map 823): a way out in heroic and Mythic
--
-- The dungeon has no exit trigger. Its teleporter, the only way out, stood in normal mode only.
-- Can be run again. Works from the next server start. Undo: 24_exit_all_modes_undo.sql.

UPDATE `creature` SET `spawnMask` = 7 WHERE `guid` = 16622010 AND `id` = 800002 AND `map` = 823;
