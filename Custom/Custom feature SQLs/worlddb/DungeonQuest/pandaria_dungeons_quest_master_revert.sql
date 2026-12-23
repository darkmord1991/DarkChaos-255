-- =====================================================================
-- Undo pandaria_dungeons_quest_master.sql: takes the Temple of the Jade Serpent (960) and Stormstout Brewery
-- (961) back out of the Universal Quest Master (700100) system.
-- None of these rows existed before; the in-dungeon quest givers keep their own starter/ender rows.
-- =====================================================================

DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (31355, 31356, 31327);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (31355, 31356, 31327);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (31355, 31356, 31327);
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` IN (960, 961) AND `quest_master_entry` = 700100;
