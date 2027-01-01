-- Undo of 09_felwood_protectors.sql (2026-12-30)

UPDATE `creature_template` SET `minlevel` = 47, `maxlevel` = 47, `exp` = 0, `ScriptName` = '' WHERE `entry` IN (3748032, 3748044);
UPDATE `creature_template` SET `ScriptName` = '' WHERE `entry` = 3748042;
DELETE FROM `creature_template` WHERE `entry` = 3748241;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3748241;
DELETE FROM `creature` WHERE `id` IN (3748032, 3748044, 3748241) AND `guid` IN (15862544, 15862545, 15862546);
UPDATE `creature` SET `position_x` = 6220.7, `position_y` = -1152.1, `position_z` = 383.4, `orientation` = 4.7 WHERE `id` = 3748042 AND `guid` = 9030010;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3748038 AND `guid` IN (15830096, 15830097, 15830098, 15830099, 15830100, 15830101, 15830102, 15830103, 15830104, 15830105, 15830106, 15830107, 15830108, 15830109, 15830110, 15830111, 15830112);
DELETE FROM `creature_text` WHERE `CreatureID` = 3748044;
DELETE FROM `dc_quest_phase` WHERE `map` = 750 AND `phase_mask` = 512 AND `quest` = 28228;

DELETE FROM `gameobject_template` WHERE `entry` IN (3906963, 3906966, 3906967, 3907063);
DELETE FROM `gameobject` WHERE `id` IN (3906963, 3906966, 3906967, 3907063) AND `guid` IN (15862734, 15862735, 15862736, 15862737, 15862738, 15862739, 15862740, 15862741, 15862742, 15862743, 15862744, 15862745, 15862746, 15862747, 15862748, 15862749, 15862750, 15862751, 15862752, 15862753, 15862754, 15862755);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3906966, 3906967) AND `source_type` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` IN (3906966, 3906967) AND `SourceId` = 1;

UPDATE `quest_template` SET `QuestLevel` = 48, `MinLevel` = 46, `AllowableRaces` = 2145388543, `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` IN (28219, 28220, 28222, 28228, 28229);
UPDATE `quest_template` SET `RewardMoney` = 7000 WHERE `ID` IN (28219, 28220, 28222);
UPDATE `quest_template` SET `RewardNextQuest` = 28222 WHERE `ID` IN (28219, 28220);
UPDATE `quest_template` SET `RewardItem1` = 65286, `RewardAmount1` = 1 WHERE `ID` = 28220;
UPDATE `quest_template` SET `RewardNextQuest` = 28224 WHERE `ID` = 28222;
UPDATE `quest_template` SET `RewardNextQuest` = 28220, `RewardMoney` = 5000, `RewardSpell` = 89362 WHERE `ID` = 28229;
UPDATE `quest_template` SET `RewardMoney` = 14000, `Flags` = `Flags` | 65536, `RewardChoiceItemID1` = 65287, `RewardChoiceItemID2` = 65306, `RewardChoiceItemID3` = 65325 WHERE `ID` = 28228;
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 28219 WHERE `ID` IN (28219, 28220);
UPDATE `quest_template_addon` SET `ExclusiveGroup` = 28221, `NextQuestID` = 28224, `PrevQuestID` = 0 WHERE `ID` = 28222;
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 28228;

DELETE FROM `creature_queststarter` WHERE `quest` = 28222;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3748032, 28222);
DELETE FROM `creature_questender` WHERE `id` IN (3748032, 3748044, 3748241) AND `quest` IN (28224, 28228, 28229);
DELETE FROM `quest_poi` WHERE `QuestID` IN (28219, 28220, 28222, 28229) AND `id` = 1;
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (28219, 28220, 28222, 28229) AND `Idx1` = 1;
