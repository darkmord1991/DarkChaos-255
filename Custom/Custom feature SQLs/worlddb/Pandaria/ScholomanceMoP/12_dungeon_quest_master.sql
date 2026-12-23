-- =====================================================================
-- Scholomance (Pandaria) (1007) in the Universal Quest Master (700100) system
-- ---------------------------------------------------------------------
-- As in ShadoPanMonastery/12_dungeon_quest_master.sql: the quest-master follower spawns in the instance and offers / takes
-- back the quests started inside.
--
--   map   dungeon                 levels   follower look (the giver inside)      quests
--   1007  Scholomance (Pandaria)  220-225  43626 (64562)                                 31440, 31447
--
-- Levels are the zone's (informational only, the quests keep their own MinLevel). expansion 4 = Mists of Pandaria.
--
-- Apply AFTER 08_quests.sql, which creates the quests and their givers. It deletes starter / ender rows by giver and
-- quest, so running it again keeps the 700100 rows of this file.
-- Undo: 12_dungeon_quest_master_revert.sql.
-- =====================================================================
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1007 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (1007, 700100, 'Scholomance (Pandaria)', 4, 220, 225, 1, 43626);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31440, 31447);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (31440, 1007, 1), (31447, 1007, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31440, 31447);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 31440), (700100, 31447);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31440, 31447);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 31440), (700100, 31447);
