-- Takes 01_therazane_line.sql back.
UPDATE `creature_template` SET `faction` = 2288 WHERE `entry` = 42471;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0, `ExclusiveGroup` = 0 WHERE `ID` IN (26376, 26377);
UPDATE `quest_template_addon` SET `PrevQuestID` = 0, `NextQuestID` = 26584, `ExclusiveGroup` = 0 WHERE `ID` IN (26657, 26658);
UPDATE `quest_template_addon` SET `NextQuestID` = 26750 WHERE `ID` IN (26584, 26659);
UPDATE `quest_template` SET `AllowableRaces` = 1791 WHERE `ID` = 26583;
