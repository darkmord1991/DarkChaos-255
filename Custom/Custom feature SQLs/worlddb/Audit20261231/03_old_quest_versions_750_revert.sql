-- Undo of 03_old_quest_versions_750.sql (state of 2026-12-31). Restart the server after it.

DELETE FROM `creature_queststarter` WHERE `quest` IN (108461, 108464, 209516, 209517, 209518, 209534);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3617303, 209516),
(3617355, 209534),
(3617291, 209517),
(3617287, 209518),
(3711556, 108464),
(3715395, 108461);

UPDATE `quest_template_addon` SET `PrevQuestID` = 108464 WHERE `ID` = 108469;

UPDATE `quest_template` SET `RewardItem1` = 0, `RewardAmount1` = 0 WHERE `ID` = 28522;
