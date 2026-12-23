-- =====================================================================
-- Gate of the Setting Sun (962) in the Universal Quest Master (700100) system
-- ---------------------------------------------------------------------
-- As in ShadoPanMonastery/12_dungeon_quest_master.sql: the quest-master follower spawns in the instance and offers / takes
-- back the quests started inside.
--
--   map   dungeon                 levels   follower look (the giver at the entrance)      quests
--   962   Gate of the Setting Sun 221-228  42354 Bowmistress Li (64467)                  31363, 31364
--
-- Levels are the zone's (informational only, the quests keep their own MinLevel). expansion 4 = Mists of Pandaria.
--
-- Apply AFTER 08_quests.sql, which creates the quests and their givers. It deletes starter / ender rows by giver and
-- quest, so running it again keeps the 700100 rows of this file.
-- Undo: 12_dungeon_quest_master_revert.sql.
-- =====================================================================
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 962 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (962, 700100, 'Gate of the Setting Sun', 4, 221, 228, 1, 42354);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31363, 31364);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (31363, 962, 1), (31364, 962, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31363, 31364);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 31363), (700100, 31364);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31363, 31364);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 31363), (700100, 31364);
