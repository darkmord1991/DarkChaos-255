-- Way back of 17_monk_duels_and_marsh_lily.sql

UPDATE `creature_template` SET `unit_flags` = 33024 WHERE `entry` IN (54924, 54925);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 54924 AND `SourceId` = 0;
UPDATE `gameobject_loot_template` SET `Chance` = 3 WHERE `Entry` = 41367 AND `Item` = 79269;
UPDATE `quest_poi_points` SET `X` = -360, `Y` = 2441 WHERE `QuestID` = 30627 AND `Idx1` = 1 AND `Idx2` = 0;
