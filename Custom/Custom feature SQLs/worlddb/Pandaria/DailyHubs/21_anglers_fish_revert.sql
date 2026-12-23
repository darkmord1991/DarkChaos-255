-- Undo 21_anglers_fish.sql: the three fish are caught only with their quest again, as the zones' 06_loot.sql writes them.
UPDATE `fishing_loot_template` SET `QuestRequired` = 1 WHERE `Entry` IN (5842, 6138, 5840, 10920, 6757) AND `Item` IN (86542, 86544, 86545);
