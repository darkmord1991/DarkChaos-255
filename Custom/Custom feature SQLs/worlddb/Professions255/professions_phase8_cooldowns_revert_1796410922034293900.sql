-- DarkChaos professions phase 8.4f: undo (generated with the forward files; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item templates stay: nothing references
-- them after this file.

-- products: spells, stacking rows, feast objects and loot gone (item and object templates stay)
DELETE FROM `item_loot_template` WHERE `Entry` IN (137590, 137593, 152578, 152580, 152581, 160322, 165851);
DELETE FROM `item_dbc` WHERE `ID` IN (137590, 137593, 152578, 152580, 152581, 160322, 165851);

DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (8132894, 8132907, 8961617);
DELETE FROM `npc_vendor` WHERE `entry` = 360015 AND `item` IN (151710);
-- recipes: spells, skill rows, trainer rows and vendor rows gone
DELETE FROM `trainer_spell` WHERE `SpellId` IN (213248, 213251, 251305, 251306, 251309, 251310, 251311, 251832, 286547);
DELETE FROM `spell_dbc` WHERE `ID` IN (213248, 213251, 247701, 251305, 251306, 251309, 251310, 251311, 251832, 286547);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (64000, 64001, 64002, 64003, 64004, 64005, 64006, 64007, 64008, 64009);

DELETE FROM `item_dbc` WHERE `ID` IN (151710);
