-- =====================================================================
-- Undo 12_dungeon_quest_master.sql: takes Scholomance (Pandaria) (1007) back out of the Universal Quest Master (700100)
-- system. None of these rows existed before; the giver inside keeps his own starter / ender rows.
-- =====================================================================
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31440, 31447);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31440, 31447);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31440, 31447);
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1007 AND `quest_master_entry` = 700100;
