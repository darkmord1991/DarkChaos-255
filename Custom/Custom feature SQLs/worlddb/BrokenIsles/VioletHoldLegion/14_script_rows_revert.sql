-- Undo of 14_script_rows.sql (Violet Hold, map 1544). None of these rows existed before.

DELETE FROM `creature_queststarter` WHERE `id` = 102278 AND `quest` = 44400;
DELETE FROM `spell_proc` WHERE `SpellId` = 204140;
DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (201354, 202781);
