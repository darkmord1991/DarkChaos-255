-- The Murksweats (30268, Krasarang Wilds, level 201, map 870): the quest gets its giver (2026-12-30)
--
-- Quest, enemies, item, reward and texts are all there, but the Anduin Wrynn who gives it (58609) was never placed. The Anduin Wrynn who already
-- stands in the Crane Wing Refuge (59188, gives "In the House of the Red Crane") now gives it and takes it back, so there is no second one beside them.
-- The mark on the map moves to them, and the 15 snakes come back after 1 minute instead of 5: each player needs 6 heads.
-- Run it together with 05_enemies_that_lie_dead.sql: without that file the snakes lie dead and no player can kill them.
-- Can be run again. Works from the next server start. Undo: 06_the_murksweats_revert.sql.

DELETE FROM `creature_queststarter` WHERE `id` = 59188 AND `quest` = 30268;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(59188, 30268);

DELETE FROM `creature_questender` WHERE `id` = 59188 AND `quest` = 30268;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(59188, 30268);

UPDATE `quest_poi_points` SET `X` = -1165, `Y` = 1043 WHERE `QuestID` = 30268 AND `Idx1` = 2 AND `Idx2` = 0;

UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 58631 AND `guid` IN (4417969, 4417993, 4417994, 4417995, 4417996, 4417997, 4418000, 4418001, 4418004, 4418011, 4418012, 4418013, 4418204, 4418211, 4418213);
