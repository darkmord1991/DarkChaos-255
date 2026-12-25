-- Two quest creatures that could not be fought as intended.

-- Deathwing (46471, map 753) has about 1.5 billion health. His quest 27713 only asks a player to come near him, but
-- that credit does not run while he is in combat. Players and their pets can no longer attack him (immune to PC, 256).
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 256 WHERE `entry` = 46471;

-- Quest 13515 "Ending the Threat" (map 750): Jor'kil the Soulripper (3732862) carries a shield (64549, -99% damage
-- taken) that Huntress Sandrya Moonfall (3733178) breaks when a player asks her to attack. She had no script and the
-- gossip option was hidden, so the shield never broke. The scripts follow the original ones (32862, 33178). The
-- original arrow spell 64550 does not exist here, so Sandrya breaks the shield with a data event and uses Shoot.

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3733178;

-- The core shows a gossip option only with type 1 and npc flag 1.
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 10431 AND `OptionID` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10431 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 10431, 0, 0, 0, 9, 0, 13515, 0, 0, 0, 0, 0, '', 'Huntress Sandrya Moonfall - Show attack option if quest Ending the Threat is taken'),
(15, 10431, 0, 0, 0, 29, 0, 3732862, 100, 0, 0, 0, 0, '', 'Huntress Sandrya Moonfall - Show attack option if Jor''kil is alive within 100 yards');

DELETE FROM `creature_text` WHERE `CreatureID` IN (3732862, 3733178);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3732862, 0, 0, 'We do not act alone in this. Whatever happens to us this day, the night elves will still fall!', 14, 0, 100, 0, 0, 0, 34220, 0, 'Jor''kil the Soulripper - shield broken'),
(3733178, 0, 0, 'Let me know when you are ready to begin the attack.', 12, 0, 100, 0, 0, 0, 34223, 0, 'Huntress Sandrya Moonfall - quest accepted'),
(3733178, 1, 0, 'Let us put an end to this Shatterspear threat for good. Sentinels, attack now!', 12, 0, 100, 0, 0, 0, 34218, 0, 'Huntress Sandrya Moonfall - attack starts'),
(3733178, 2, 0, 'It was folly for them to think us weak amidst recent events. There is no more hope for these trolls  - we will end this today.', 12, 0, 100, 0, 0, 0, 34221, 0, 'Huntress Sandrya Moonfall - on the way'),
(3733178, 3, 0, 'I''ve shattered the shield protecting their leader! Quickly, kill him!', 14, 0, 100, 0, 0, 0, 34219, 0, 'Huntress Sandrya Moonfall - shield broken');

-- Jor'kil: rows 0 and 1 (Chain Lightning, Terror Totem) stay as they are. Row 6 is not in the original: the shield also
-- breaks after 30 seconds of combat, for playerbots and players who do not talk to Sandrya. It returns when he evades.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3732862 AND `source_type` = 0 AND `id` BETWEEN 2 AND 6;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3732862, 0, 2, 3, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 28, 64549, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Jor''kil the Soulripper - On Data Set 1 1 - Remove Aura ''Aegis of the Shatterspear'''),
(3732862, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Jor''kil the Soulripper - On Data Set 1 1 - Yell Line 0'),
(3732862, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Jor''kil the Soulripper - On Data Set 1 1 - Attack Sandrya'),
(3732862, 0, 5, 0, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3733178, 100, 0, 0, 0, 0, 0, 0, 'Jor''kil the Soulripper - On Just Died - Set Data 1 1 On Sandrya'),
(3732862, 0, 6, 0, 0, 0, 100, 1, 30000, 30000, 0, 0, 0, 0, 28, 64549, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Jor''kil the Soulripper - In Combat - Remove Aura ''Aegis of the Shatterspear'' (No Repeat)');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 3733178 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3733178, 0, 0, 0, 19, 0, 100, 0, 13515, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Quest ''Ending the Threat'' Taken - Say Line 0'),
(3733178, 0, 1, 2, 62, 0, 100, 0, 10431, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Gossip Option 0 Selected - Close Gossip'),
(3733178, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Gossip Option 0 Selected - Remove Gossip And Questgiver Flags'),
(3733178, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 373317800, 2, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Gossip Option 0 Selected - Run Script'),
(3733178, 0, 4, 5, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 101, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Data Set 1 1 - Set Home Position To Her Post'),
(3733178, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Data Set 1 1 - Evade'),
(3733178, 0, 6, 0, 21, 0, 100, 0, 0, 0, 0, 0, 0, 0, 81, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - On Reached Home - Set Gossip And Questgiver Flags'),
(3733178, 0, 7, 0, 0, 0, 100, 0, 0, 0, 2300, 3900, 0, 0, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - In Combat - Cast ''Shoot''');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 373317800 AND `source_type` = 9;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(373317800, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 43, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Dismount'),
(373317800, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 18, 512, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Flag Immune To NPCs'),
(373317800, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Reactstate Passive'),
(373317800, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Say Line 1'),
(373317800, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 13, 0, 0, 0, 0, 9, 3732969, 0, 25, 1, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Data 1 13 On Lor''danel Sentinels'),
(373317800, 9, 5, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 59, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Run On'),
(373317800, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 69, 1, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 7425, -1676, 196.2, 0, 'Huntress Sandrya Moonfall - Actionlist - Move To Position'),
(373317800, 9, 7, 0, 0, 0, 100, 0, 1500, 1500, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Say Line 2'),
(373317800, 9, 8, 0, 0, 0, 100, 0, 2000, 2000, 0, 0, 0, 0, 19, 512, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Remove Flag Immune To NPCs'),
(373317800, 9, 9, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Reactstate Aggressive'),
(373317800, 9, 10, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3732862, 100, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Attack Jor''kil'),
(373317800, 9, 11, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 3732862, 100, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Data 1 1 On Jor''kil'),
(373317800, 9, 12, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Yell Line 3'),
(373317800, 9, 13, 0, 0, 0, 100, 0, 180000, 180000, 0, 0, 0, 0, 101, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Set Home Position To Her Post'),
(373317800, 9, 14, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Huntress Sandrya Moonfall - Actionlist - Evade');

-- The Sentinels next to Sandrya attack the troll guards when she gives the order (rows 30-35 belong to quest 13518).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3732969 AND `source_type` = 0 AND `id` = 36;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3732969, 0, 36, 0, 38, 0, 100, 0, 1, 13, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 3732858, 60, 0, 0, 0, 0, 0, 0, 'Lor''danel Sentinel - On Data Set 1 13 - Attack Shatterspear Champion (13515)');
