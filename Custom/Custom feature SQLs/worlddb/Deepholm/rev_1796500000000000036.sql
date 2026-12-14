-- DarkChaos: Deepholm - five more quest turn-in map points on the NPC that takes the quest
--
-- Same fault as rev ...035, smaller: a bot moves to the turn-in NPC's own spawn only when one stands within 60 yd of
-- the quest's turn-in map point (quest_poi, ObjectiveIndex -1); otherwise it goes to the ground under the point and
-- has to find the NPC from there. These five points stand 62-106 yd from their NPC. Petrified Delicacies has a
-- 12-point area outline round the Shuddering Spires Pebble of rev ...030; a bot picks a random point inside it, up to
-- about 130 yd from Pebble. It now gets a single point on Pebble. Players see the same points on their map.
--
--   quest  turn-in NPC                               point before                  point now
--   26376  Hatred Runs Deep, Diamant 42467           1450, 187 (106 yd)            1345, 169
--   26507  Petrified Delicacies, Pebble 49956        outline of 12 points          1897, 721
--   27049  Soft Rock, Gorsik 43804                   2342, 104 (70 yd)             2318, 39
--   27050  Fungal Fury, Gorsik 43804                 2352, 109 (78 yd)             2318, 39
--   28391  The Restless Brood, Terrath 43806         2357, 210 (62 yd)             2315, 164
--
-- Undo: turnin_revert_1796500000000000036.sql puts the old points back.
-- Apply to acore_world, then restart the worldserver. Not `.reload quest_poi`: it rebuilds the point lists while
-- bots read them on the map threads.

UPDATE `quest_poi_points` SET `X` = 1345, `Y` = 169 WHERE `QuestID` = 26376 AND `Idx1` = 0 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2318, `Y` = 39 WHERE `QuestID` = 27049 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2318, `Y` = 39 WHERE `QuestID` = 27050 AND `Idx1` = 1 AND `Idx2` = 0;
UPDATE `quest_poi_points` SET `X` = 2315, `Y` = 164 WHERE `QuestID` = 28391 AND `Idx1` = 2 AND `Idx2` = 0;

-- 26507: the outline's first point moves onto Pebble, the other eleven go.
UPDATE `quest_poi_points` SET `X` = 1897, `Y` = 721 WHERE `QuestID` = 26507 AND `Idx1` = 1 AND `Idx2` = 0;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 26507 AND `Idx1` = 1 AND `Idx2` BETWEEN 1 AND 11;
