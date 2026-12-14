-- DarkChaos professions phase 8.4j: undo (generated with the forward files; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item templates stay: nothing references
-- them after this file.

-- procs: proc rows and custom attributes gone
DELETE FROM `spell_proc` WHERE `SpellId` IN (188027, 188028, 247625, 251316, 269853, 300714, 362510, 362512, 362514, 362516);
DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (265514);

-- products: spells, stacking rows, feast objects and loot gone (item and object templates stay)
DELETE FROM `spell_dbc` WHERE `ID` IN (156432, 188027, 188028, 188030, 188091, 193397, 201349, 201670, 221409, 230058, 230059, 233150, 247625, 251316, 252258, 252753, 265514, 269853, 271292, 286124, 286351, 295402, 300714, 300717, 362510, 362511, 362512, 362513, 362514, 362515, 362516);
DELETE FROM `spell_group` WHERE `spell_id` IN (362512, 362513, 362514, 362515, 362516);
DELETE FROM `spell_script_names` WHERE `spell_id` IN (221409);
DELETE FROM `item_dbc` WHERE `ID` IN (109221, 127843, 127844, 127846, 133576, 133577, 136653, 142334, 151608, 152559, 152560, 152561, 165755, 169280, 169299, 169300);

DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (8134042, 8464028, 8464029, 8967554, 9385154, 9385239, 9385259, 9387609, 9387641, 9387649, 9686569, 10057564, 10057566, 10057567, 10443145);
DELETE FROM `npc_vendor` WHERE `entry` = 360015 AND `item` IN (112042, 127907, 127908, 127910, 151657);
DELETE FROM `npc_vendor` WHERE `entry` = 360016 AND `item` IN (133827, 133828, 142331, 170075);
-- recipes: spells, skill rows, trainer rows and vendor rows gone
DELETE FROM `trainer_spell` WHERE `SpellId` IN (221690, 252337, 252341, 252344, 286381, 362517, 362518);
DELETE FROM `spell_dbc` WHERE `ID` IN (156581, 188325, 188328, 188334, 201513, 201514, 221690, 230046, 247619, 252337, 252341, 252344, 286381, 362517, 362518, 362519);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (64312, 64313, 64314, 64315, 64316, 64317, 64318, 64319, 64320, 64321, 64322, 64323, 64324, 64325, 64326, 64327);

DELETE FROM `item_dbc` WHERE `ID` IN (112042, 127907, 127908, 127910, 133827, 133828, 142331, 151657, 170075);
