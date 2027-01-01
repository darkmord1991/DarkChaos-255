-- End Time (map 938): instance, doors, graveyard, boss credits, finder, keystones
--
-- Everything that the Throne of the Tides (643) has. Way in: a portal in the Caverns of Time in Tanaris (map 752), areatrigger 11180; way out: the
-- portal behind the arrival, areatrigger 11181. Needs the rows of the port in AreaTrigger.dbc, DungeonEncounter.dbc, LFGDungeons.dbc,
-- Map.dbc and MapDifficulty.dbc of client and server. Normal from level 172, heroic from 186, Mythic and keystones from 230.
-- Written by HourOfTwilight/tools/cot_world_make_sql.py et: change the tools, not this file.

-- dc_dungeon_mythic_profile is the parent of the other two: their rows go before it is replaced
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 938;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 938;

DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 938;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `base_health_mult`, `base_damage_mult`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `boss_extra_seconds`, `loot_ilvl`, `reward_band`, `spell_level`) VALUES
(938, 'End Time', 0, 1.35, 1.2, 230, 231, 232, 12, 60, 742, 1, 190);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 938;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `mythic_plus_enabled`, `notes`) VALUES
(938, 'End Time', 3, 1, 'Level 230 endgame');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 938;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(938, 752, -8304.37, -4461.43, -208.077, 3.59538, 'End Time - in front of the portal');

DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 938;
INSERT INTO `dc_mplus_dungeons` (`dungeon_id`, `dungeon_name`, `short_name`, `min_level`, `base_timer`, `boss_count`, `difficulty_rating`, `teleport_x`, `teleport_y`, `teleport_z`, `teleport_o`) VALUES
(938, 'End Time', 'ET', 230, 2100, 3, 4, 3726.54, -400.181, 110.834, 1.85005);

-- the quest master of the server; the look is Chromie's
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 938;
INSERT INTO `dc_dungeon_npc_mapping` (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `display_id`) VALUES
(938, 700100, 'End Time', 3, 172, 190, 10008);

DELETE FROM `instance_template` WHERE `map` = 938;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(938, 752, 'instance_end_time');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 938;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1328, 938, 0, 172, 0, 0, 'End Time'),
(1329, 938, 1, 186, 255, 0, 'End Time - Heroic'),
(1330, 938, 2, 230, 255, 0, 'End Time - Mythic');

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (434, 435);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(434, 'End Time', 3726.54, -400.181, 110.834, 1.85005, 15595),
(435, 'End Time (Heroic)', 3726.54, -400.181, 110.834, 1.85005, 15595);

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3950 AND 3958;
INSERT INTO `instance_encounters` (`entry`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3950, 54123, 0, 'End Time (normal) - Echo of Sylvanas or Tyrande'),
(3951, 54445, 0, 'End Time (normal) - Echo of Jaina or Baine'),
(3952, 54432, 434, 'End Time (normal) - Murozond'),
(3953, 54123, 0, 'End Time (heroic) - Echo of Sylvanas or Tyrande'),
(3954, 54445, 0, 'End Time (heroic) - Echo of Jaina or Baine'),
(3955, 54432, 435, 'End Time (heroic) - Murozond'),
(3956, 54123, 0, 'End Time (Mythic) - Echo of Sylvanas or Tyrande'),
(3957, 54445, 0, 'End Time (Mythic) - Echo of Jaina or Baine'),
(3958, 54432, 0, 'End Time (Mythic) - Murozond');

-- 11180 way in, 11181 way out; 11182 is in the map part's rows of AreaTrigger.dbc, nothing uses it; 11183 is in the map part's rows of AreaTrigger.dbc, nothing uses it
DELETE FROM `areatrigger` WHERE `entry` IN (11180, 11181, 11182, 11183);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `length`, `width`, `height`, `orientation`) VALUES
(11180, 752, -8281.13, -4456.64, -190, 40, 8, 45, 5.368),
(11181, 938, 3728.76, -429.809, 118, 35, 8, 20, 0.1763),
(11182, 938, 2937.29, 71.691, 5, 110, 99.24, 20, 4.693),
(11183, 938, 3710.3, -385.198, 112.499, 78.44, 11.94, 10, 0.7192);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11180, 11181);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(11180, 'End Time - Entrance', 938, 3726.54, -400.181, 110.834, 1.85005),
(11181, 'End Time - Exit', 752, -8304.37, -4461.43, -208.077, 3.59538);

-- The portal to see, one for each difficulty that a player has chosen; the client shows the right one.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7250001 AND 7250999 AND `map` = 752 AND `id` IN (209839, 210014);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7250034, 210014, 752, -8287.09, -4456.06, -208.09, 0.666104, 0.326928836, 0.945049, 300, 100, 1),
(7250035, 209839, 752, -8287.09, -4456.06, -208.09, 0.666104, 0.326928836, 0.945049, 300, 100, 1);

-- The graveyard nearest to the way in, for both sides
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5789 AND `ID` = 15342;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(15342, 5789, 'End Time - DC752 Tanaris, Central GY (Cata WSL 1282)');

DELETE FROM `game_tele` WHERE `id` IN (5842028, 5842029);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842028, -8304.37, -4461.43, -208.077, 3.59538, 752, 'EndTime'),
(5842029, 3726.54, -400.181, 110.834, 1.85005, 938, 'EndTimeInside');

DELETE FROM `dc_teleporter` WHERE `id` = 184;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(184, 170, 2, 'Caverns of Time, exit 11181 arrival; map 938', 2, 'End Time (172+)', 752, -8304.37, -4461.43, -208.077, 3.59538);
