-- Undo of 07_unfinishable_cata_quests.sql (2026-12-30)

UPDATE `creature_template` SET `npcflag` = 0, `unit_flags` = 537133824, `unit_flags2` = 2049, `dynamicflags` = 32 WHERE `entry` = 43115;
UPDATE `creature_template_addon` SET `bytes1` = 0 WHERE `entry` = 43115;

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (43115, 4147872);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (43115, 4147872) AND `SourceEntry` = 56685;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 43115 AND `source_type` = 0 AND `id` IN (0, 5, 6);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43115, 0, 0, 0, 8, 0, 100, 1, 56685, 0, 0, 0, 0, 0, 80, 4311500, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ' ');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 4311500 AND `source_type` = 9 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4311500, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 43115, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, ' '),
(4311500, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 28, 31261, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, ' ');

UPDATE `creature_template` SET `npcflag` = 0, `faction` = 7, `AIName` = '' WHERE `entry` = 4147872;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4147872 AND `source_type` = 0;
DELETE FROM `creature_text` WHERE `CreatureID` = 4147872;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 4147872 AND `guid` IN (16717190, 16717191, 16717192, 16717193, 16717203, 16717327, 16717328, 16717331, 16717332, 16717333, 16717336, 16717339, 16717340, 16717341, 16717343, 16717344, 16717345, 16717347, 16717348, 16717349, 16717353, 16717355, 16717356, 16717357, 16717358, 16717362, 16717363, 16717367);

DELETE FROM `gameobject` WHERE `id` IN (257, 1593, 2868, 2875, 142122, 142343, 148504, 161505, 164867, 164868, 173265, 174682) AND `guid` IN (10000866, 10031426, 10032685, 10033154, 10034064, 10036010, 14000109, 14025160, 14025164, 14034791, 14034792, 14035828);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(10000866, 1593, 752, 16881, 16881, 1, 1, -7070.06, -4137.65, 0.00113174, 6.11572, 0, 0, 0.083634, -0.996497, 120, 0, 1, '', 0, 'TU-Nel 866 phase 1'),
(10031426, 142122, 752, 16881, 16884, 1, 1, -6900.14, -4829.42, -5.06136, 2.53073, 0.10825, 0.125613, 0.943505, 0.286882, 120, 255, 1, '', 0, 'TU-Nel 31426 phase 1'),
(10032685, 142343, 752, 16881, 16896, 1, 1, -9619.27, -2815.05, 8.21132, -3.13311, 0, 0, -0.999991, 0.0043673, 120, 255, 1, '', 0, 'TU-Nel 32685 phase 1'),
(10033154, 148504, 752, 16881, 16883, 1, 1, -7211.86, -3931.95, -9.20854, 1.55334, 0, 0, 0.700909, 0.713251, 120, 255, 1, '', 0, 'TU-Nel 33154 phase 1'),
(10034064, 161505, 752, 16882, 16918, 1, 1, -7658.82, -1798.54, -273.077, -2.23257, 0.197005, -0.384048, -0.898475, 0.0802487, 120, 255, 1, '', 0, 'TU-Nel 34064 phase 1'),
(10036010, 174682, 752, 16882, 16915, 1, 1, -6174.8, -1077.27, -202.574, -1.06465, 0, 0, -0.507538, 0.861629, 120, 255, 1, '', 0, 'TU-Nel 36010 phase 1'),
(14000109, 257, 753, 16922, 16931, 1, 1, -4730.98, -3539.81, 302.685, 2.81258, -0.138644, 0.0863075, 0.986499, 0.0122056, 120, 255, 1, '', 0, 'SGBS-Nel 109 phase 1'),
(14025160, 2868, 753, 16923, 16954, 1, 1, -6452.43, -3398.21, 241.579, -3.07866, -0.0261726, -0.0174456, -0.999505, 0, 120, 255, 1, '', 0, 'SGBS-Nel 25160 phase 1'),
(14025164, 2875, 753, 16923, 16923, 1, 1, -6924.42, -3345.08, 243.462, -0.994467, 0.128441, 0.0373259, -0.476996, 0.868668, 120, 255, 1, '', 0, 'SGBS-Nel 25164 phase 1'),
(14034791, 164867, 753, 16923, 16948, 1, 1, -6669.55, -2165.62, 273.416, -2.04582, -0.389852, 0.0873232, -0.853628, 0.334229, 120, 255, 1, '', 0, 'SGBS-Nel 34791 phase 1'),
(14034792, 164868, 753, 16923, 16948, 1, 1, -6664.46, -2177.26, 277.859, -0.962149, -0.315335, -0.59087, -0.462732, 0.580789, 120, 255, 1, '', 0, 'SGBS-Nel 34792 phase 1'),
(14035828, 173265, 753, 16924, 16963, 1, 1, -7024.78, -1786.5, 265.828, 2.16421, 0, 0, 0.882947, 0.469473, 120, 255, 1, '', 0, 'SGBS-Nel 35828 phase 1');

DELETE FROM `creature_queststarter` WHERE `id` = 4112920 AND `quest` = 6622;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(4112920, 6622);
