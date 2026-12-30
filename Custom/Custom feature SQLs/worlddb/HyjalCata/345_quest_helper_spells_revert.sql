-- Undo of 345_quest_helper_spells.sql (World DB). Before it none of these rows existed. Undo 346 first: its items
-- and scripts use these spells. Safe to re-run. Needs a worldserver restart.

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` IN (75554,76353,76421,76607,77346);
DELETE FROM `spell_cone` WHERE `ID` = 78143;
DELETE FROM `spell_dbc` WHERE `ID` IN (75554,75567,76353,76421,76607,77346,77348,78143,78160,78162,80605);
