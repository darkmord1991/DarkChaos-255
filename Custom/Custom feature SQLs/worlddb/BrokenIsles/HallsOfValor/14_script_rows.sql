-- Halls of Valor (map 1477): rows that belong to the scripts and that no importer writes. Hand-written.
-- Needs 01_spell_dbc.sql or its stand-in 05_spell_dbc.sql, 02_templates.sql, and Stormheim's 05_quests.sql (quest 40072).
-- Undo: 14_script_rows_revert.sql.

-- Claw Frenzy (196512) of Fenryr: everybody in front of him shares the blow. The flag stands in a column that 3.3.5 keeps here.
DELETE FROM `spell_custom_attr` WHERE `spell_id` = 196512;
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(196512,8);

-- Halls of Valor: Securing the Aegis (40072): the Aegis on its pedestal behind Odyn ends the quest.
DELETE FROM `gameobject_questender` WHERE `id` = 251991 AND `quest` = 40072;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(251991,40072);
