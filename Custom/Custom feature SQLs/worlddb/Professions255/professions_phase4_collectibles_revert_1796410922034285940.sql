-- DarkChaos professions phase 4.4e: undo (generated with the forward file; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item and creature templates stay: nothing
-- sells or makes them after this file.

-- the products go back on the Skeletal vendors, with their vendor sources
DELETE FROM `npc_vendor` WHERE `item` IN (300460, 302186) AND `entry` IN (3461020, 3461229);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(3461020, 28, 300460, 0, 0, 0, 0),
(3461229, 605, 302186, 0, 0, 0, 0);
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300790;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302186;

-- the De-Weaponized Mechanical Companion leaves the collection
DELETE FROM `dc_pet_definitions` WHERE `pet_entry` = 60216;
DELETE FROM `dc_collection_definitions` WHERE `collection_type` = 2 AND `entry_id` = 60216;

-- the Quartermaster's goods, the spells, their skill and trainer rows and the Item.dbc rows go;
-- the item and creature templates stay
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (65892, 65893, 380155, 380156, 380157);
DELETE FROM `trainer_spell` WHERE `SpellId` IN (80486, 84411);
DELETE FROM `spell_dbc` WHERE `ID` IN (80486, 82173, 84411, 84412, 84413, 93328);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (61950, 61951, 61952, 61953, 61954, 61955);
DELETE FROM `item_dbc` WHERE `ID` IN (56850, 60216, 60223, 65892, 65893, 380155, 380156, 380157);
DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (75175, 75974, 77180);
