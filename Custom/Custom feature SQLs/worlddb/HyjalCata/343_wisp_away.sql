-- Quest 29143 "Wisp Away" (Molten Front, map 861). World DB only. Every statement is safe to re-run.
-- Revert: 343_wisp_away_revert.sql. Needs a worldserver restart (spell_dbc is read at startup).
--
-- 1. Portal 3652531 lost the 8 smart-event conditions that pace its Firekin waves (nelt_world has them on 52531).
--    Without them any player within 15 yards started a wave every 8 seconds, with or without a wisp. Each periodic
--    cast now needs the portal to be in its stage (dummy aura) and no living Firekin 3653092 within 10 yards.
-- 2. Wisp 3653083: the portal hits it with 98162 every 2 seconds. npc_hyjal_wisp_away starts over on every hit, so
--    its summon aura 98184 (7.5 s period) is refreshed before it ever ticks (from the code, not seen in game).
--    The source SmartAI is already in smart_scripts (3653083, list 5308300) and reacts once, so the portal runs
--    the fight again, with 4 Firekin instead of the script's 8. Reverses 153 for this entry.
-- 3. Summon Wisp 98151: the script removed an abandoned wisp, the SmartAI does not, so the wisp now lasts
--    10 minutes (SpellDuration 6) instead of forever.
-- Re-running 46 gives the wisp its ScriptName back; re-running 41 resets 98151 (then 46 and the rev_ fix again).

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3652531 AND `SourceId` = 0
    AND `SourceGroup` IN (3, 5, 7, 9);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `Comment`) VALUES
(22, 3, 3652531, 0, 0, 1, 1, 151100, 0, 0, 0, 'Wisp Away portal - wave 2 only in stage 1'),
(22, 3, 3652531, 0, 0, 29, 1, 3653092, 10, 0, 1, 'Wisp Away portal - wave 2 only with no living Firekin near'),
(22, 5, 3652531, 0, 0, 1, 1, 151099, 0, 0, 0, 'Wisp Away portal - wave 3 only in stage 2'),
(22, 5, 3652531, 0, 0, 29, 1, 3653092, 10, 0, 1, 'Wisp Away portal - wave 3 only with no living Firekin near'),
(22, 7, 3652531, 0, 0, 1, 1, 151203, 0, 0, 0, 'Wisp Away portal - wave 4 only in stage 3'),
(22, 7, 3652531, 0, 0, 29, 1, 3653092, 10, 0, 1, 'Wisp Away portal - wave 4 only with no living Firekin near'),
(22, 9, 3652531, 0, 0, 1, 1, 151204, 0, 0, 0, 'Wisp Away portal - close only in stage 4'),
(22, 9, 3652531, 0, 0, 29, 1, 3653092, 10, 0, 1, 'Wisp Away portal - close only with no living Firekin near');

UPDATE `creature_template` SET `AIName` = 'SmartAI', `ScriptName` = '' WHERE `entry` = 3653083;

UPDATE `spell_dbc` SET `DurationIndex` = 6 WHERE `ID` = 98151;
