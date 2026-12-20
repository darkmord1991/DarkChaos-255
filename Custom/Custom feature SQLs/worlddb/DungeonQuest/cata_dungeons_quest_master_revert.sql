-- =====================================================================
-- Undo cata_dungeons_quest_master.sql: takes Lost City (755), Halls of Origination (644), Grim Batol (670),
-- the Vortex Pinnacle (657) and the Stonecore (725) back out of the Universal Quest Master (700100) system.
-- None of these rows existed before; the in-dungeon quest givers keep their own starter/ender rows.
-- =====================================================================

DELETE FROM `creature_questender` WHERE `id` = 700100
    AND `quest` IN (28781, 28783, 28746, 28753, 28852, 28853, 28854, 28760, 28779, 28814, 28815);
DELETE FROM `creature_queststarter` WHERE `id` = 700100
    AND `quest` IN (28781, 28783, 28746, 28753, 28852, 28853, 28854, 28760, 28779, 28814, 28815);
DELETE FROM `dc_dungeon_quest_mapping`
    WHERE `quest_id` IN (28781, 28783, 28746, 28753, 28852, 28853, 28854, 28760, 28779, 28814, 28815);
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` IN (755, 644, 670, 657, 725) AND `quest_master_entry` = 700100;
