-- DarkChaos professions phase 3.5 (kits, crafting dailies, zone recipe pools): undo
-- Apply to acore_world, then restart the worldserver. Values are as they were when the forward files were generated.

-- kit: off the Quartermaster, out of dc_profession_kit and the overlays (the item templates stay)
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (380040, 380041, 380042, 380043, 380044, 380045, 380046, 380047, 380048, 380050, 380051, 380052, 380053, 380054, 380055, 380056, 380057, 380058, 380059, 380060, 380061, 380062, 380063, 380064, 380065, 380066, 380067, 380068, 380069, 380070, 380071, 380072, 380073);
DELETE FROM `dc_profession_kit` WHERE `item` IN (380040, 380041, 380042, 380043, 380044, 380045, 380046, 380047, 380048, 380050, 380051, 380052, 380053, 380054, 380055, 380056, 380057, 380058, 380059, 380060, 380061, 380062, 380063, 380064, 380065, 380066, 380067, 380068, 380069, 380070, 380071, 380072, 380073);
DELETE FROM `item_dbc` WHERE `ID` IN (380040, 380041, 380042, 380043, 380044, 380045, 380046, 380047, 380048, 380050, 380051, 380052, 380053, 380054, 380055, 380056, 380057, 380058, 380059, 380060, 380061, 380062, 380063, 380064, 380065, 380066, 380067, 380068, 380069, 380070, 380071, 380072, 380073);
DELETE FROM `itemextendedcost_dbc` WHERE `ID` IN (14114, 14115, 14116, 14117, 14118);

-- dailies: off the trainers and out of the pools (the quest templates stay, unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 302027 AND 302089;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 302027 AND 302089;
DELETE FROM `pool_quest` WHERE `entry` BETWEEN 302027 AND 302089;
DELETE FROM `pool_template` WHERE `entry` BETWEEN 302009 AND 302029;
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (95001, 95003, 95006, 95007, 95012, 95013, 95014);

-- pools: off the creatures, the references go, the recipes back on their vendors
DELETE FROM `creature_loot_template` WHERE `Reference` IN (752250, 752251, 752252, 752253, 752254, 752255, 752256);
DELETE FROM `reference_loot_template` WHERE `Entry` IN (752250, 752251, 752252, 752253, 752254, 752255, 752256);
DELETE FROM `npc_vendor` WHERE `entry` IN (360002, 360003) AND `item` IN (52363, 52364, 52365, 52366, 52367, 52368, 52369, 52370, 52371, 52372, 52373, 52374, 52375, 52378, 52379, 52382, 52383, 52385, 52386, 68787, 68788, 68789, 69820);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360002, 0, 52363, 0, 0, 0, 0),
(360002, 1, 52364, 0, 0, 0, 0),
(360002, 2, 52365, 0, 0, 0, 0),
(360002, 3, 52366, 0, 0, 0, 0),
(360002, 4, 52367, 0, 0, 0, 0),
(360002, 5, 52368, 0, 0, 0, 0),
(360002, 6, 52369, 0, 0, 0, 0),
(360002, 7, 52370, 0, 0, 0, 0),
(360002, 8, 52371, 0, 0, 0, 0),
(360002, 9, 52372, 0, 0, 0, 0),
(360002, 10, 52373, 0, 0, 0, 0),
(360002, 11, 52374, 0, 0, 0, 0),
(360002, 12, 52375, 0, 0, 0, 0),
(360002, 13, 52378, 0, 0, 0, 0),
(360002, 14, 52379, 0, 0, 0, 0),
(360002, 15, 52382, 0, 0, 0, 0),
(360002, 16, 52383, 0, 0, 0, 0),
(360002, 17, 52385, 0, 0, 0, 0),
(360002, 18, 52386, 0, 0, 0, 0),
(360002, 19, 69820, 0, 0, 0, 0),
(360003, 1, 68787, 0, 0, 0, 0),
(360003, 2, 68788, 0, 0, 0, 0),
(360003, 3, 68789, 0, 0, 0, 0);
