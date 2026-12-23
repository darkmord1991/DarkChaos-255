-- Quest 206146 "Nathanos' Ruse" (map 751) can be finished: the disguise of the Rotten Apple works in our Eastern Plaguelands (2026-12-23)
--
-- The spell 19690 Scarlet Illusion only works in area group 25, which holds the stock Eastern Plaguelands (139) alone. Without the disguise Crusader Lord Valdelmar, who takes the quest, stays an enemy.
-- This row adds our zone 4924 to the group; the stock zone stays in it. 19690 is the only spell with this group. Read at the start of the server. Undo: 12_nathanos_disguise.revert.sql

DELETE FROM `areagroup_dbc` WHERE `ID` = 25;
INSERT INTO `areagroup_dbc` (`ID`, `AreaID_1`, `AreaID_2`, `AreaID_3`, `AreaID_4`, `AreaID_5`, `AreaID_6`, `NextAreaID`) VALUES
(25, 139, 4924, 0, 0, 0, 0, 0);
