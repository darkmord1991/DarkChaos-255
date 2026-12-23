-- Scarlet Monastery of Pandaria: the two quest items of 08_quests.sql get the material of their Item.dbc row (1).
-- The core corrects it while loading, but writes an error line for each at every start. Undo: 09_item_material_revert.sql
UPDATE `item_template` SET `Material` = 1 WHERE `entry` IN (87282,87388) AND `Material` = 0;
