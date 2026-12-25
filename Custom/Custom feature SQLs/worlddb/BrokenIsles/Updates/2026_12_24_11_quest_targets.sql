-- Quests of the Broken Isles that nobody finished: what was wrong with each of them stands above its lines.
-- For the database acore_world. Can be run again. Takes effect at the next restart.
-- Undo: 2026_12_24_11_quest_targets_undo.sql

-- 38015 On the Brink: the ley crystal hit the player, because its spell did not know the four dragons
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 1 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107962 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 2 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107963 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 3 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107961 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 4 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107964 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 214482, 0, 1, 31, 0, 3, 107962, 0, 0, 0, 0, '', 'Radiant Ley Crystal - hits Cedonu only (DC)'),
(13, 1, 214482, 0, 2, 31, 0, 3, 107963, 0, 0, 0, 0, '', 'Radiant Ley Crystal - hits Kharmeera only (DC)'),
(13, 1, 214482, 0, 3, 31, 0, 3, 107961, 0, 0, 0, 0, '', 'Radiant Ley Crystal - hits Emmigosa only (DC)'),
(13, 1, 214482, 0, 4, 31, 0, 3, 107964, 0, 0, 0, 0, '', 'Radiant Ley Crystal - hits Berazus only (DC)');

-- 40003 Stem the Tide: the horn did not know the three portals
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193327 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 97983 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193327 AND `SourceId` = 0 AND `ElseGroup` = 1 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 97984 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193327 AND `SourceId` = 0 AND `ElseGroup` = 2 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 97985 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 193327, 0, 0, 31, 0, 3, 97983, 0, 0, 0, 0, '', 'Stormforged Horn - hits the north portal only (DC)'),
(13, 1, 193327, 0, 1, 31, 0, 3, 97984, 0, 0, 0, 0, '', 'Stormforged Horn - hits the east portal only (DC)'),
(13, 1, 193327, 0, 2, 31, 0, 3, 97985, 0, 0, 0, 0, '', 'Stormforged Horn - hits the south portal only (DC)');

-- 45063 The Felsoul Experiments: the orb did not know the Felsoul Shards
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230193 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 115964 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230193 AND `SourceId` = 0 AND `ElseGroup` = 1 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 115971 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230193 AND `SourceId` = 0 AND `ElseGroup` = 2 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 115972 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 230193, 0, 0, 31, 0, 3, 115964, 0, 0, 0, 0, '', 'Experimental Targeting Orb - hits Felsoul Shard 115964 only (DC)'),
(13, 1, 230193, 0, 1, 31, 0, 3, 115971, 0, 0, 0, 0, '', 'Experimental Targeting Orb - hits Felsoul Shard 115971 only (DC)'),
(13, 1, 230193, 0, 2, 31, 0, 3, 115972, 0, 0, 0, 0, '', 'Experimental Targeting Orb - hits Felsoul Shard 115972 only (DC)');

-- 45062 Resisting Arrest: the orb did not know the Fel Power Source
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230492 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 116019 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 230492, 0, 0, 31, 0, 3, 116019, 0, 0, 0, 0, '', 'Advanced Targeting Orb - hits the Fel Power Source only (DC)');

-- 39986 Magic Message: the click spell of the Arcane Anomaly hit the player. The click itself now counts, too; the echo comes only once in 45 seconds
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193618 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 98266 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 193618, 0, 0, 31, 0, 3, 98266, 0, 0, 0, 0, '', 'Catalyzing Arcane Sequence - hits the Arcane Anomaly only (DC)');
UPDATE `smart_scripts` SET `event_param3` = 45000, `event_param4` = 45000 WHERE `entryorguid` = 98266 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 8 AND `event_param3` = 0 AND `event_param4` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98266 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(98266, 0, 2, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 98266, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Arcane Anomaly - On Spellclick - Quest Credit ''Magic Message'' (DC)');

-- 40364 Bubble Trouble: the coral did not know the captured vrykul, who only answered to a click
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 196494 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 99825 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 196494, 0, 0, 31, 0, 3, 99825, 0, 0, 0, 0, '', 'Needle Coral - hits the Captured Vrykul only (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99825 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(99825, 0, 4, 1, 8, 0, 100, 0, 196494, 0, 0, 0, 0, 0, 33, 99826, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Captured Vrykul - On Spellhit ''Pierce Sashj''tar Bubble'' - Quest Credit (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 99825 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 32 AND `ConditionTarget` = 0 AND `ConditionValue1` = 16 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 5, 99825, 0, 0, 32, 0, 16, 0, 0, 0, 0, 0, '', 'Captured Vrykul - row 4 only for the item of a player, not for the own spell of the click (DC)');

-- 42884 Grassroots Effort: the staff did not know the brambles, and there was only one of five. Now one stands at each bramble object.
-- Object or staff, each use counts once: after a click on the object the bramble beside it no longer counts
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 217165 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 109182 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 217165, 0, 0, 31, 0, 3, 109182, 0, 0, 0, 0, '', 'Old Grizzleback''s Staff - hits Snarled Bramble only (DC)');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 109182 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 109182 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(109182, 0, 0, 1, 8, 1, 100, 1, 217165, 0, 0, 0, 0, 0, 33, 109182, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Snarled Bramble - On Spellhit ''Disentangle'' - Quest Credit (Phase 1) (DC)'),
(109182, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Snarled Bramble - Linked - Despawn (DC)'),
(109182, 0, 2, 3, 38, 0, 100, 0, 1, 1, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Snarled Bramble - On Data Set 1 1 (the object was used) - Set Event Phase 2 (DC)'),
(109182, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Snarled Bramble - Linked - Despawn (DC)'),
(109182, 0, 4, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Snarled Bramble - On Reset - Set Event Phase 1 (DC)');
UPDATE `smart_scripts` SET `link` = 1 WHERE `entryorguid` = 251434 AND `source_type` = 1 AND `id` = 0 AND `event_type` = 64 AND `link` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 251434 AND `source_type` = 1 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(251434, 1, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 19, 109182, 10, 0, 0, 0, 0, 0, 0, 'Snarled Bramble (object) - Linked - Tell the bramble beside it (DC)');
UPDATE `creature` SET `spawntimesecs` = 45 WHERE `guid` = 5740658 AND `id` = 109182 AND `spawntimesecs` = 300;
DELETE FROM `creature` WHERE `guid` = 6810001 AND `id` = 109182;
DELETE FROM `creature` WHERE `guid` = 6810002 AND `id` = 109182;
DELETE FROM `creature` WHERE `guid` = 6810003 AND `id` = 109182;
DELETE FROM `creature` WHERE `guid` = 6810004 AND `id` = 109182;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `MovementType`, `Comment`) VALUES
(6810001, 109182, 1220, 7558, 8278, 1, 1, 2228.28, 5846.54, 162.457, 0.173362, 45, 0, 'Quest 42884, at the bramble object 5725988 (DC)'),
(6810002, 109182, 1220, 7558, 8278, 1, 1, 2250.75, 5818.05, 160.585, 1.2174, 45, 0, 'Quest 42884, at the bramble object 5725990 (DC)'),
(6810003, 109182, 1220, 7558, 8278, 1, 1, 2269.85, 5822.01, 160.609, 2.82388, 45, 0, 'Quest 42884, at the bramble object 5725993 (DC)'),
(6810004, 109182, 1220, 7558, 8278, 1, 1, 2297.06, 5821.34, 169.161, 1.97944, 45, 0, 'Quest 42884, at the bramble object 5725994 (DC)');

-- 42694 Back from the Dead: the orb stood as already used, and the ghosts of the Academy and of the plaza fountain had each other's place (the map shows the right ones)
UPDATE `gameobject` SET `state` = 1 WHERE `guid` = 5720372 AND `id` = 251182 AND `state` = 0;
UPDATE `creature` SET `id` = 108445 WHERE `guid` = 5741806 AND `id` = 108443;
UPDATE `creature` SET `id` = 108443 WHERE `guid` = 5741815 AND `id` = 108445;

-- 37656 Fel Machinations: the Soul Harvesters stood as already used. The prisoners can also be freed by talking to them (the only way for bots)
UPDATE `gameobject` SET `state` = 1 WHERE `guid` IN (5720058, 5720060, 5720061, 5720064, 5720065, 5720066, 5720069, 5720070, 5720072) AND `id` IN (240075, 240121, 240122, 240123) AND `state` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90487 AND `source_type` = 0 AND `id` IN (1, 2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90487, 0, 1, 2, 64, 0, 100, 1, 0, 0, 0, 0, 0, 0, 80, 9048700, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Hunter - On Gossip Hello - Run Script (freed) (DC)'),
(90487, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Hunter - Linked - Close Gossip (DC)');

-- 37859 The Consumed: who clicked from a mount got nothing, the whelpling flew away. Bots always come on a mount
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90167 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90167, 0, 1, 0, 73, 0, 100, 1, 0, 0, 0, 0, 0, 0, 134, 180463, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mana-Drained Whelpling - On Spellclick (Mounted) - Invoker Cast ''Resuscitating'' (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90167 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 90167, 0, 0, 102, 0, 78, 0, 0, 0, 0, 0, '', 'Mana-Drained Whelpling - row 1 only when the clicking player is mounted (DC)');

-- 42630 Bolas Bastion: the hags come when the Bolas Launcher is used. This row never runs (phase 12), it only tells the bots so
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107988 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(107988, 0, 4, 0, 64, 2048, 100, 0, 0, 0, 0, 0, 0, 0, 33, 108052, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bolas Launcher - Never runs (Phase 12), shows bots where the Coven Hags come from (DC)');

-- 38035 A Royal Summons (Alliance): Sky Admiral Rogers offered the voyage only after the letter was read, which no bot does. Now the talk is enough and counts for the letter, too
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 19355 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38035 AND `ConditionValue2` = 0 AND `ConditionValue3` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 19355 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38035 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 19355, 0, 0, 0, 9, 0, 38035, 0, 0, 0, 0, 0, '', 'Sky Admiral Rogers - option 0 while 38035 is in the log (DC)');
UPDATE `smart_scripts` SET `link` = 4 WHERE `entryorguid` = 96644 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 61 AND `link` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96644 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(96644, 0, 4, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 96644, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sky Admiral Rogers - On Gossip Option 0 Selected - Quest Credit, summons read (DC)');

-- 38307 The Warchief Beckons (Horde): the same with Nathanos
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 96683 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38307 AND `ConditionValue2` = 0 AND `ConditionValue3` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 96683 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38307 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 96683, 0, 0, 0, 9, 0, 38307, 0, 0, 0, 0, 0, '', 'Nathanos Blightcaller - option 0 while 38307 is in the log (DC)');
UPDATE `smart_scripts` SET `link` = 4 WHERE `entryorguid` = 96683 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 61 AND `link` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96683 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(96683, 0, 4, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 96683, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Nathanos Blightcaller - On Gossip Option 0 Selected - Quest Credit, summons read (DC)');

-- 40045 Nature vs. Nurture: the click did nothing from a mount
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98046 AND `source_type` = 0 AND `id` = 4;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(98046, 0, 4, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 134, 193370, 2, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Swamprock Tadpole - On Spellclick (Mounted) - Invoker Cast ''Tadpole Negotiations'' (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 98046 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 5, 98046, 0, 0, 102, 0, 78, 0, 0, 0, 0, 0, '', 'Swamprock Tadpole - row 4 only when the clicking player is mounted (DC)');

-- 42750 Dreamcatcher: the totem objects work for players. Bots now can talk to the three totem creatures, which nobody could before
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 108712 AND `AIName` = '';
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 108684 AND `AIName` = '';
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 108713 AND `AIName` = '';
UPDATE `creature_template` SET `npcflag` = 1 WHERE `entry` = 108712 AND `npcflag` = 0;
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 108684 AND `unit_flags` = 33554432;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108712 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(108712, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 108712, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shriektalon Totem - On Gossip Hello - Quest Credit (DC)'),
(108712, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shriektalon Totem - Linked - Close Gossip (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108684 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(108684, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 108684, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fearfeather Totem - On Gossip Hello - Quest Credit (DC)'),
(108684, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Fearfeather Totem - Linked - Close Gossip (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108713 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(108713, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 108713, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Reaverbeak Totem - On Gossip Hello - Quest Credit (DC)'),
(108713, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Reaverbeak Totem - Linked - Close Gossip (DC)');

-- 42748 Emerald Sisters: the click did nothing from a mount
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108600 AND `source_type` = 0 AND `id` IN (5, 6);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(108600, 0, 5, 1, 73, 0, 100, 1, 0, 0, 0, 0, 0, 0, 33, 108600, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sister of the Moon - On Spellclick (Mounted) - Quest Credit (DC)'),
(108600, 0, 6, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 81, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sister of the Moon - On Spellclick (Mounted) - No click while she leaves (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 6 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 6 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42748 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 7 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 7 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42748 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 6, 108600, 0, 0, 102, 0, 78, 0, 0, 0, 0, 0, '', 'Sister of the Moon - row 5 only when the clicking player is mounted (DC)'),
(22, 6, 108600, 0, 0, 9, 0, 42748, 0, 0, 0, 0, 0, '', 'Sister of the Moon - row 5 only with quest 42748 (DC)'),
(22, 7, 108600, 0, 0, 102, 0, 78, 0, 0, 0, 0, 0, '', 'Sister of the Moon - row 6 only when the clicking player is mounted (DC)'),
(22, 7, 108600, 0, 0, 9, 0, 42748, 0, 0, 0, 0, 0, '', 'Sister of the Moon - row 6 only with quest 42748 (DC)');

-- 42271 Their Dying Breaths: nobody could get the Grievously Wounded Whelpling (122292), players could not finish at all. After four revived whelplings
-- the next one clicked is picked up. And the click did nothing from a mount
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 90880 AND `spell_id` = 180515;
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(90880, 180515, 1, 0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180515 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180515 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180515 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 2 AND `ConditionTarget` = 0 AND `ConditionValue1` = 122292 AND `ConditionValue2` = 1 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180713 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 90880, 180515, 0, 0, 9, 0, 42271, 0, 0, 0, 0, 0, '', 'Mana-Drained Whelpling - picked up with quest 42271 (DC)'),
(18, 90880, 180515, 0, 0, 48, 0, 42271, 0, 4, 0, 0, 0, '', 'Mana-Drained Whelpling - picked up once four are revived (DC)'),
(18, 90880, 180515, 0, 0, 2, 0, 122292, 1, 0, 1, 0, 0, '', 'Mana-Drained Whelpling - picked up only once (DC)'),
(18, 90880, 180713, 0, 0, 48, 0, 42271, 0, 4, 1, 0, 0, '', 'Mana-Drained Whelpling - revived until four are done (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90880 AND `source_type` = 0 AND `id` IN (1, 2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90880, 0, 1, 0, 73, 0, 100, 1, 0, 0, 0, 0, 0, 0, 134, 180713, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mana-Drained Whelpling - On Spellclick (Mounted) - Invoker Cast ''Resuscitating'' (DC)'),
(90880, 0, 2, 0, 73, 0, 100, 1, 0, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Mana-Drained Whelpling - On Spellclick (four revived) - Despawn, picked up (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90880 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90880 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 90880 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 90880, 0, 0, 102, 0, 78, 0, 0, 0, 0, 0, '', 'Mana-Drained Whelpling - row 1 only when the clicking player is mounted (DC)'),
(22, 2, 90880, 0, 0, 48, 0, 42271, 0, 4, 1, 0, 0, '', 'Mana-Drained Whelpling - row 1 only until four are done (DC)'),
(22, 3, 90880, 0, 0, 48, 0, 42271, 0, 4, 0, 0, 0, '', 'Mana-Drained Whelpling - row 2 only once four are revived (DC)');

-- 37730 The Headmistress' Keys: bots never spoke to Elya Azuremoon. Now she also begins the fight by herself when somebody with the quest comes within 8 yards
DELETE FROM `smart_scripts` WHERE `entryorguid` = 88859 AND `source_type` = 0 AND `id` = 6;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(88859, 0, 6, 0, 10, 0, 100, 0, 1, 8, 20000, 20000, 1, 0, 80, 8885900, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Elya Azuremoon - Within 8 Yards Out of Combat LoS - Run Script (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 7 AND `SourceEntry` = 88859 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 37730 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 7, 88859, 0, 0, 9, 0, 37730, 0, 0, 0, 0, 0, '', 'Elya Azuremoon - row 6 only with quest 37730 (DC)');

-- 37565 The Right Weapon for the Job: the weapons work for players. These rows never run (phase 12), they only tell the bots to use them beside a captive
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89104 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89110 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89111 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89112 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89113 AND `source_type` = 0 AND `id` = 5;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(89104, 0, 4, 0, 8, 2048, 100, 0, 179071, 0, 0, 0, 0, 0, 33, 89104, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shipwrecked Captive - Never runs (Phase 12), shows bots where to use the Pile of Weapons (DC)'),
(89110, 0, 3, 0, 8, 2048, 100, 0, 179071, 0, 0, 0, 0, 0, 33, 89104, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shipwrecked Captive - Never runs (Phase 12), shows bots where to use the Pile of Weapons (DC)'),
(89111, 0, 2, 0, 8, 2048, 100, 0, 179071, 0, 0, 0, 0, 0, 33, 89104, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shipwrecked Captive - Never runs (Phase 12), shows bots where to use the Pile of Weapons (DC)'),
(89112, 0, 4, 0, 8, 2048, 100, 0, 179071, 0, 0, 0, 0, 0, 33, 89104, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shipwrecked Captive - Never runs (Phase 12), shows bots where to use the Pile of Weapons (DC)'),
(89113, 0, 5, 0, 8, 2048, 100, 0, 179071, 0, 0, 0, 0, 0, 33, 89104, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shipwrecked Captive - Never runs (Phase 12), shows bots where to use the Pile of Weapons (DC)');

-- 38644 The Farmsteads: the first farm counted only after a talk in a closed cellar. Now it counts on entering the house, like the other two
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 93956 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93956 AND `source_type` = 0 AND `id` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(93956, 0, 0, 0, 10, 0, 100, 512, 1, 15, 0, 0, 1, 0, 33, 93956, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Kill Credit: Check Farm 1 - Within 15 Yards Out of Combat LoS - Quest Credit (DC)');

-- 39775 Stormforged Grapple Launcher: once in the log it could never be finished, it waited for an event that does not exist
UPDATE `quest_template_addon` SET `SpecialFlags` = 0 WHERE `ID` = 39775 AND `SpecialFlags` = 2;

-- 39769 The Gates of Wax (and 40339 Candle of Command): the Bluewax Gatekeeper was an enemy of all players, nobody could hand in
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 97130 AND `faction` = 26;

-- 37957 Runas the Shamed: his scene came only at exactly 50 % health, so hardly ever. Now at 50 % or below
UPDATE `smart_scripts` SET `event_param1` = 0 WHERE `entryorguid` = 90372 AND `source_type` = 0 AND `id` = 5 AND `event_type` = 2 AND `event_param1` = 50;

-- 38857 A Favor for Mr. Shackle: the cages work for players. The three prisoners now also answer when spoken to (the only way for bots)
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 93475 AND `AIName` = '';
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 93487 AND `AIName` = '';
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 93492 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93475 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(93475, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 93475, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Cleave Thunderhill - On Gossip Hello - Quest Credit (DC)'),
(93475, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Cleave Thunderhill - Linked - Close Gossip (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93487 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(93487, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 93487, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gentle Rosh - On Gossip Hello - Quest Credit (DC)'),
(93487, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gentle Rosh - Linked - Close Gossip (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93492 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(93492, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 93492, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Grace the Green - On Gossip Hello - Quest Credit (DC)'),
(93492, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Grace the Green - Linked - Close Gossip (DC)');

-- 38059 Pins and Needles: the click did nothing from a mount
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90948 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90948, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 9094800, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, '7th Legion Dragoon - On Spellclick (Mounted) - Run Script (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90948 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 90948, 0, 0, 102, 0, 78, 0, 0, 0, 0, 0, '', '7th Legion Dragoon - row 1 only when the clicking player is mounted (DC)');

-- 42447 Dances With Ravenbears: the ritual lasts 75 seconds, and its end is lost when Cukkaw is drawn into a fight meanwhile. Now it counts for everybody within 40 yards,
-- and the summoned Nithogg attacks nobody
UPDATE `smart_scripts` SET `target_type` = 18, `target_param1` = 40 WHERE `entryorguid` = 10749800 AND `source_type` = 9 AND `id` IN (14, 15) AND `action_type` IN (28, 33) AND `target_type` = 7 AND `target_param1` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107544 AND `source_type` = 0 AND `id` = 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(107544, 0, 3, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Nithogg - On Just Summoned - Set Reactstate Passive (DC)');

-- 39984 Remnants of the Past: three of the four books stood as already used, no bot could open them
UPDATE `gameobject` SET `state` = 1 WHERE `guid` IN (5724472, 5724479, 5724484) AND `id` IN (244717, 244718, 244720) AND `state` = 0;

-- 42590 Moozy's Reunion: when the calf gets lost on the way, Sella cannot be satisfied any more. Now a talk to her counts once Ethel has sent the calf
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96084 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(96084, 0, 2, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 96084, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sella Waterwise - On Gossip Hello - Quest Credit (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 96084 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42590 AND `ConditionValue2` = 0 AND `ConditionValue3` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 3, 96084, 0, 0, 48, 0, 42590, 0, 1, 0, 0, 0, '', 'Sella Waterwise - row 2 only once Ethel has sent the calf (DC)');

-- 37542 No Time for Tryouts: Ooker Dooker could not be attacked by any player. He never dies, the loot of a Sentry Brute is only there because bots attack no neutral creature without loot
UPDATE `creature_template` SET `unit_flags` = 32768, `lootid` = 88888 WHERE `entry` = 89082 AND `unit_flags` = 33024 AND `lootid` = 0;

-- 37660 The Scythe of Souls: the Soul Gems work for players. The two souls now also answer when spoken to (the only way for bots), and the map shows them
UPDATE `creature_template` SET `faction` = 190, `npcflag` = 1 WHERE `entry` = 90402 AND `faction` = 14 AND `npcflag` = 0;
UPDATE `creature_template` SET `faction` = 190, `npcflag` = 1 WHERE `entry` = 89276 AND `faction` = 14 AND `npcflag` = 0;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 5720291 AND `id` = 90402 AND `spawntimesecs` = 300;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 5720292 AND `id` = 89276 AND `spawntimesecs` = 300;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90402 AND `source_type` = 0 AND `id` IN (1, 2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(90402, 0, 1, 2, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 90402, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Soul - On Gossip Hello - Quest Credit (DC)'),
(90402, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Soul - Linked - Close Gossip (DC)'),
(90402, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 9040200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Soul - Linked - Run Script (DC)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89276 AND `source_type` = 0 AND `id` IN (1, 2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(89276, 0, 1, 2, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 89276, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Soul - On Gossip Hello - Quest Credit (DC)'),
(89276, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Soul - Linked - Close Gossip (DC)'),
(89276, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 8927600, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Demon Soul - Linked - Run Script (DC)');
DELETE FROM `quest_poi` WHERE `QuestID` = 37660 AND `id` = 2;
DELETE FROM `quest_poi` WHERE `QuestID` = 37660 AND `id` = 3;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(37660, 2, 1, 1220, 1227, 0, 0, 0, 26972),
(37660, 3, 2, 1220, 1227, 0, 0, 0, 26972);
DELETE FROM `quest_poi_points` WHERE `QuestID` = 37660 AND `Idx1` = 2 AND `Idx2` = 0;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 37660 AND `Idx1` = 3 AND `Idx2` = 0;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(37660, 2, 0, -159, 6894, 26972),
(37660, 3, 0, -164, 6917, 26972);

-- 39577, 39940, 40219, 42369 and 44740: runes, braziers, portal stabilizers and a beacon stood as already used, no bot could open them
UPDATE `gameobject` SET `state` = 1 WHERE `guid` IN (5720627, 5720628, 5720629, 5720634, 5720644, 5720645, 5720646, 5720648, 5720649, 5720651, 5720652, 5721349, 5721352, 5726716, 5726722, 5759124) AND `id` IN (244706, 250361, 250916, 250978, 250979, 251031, 266009) AND `state` = 0;
