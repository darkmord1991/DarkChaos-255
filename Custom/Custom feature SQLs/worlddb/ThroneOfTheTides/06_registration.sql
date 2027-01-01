-- Throne of the Tides (map 643): instance, doors, graveyard, boss credits, finder, keystones
--
-- Everything that Grim Batol (670) has. Way in: a portal on the south coast of the Twilight Highlands (map 753, areatrigger 6201), on
-- dry land and reachable on foot. Way out: the two boxes behind the first hall (6073 and 6197, Cataclysm's own).
-- Needs the rows of the port in AreaTrigger.dbc, DungeonEncounter.dbc, LFGDungeons.dbc, Map.dbc and MapDifficulty.dbc of client and
-- server. Normal from level 170, heroic from 186, Mythic and keystones from 230.
-- boss_extra_seconds 60: the time that Neptulon's cleansing takes no matter how strong the group is is added to the key's clock.
-- Written by tools/tott_world_make_sql.py: change the tools, not this file.

-- dc_dungeon_mythic_profile is the parent of the other two: their rows go before it is replaced
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 643;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 643;

DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 643;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `base_health_mult`, `base_damage_mult`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `boss_extra_seconds`, `loot_ilvl`, `reward_band`, `spell_level`) VALUES
(643, 'Throne of the Tides', 0, 1.35, 1.2, 230, 231, 232, 12, 60, 742, 1, 178);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 643;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `mythic_plus_enabled`, `notes`) VALUES
(643, 'Throne of the Tides', 3, 1, 'Level 230 endgame');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 643;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(643, 753, -4841, -6122.5, 2.9, 4.712389, 'Throne of the Tides - in front of the portal');

DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 643;
INSERT INTO `dc_mplus_dungeons` (`dungeon_id`, `dungeon_name`, `short_name`, `min_level`, `base_timer`, `boss_count`, `difficulty_rating`, `teleport_x`, `teleport_y`, `teleport_z`, `teleport_o`) VALUES
(643, 'Throne of the Tides', 'TOTT', 230, 2100, 4, 4, -601.151, 809.526, 244.809, 0);

-- the quest master of the server; 36746 = Captain Taylor
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 643;
INSERT INTO `dc_dungeon_npc_mapping` (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `display_id`) VALUES
(643, 700100, 'Throne of the Tides', 3, 170, 190, 36746);

DELETE FROM `instance_template` WHERE `map` = 643;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(643, 753, 'instance_throne_of_the_tides');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 643;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1303, 643, 0, 170, 0, 0, 'Throne of the Tides'),
(1304, 643, 1, 186, 255, 0, 'Throne of the Tides - Heroic'),
(1305, 643, 2, 230, 255, 0, 'Throne of the Tides - Mythic');

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (302, 324);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `VerifiedBuild`) VALUES
(302, 'Throne of the Tides', -601.151, 809.526, 244.809, 15595),
(324, 'Throne of the Tides (Heroic)', -601.151, 809.526, 244.809, 15595);

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3908 AND 3919;
INSERT INTO `instance_encounters` (`entry`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3908, 40586, 0, 'Throne of the Tides (normal) - Lady Naz''jar'),
(3909, 40765, 0, 'Throne of the Tides (normal) - Commander Ulthok'),
(3910, 40788, 0, 'Throne of the Tides (normal) - Mindbender Ghur''sha'),
(3911, 44566, 302, 'Throne of the Tides (normal) - Ozumat'),
(3912, 40586, 0, 'Throne of the Tides (heroic) - Lady Naz''jar'),
(3913, 40765, 0, 'Throne of the Tides (heroic) - Commander Ulthok'),
(3914, 40788, 0, 'Throne of the Tides (heroic) - Mindbender Ghur''sha'),
(3915, 44566, 324, 'Throne of the Tides (heroic) - Ozumat'),
(3916, 40586, 0, 'Throne of the Tides (Mythic) - Lady Naz''jar'),
(3917, 40765, 0, 'Throne of the Tides (Mythic) - Commander Ulthok'),
(3918, 40788, 0, 'Throne of the Tides (Mythic) - Mindbender Ghur''sha'),
(3919, 44566, 0, 'Throne of the Tides (Mythic) - Ozumat');

DELETE FROM `areatrigger` WHERE `entry` IN (6073, 6197, 6201);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `length`, `width`, `height`, `orientation`) VALUES
(6073, 643, -651.878, 807.446, 270, 6, 54, 48, 0),
(6197, 643, -660.953, 807.432, 244.753, 25.72, 60.99, 110.4, 6.259),
(6201, 753, -4841, -6111.6, 9, 4, 9, 10, 1.570796);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (6073, 6197, 6201);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(6073, 'Throne of the Tides - Exit', 753, -4841, -6122.5, 2.9, 4.712389),
(6197, 'Throne of the Tides - Exit (behind the portal)', 753, -4841, -6122.5, 2.9, 4.712389),
(6201, 'Throne of the Tides - Entrance', 643, -601.151, 809.526, 244.809, 0);

-- The portal to see, one for each difficulty that a player has chosen; the client shows the right one.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7220001 AND 7220999 AND `map` = 753 AND `id` IN (643000, 643001);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7220018, 643000, 753, -4841, -6112.5, 6.1, 4.712389, 0.70710677, -0.70710679, 300, 100, 1),
(7220019, 643001, 753, -4841, -6112.5, 6.1, 4.712389, 0.70710677, -0.70710679, 300, 100, 1);

-- The nearest graveyard, for both sides. In the Highlands themselves it stays with the Alliance.
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 4738 AND `ID` = 1805;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(1805, 4738, 'Throne of the Tides - Twilight Shore GY');

DELETE FROM `game_tele` WHERE `id` IN (5842006, 5842007);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842006, -4841, -6122.5, 2.9, 4.712389, 753, 'ThroneOfTheTides'),
(5842007, -601.151, 809.526, 244.809, 0, 643, 'ThroneOfTheTidesInside');

DELETE FROM `dc_teleporter` WHERE `id` = 177;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(177, 170, 2, 'Twilight Highlands, exit 6073 arrival; map 643', 2, 'Throne of the Tides (170+)', 753, -4841, -6122.5, 2.9, 4.712389);
