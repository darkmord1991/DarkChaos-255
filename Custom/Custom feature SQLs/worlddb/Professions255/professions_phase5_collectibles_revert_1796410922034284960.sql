-- DarkChaos professions phase 5.10: undo (generated with the forward file; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item templates stay: nothing sells or makes
-- them after this file.

-- the products go back on the Skeletal vendors, with their vendor sources
DELETE FROM `npc_vendor` WHERE `item` IN (300462, 300592, 300593, 300594, 300595, 300596, 301325, 302077, 302366, 302435, 302482, 302556, 302573, 302593, 302598, 351109) AND `entry` IN (3461020, 3461229);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(3461020, 30, 300462, 0, 0, 0, 0),
(3461020, 160, 300592, 0, 0, 0, 0),
(3461020, 161, 300593, 0, 0, 0, 0),
(3461020, 162, 300594, 0, 0, 0, 0),
(3461020, 163, 300595, 0, 0, 0, 0),
(3461020, 164, 300596, 0, 0, 0, 0),
(3461020, 893, 301325, 0, 0, 0, 0),
(3461020, 1211, 302573, 0, 0, 0, 0),
(3461229, 496, 302077, 0, 0, 0, 0),
(3461229, 785, 302366, 0, 0, 0, 0),
(3461229, 854, 302435, 0, 0, 0, 0),
(3461229, 901, 302482, 0, 0, 0, 0),
(3461229, 975, 302556, 0, 0, 0, 0),
(3461229, 995, 302593, 0, 0, 0, 0),
(3461229, 1000, 302598, 0, 0, 0, 0),
(3461229, 1988, 351109, 0, 0, 0, 0);
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300922;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300924;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300925;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300926;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300923;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229,"origin":"ascension"}' WHERE `pet_entry` = 351109;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302077;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 301655;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 302903;
UPDATE `dc_mount_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Stablemaster","npcEntry":3461020}' WHERE `spell_id` = 300792;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302366;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302556;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302482;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302598;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302435;
UPDATE `dc_pet_definitions` SET `source` = '{"type":"vendor","npc":"Skeletal Petkeeper","npcEntry":3461229}' WHERE `pet_entry` = 302593;

-- the Quartermaster's patterns, the recipes, their skill and trainer rows and the Item.dbc rows go;
-- the item templates stay
DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` IN (380131, 380132, 380133, 380134, 380135, 380136, 380137, 380138, 380139, 380140, 380141, 380142, 380143, 380144, 380145, 380146);
DELETE FROM `trainer_spell` WHERE `SpellId` IN (139176);
DELETE FROM `spell_dbc` WHERE `ID` IN (93841, 93843, 120045, 121841, 121842, 121843, 121844, 127007, 127009, 127135, 127138, 127139, 131898, 139176, 139192, 139196, 143714);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (61900, 61901, 61902, 61903, 61904, 61905, 61906, 61907, 61908, 61909, 61910, 61911, 61912, 61913, 61914, 61915, 61916);
DELETE FROM `item_dbc` WHERE `ID` IN (94113, 380131, 380132, 380133, 380134, 380135, 380136, 380137, 380138, 380139, 380140, 380141, 380142, 380143, 380144, 380145, 380146);
