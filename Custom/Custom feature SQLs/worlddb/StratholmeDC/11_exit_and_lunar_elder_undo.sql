-- Stratholme (map 821): takes 11_exit_and_lunar_elder.sql back.

UPDATE `creature` SET `spawnMask` = 1 WHERE `guid` = 16741003 AND `id` = 5520003 AND `map` = 821;
UPDATE `creature` SET `spawnMask` = 1 WHERE `guid` = 16741006 AND `id` = 800002 AND `map` = 821;

DELETE FROM `game_event_creature` WHERE `guid` = 16740461;
