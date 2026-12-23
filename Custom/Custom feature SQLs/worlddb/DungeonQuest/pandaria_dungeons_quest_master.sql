-- =====================================================================
-- Pandaria dungeons in the Universal Quest Master (700100) system
-- ---------------------------------------------------------------------
-- The two release-1 dungeons of the Pandaria 190-230 port join the dungeon quest system: the quest-master
-- follower spawns in the instance and offers / takes back the quests started inside, like the Cata ports
-- (cata_dungeons_quest_master.sql) and every stock dungeon.
--
--   map  dungeon                     levels   follower look (the dungeon's own quest giver)        quests
--   960  Temple of the Jade Serpent  190-200  43541 Master Windstrong (64399)                       31355, 31356
--   961  Stormstout Brewery          200-206  39698 Chen Stormstout (56133, his Four Winds copy)    31327
--
-- Levels are the LFGDungeons.dbc ranges (464 and 465; informational only, the quests keep their own MinLevel).
-- expansion 4 = Mists of Pandaria (the DungeonQuests code does not read the column).
--
-- Left out on purpose:
--   * 30085 Into the Brewery: a breadcrumb started outside, in the Valley of the Four Winds (Chen 56133); only its
--     ender, Chen 59704, stands inside. The follower would hand it out for free inside the instance it leads to.
--   * 31324 Family Secrets (Stormstout): waits for item 86431 and chest 213795.
--   * The challenge-mode quests 31520 / 31998 and the 5.4 quest 33107 (Temple): not ported.
--
-- Apply AFTER TempleOfTheJadeSerpent/09_quests.sql and StormstoutBrewery/08_quests.sql, which create the
-- quests and their in-dungeon givers. Those files delete starter / ender rows by their own givers only, so a
-- re-run of them keeps the 700100 rows of this file.
--
-- Takes effect after a worldserver restart, or `.reload dc_dungeon_quests` (the follower mapping is cached)
-- plus `.reload creature_queststarter` and `.reload creature_questender`.
-- Undo: pandaria_dungeons_quest_master_revert.sql.
-- =====================================================================

-- ---------------------------------------------------------------------
-- Temple of the Jade Serpent (960)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 960 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (960, 700100, 'Temple of the Jade Serpent', 4, 190, 200, 1, 43541);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31355, 31356);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (31355, 960, 1), (31356, 960, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31355, 31356);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 31355), (700100, 31356);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31355, 31356);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 31355), (700100, 31356);

-- ---------------------------------------------------------------------
-- Stormstout Brewery (961)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 961 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (961, 700100, 'Stormstout Brewery', 4, 200, 206, 1, 39698);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31327);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (31327, 961, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31327);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 31327);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31327);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 31327);
