-- The pet area at Thunderpaw Refuge, Jade Forest hub (class pet expansion, stage M).
-- Written by tools/gen_pet_area.py in this folder.
-- Database: acore_world. Can be run at any time, it works from the next server start on. No server build needed.
--
-- In the yard in front of the pagoda: a stable master, a vendor with all six kinds of pet food and a pet trainer on
-- the west side, 5 training dummies of levels 80, 130, 180, 230, 255 on the east side,
-- and 8 beasts that walk around. They get their looks from 01b_refuge_beast_looks.sql and do not appear without it.
-- The Beast Handler comes with 02_pet_identity.sql. The teleporter and the guards in the yard stay as they are.

-- The three people
DELETE FROM `creature_template` WHERE `entry` IN (880001, 880002, 880003);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`,
  `npcflag`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `HealthModifier`, `flags_extra`,
  `ScriptName`) VALUES
(880001, 'Lian Goldenmane', 'Stable Master', 9821, 80, 80, 2, 35, 4194305, 2000, 2000, 1, 2, 7, 5, 2, 'npc_stable_master'),
(880002, 'Po Fullbasket', 'Pet Food', 0, 80, 80, 2, 35, 128, 2000, 2000, 1, 2, 7, 5, 2, ''),
(880003, 'Tam Quickwhistle', 'Pet Trainer', 4783, 80, 80, 2, 35, 1, 2000, 2000, 1, 2, 7, 5, 2, 'npc_pet_trainer');

-- The training dummies: they take no damage and do not fight back
DELETE FROM `creature_template` WHERE `entry` IN (880021, 880022, 880023, 880024, 880025);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `HealthModifier`, `CreatureImmunitiesId`,
  `flags_extra`, `ScriptName`) VALUES
(880021, 'Training Dummy', 'Level 80', 80, 80, 2, 7, 0, 2000, 2000, 1, 131072, 9, 10, -26, 1074003968, 'npc_training_dummy'),
(880022, 'Training Dummy', 'Level 130', 130, 130, 2, 7, 0, 2000, 2000, 1, 131072, 9, 10, -26, 1074003968, 'npc_training_dummy'),
(880023, 'Training Dummy', 'Level 180', 180, 180, 2, 7, 0, 2000, 2000, 1, 131072, 9, 10, -26, 1074003968, 'npc_training_dummy'),
(880024, 'Training Dummy', 'Level 230', 230, 230, 2, 7, 0, 2000, 2000, 1, 131072, 9, 10, -26, 1074003968, 'npc_training_dummy'),
(880025, 'Training Dummy', 'Level 255', 255, 255, 2, 7, 0, 2000, 2000, 1, 131072, 9, 10, -26, 1074003968, 'npc_training_dummy');

-- The beasts: nobody can tame or attack them
DELETE FROM `creature_template` WHERE `entry` = 880010;
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `type`, `AIName`, `MovementType`, `flags_extra`)
  VALUES
(880010, 'Refuge Beast', 'Thunderpaw Refuge', 80, 80, 2, 35, 0, 2000, 2000, 1, 770, 1, 'SmartAI', 1, 2);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (880001, 880002, 880003, 880021, 880022, 880023, 880024, 880025);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(880001, 0, 44905, 1, 1),
(880002, 0, 42606, 1, 1),
(880003, 0, 44886, 1, 1),
(880021, 0, 42178, 1, 1),
(880022, 0, 42178, 1, 1),
(880023, 0, 42178, 1, 1),
(880024, 0, 42178, 1, 1),
(880025, 0, 42178, 1, 1);

-- Pet food: a cheap and a good one of each kind
DELETE FROM `npc_vendor` WHERE `entry` = 880002 AND `slot` < 12;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`) VALUES
(880002, 0, 117, 0, 0, 0), -- meat
(880002, 1, 787, 0, 0, 0), -- fish
(880002, 2, 2070, 0, 0, 0), -- cheese
(880002, 3, 4540, 0, 0, 0), -- bread
(880002, 4, 4604, 0, 0, 0), -- fungus
(880002, 5, 4536, 0, 0, 0), -- fruit
(880002, 6, 35953, 0, 0, 0), -- meat
(880002, 7, 35951, 0, 0, 0), -- fish
(880002, 8, 35952, 0, 0, 0), -- cheese
(880002, 9, 35950, 0, 0, 0), -- bread
(880002, 10, 35947, 0, 0, 0), -- fungus
(880002, 11, 35948, 0, 0, 0); -- fruit

DELETE FROM `creature` WHERE `guid` BETWEEN 9050001 AND 9050016 AND `id` IN (880001, 880002, 880003, 880010, 880021, 880022, 880023, 880024, 880025);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `MovementType`, `Comment`) VALUES
(9050001, 880001, 745, 5019, 5060, 1, 1, 2226, -974, 450.771, 4.105, 60, 0, 1, 0, 'Thunderpaw Refuge: Stable Master'),
(9050002, 880002, 745, 5019, 5060, 1, 1, 2225, -983, 450.771, 3.986, 60, 0, 1, 0, 'Thunderpaw Refuge: Pet Food'),
(9050003, 880003, 745, 5019, 5060, 1, 1, 2220.5, -991.5, 450.771, 3.901, 60, 0, 1, 0, 'Thunderpaw Refuge: Pet Trainer'),
(9050004, 880021, 745, 5019, 5060, 1, 1, 2195.5, -1033.5, 450.771, 1.341, 60, 0, 1, 0, 'Thunderpaw Refuge: training dummy, level 80'),
(9050005, 880022, 745, 5019, 5060, 1, 1, 2198, -1040, 450.771, 1.471, 60, 0, 1, 0, 'Thunderpaw Refuge: training dummy, level 130'),
(9050006, 880023, 745, 5019, 5060, 1, 1, 2204, -1043.5, 450.771, 1.66, 60, 0, 1, 0, 'Thunderpaw Refuge: training dummy, level 180'),
(9050007, 880024, 745, 5019, 5060, 1, 1, 2211, -1044, 450.771, 1.857, 60, 0, 1, 0, 'Thunderpaw Refuge: training dummy, level 230'),
(9050008, 880025, 745, 5019, 5060, 1, 1, 2217, -1042, 450.771, 2.034, 60, 0, 1, 0, 'Thunderpaw Refuge: training dummy, level 255'),
(9050009, 880010, 745, 5019, 5060, 1, 1, 2206, -974, 450.771, 0.0, 60, 8, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050010, 880010, 745, 5019, 5060, 1, 1, 2198, -982, 450.771, 0.7, 60, 8, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050011, 880010, 745, 5019, 5060, 1, 1, 2210, -984, 450.771, 1.4, 60, 8, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050012, 880010, 745, 5019, 5060, 1, 1, 2196, -993, 450.771, 2.1, 60, 7, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050013, 880010, 745, 5019, 5060, 1, 1, 2206, -997, 450.771, 2.8, 60, 8, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050014, 880010, 745, 5019, 5060, 1, 1, 2191, -1003, 450.771, 3.5, 60, 6, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050015, 880010, 745, 5019, 5060, 1, 1, 2202, -1010, 450.771, 4.2, 60, 8, 1, 1, 'Thunderpaw Refuge: wandering beast'),
(9050016, 880010, 745, 5019, 5060, 1, 1, 2200, -1021, 450.771, 4.9, 60, 7, 1, 1, 'Thunderpaw Refuge: wandering beast');

-- One more line in the menu of the Teleporter, under "Cities and hubs"
DELETE FROM `dc_teleporter` WHERE `id` = 2190;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`,
  `x`, `y`, `z`, `o`) VALUES
(2190, 2001, 2, -1, 0, NULL, 2, 'Jade Forest, pet area', 745, 2219.01, -1012.81, 452.676, 3.356);
