-- Undo of 06_the_murksweats.sql: nobody gives the quest again.

DELETE FROM `creature_queststarter` WHERE `id` = 59188 AND `quest` = 30268;
DELETE FROM `creature_questender` WHERE `id` = 59188 AND `quest` = 30268;
UPDATE `quest_poi_points` SET `X` = -1193, `Y` = 1050 WHERE `QuestID` = 30268 AND `Idx1` = 2 AND `Idx2` = 0;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 58631 AND `guid` IN (4417969, 4417993, 4417994, 4417995, 4417996, 4417997, 4418000, 4418001, 4418004, 4418011, 4418012, 4418013, 4418204, 4418211, 4418213);
