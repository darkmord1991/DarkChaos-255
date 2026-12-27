-- --------------------------------------------------------------------------
-- Gilneas City (map 815): our difficulty tables, normal only
--
-- dc_dungeon_mythic_profile is the parent table: children are deleted first, the parent is inserted first.
-- Heroic, Mythic and keystones are closed.
-- Written by tools/gen_gilneas_city.py: change the script, not this file.
-- --------------------------------------------------------------------------

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 815;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 815;
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 815;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `mythic_enabled`, `base_health_mult`, `base_damage_mult`, `heroic_level_normal`, `heroic_level_elite`, `heroic_level_boss`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `wipe_budget`, `loot_ilvl`, `token_reward`) VALUES
(815, 'Gilneas City', 0, 0, 1.35, 1.2, 0, 0, 0, 0, 0, 0, 12, 3, 450, 300311);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 815;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `is_unlocked`, `normal_enabled`, `heroic_enabled`, `heroic_scaling_mode`, `mythic_enabled`, `mythic_plus_enabled`, `season_lock`, `notes`) VALUES
(815, 'Gilneas City', 0, 1, 1, 0, 0, 0, 0, NULL, 'Turtle 5-man on map 751, normal 130-136 only');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 815;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(815, 751, -880.3, 1447.5, 36.95, 2.23, 'Gilneas City - Greymane Wall, map 751');
