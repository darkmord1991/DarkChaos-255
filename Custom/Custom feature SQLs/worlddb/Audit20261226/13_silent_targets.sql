-- Three quests whose targets never answered a player (2026-12-26)
--
-- Bots get the credit for these goals at the map marker, so nobody noticed it.
-- Run any time, works from the next server start. Can be run twice. Way back: 13_silent_targets_revert.sql

-- Helcular's Rod Giveth... (28331): a Dark Ranger hit by the rod says a line and counts
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4148269 AND `source_type` = 0 AND `id` IN (3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4148269, 0, 3, 4, 8, 0, 100, 0, 89821, 0, 5000, 5000, 0, 0, 33, 4148269, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dark Ranger - On Spellhit ''Helcular''s Rod'' - Quest Credit (DC)'),
(4148269, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Dark Ranger - On Link - Say Line 0 (DC)');
DELETE FROM `creature_text` WHERE `CreatureID` = 4148269 AND `GroupID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(4148269, 0, 0, 'I am renewed!', 12, 0, 100, 5, 0, 0, 0, 0, 'Dark Ranger'),
(4148269, 0, 1, 'Lordaeron is ours!', 12, 0, 100, 5, 0, 0, 0, 0, 'Dark Ranger'),
(4148269, 0, 2, 'Our enemies will perish!', 12, 0, 100, 5, 0, 0, 0, 0, 'Dark Ranger'),
(4148269, 0, 3, 'Such glorious, beautiful power!', 12, 0, 100, 5, 0, 0, 0, 0, 'Dark Ranger'),
(4148269, 0, 4, 'Victory to the Forsaken!', 12, 0, 100, 5, 0, 0, 0, 0, 'Dark Ranger');

-- Slap and Cap (28336): a Panicking Worker can be slapped with a click, says a line, counts and is back after 45 seconds
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` = 3748331;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 3748331;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3748331, 129604, 3, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 3748331 AND `SourceEntry` = 129604;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3748331, 129604, 0, 0, 9, 0, 28336, 0, 0, 0, 0, 0, '', 'Panicking Worker - only while quest 28336 is taken (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3748331 AND `source_type` = 0 AND `id` BETWEEN 2 AND 6;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3748331, 0, 2, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 81, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Panicking Worker - On Respawn - Set Npc Flag Spellclick (DC)'),
(3748331, 0, 3, 4, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3748331, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Panicking Worker - On Spellclick - Quest Credit (DC)'),
(3748331, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 16777216, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Panicking Worker - On Link - Remove Npc Flag Spellclick (DC)'),
(3748331, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Panicking Worker - On Link - Say Line 0 (DC)'),
(3748331, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 4000, 45, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Panicking Worker - On Link - Despawn in 4 s, back in 45 s (DC)');
DELETE FROM `creature_text` WHERE `CreatureID` = 3748331 AND `GroupID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3748331, 0, 0, 'Deep breaths... deep breaths!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker'),
(3748331, 0, 1, 'I''m okay!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker'),
(3748331, 0, 2, 'Pull it together!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker'),
(3748331, 0, 3, 'That felt kinda good!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker'),
(3748331, 0, 4, 'That''s enough! Time to act like a goblin!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker'),
(3748331, 0, 5, 'Wow! Where am I?!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker'),
(3748331, 0, 6, 'You don''t have to tell me that twice!', 12, 0, 100, 0, 0, 0, 0, 0, 'Panicking Worker');

-- Playing With Felfire (13730): the credit of the canister went to the fire itself instead of the player
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3633736;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3633736 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3633736, 0, 0, 0, 8, 0, 100, 0, 63565, 0, 5000, 5000, 0, 0, 33, 3633736, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fel Fire Bunny - On Spellhit ''Siphon Fel Fire'' - Quest Credit (DC)');
