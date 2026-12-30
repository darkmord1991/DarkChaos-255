-- Crescent Grove (map 823): takes 24_exit_all_modes.sql back.

UPDATE `creature` SET `spawnMask` = 1 WHERE `guid` = 16622010 AND `id` = 800002 AND `map` = 823;
