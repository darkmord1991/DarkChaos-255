-- Blackrock Caverns (map 645): Rom'ogg Bonecrusher pulls the players to a spot beside him
--
-- Chains of Woe (75464) puts every player on a random spot around the boss. The row asked for a radius of 50,000 yards
-- (index 28) instead of 3 yards (index 15). The server found no such spot and wrote one line "invalid coordinates" into
-- Server.log for every player it pulled, and nobody was spread around the boss.
--
-- Run it on acore_world. Works from the next restart. Can be run again.
-- Undo: 19_romogg_pull_revert.sql

UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 15 WHERE `ID` = 75464;
