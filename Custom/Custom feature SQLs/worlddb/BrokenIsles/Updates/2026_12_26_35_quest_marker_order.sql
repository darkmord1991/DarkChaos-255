-- Broken Isles: four quests whose map markers were attached to the wrong goal (world database). Takes effect at the next server start.
-- The marker rows number the goals in another order than our quests do. Checked against the goal ids in the source and the places of the targets.
-- 39387 The Skies of Highmountain, 39456 Unexpected Allies: the oath is heard at the council, Lasan and Navarrogg wait outside.
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 39387 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 39387 AND `id` = 5;
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 39456 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 39456 AND `id` IN (9, 10, 11);
-- 42834 Intense Concentration: the essence, the wine, the vessel.
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 42834 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 2 WHERE `QuestID` = 42834 AND `id` = 2;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 42834 AND `id` = 3;
-- 43318 Ly'leth's Champion: Coryn is up in the house, Ly'leth stands in front of it.
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 43318 AND `id` = 1;
UPDATE `quest_poi` SET `ObjectiveIndex` = 0 WHERE `QuestID` = 43318 AND `id` = 2;
