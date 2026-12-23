-- Undo of 06_horde_first_quests.sql: 29694 and 31978 wait for 31769 again.
UPDATE `quest_template_addon` SET `PrevQuestID` = 31769 WHERE `ID` IN (29694, 31978) AND `PrevQuestID` = 29690;
