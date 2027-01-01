-- Well of Eternity (map 939): instance, doors, graveyard, boss credits, finder, keystones
--
-- Everything that the Throne of the Tides (643) has. Way in: a portal in the Caverns of Time in Tanaris (map 752), areatrigger 11190; way out: the
-- portal behind the arrival, areatrigger 11191. Needs the rows of the port in AreaTrigger.dbc, DungeonEncounter.dbc, LFGDungeons.dbc,
-- Map.dbc and MapDifficulty.dbc of client and server. Normal from level 172, heroic from 186, Mythic and keystones from 230.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py woe: change the tools, not this file.

-- dc_dungeon_mythic_profile is the parent of the other two: their rows go before it is replaced
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 939;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 939;

DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 939;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `base_health_mult`, `base_damage_mult`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `boss_extra_seconds`, `loot_ilvl`, `reward_band`, `spell_level`) VALUES
(939, 'Well of Eternity', 0, 1.35, 1.2, 230, 231, 232, 12, 60, 742, 1, 190);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 939;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `mythic_plus_enabled`, `notes`) VALUES
(939, 'Well of Eternity', 3, 1, 'Level 230 endgame');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 939;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(939, 752, -8599.41, -4015.61, -205.547, 4.59022, 'Well of Eternity - in front of the portal');

DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 939;
INSERT INTO `dc_mplus_dungeons` (`dungeon_id`, `dungeon_name`, `short_name`, `min_level`, `base_timer`, `boss_count`, `difficulty_rating`, `teleport_x`, `teleport_y`, `teleport_z`, `teleport_o`) VALUES
(939, 'Well of Eternity', 'WOE', 230, 2100, 3, 4, 3238.55, -4998.39, 194.093, 2.35619);

-- the quest master of the server; the look is Chromie's
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 939;
INSERT INTO `dc_dungeon_npc_mapping` (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `display_id`) VALUES
(939, 700100, 'Well of Eternity', 3, 172, 190, 10008);

DELETE FROM `instance_template` WHERE `map` = 939;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(939, 752, 'instance_well_of_eternity');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 939;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1331, 939, 0, 172, 0, 0, 'Well of Eternity'),
(1332, 939, 1, 186, 255, 0, 'Well of Eternity - Heroic'),
(1333, 939, 2, 230, 255, 0, 'Well of Eternity - Mythic');

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (436, 437);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(436, 'Well of Eternity', 3238.55, -4998.39, 194.093, 2.35619, 15595),
(437, 'Well of Eternity (Heroic)', 3238.55, -4998.39, 194.093, 2.35619, 15595);

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3970 AND 3978;
INSERT INTO `instance_encounters` (`entry`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3970, 55085, 0, 'Well of Eternity (normal) - Peroth''arn'),
(3971, 54853, 0, 'Well of Eternity (normal) - Queen Azshara'),
(3972, 54969, 436, 'Well of Eternity (normal) - Mannoroth'),
(3973, 55085, 0, 'Well of Eternity (heroic) - Peroth''arn'),
(3974, 54853, 0, 'Well of Eternity (heroic) - Queen Azshara'),
(3975, 54969, 437, 'Well of Eternity (heroic) - Mannoroth'),
(3976, 55085, 0, 'Well of Eternity (Mythic) - Peroth''arn'),
(3977, 54853, 0, 'Well of Eternity (Mythic) - Queen Azshara'),
(3978, 54969, 0, 'Well of Eternity (Mythic) - Mannoroth');

-- 11190 way in, 11191 way out
DELETE FROM `areatrigger` WHERE `entry` IN (11190, 11191);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `length`, `width`, `height`, `orientation`) VALUES
(11190, 752, -8595.2, -3993.16, -198, 30, 8, 25, 6.079),
(11191, 939, 3249.25, -5007.95, 197, 11, 6, 10, 0.7755);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11190, 11191);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(11190, 'Well of Eternity - Entrance', 939, 3238.55, -4998.39, 194.093, 2.35619),
(11191, 'Well of Eternity - Exit', 752, -8599.41, -4015.61, -205.547, 4.59022);

-- The portal to see in heroic mode; the one for normal mode (210010, guid 10124023) stands there since the cave came.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7260001 AND 7260999 AND `map` = 752 AND `id` IN (209840);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7260038, 209840, 752, -8594.5, -3995.27, -203.842, 1.34754, 0.6239366, 0.781475, 300, 100, 1);

-- The graveyard nearest to the way in, for both sides
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17234 AND `ID` = 15342;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(15342, 17234, 'Well of Eternity - DC752 Tanaris, Central GY (Cata WSL 1282)');

DELETE FROM `game_tele` WHERE `id` IN (5842030, 5842031);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842030, -8599.41, -4015.61, -205.547, 4.59022, 752, 'WellOfEternity'),
(5842031, 3238.55, -4998.39, 194.093, 2.35619, 939, 'WellOfEternityInside');

DELETE FROM `dc_teleporter` WHERE `id` = 185;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(185, 170, 2, 'Caverns of Time, exit 11191 arrival; map 939', 2, 'Well of Eternity (172+)', 752, -8599.41, -4015.61, -205.547, 4.59022);
