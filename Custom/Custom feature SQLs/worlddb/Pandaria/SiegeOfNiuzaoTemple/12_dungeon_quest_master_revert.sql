-- =====================================================================
-- Undo 12_dungeon_quest_master.sql: takes the Siege of Niuzao Temple (1011) back out of the Universal Quest Master (700100)
-- system. None of these rows existed before; the giver inside keeps his own starter / ender rows.
-- =====================================================================
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31365, 31366);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31365, 31366);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31365, 31366);
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1011 AND `quest_master_entry` = 700100;
