-- Halls of Valor (map 1477): undo of 14_script_rows.sql.

DELETE FROM `gameobject_questender` WHERE `id` = 251991 AND `quest` = 40072;
DELETE FROM `spell_custom_attr` WHERE `spell_id` = 196512;
