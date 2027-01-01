-- Throne of the Tides (map 643): the jellyfish lift between the lower and the upper floor
--
-- 04_spawns.sql gave object 207209 the state 24 of the Cataclysm data. This server knows only 0, 1 and 2 and left the lift out at its start
-- ("invalid `state` (24) value"), so players have no way up. 1 is the state of the other lifts; it runs by itself.
-- 04_spawns.sql is corrected too; this file is for a database that ran it before.
-- Needs a restart.

UPDATE `gameobject` SET `state` = 1 WHERE `guid` = 7220010 AND `id` = 207209 AND `map` = 643;
