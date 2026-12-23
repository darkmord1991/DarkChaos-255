-- Revert of 343_wisp_away.sql (World DB). Before it: no conditions on portal 3652531, the wisp 3653083 runs
-- npc_hyjal_wisp_away and Summon Wisp 98151 has no time limit. Safe to re-run. Needs a worldserver restart.

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3652531 AND `SourceId` = 0
    AND `SourceGroup` IN (3, 5, 7, 9);

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = 'npc_hyjal_wisp_away' WHERE `entry` = 3653083;

UPDATE `spell_dbc` SET `DurationIndex` = 21 WHERE `ID` = 98151;
