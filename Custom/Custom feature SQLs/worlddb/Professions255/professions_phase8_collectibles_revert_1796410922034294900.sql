-- DarkChaos professions phase 8.4g: undo (generated with the forward files; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item templates stay: nothing sells or makes
-- them after this file.

-- products: spells, stacking rows, feast objects and loot gone (item and object templates stay)
DELETE FROM `spell_dbc` WHERE `ID` IN (156132, 230048);
DELETE FROM `item_dbc` WHERE `ID` IN (109183, 142332);

-- collection: the collectibles back on the Skeletal vendors with their vendor sources, the ATV
-- parts without a use spell, the toy's row gone
DELETE FROM `npc_vendor` WHERE `item` IN (301647, 302058, 302119, 302399, 302401, 302406) AND `entry` IN (3461020, 3461229);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(3461020, 1068, 301647, 0, 0, 0, 0),
(3461229, 477, 302058, 0, 0, 0, 0),
(3461229, 538, 302119, 0, 0, 0, 0),
(3461229, 818, 302399, 0, 0, 0, 0),
(3461229, 820, 302401, 0, 0, 0, 0),
(3461229, 825, 302406, 0, 0, 0, 0);
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = -1, `spellcategory_1` = 0, `spellcategorycooldown_1` = -1 WHERE `entry` = 158886;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = -1, `spellcategory_1` = 0, `spellcategorycooldown_1` = -1 WHERE `entry` = 158887;
DELETE FROM `spell_dbc` WHERE `ID` = 265935;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 301977;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302058;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302119;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302399;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302401;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302406;
DELETE FROM `dc_toy_definitions` WHERE `item_id` = 109183;

DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (8132911, 8133867);
DELETE FROM `npc_vendor` WHERE `entry` = 360021 AND `item` IN (142333, 142335);
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (119329);
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (118481, 118484, 165844);
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (128621, 128622);
-- recipes: spells, skill rows, trainer rows and vendor rows gone
DELETE FROM `spell_dbc` WHERE `ID` IN (162206, 162209, 177169, 191074, 191075, 230047, 286478);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (64100, 64101, 64102, 64103, 64104, 64105, 64106);

DELETE FROM `item_dbc` WHERE `ID` IN (118481, 118484, 119329, 128621, 128622, 142333, 165844);
