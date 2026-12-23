-- =====================================================================
-- Undo 12_dungeon_quest_master.sql: takes the Gate of the Setting Sun (962) back out of the Universal Quest Master (700100)
-- system. None of these rows existed before; the giver inside keeps his own starter / ender rows.
-- =====================================================================
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31363, 31364);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31363, 31364);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31363, 31364);
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 962 AND `quest_master_entry` = 700100;
