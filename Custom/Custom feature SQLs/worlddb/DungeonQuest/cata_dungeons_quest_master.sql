-- =====================================================================
-- Cataclysm dungeons in the Universal Quest Master (700100) system
-- ---------------------------------------------------------------------
-- Five Cata dungeon ports join the dungeon quest system: the quest-master follower spawns in the instance and
-- offers / takes back the dungeon's own quests, like every stock dungeon (Pit of Saron: 38161 + 700100).
--
--   map  dungeon                    levels   follower look (the dungeon's own quest giver)   quests
--   755  Lost City of the Tol'vir   164-170  35396 Captain Hadan (50038)                     28781, 28783
--   644  Halls of Origination       166-170  26353 Brann Bronzebeard (39908)                 28746, 28753
--   670  Grim Batol                 180-190  34534 Velastrasza (50390)                       28852, 28853, 28854
--   657  The Vortex Pinnacle        160-170  35119 Itesh (49943)                             28760, 28779
--   725  The Stonecore              126-130  36695 Earthwarden Yrsa (50048)                  28814, 28815
--
-- Levels are the LFGDungeons.dbc ranges (informational only; the quests keep their own MinLevel).
-- expansion 3 = Cataclysm.
--
-- Left out on purpose:
--   * Breadcrumbs started outside the dungeon (LC 28870, HoO 28654, VP 28845, SC 28866): the follower would hand
--     them out for free inside the instance they lead to.
--   * Blackrock Caverns 645: its port writes its own file (BlackrockCaverns/NN_dungeon_quest_system.sql).
--   * Raids Blackwing Descent 669, Bastion of Twilight 671, Throne of the Four Winds 754: raids opt out of the
--     follower (see EmeraldSanctum/15_dungeonquest_raid_exception.sql: it re-links across the raid and despawns
--     in combat). BWD runs its own giver Emissary Blackscale 700110 (BlackwingDescent/12_quests.sql removes its
--     row); BoT and ToFW have no quests.
--
-- The in-dungeon givers keep their starter/ender rows; 700100 is added next to them. QuestHandler refuses
-- accept and reward from an NPC that is not a starter / ender, so both relation rows are needed.
--
-- Re-run order: LostCityOfTheTolvir/15_, HallsOfOrigination/15_, GrimBatol/11_, VortexPinnacle/15_ and
-- Stonecore/15_quests.sql delete ALL starter/ender rows of their quests (`WHERE quest IN (...)`), which takes out
-- the 700100 rows too. Re-run this file after any of them.
--
-- Takes effect after a worldserver restart, or `.reload dc_dungeon_quests` (the follower mapping is cached)
-- plus `.reload creature_queststarter` and `.reload creature_questender`.
-- Undo: cata_dungeons_quest_master_revert.sql.
-- =====================================================================

-- ---------------------------------------------------------------------
-- Lost City of the Tol'vir (755)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 755 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (755, 700100, 'Lost City of the Tol''vir', 3, 164, 170, 1, 35396);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (28781, 28783);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (28781, 755, 1), (28783, 755, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (28781, 28783);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 28781), (700100, 28783);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (28781, 28783);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 28781), (700100, 28783);

-- ---------------------------------------------------------------------
-- Halls of Origination (644)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 644 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (644, 700100, 'Halls of Origination', 3, 166, 170, 1, 26353);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (28746, 28753);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (28746, 644, 1), (28753, 644, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (28746, 28753);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 28746), (700100, 28753);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (28746, 28753);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 28746), (700100, 28753);

-- ---------------------------------------------------------------------
-- Grim Batol (670)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 670 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (670, 700100, 'Grim Batol', 3, 180, 190, 1, 34534);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (28852, 28853, 28854);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (28852, 670, 1), (28853, 670, 1), (28854, 670, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (28852, 28853, 28854);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 28852), (700100, 28853), (700100, 28854);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (28852, 28853, 28854);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 28852), (700100, 28853), (700100, 28854);

-- ---------------------------------------------------------------------
-- The Vortex Pinnacle (657)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 657 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (657, 700100, 'The Vortex Pinnacle', 3, 160, 170, 1, 35119);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (28760, 28779);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (28760, 657, 1), (28779, 657, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (28760, 28779);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 28760), (700100, 28779);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (28760, 28779);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 28760), (700100, 28779);

-- ---------------------------------------------------------------------
-- The Stonecore (725)
-- ---------------------------------------------------------------------
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 725 AND `quest_master_entry` = 700100;
INSERT INTO `dc_dungeon_npc_mapping`
    (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `enabled`, `display_id`)
VALUES (725, 700100, 'The Stonecore', 3, 126, 130, 1, 36695);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` IN (28814, 28815);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES (28814, 725, 1), (28815, 725, 1);
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (28814, 28815);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES (700100, 28814), (700100, 28815);
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (28814, 28815);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (700100, 28814), (700100, 28815);
