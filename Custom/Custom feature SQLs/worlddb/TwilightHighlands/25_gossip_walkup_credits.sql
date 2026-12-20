-- DarkChaos: Twilight Highlands (map 753) fix 25 - walk-up credits for the gossip-only objectives, 2026-12-16
--
-- These quests give their credit only when the player talks to a friendly NPC (SmartAI gossip hello / gossip
-- option). Bots never open a gossip window, so in the 28 h from 12-15 17:09 to 12-16 21:09 on the minipc none of
-- them was ever finished by a bot:
--   27811 The Scent of Battle            933 accepted, 0 rewarded   Mullan Gryphon 46968 (hello -> credit, despawn)
--   27642 Sifting Through The Wreckage   685 accepted, 0 rewarded   Dunwald Victim 46609 (hello -> credit, despawn)
--   27810 The Fighting Spirit            201 accepted, 0 rewarded   Mullan Gryphon Rider 46813 (option -> duel)
--   27485 / 27486 Warm Welcome            73 accepted, 0 rewarded   Lirastrasza 45708 (npcflag 0: nobody can talk
--                                                                   to her; players get the credit from Calen 45528)
-- Each NPC gets a second way to the same result, as fix 19's walk-up credits: SmartAI "player in line of sight"
-- (event 10, any hostility, players only) gated on the quest being taken (condition 9). The gossip rows stay.
-- The rider turns hostile and attacks the walker; his own rows at 15% health give the credit and reset him.
-- Ranges: gryphons and victims 30 yd ("found"; bots wander a random point of the quest area), rider 10 yd,
-- Lirastrasza 20 yd.
--
-- Takes effect after a worldserver restart (or `.reload conditions` then `.reload smart_scripts`). Re-runnable.
-- Re-apply after a regenerated 08_smartai.sql / 09_conditions.sql / 19_quest_fixes.sql.
-- Revert: 25_gossip_walkup_credits_revert.sql.

-- Mullan Gryphon 46968: id 2 walk-up credit, then its despawn row (id 1)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46968 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
`event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
`event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
`target_y`, `target_z`, `target_o`, `comment`) VALUES
(46968, 0, 2, 1, 10, 0, 100, 0, 2, 30, 1000, 1000, 1, 0, 33, 46968, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
'Mullan Gryphon - player with 27811 in LOS 30 yd - credit, despawn (TH fix 25)');

-- Dunwald Victim 46609: id 2 walk-up credit, then its despawn row (id 1)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46609 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
`event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
`event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
`target_y`, `target_z`, `target_o`, `comment`) VALUES
(46609, 0, 2, 1, 10, 0, 100, 0, 2, 30, 1000, 1000, 1, 0, 33, 46609, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
'Dunwald Victim - player with 27642 in LOS 30 yd - credit, despawn (TH fix 25)');

-- Mullan Gryphon Rider 46813: id 7 walk-up turns him hostile (8: attackable, 9: attacks the walker). Rows 3-6
-- (fix 19) credit his opponent at 15% health, restore faction and immunity, evade.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` IN (7, 8, 9);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
`event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
`event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
`target_y`, `target_z`, `target_o`, `comment`) VALUES
(46813, 0, 7, 8, 10, 0, 100, 0, 2, 10, 5000, 5000, 1, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
'Mullan Gryphon Rider - player with 27810 in LOS 10 yd - hostile (TH fix 25)'),
(46813, 0, 8, 9, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 19, 768, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
'Mullan Gryphon Rider - linked - attackable (TH fix 25)'),
(46813, 0, 9, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
'Mullan Gryphon Rider - linked - attack the walker (TH fix 25)');

-- Lirastrasza 45708: id 1 walk-up credit (her id 0 gossip row cannot fire: npcflag 0)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45708 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
`event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
`event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`,
`action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`,
`target_y`, `target_z`, `target_o`, `comment`) VALUES
(45708, 0, 1, 0, 10, 0, 100, 0, 2, 20, 1000, 1000, 1, 0, 33, 45708, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
'Lirastrasza - player with 27485/27486 in LOS 20 yd - credit (TH fix 25)');

-- Conditions: only for players with the quest taken (SourceGroup = SmartAI id + 1; 9 = quest taken)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 46968;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 46609;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 8 AND `SourceEntry` = 46813;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 45708;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
`ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
`NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 3, 46968, 0, 0, 9, 0, 27811, 0, 0, 0, 0, 0, '', 'Highlands quest fix 25: SAI 46968/2, taken 27811'),
(22, 3, 46609, 0, 0, 9, 0, 27642, 0, 0, 0, 0, 0, '', 'Highlands quest fix 25: SAI 46609/2, taken 27642'),
(22, 8, 46813, 0, 0, 9, 0, 27810, 0, 0, 0, 0, 0, '', 'Highlands quest fix 25: SAI 46813/7, taken 27810'),
(22, 2, 45708, 0, 0, 9, 0, 27485, 0, 0, 0, 0, 0, '', 'Highlands quest fix 25: SAI 45708/1, taken 27485'),
(22, 2, 45708, 0, 1, 9, 0, 27486, 0, 0, 0, 0, 0, '', 'Highlands quest fix 25: SAI 45708/1, taken 27486');
