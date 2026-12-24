-- Undo of 14_script_rows.sql (Neltharion's Lair, map 1458). None of these rows existed before.

DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 128765;
DELETE FROM `gameobject_questender` WHERE `id` = 250548 AND `quest` = 39781;
DELETE FROM `spell_proc` WHERE `SpellId` = 187714;
