-- Neltharion's Lair (map 1458): rows that belong to the scripts and that no importer writes. Hand-written.
-- Needs 02_templates.sql and 03_items.sql, and Highmountain's 05_quests.sql (quest 39781). Undo: 14_script_rows_revert.sql.

-- Brittle (187714) of Rokmora: every hit breaks off a skitter; one in five seconds at most, or a group of five drowns in them.
DELETE FROM `spell_proc` WHERE `SpellId` = 187714;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(187714,0,0,0,0,0,0,0,0,0,0,0,0,0,5000,0);

-- Neltharion's Lair: Death to the Underking (39781): the Hammer of Khaz'goroth ends the quest; Dargrul drops the quest's hammer.
DELETE FROM `gameobject_questender` WHERE `id` = 250548 AND `quest` = 39781;
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(250548,39781);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 128765;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(91007,128765,0,100,1,1,0,1,1,'Dargrul - Hammer of Khaz''goroth (quest 39781)');
