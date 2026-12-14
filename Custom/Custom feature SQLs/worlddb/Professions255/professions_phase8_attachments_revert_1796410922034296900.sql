-- DarkChaos professions phase 8.4i: undo (generated with the forward files; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item templates stay: nothing references
-- them after this file.

-- enchants: spells, enchants and proc rows gone
DELETE FROM `spell_dbc` WHERE `ID` IN (156052, 156055, 156059, 156060, 255974, 264876, 264878, 264957, 264958, 265090, 265092, 265094, 265096, 269120, 269186, 269558, 269559);
DELETE FROM `spellitemenchantment_dbc` WHERE `ID` IN (5275, 5276, 5952, 5953, 5955, 5956, 5957, 5958, 5967, 6088, 6089);
DELETE FROM `spell_proc` WHERE `SpellId` IN (156052, 156059, 264876, 264958, 265090, 265094);

-- products: spells, stacking rows, feast objects and loot gone (item and object templates stay)
DELETE FROM `spell_dbc` WHERE `ID` IN (156050, 156061, 173260, 264762, 264877, 264959, 265095);
DELETE FROM `item_dbc` WHERE `ID` IN (109120, 109122, 118006, 158203, 158212, 158327, 158377);

DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (10115310, 10115313, 10115315, 10115319);
DELETE FROM `npc_vendor` WHERE `entry` = 360022 AND `item` IN (118477, 118478);
-- recipes: spells, skill rows, trainer rows and vendor rows gone
DELETE FROM `trainer_spell` WHERE `SpellId` IN (173309, 255936, 255940, 264960, 264964, 265097, 265100, 269123, 279183, 279184);
DELETE FROM `spell_dbc` WHERE `ID` IN (162202, 162203, 173309, 255936, 255940, 264960, 264964, 265097, 265100, 269123, 279183, 279184);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (64300, 64301, 64302, 64303, 64304, 64305, 64306, 64307, 64308, 64309, 64310, 64311);

DELETE FROM `item_dbc` WHERE `ID` IN (118477, 118478);
