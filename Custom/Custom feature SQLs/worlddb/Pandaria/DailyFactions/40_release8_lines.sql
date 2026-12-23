-- Pandaria: two harmless error lines that release 8 writes at every start. Undo: 40_release8_lines_revert.sql
-- Item 86532 gets the material of its Item.dbc row (the core corrects it while loading); quest 31705 has no start item, so no count either.
UPDATE `item_template` SET `Material` = 4 WHERE `entry` = 86532 AND `Material` = 8;
UPDATE `quest_template_addon` SET `ProvidedItemCount` = 0 WHERE `ID` = 31705 AND `ProvidedItemCount` = 1;
