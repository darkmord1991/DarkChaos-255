-- DarkChaos professions phase 5.5: undo (generated with the forward file; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item templates stay: nothing references
-- them after this file.

-- recipe items: off the vendors (the item templates stay)
DELETE FROM `npc_vendor` WHERE `entry` = 360007 AND `item` IN (84149);
DELETE FROM `npc_vendor` WHERE `entry` = 360012 AND `item` IN (95467, 95468);
-- recipes: spells, skill rows and trainer rows gone
DELETE FROM `trainer_spell` WHERE `SpellId` IN (112996);
DELETE FROM `spell_dbc` WHERE `ID` IN (112996, 114780, 140040, 140041);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (61800, 61801, 61802, 61803);
DELETE FROM `item_dbc` WHERE `ID` IN (84149, 95467, 95468);
