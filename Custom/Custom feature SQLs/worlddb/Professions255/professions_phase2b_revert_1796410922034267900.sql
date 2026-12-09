-- DarkChaos professions phase 2 (token, Quartermaster, dailies, zone materials, kit, Inscription trainers): undo
-- Apply to acore_world, then restart the worldserver. Values are as they were when the forward files were generated.

-- signature: loot rows, conditions and the dc_professions.cpp tables' rows
-- items: overlay rows (the item templates stay; nothing sells or drops them after this file)
DELETE FROM `item_dbc` WHERE `ID` IN (380000, 380010, 380011, 380012, 380013, 380014, 380015, 380016, 380017, 380018, 380030, 380031, 380032, 380033, 380034);
DELETE FROM `currencytypes_dbc` WHERE `ID` = 398;
DELETE FROM `itemextendedcost_dbc` WHERE `ID` IN (14110, 14111, 14112, 14113);

-- vendor: the Quartermaster's spawn and goods go; the goods get their old price back
DELETE FROM `creature` WHERE `id` = 360000 AND `guid` = 9010500;
DELETE FROM `npc_vendor` WHERE `entry` = 360000;
UPDATE `item_template` SET `BuyCount` = 1, `BuyPrice` = 3500 WHERE `entry` = 52325; -- Volatile Fire
UPDATE `item_template` SET `BuyCount` = 1, `BuyPrice` = 3500 WHERE `entry` = 52326; -- Volatile Water
UPDATE `item_template` SET `BuyCount` = 1, `BuyPrice` = 3500 WHERE `entry` = 52327; -- Volatile Earth
UPDATE `item_template` SET `BuyCount` = 1, `BuyPrice` = 3500 WHERE `entry` = 52328; -- Volatile Air
UPDATE `item_template` SET `BuyCount` = 1, `BuyPrice` = 3500 WHERE `entry` = 52329; -- Volatile Life

-- dailies: off the trainers and out of the pools (the quest templates stay, unreachable)
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 302000 AND 302026;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 302000 AND 302026;
DELETE FROM `pool_quest` WHERE `entry` BETWEEN 302000 AND 302026;
DELETE FROM `pool_template` WHERE `entry` BETWEEN 302000 AND 302008;
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~2 WHERE `entry` IN (95005, 95009, 95010);

DELETE FROM `creature_loot_template` WHERE `Item` = 380030 AND `Entry` IN (3606118, 3606648, 3606649, 3606650, 3606651, 3608660, 3613896, 3702172, 3702175, 3702184, 3702186, 3702192, 3707015, 3707016, 3707017);
DELETE FROM `creature_loot_template` WHERE `Item` = 380031 AND `Entry` IN (3603773, 3610641, 3612037, 3703792, 3710559, 3710639, 3710644);
DELETE FROM `creature_loot_template` WHERE `Item` = 380032 AND `Entry` IN (3707104, 3707137, 3714339, 3714340, 3714342, 3714343, 3714344, 3714345);
DELETE FROM `creature_loot_template` WHERE `Item` = 380033 AND `Entry` IN (3710196, 3710197, 3710198, 3710199, 3710200, 3710202);
DELETE FROM `creature_loot_template` WHERE `Item` = 380034 AND `Entry` IN (3638896, 3639348, 3639726, 3640147, 3640340, 3640464, 3640573, 3640814, 3640845, 3640998, 3641255, 3641614, 3641634, 3650055, 3652552, 3652863, 3653055, 3653249, 3653308, 3653310, 3653366, 3653470, 3653476, 3653479, 3653759, 3653771, 3653834, 3653864);
DELETE FROM `creature_loot_template` WHERE `Item` = 380034 AND `Entry` IN (3650053, 3650056, 3650057, 3650058, 3654318, 3654320, 3654322);
DELETE FROM `fishing_loot_template` WHERE `Item` = 380030 AND `Entry` IN (4929, 4930);
DELETE FROM `gameobject_loot_template` WHERE `Item` = 380031 AND `Entry` IN (360010, 360011);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceGroup` IN (360010, 360011) AND `SourceEntry` = 380031;
DELETE FROM `gameobject_loot_template` WHERE `Item` = 380032 AND `Entry` IN (360001, 360002, 360003);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceGroup` IN (360001, 360002, 360003) AND `SourceEntry` = 380032;
DELETE FROM `skinning_loot_template` WHERE `Item` = 380033 AND `Entry` IN (360001, 360002, 360003);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 11 AND `SourceGroup` IN (360001, 360002, 360003) AND `SourceEntry` = 380033;
DELETE FROM `dc_profession_kit` WHERE `item` IN (380010, 380011, 380012, 380013, 380014, 380015, 380016, 380017, 380018);
DELETE FROM `dc_profession_zone_material` WHERE `zone` IN (4923, 4925, 4926, 4927, 4929, 4930, 4931);

-- trainers: the map 750 Inscription trainers go
DELETE FROM `creature` WHERE `id` = 95006 AND `guid` IN (9010501, 9010502);
