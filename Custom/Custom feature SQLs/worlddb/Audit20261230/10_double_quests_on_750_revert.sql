-- Undo of 10_double_quests_on_750.sql (state of 2026-12-30). Restart the server after it.

DELETE FROM `creature_queststarter` WHERE `quest` IN
  (103783, 105056, 105128, 105165, 108465, 108466, 108467, 201020, 201021, 201031, 201032, 201033, 209519, 209533);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3617106, 209533),
(3710305, 103783),
(3710922, 105165),
(3603894, 201033),
(3711554, 108466),
(3715395, 108467),
(3703847, 201020),
(3603901, 201032),
(3715395, 108465),
(3603920, 201031),
(3603848, 209519),
(3603901, 201021),
(3709298, 105128),
(3710303, 105056);

UPDATE `quest_template_addon` SET `PrevQuestID` = 103783 WHERE `ID` = 100977;
UPDATE `quest_template_addon` SET `PrevQuestID` = 105165 WHERE `ID` = 105242;
UPDATE `quest_template_addon` SET `PrevQuestID` = 201033 WHERE `ID` = 201034;
UPDATE `quest_template_addon` SET `PrevQuestID` = 105056 WHERE `ID` = 105057;

UPDATE `quest_template` SET `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` IN (28629, 28521);
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 28395;
UPDATE `smart_scripts` SET `event_param1` = 201020 WHERE `entryorguid` = 3603894 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `event_param1` = 201033 WHERE `entryorguid` = 3603894 AND `source_type` = 0 AND `id` = 2;
