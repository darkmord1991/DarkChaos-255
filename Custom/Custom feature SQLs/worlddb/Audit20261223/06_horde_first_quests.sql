-- DarkChaos Pandaria, map 870 (Jade Forest), Horde: "Regroup!" (29694) and "Priorities!" (31978) can be taken again.
-- Both waited for 31769 "The Final Blow!", a quest of the gunship that is switched off, so no Horde player could take
-- them or the eight quests behind them. They now wait for 29690 "Into the Mists" like the camp's other quests.
-- Undo: 06_horde_first_quests.revert.sql. Active after a restart of the worldserver.
UPDATE `quest_template_addon` SET `PrevQuestID` = 29690 WHERE `ID` IN (29694, 31978) AND `PrevQuestID` = 31769;
