-- Hour of Twilight (map 940): instance, doors, graveyard, boss credits, finder, keystones
--
-- Everything that the Throne of the Tides (643) has. Way in: a portal in the Caverns of Time in Tanaris (map 752), areatrigger 11170; way out: the
-- portal behind the arrival, areatrigger 11171. Needs the rows of the port in AreaTrigger.dbc, DungeonEncounter.dbc, LFGDungeons.dbc,
-- Map.dbc and MapDifficulty.dbc of client and server. Normal from level 172, heroic from 186, Mythic and keystones from 230.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py hot: change the tools, not this file.

-- dc_dungeon_mythic_profile is the parent of the other two: their rows go before it is replaced
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 940;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 940;

DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 940;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `base_health_mult`, `base_damage_mult`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `boss_extra_seconds`, `loot_ilvl`, `reward_band`, `spell_level`) VALUES
(940, 'Hour of Twilight', 0, 1.35, 1.2, 230, 231, 232, 12, 60, 742, 1, 190);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 940;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `mythic_plus_enabled`, `notes`) VALUES
(940, 'Hour of Twilight', 3, 1, 'Level 230 endgame');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 940;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(940, 752, -8291.52, -4561.34, -223.312, 1.48353, 'Hour of Twilight - in front of the portal');

DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 940;
INSERT INTO `dc_mplus_dungeons` (`dungeon_id`, `dungeon_name`, `short_name`, `min_level`, `base_timer`, `boss_count`, `difficulty_rating`, `teleport_x`, `teleport_y`, `teleport_z`, `teleport_o`) VALUES
(940, 'Hour of Twilight', 'HOT', 230, 2100, 3, 4, 4927.03, 315.03, 100.157, 4.71239);

-- the quest master of the server; the look is Chromie's
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 940;
INSERT INTO `dc_dungeon_npc_mapping` (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `display_id`) VALUES
(940, 700100, 'Hour of Twilight', 3, 172, 190, 10008);

DELETE FROM `instance_template` WHERE `map` = 940;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(940, 752, 'instance_hour_of_twilight');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 940;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1325, 940, 0, 172, 0, 0, 'Hour of Twilight'),
(1326, 940, 1, 186, 255, 0, 'Hour of Twilight - Heroic'),
(1327, 940, 2, 230, 255, 0, 'Hour of Twilight - Mythic');

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (438, 439);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(438, 'Hour of Twilight', 4927.03, 315.03, 100.157, 4.71239, 15595),
(439, 'Hour of Twilight (Heroic)', 4927.03, 315.03, 100.157, 4.71239, 15595);

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3940 AND 3948;
INSERT INTO `instance_encounters` (`entry`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3940, 54590, 0, 'Hour of Twilight (normal) - Arcurion'),
(3941, 54968, 0, 'Hour of Twilight (normal) - Asira Dawnslayer'),
(3942, 54938, 438, 'Hour of Twilight (normal) - Archbishop Benedictus'),
(3943, 54590, 0, 'Hour of Twilight (heroic) - Arcurion'),
(3944, 54968, 0, 'Hour of Twilight (heroic) - Asira Dawnslayer'),
(3945, 54938, 439, 'Hour of Twilight (heroic) - Archbishop Benedictus'),
(3946, 54590, 0, 'Hour of Twilight (Mythic) - Arcurion'),
(3947, 54968, 0, 'Hour of Twilight (Mythic) - Asira Dawnslayer'),
(3948, 54938, 0, 'Hour of Twilight (Mythic) - Archbishop Benedictus');

-- 11170 way in, 11171 way out; 11172 is in the map part's rows of AreaTrigger.dbc, nothing uses it
DELETE FROM `areatrigger` WHERE `entry` IN (11170, 11171, 11172);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(11170, 752, -8287.83, -4593.46, -209, 0, 55, 8, 55, 0.2181),
(11171, 940, 4927.62, 338.502, 115, 0, 50, 8, 25, 0.098),
(11172, 940, 4042.36, 534.955, 51.1024, 113.347, 0, 0, 0, 0);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11170, 11171);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(11170, 'Hour of Twilight - Entrance', 940, 4927.03, 315.03, 100.157, 4.71239),
(11171, 'Hour of Twilight - Exit', 752, -8291.52, -4561.34, -223.312, 1.48353);

-- The portal to see, one for each difficulty that a player has chosen; the client shows the right one.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7240001 AND 7240999 AND `map` = 752 AND `id` IN (209841, 210009);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7240011, 210009, 752, -8291.35, -4590.09, -225.932, 4.92831, 0.62679855, -0.77918135, 300, 100, 1),
(7240012, 209841, 752, -8291.35, -4590.09, -225.932, 4.92831, 0.62679855, -0.77918135, 300, 100, 1);

-- The graveyard nearest to the way in, for both sides
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5844 AND `ID` = 15342;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(15342, 5844, 'Hour of Twilight - DC752 Tanaris, Central GY (Cata WSL 1282)');

DELETE FROM `game_tele` WHERE `id` IN (5842026, 5842027);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842026, -8291.52, -4561.34, -223.312, 1.48353, 752, 'HourOfTwilight'),
(5842027, 4927.03, 315.03, 100.157, 4.71239, 940, 'HourOfTwilightInside');

DELETE FROM `dc_teleporter` WHERE `id` = 179;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(179, 170, 2, 'Caverns of Time, exit 11171 arrival; map 940', 2, 'Hour of Twilight (172+)', 752, -8291.52, -4561.34, -223.312, 1.48353);
