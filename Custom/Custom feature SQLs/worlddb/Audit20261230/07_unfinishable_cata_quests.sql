-- Quests of the rebuilt Cataclysm zones that no player can finish (2026-12-30)
--
-- 1. Putting the Pieces Together (26439, Deepholm, map 646): the 34 Dormant Stonebound Elementals had the click flag but no click, so nothing happened.
--    Now they can be clicked while the quest is in the log, give the credit, stand up and leave. This also opens "Pebble" (28869) behind it.
-- 2. Do the Right Thing (28189, Hillsbrad, map 751): the 28 Human Seedlings had no click at all. Now each one can be freed, says a line and leaves.
--    They come back after 1 minute instead of 5, because each player needs 15 of the 28.
-- 3. Twelve objects on the maps 752 and 753 (posters, a barrel, a map, a grave ...) still handed out quests of the old world, whose takers stand only on
--    the maps 0 and 1: 199, 439, 720, 739, 2781, 2875, 2967, 2977, 3844, 3914, 4081, 4082, 4449, 4450, 4501. They are taken away on 752 and 753 only.
--    The objects and quests on the old maps stay as they are.
-- 4. Triage (6622) at the copy of Doctor Gregory Victor in Hammerfall (4112920, map 751): the script looks only for the beds of the old doctor, so no
--    patient ever came and the doctor could not be selected any more. The copy no longer offers it. The doctor of the old map still does.
--
-- Can be run again. Works from the next server start. Undo: 07_unfinishable_cata_quests_revert.sql.

-- 1. Dormant Stonebound Elemental
UPDATE `creature_template` SET `npcflag` = 16777216, `unit_flags` = 512, `unit_flags2` = 2048, `dynamicflags` = 0 WHERE `entry` = 43115;
UPDATE `creature_template_addon` SET `bytes1` = 7 WHERE `entry` = 43115;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (43115, 4147872);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(43115, 56685, 1, 0),
(4147872, 56685, 1, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (43115, 4147872) AND `SourceEntry` = 56685;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 43115, 56685, 0, 0, 9, 0, 26439, 0, 0, 0, 0, 0, '', 'Dormant Stonebound Elemental - click only with quest 26439 Putting the Pieces Together'),
(18, 4147872, 56685, 0, 0, 9, 0, 28189, 0, 0, 0, 0, 0, '', 'Human Seedling - click only with quest 28189 Do the Right Thing');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 43115 AND `source_type` = 0 AND `id` IN (0, 5, 6);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43115, 0, 0, 5, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 43115, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dormant Stonebound Elemental - On Spellclick - Quest Credit'),
(43115, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dormant Stonebound Elemental - Linked - Remove Click Flag'),
(43115, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 4311500, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dormant Stonebound Elemental - Linked - Run Script');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4311500 AND `source_type` = 9 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4311500, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 91, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dormant Stonebound Elemental - Script - Stand Up'),
(4311500, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 80661, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dormant Stonebound Elemental - Script - Remove Aura Permanent Feign Death');

-- 2. Human Seedling
UPDATE `creature_template` SET `npcflag` = 16777216, `faction` = 35, `AIName` = 'SmartAI' WHERE `entry` = 4147872;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4147872 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4147872, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 4147872, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Human Seedling - On Spellclick - Quest Credit'),
(4147872, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Human Seedling - Linked - Remove Click Flag'),
(4147872, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Human Seedling - Linked - Say Line 0'),
(4147872, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 4000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Human Seedling - Linked - Gone Until Respawn');

DELETE FROM `creature_text` WHERE `CreatureID` = 4147872;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(4147872, 0, 0, 'He killed everyone! EVERYONE!', 12, 0, 25, 0, 0, 0, 0, 0, 'Human Seedling'),
(4147872, 0, 1, 'I won''t soon forget this kindness, $r.', 12, 0, 25, 0, 0, 0, 0, 0, 'Human Seedling'),
(4147872, 0, 2, 'It... they planted us in the dirt like crops! Stillwater is insane! Get out of here while you still can!', 12, 0, 25, 0, 0, 0, 0, 0, 'Human Seedling'),
(4147872, 0, 3, 'M... maybe you''re not all bad after all...', 12, 0, 25, 0, 0, 0, 0, 0, 'Human Seedling');

UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` = 4147872 AND `guid` IN (16717190, 16717191, 16717192, 16717193, 16717203, 16717327, 16717328, 16717331, 16717332, 16717333, 16717336, 16717339, 16717340, 16717341, 16717343, 16717344, 16717345, 16717347, 16717348, 16717349, 16717353, 16717355, 16717356, 16717357, 16717358, 16717362, 16717363, 16717367);

-- 3. Objects with quests of the old world
DELETE FROM `gameobject` WHERE `id` IN (257, 1593, 2868, 2875, 142122, 142343, 148504, 161505, 164867, 164868, 173265, 174682) AND `guid` IN (10000866, 10031426, 10032685, 10033154, 10034064, 10036010, 14000109, 14025160, 14025164, 14034791, 14034792, 14035828);

-- 4. Doctor Gregory Victor
DELETE FROM `creature_queststarter` WHERE `id` = 4112920 AND `quest` = 6622;
