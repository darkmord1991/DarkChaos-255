-- Quest targets whose credit comes from a script (2026-12-25), after 12_quest_target_respawns.sql, which counted plain kills only.
--
-- 1. Lay of the Land 29822 (Jade Forest) could not be finished by anybody: the marker at the Shrine of the Sun was not spawned, and the
--    markers cast a credit that lands on themselves. Now both give the credit to every player who comes within 15 yards.
-- 2. Priorities! 31978 and 31772 (Jade Forest): the Barrel of Honeybrew gives its credit by its own script, so that bots find it too.
-- 3. Shorter respawn for 28 kinds of scripted targets (408 places): people one talks to, frees, feeds or uses an item on. Aim: everybody
--    who waits today is served in about 20 minutes, never shorter than 20 seconds (objects 15, camps of enemies 90).
--
-- Run any time, works from the next server start. Can be run twice. Way back: 16_scripted_quest_targets_revert.sql

-- 1. Lay of the Land
DELETE FROM `creature` WHERE `guid` = 3889710 AND `id` = 63058;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`, `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(3889710, 63058, 870, 5785, 0, 1, 1, 0, 2351.08, -784.411, 415.654, 0, 60, 0, 0, 1, 0, 0, 0, 0, 0, '', 0, 0, 'Lay of the Land: Shrine of the Sun, place of bfa_world 10557751');
UPDATE `creature` SET `wander_distance` = 0, `MovementType` = 0 WHERE `guid` = 4402395 AND `id` = 63059;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 63058 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(63058, 0, 1, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 63058, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shrine of the Sun - A player within 15 yards - Kill credit 63058 (Lay of the Land 29822)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 63059 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(63059, 0, 1, 0, 10, 0, 100, 0, 2, 15, 1000, 1000, 1, 0, 33, 63059, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shrine of the Moon - A player within 15 yards - Kill credit 63059 (Lay of the Land 29822)');

-- 2. Priorities!
DELETE FROM `smart_scripts` WHERE `entryorguid` = 215695 AND `source_type` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(215695, 1, 0, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 33, 66873, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Barrel of Honeybrew - Used - Kill credit 66873 (Priorities! 31978, 31772)');
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 215695;
DELETE FROM `event_scripts` WHERE `id` = 215695;

-- 3. Respawn
-- Steamwheedle Survivor: Rocket Rescue 24910 (23 places, 500 -> 55 s)
UPDATE `creature` SET `spawntimesecs` = 55 WHERE `spawntimesecs` = 500 AND `id` = 38571 AND `guid` IN (
    10186871, 10186872, 10186873, 10186874, 10186875, 10186876, 10186877, 10186878, 10186879, 10186880, 10186881, 10186882,
    10186883, 10186884, 10186885, 10186886, 10186887, 10186888, 10186889, 10186890, 10186891, 10186892, 10186893);
-- Highbank Siege Tank: Siege Tank Rescue 27468 (4 places, 300 -> 125 s)
UPDATE `creature` SET `spawntimesecs` = 125 WHERE `spawntimesecs` = 300 AND `id` = 45526 AND `guid` IN (
    8221460, 8221461, 8221462, 8221463);
-- Orsis Survivor Vehicle: Under the Choking Sands 27519 (28 places, 300 -> 105 s)
UPDATE `creature` SET `spawntimesecs` = 105 WHERE `spawntimesecs` = 300 AND `id` = 45716 AND `guid` IN (
    7722512, 7722513, 7722514, 7722515, 7722516, 7722517, 7722518, 7722519, 7722520, 7722521, 7722522, 7722523,
    7722524, 7722525, 7722526, 7722527, 7722528, 7722529, 7722530, 7722531, 7722532, 7722533, 7722534, 7722535,
    7722536, 7722537, 7722538, 7722539);
-- Ramkahen Prisoner: Neferset Prison 27707 (1 places, 300 -> 20 s)
UPDATE `creature` SET `spawntimesecs` = 20 WHERE `spawntimesecs` = 300 AND `id` = 46425 AND `guid` IN (
    7726241);
-- Highland Black Drake: How to Maim Your Dragon 28043 (5 places, 300 -> 105 s)
UPDATE `creature` SET `spawntimesecs` = 105 WHERE `spawntimesecs` = 300 AND `id` = 47391 AND `guid` IN (
    8230204, 8230205, 8230206, 8230207, 8230208);
-- Blackrock War Kodo: The Kodocaller's Horn 28252 (10 places, 500 -> 110 s)
UPDATE `creature` SET `spawntimesecs` = 110 WHERE `spawntimesecs` = 500 AND `id` = 48111 AND `guid` IN (
    14232575, 14232578, 14232582, 14232585, 14232586, 14232587, 14232589, 14232590, 14232591, 14232592);
-- Krazzworks Laborer: Pool Pony Rescue 28586 (20 places, 300 -> 160 s)
UPDATE `creature` SET `spawntimesecs` = 160 WHERE `spawntimesecs` = 300 AND `id` = 49548 AND `guid` IN (
    8242193, 8242194, 8242195, 8242196, 8242197, 8242198, 8242199, 8242200, 8242201, 8242202, 8242203, 8242204,
    8242205, 8242206, 8242207, 8242208, 8242209, 8242210, 8242211, 8242212);
-- Despondent Warden of Zhu: Apply Directly to the Forehead 30089 (13 places, 300 -> 40 s)
UPDATE `creature` SET `spawntimesecs` = 40 WHERE `spawntimesecs` = 300 AND `id` = 58242 AND `guid` IN (
    4417067, 4417068, 4417069, 4417070, 4417071, 4417072, 4417073, 4417084, 4417085, 4417086, 4417087, 4417091,
    4417092);
-- Yi-Mo Longbrow: Cheer Up, Yi-Mo 30082 (1 places, 300 -> 20 s)
UPDATE `creature` SET `spawntimesecs` = 20 WHERE `spawntimesecs` = 300 AND `id` = 58376 AND `guid` IN (
    4417439);
-- Fear-Stricken Sentinel: Give Them Peace 30927 (15 places, 300 -> 55 s)
UPDATE `creature` SET `spawntimesecs` = 55 WHERE `spawntimesecs` = 300 AND `id` = 62276 AND `guid` IN (
    4424554, 4424555, 4424556, 4424557, 4424558, 4424559, 4424561, 4424562, 4424563, 4424564, 4424568, 4424570,
    4424571, 4424572, 4424754);
-- Lost Warden: Lost Wardens 25881 (47 places, 300 -> 60 s)
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `spawntimesecs` = 300 AND `id` = 3641499 AND `guid` IN (
    12192919, 12192920, 12192921, 12192922, 12192923, 12192924, 12192925, 12192926, 12192927, 12192928, 12192929, 12192930,
    12192931, 12192932, 12192933, 12192934, 12192935, 12195588, 12195589, 12202218, 12202219, 12202220, 12202221, 12202222,
    12202223, 12202224, 12202225, 12202226, 12202227, 15500874, 15500875, 15500876, 15500877, 15500878, 15500879, 15500880,
    15500881, 15500882, 15500883, 15500884, 15500885, 15500886, 15500887, 15500888, 15500889, 15500890, 15500891);
-- AWOL Grunt: Ready the Ground Troops 26374 (15 places, 300 -> 90 s)
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `spawntimesecs` = 300 AND `id` = 3642646 AND `guid` IN (
    16464408, 16464409, 16464480, 16464491, 16464492, 16464498, 16464499, 16464500, 16464502, 16464503, 16464518, 16464519,
    16464555, 16464556, 16464557);
-- Enraged Tidal Spirit: Power Over the Tides 13523 (19 places, 300 -> 90 s)
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `spawntimesecs` = 300 AND `id` = 3732890 AND `guid` IN (
    15860069, 15860070, 15860071, 15860072, 15860073, 15860074, 15860075, 15860076, 15860077, 15860078, 15860079, 15860080,
    15860081, 15860082, 15860083, 15860084, 15860085, 15860086, 15860087);
-- Impsy: Do the Imp-Possible 28000 (1 places, 300 -> 20 s)
UPDATE `creature` SET `spawntimesecs` = 20 WHERE `spawntimesecs` = 300 AND `id` = 3747339 AND `guid` IN (
    15840028);
-- Jadefire Imp: Open Their Eyes 28288 (55 places, 300 -> 195 s)
UPDATE `creature` SET `spawntimesecs` = 195 WHERE `spawntimesecs` = 300 AND `id` = 3747369 AND `guid` IN (
    15840031, 15840032, 15840033, 15840034, 15840035, 15840036, 15840037, 15840038, 15840039, 15840040, 15840041, 15840042,
    15840043, 15840044, 15840045, 15840046, 15840047, 15840048, 15840049, 15840050, 15840051, 15840052, 15840053, 15840054,
    15840055, 15840056, 15840057, 15840058, 15840059, 15840060, 15840061, 15840062, 15840063, 15840064, 15840065, 15840066,
    15840067, 15840068, 15840069, 15840070, 15840071, 15840072, 15840073, 15840074, 15840075, 15840076, 15840077, 15840078,
    15840079, 15840080, 15840081, 15840082, 15840083, 15840084, 15840085);
-- Trained Razorbeak: Razorbeak Friends 26546 (12 places, 300 -> 90 s)
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `spawntimesecs` = 300 AND `id` = 4102657 AND `guid` IN (
    16713191, 16713192, 16713208, 16713214, 16713218, 16713221, 16713227, 16713228, 16713236, 16713238, 16713240, 16713252);
-- Hill Fawn: A Fighting Chance 28495 (23 places, 300 -> 20 s)
UPDATE `creature` SET `spawntimesecs` = 20 WHERE `spawntimesecs` = 300 AND `id` = 4148187 AND `guid` IN (
    16716549, 16716682, 16716683, 16716684, 16716837, 16716838, 16716901, 16716903, 16716904, 16716923, 16716926, 16717012,
    16717013, 16717016, 16717035, 16717101, 16717197, 16717198, 16717212, 16717216, 16717308, 16717312, 16717313);
-- SI:7 Operative: Cry of the Banshee 28538 (10 places, 300 -> 90 s)
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `spawntimesecs` = 300 AND `id` = 4148741 AND `guid` IN (
    16716817, 16716818, 16716819, 16716821, 16716822, 16716823, 16716905, 16716914, 16716915, 16716918);
-- SI:7 Assassin: Cry of the Banshee 28538 (9 places, 300 -> 90 s)
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `spawntimesecs` = 300 AND `id` = 4148742 AND `guid` IN (
    16716816, 16716820, 16716917, 16716919, 16717069, 16717070, 16717071, 16717084, 16717254);
-- Glasshide Basilisk: Butcherbot 25112 (43 places, 500 -> 90 s)
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `spawntimesecs` = 500 AND `id` = 4205419 AND `guid` IN (
    10047684, 10047685, 10047686, 10047687, 10047688, 10047689, 10047690, 10047691, 10047692, 10047693, 10047694, 10047695,
    10047696, 10047697, 10047698, 10047699, 10047700, 10047701, 10047702, 10047703, 10047704, 10047705, 10047706, 10047707,
    10047708, 10047709, 10047710, 10047711, 10047712, 10047713, 10047714, 10047715, 10047716, 10047717, 10047718, 10047719,
    10047720, 10047721, 10047722, 10047723, 10047724, 10047725, 10047726);
-- Gurgling Toadspawn: Bottletoads 29757 (16 places, 120 -> 30 s)
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `spawntimesecs` = 120 AND `id` = 209950 AND `guid` IN (
    4412487, 4412493, 4412494, 4412495, 4412498, 4412499, 4412500, 4412501, 4412504, 4412507, 4412509, 4412510,
    4412511, 4412513, 4412514, 4412651);
-- Peat Clump: Golgoss 30788 (1 places, 300 -> 195 s)
UPDATE `gameobject` SET `spawntimesecs` = 195 WHERE `spawntimesecs` = 300 AND `id` = 211513 AND `guid` IN (
    4418941);
-- Ancient Statue Torso: Monstrosity 29743 (1 places, 120 -> 65 s)
UPDATE `gameobject` SET `spawntimesecs` = 65 WHERE `spawntimesecs` = 120 AND `id` = 212182 AND `guid` IN (
    4401477);
-- Ancient Statue Head: Monstrosity 29743 (1 places, 120 -> 115 s)
UPDATE `gameobject` SET `spawntimesecs` = 115 WHERE `spawntimesecs` = 120 AND `id` = 212186 AND `guid` IN (
    4401479);
-- Ancient Statue Head: Monstrosity 29743 (2 places, 300 -> 115 s)
UPDATE `gameobject` SET `spawntimesecs` = 115 WHERE `spawntimesecs` = 300 AND `id` = 212186 AND `guid` IN (
    4401490, 4401557);
-- Abandoned Wreckage: One Traveler's Misfortune 30683 (1 places, 300 -> 55 s)
UPDATE `gameobject` SET `spawntimesecs` = 55 WHERE `spawntimesecs` = 300 AND `id` = 212903 AND `guid` IN (
    4405880);
-- Thundermar Ale Barrel: Total War 27747 (31 places, 300 -> 40 s)
UPDATE `gameobject` SET `spawntimesecs` = 40 WHERE `spawntimesecs` = 300 AND `id` = 690999 AND `guid` IN (
    8124802, 8124803, 8124804, 8124805, 8124806, 8124807, 8124808, 8124809, 8124810, 8124811, 8124812, 8124813,
    8124814, 8124815, 8124816, 8124817, 8124818, 8124819, 8124820, 8124821, 8124822, 8124823, 8124824, 8124825,
    8124826, 8124827, 8124828, 8124829, 8124830, 8124831, 8124832);
-- Lighthouse Fire: Keep the Fires Burning 13890 (1 places, 300 -> 35 s)
UPDATE `gameobject` SET `spawntimesecs` = 35 WHERE `spawntimesecs` = 300 AND `id` = 3795024 AND `guid` IN (
    16328897);
