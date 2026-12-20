-- DarkChaos: Uldum (map 752) fix 27 - walk-up credits for Eastern Hospitality's gossip objectives, 2026-12-16
--
-- 27926 Eastern Hospitality gives its two credits only through gossip options (Ambassador Laurent 47176, menu
-- 12210; a Refined Gentleman 47185, menu 12215). Bots never open a gossip window: 32 accepted, 0 rewarded in the
-- 28 h from 12-15 17:09 to 12-16 21:09 on the minipc. Both NPCs get a second way to the same credit, as the
-- Twilight Highlands walk-up credits: SmartAI "player in line of sight" (event 10, any hostility, players only,
-- 15 yd) gated on the quest being taken (condition 9). The gossip rows stay. Both stand in phase 128, the
-- Schnottz's Landing hub layer dc_quest_phase gives every player on 752 until Battlezone 27990 is complete.
--
-- Takes effect after a worldserver restart (or `.reload conditions` then `.reload smart_scripts`). Re-runnable.
-- Re-apply after a regenerated 08_smartai.sql / 09_conditions.sql. Revert: 27_gossip_walkup_credits_revert.sql.

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (47176, 47185) AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
`event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
`event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
`target_y`, `target_z`, `target_o`, `comment`) VALUES
(47176, 0, 2, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 47176, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
'Ambassador Laurent - player with 27926 in LOS 15 yd - credit (Uldum fix 27)'),
(47185, 0, 2, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 47185, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
'Refined Gentleman - player with 27926 in LOS 15 yd - credit (Uldum fix 27)');

-- Conditions: only for players with the quest taken (SourceGroup = SmartAI id + 1; 9 = quest taken)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` IN (47176, 47185);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
`ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
`NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 3, 47176, 0, 0, 9, 0, 27926, 0, 0, 0, 0, 0, '', 'Uldum quest fix 27: SAI 47176/2, taken 27926'),
(22, 3, 47185, 0, 0, 9, 0, 27926, 0, 0, 0, 0, 0, '', 'Uldum quest fix 27: SAI 47185/2, taken 27926');
