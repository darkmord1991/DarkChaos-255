-- The Anglers, addition to 20_anglers.sql: the three rare fish that start a quest (86542, 86544, 86545) can be caught in the other
-- Pandaria zones as well. The importer writes them as "only with the quest", and the quest starts from the fish: nobody could catch one.
-- Zones: Townlong Steppes 5842, Dread Wastes 6138, Vale 5840, Veiled Stair 10920, Timeless Isle 6757. Run it after those zones' 06_loot.sql
-- (again after every later run of one of them). A zone that is not imported yet has no row and is left alone.
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` IN (5842, 6138, 5840, 10920, 6757) AND `Item` IN (86542, 86544, 86545);
