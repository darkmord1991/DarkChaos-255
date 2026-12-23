-- =====================================================================
-- Undo 12_dungeon_quest_master.sql: takes Shado-Pan Monastery (959) back out of the Universal Quest Master (700100)
-- system. None of these rows existed before; the givers inside keep their own starter / ender rows.
-- =====================================================================
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (30757, 31342);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (30757, 31342);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (30757, 31342);
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 959 AND `quest_master_entry` = 700100;
