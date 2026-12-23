-- Pandaria, patch 5.1 landfall: takes back 10_templates.sql

DELETE FROM `creature_template` WHERE `entry` IN (67281,67283,67284,67285,67296,67297,67304,67317,67330,67334,67337,67344,67346,67357,67359,67362,67369,67371,67386,67395,67399,67402,67423,67425,67427,67429,67435,67441,67461,67505,67535,67536,67537,67541,67544,67545,67547,67554,67562,67566,67598,67602,67608,67618,67626,67627,67628,67630,67631,67636,67637,67638,67639,67641,67646,67671,67689,67713,67715,67717,67721,67722,67725,67726,67730,67731,67741,67742,67743,67744,67756,67759,67765,67767,67775,67776,67785,67786,67801,67812,67822,67826,67847,67848,67861,67865,67869,67870,67871,67880,67885,67895,67897,67905,67909,67913,67939,67940,67967,68009,68010,68011,68013,68014,68015,68028,68070,68073,68074,68094,68095,68110,68111,68114,68126,68169,68170,68226,68272,68275,68277,68308,68310,68311,68317,68318,68319,68320,68321,68322,68653,68681,68700,68741,68784,68785,68786,68837,68908,69056,69059,69060,69088);

DELETE FROM `creature_template` WHERE `entry` IN (67493,67555,67557,67758,2267965);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(67493,0,0,0,0,0,'Siege-o-Matic 4000',NULL,NULL,0,207,209,2,84,0,1,1.14286,1,1,20,0,0,0.555,2000,2000,1,1,1,0,2048,0,0,9,1048576,0,0,0,0,0,8360,15048,'',0,1,0.2197,1,1,1,0,219,1,0,0,'',18414),
(67555,0,0,0,0,0,'Ancient Bloodcrown Crane',NULL,NULL,0,209,209,2,14,0,1,1.14286,1,1,20,1,0,1.3891,2000,2000,1,1,1,0,2048,0,0,1,2359496,67555,0,0,0,0,0,0,'SmartAI',1,1,12.1698,1,1,1,0,0,1,0,0,'',18414),
(67557,0,0,0,0,0,'Colossal Viseclaw',NULL,NULL,0,209,209,2,14,0,1,1.14286,1,1,20,1,0,1.3891,2000,2000,1,1,1,0,2048,0,0,1,2359496,67557,0,0,0,0,0,0,'SmartAI',1,1,12.1698,1,1,1,0,76,1,0,0,'',18414),
(67758,0,0,0,0,0,'Shale Skitterers',NULL,NULL,0,204,206,2,7,0,1,1.14286,1,1,20,0,0,0.554,2000,2000,1,1,1,0,2048,0,55,1,65537,0,0,0,0,0,0,0,'',1,1,0.2197,1,1,1,0,0,1,0,0,'',18414),
(2267965,0,0,0,67965,0,'Stormwind Royal Guard',NULL,NULL,0,209,209,2,11,0,1,1.14286,1,1,20,1,0,1.3891,2000,2000,1,1,1,0,2048,0,0,7,0,0,0,0,0,0,52250,94050,'',1,1,2.9304,1,1,1,0,0,1,0,0,'',18414);

UPDATE `creature_template` SET `minlevel` = 204, `maxlevel` = 206, `DamageModifier` = 0.831, `unit_flags` = 0, `mingold` = 20600, `maxgold` = 37080, `HealthModifier` = 0.9154 WHERE `entry` = 67354;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `npcflag` = 130, `DamageModifier` = 0.8335, `mingold` = 0, `maxgold` = 0, `HealthModifier` = 1.4198 WHERE `entry` = 67373;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 1.3891, `mingold` = 52250, `maxgold` = 94050, `HealthModifier` = 2.9304 WHERE `entry` = 67444;
UPDATE `creature_template` SET `minlevel` = 204, `maxlevel` = 206, `DamageModifier` = 0.831, `mingold` = 20600, `maxgold` = 37080, `HealthModifier` = 0.9154 WHERE `entry` = 67528;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `faction` = 14, `npcflag` = 0, `DamageModifier` = 0.8325, `lootid` = 67534, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 67534;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `DamageModifier` = 0.8335, `HealthModifier` = 0.9157 WHERE `entry` = 67542;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `faction` = 14, `npcflag` = 0, `DamageModifier` = 0.8325, `unit_flags` = 0, `lootid` = 67546, `mingold` = 20900, `maxgold` = 37620, `AIName` = '', `HealthModifier` = 0.9156, `flags_extra` = 0 WHERE `entry` = 67546;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 67563;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 67564;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 67873;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `faction` = 14, `DamageModifier` = 0.8325, `lootid` = 67907, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 67907;
UPDATE `creature_template` SET `minlevel` = 204, `maxlevel` = 206, `DamageModifier` = 0.831, `unit_flags` = 0, `mingold` = 20600, `maxgold` = 37080, `AIName` = '', `HealthModifier` = 0.9154 WHERE `entry` = 67929;
UPDATE `creature_template` SET `minlevel` = 204, `maxlevel` = 206, `DamageModifier` = 0.831, `unit_flags` = 0, `mingold` = 20600, `maxgold` = 37080, `HealthModifier` = 0.9154 WHERE `entry` = 67971;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 162.243 WHERE `entry` = 67976;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `DamageModifier` = 1.3891, `mingold` = 52250, `maxgold` = 94050, `HealthModifier` = 2.9304 WHERE `entry` = 67979;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 67988;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `faction` = 14, `DamageModifier` = 0.8325, `unit_flags` = 0, `lootid` = 68012, `mingold` = 20900, `maxgold` = 37620, `AIName` = '', `HealthModifier` = 0.9156 WHERE `entry` = 68012;
UPDATE `creature_template` SET `minlevel` = 204, `maxlevel` = 206, `faction` = 14, `unit_flags` = 0, `lootid` = 0, `flags_extra` = 0 WHERE `entry` = 68061;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 68166;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `npcflag` = 0, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 68182;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 68198;
UPDATE `creature_template` SET `minlevel` = 209, `maxlevel` = 209, `DamageModifier` = 0.8148, `HealthModifier` = 0.9157 WHERE `entry` = 68274;
UPDATE `creature_template` SET `minlevel` = 204, `maxlevel` = 206, `DamageModifier` = 0.831, `mingold` = 20600, `maxgold` = 37080, `HealthModifier` = 0.9154 WHERE `entry` = 68285;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `AIName` = 'SmartAI', `HealthModifier` = 0.9156 WHERE `entry` = 68705;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 68718;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `HealthModifier` = 0.9156 WHERE `entry` = 68902;
UPDATE `creature_template` SET `minlevel` = 207, `maxlevel` = 209, `DamageModifier` = 0.8325, `unit_flags` = 0, `mingold` = 20900, `maxgold` = 37620, `HealthModifier` = 0.9156 WHERE `entry` = 69029;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (67281,67283,67284,67285,67296,67297,67304,67317,67330,67334,67337,67344,67346,67357,67359,67362,67369,67371,67386,67395,67399,67402,67423,67425,67427,67429,67435,67441,67461,67493,67505,67535,67536,67537,67541,67544,67545,67547,67554,67555,67557,67562,67566,67598,67602,67608,67618,67626,67627,67628,67630,67631,67636,67637,67638,67639,67641,67646,67671,67689,67713,67715,67717,67721,67722,67725,67726,67730,67731,67741,67742,67743,67744,67756,67758,67759,67765,67767,67775,67776,67785,67786,67801,67812,67822,67826,67847,67848,67861,67865,67869,67870,67871,67880,67885,67895,67897,67905,67909,67913,67939,67940,67967,68009,68010,68011,68013,68014,68015,68028,68070,68073,68074,68094,68095,68110,68111,68114,68126,68169,68170,68226,68272,68275,68277,68308,68310,68311,68317,68318,68319,68320,68321,68322,68653,68681,68700,68741,68784,68785,68786,68837,68908,69056,69059,69060,69088,2267965);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(67493,0,28830,1,1,18414),
(67555,0,43243,1,1,18414),
(67557,0,46242,1,1,18414),
(67758,0,45571,1,1,18414),
(2267965,0,34004,1,3,18414),
(2267965,1,34005,1,1,18414);

DELETE FROM `creature_template_addon` WHERE `entry` IN (67281,67283,67284,67285,67296,67297,67304,67317,67330,67334,67337,67344,67346,67357,67359,67362,67369,67371,67386,67395,67399,67402,67423,67427,67429,67435,67441,67461,67535,67536,67537,67541,67545,67562,67598,67602,67608,67618,67627,67628,67630,67631,67636,67637,67638,67646,67671,67689,67713,67715,67717,67722,67741,67756,67759,67765,67767,67775,67776,67785,67786,67801,67812,67826,67847,67848,67861,67865,67869,67870,67871,67880,67885,67895,67897,67939,67940,67967,68009,68010,68013,68014,68015,68070,68073,68074,68094,68110,68114,68126,68169,68170,68226,68277,68308,68310,68311,68317,68318,68319,68320,68321,68322,68681,68700,68741,68784,68785,68786,68837,68908,69056,69059,69060,69088);

DELETE FROM `creature_template_addon` WHERE `entry` IN (67493,67555,67557,67758);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(67493,0,0,50331648,1,0,0,NULL),
(67555,0,0,0,1,0,0,NULL),
(67557,0,0,0,1,0,0,NULL),
(67758,0,0,0,1,0,0,NULL);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (67281,67283,67284,67296,67297,67317,67334,67337,67344,67357,67359,67362,67369,67399,67423,67425,67435,67441,67461,67544,67545,67598,67608,67636,67646,67689,67713,67715,67717,67721,67741,67765,67775,67776,67785,67786,67801,67822,67848,67865,67880,67885,67897,67905,67913,67939,67967,68013,68015,68028,68095,68110,68111,68169,68170,68275,68317,68321,68322,68681,68700,68837);

DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (67555,67557,2267965);
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(67555,1,0,0,0,NULL,NULL,NULL),
(67557,1,0,0,0,NULL,NULL,NULL),
(2267965,1,0,0,0,NULL,NULL,NULL);

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (67425,67636,67646,67822);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (67281,67283,67284,67296,67297,67304,67317,67330,67334,67337,67346,67357,67362,67369,67399,67423,67427,67429,67441,67461,67598,67627,67636,67637,67638,67646,67689,67765,67767,67775,67776,67786,67801,67812,67826,67847,67848,67869,67870,67871,67880,67939,68009,68014,68074,68126,68308,68310,68311,68318,68319,68321,68322,69056,69059,69060,69088);

DELETE FROM `gameobject_template` WHERE `entry` IN (216100,216101,216102,216103,216105,216106,216114,216120,216121,216126,216128,216129,216134,216136,216137,216141,216142,216147,216148,216149,216150,216177,216178,216229,216239,216247,216248,216249,216250,216251,216252,216254,216255,216265,216274,216288,216291,216322,216323,216354,216355,216356,216357,216358,216359,216465,216491,216609,216751,216781,216885);

UPDATE `gameobject_template` SET `Data8` = 0 WHERE `entry` = 216176;
UPDATE `gameobject_template` SET `Data1` = 0, `Data5` = 0, `Data10` = 133552, `AIName` = '' WHERE `entry` = 216231;
UPDATE `gameobject_template` SET `Data8` = 0 WHERE `entry` = 216314;
UPDATE `gameobject_template` SET `Data0` = 134562, `AIName` = '' WHERE `entry` = 216492;

DELETE FROM `gameobject_template_addon` WHERE `entry` IN (216147,216148,216149,216178,216229,216247,216248,216249,216250,216251,216252,216274,216288,216291,216322,216323,216354,216355,216356,216357,216358,216359,216491,216609,216781,216885);
