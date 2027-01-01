-- Zul'Aman (map 826): instance, doors, graveyards, boss credits, dungeon tables
--
-- Way in: the terrace at the top of Jintha'Alor on map 751 (areatrigger 11150, with a portal to see); way out: the passage
-- behind the first hall (11151, the box of the raid's 4739). Both need their rows in AreaTrigger.dbc of client and server,
-- the boss credits theirs in DungeonEncounter.dbc, and Map.dbc / MapDifficulty.dbc must have map 826.
-- Normal from level 140, heroic from 158, Mythic shut (255), as in 821, 822 and 825. No rows on purpose in
-- dc_mplus_dungeons (Mythic is shut), dc_dungeon_npc_mapping and dc_dungeon_quest_mapping (no quests), lfg_dungeon_template
-- (the other dungeons of map 751 have none).
-- Written by tools/world_make_sql.py: change the tools, not this file.

-- dc_dungeon_mythic_profile is the parent of the other two: their rows go before it is replaced
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 826;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 826;

DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 826;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `mythic_enabled`, `base_health_mult`, `base_damage_mult`, `death_budget`, `loot_ilvl`) VALUES
(826, 'Zul''Aman (Cataclysm)', 0, 0, 1.35, 1.2, 12, 528);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 826;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `mythic_enabled`, `notes`) VALUES
(826, 'Zul''Aman (Cataclysm)', 3, 0, 'Hinterlands band on map 751: normal 142-150, heroic 160 with its own templates');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 826;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(826, 751, -647, -3938, 238.5, 0, 'Zul''Aman (Cataclysm): Jintha''Alor, map 751');

DELETE FROM `instance_template` WHERE `map` = 826;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(826, 751, 'instance_zulaman_za826');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 826;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1300, 826, 0, 140, 0, 0, 'Zul''Aman (Cataclysm) - Normal'),
(1301, 826, 1, 158, 0, 0, 'Zul''Aman (Cataclysm) - Heroic'),
(1302, 826, 2, 255, 0, 0, 'Zul''Aman (Cataclysm) - Mythic');

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3890 AND 3907;
INSERT INTO `instance_encounters` (`entry`, `creditEntry`, `comment`) VALUES
(3890, 7423574, 'Zul''Aman 826 (normal) - Akil''zon'),
(3891, 7423576, 'Zul''Aman 826 (normal) - Nalorakk'),
(3892, 7423578, 'Zul''Aman 826 (normal) - Jan''alai'),
(3893, 7423577, 'Zul''Aman 826 (normal) - Halazzi'),
(3894, 7424239, 'Zul''Aman 826 (normal) - Hex Lord Malacrass'),
(3895, 7423863, 'Zul''Aman 826 (normal) - Daakara'),
(3896, 7423574, 'Zul''Aman 826 (heroic) - Akil''zon'),
(3897, 7423576, 'Zul''Aman 826 (heroic) - Nalorakk'),
(3898, 7423578, 'Zul''Aman 826 (heroic) - Jan''alai'),
(3899, 7423577, 'Zul''Aman 826 (heroic) - Halazzi'),
(3900, 7424239, 'Zul''Aman 826 (heroic) - Hex Lord Malacrass'),
(3901, 7423863, 'Zul''Aman 826 (heroic) - Daakara'),
(3902, 7423574, 'Zul''Aman 826 (Mythic) - Akil''zon'),
(3903, 7423576, 'Zul''Aman 826 (Mythic) - Nalorakk'),
(3904, 7423578, 'Zul''Aman 826 (Mythic) - Jan''alai'),
(3905, 7423577, 'Zul''Aman 826 (Mythic) - Halazzi'),
(3906, 7424239, 'Zul''Aman 826 (Mythic) - Hex Lord Malacrass'),
(3907, 7423863, 'Zul''Aman 826 (Mythic) - Daakara');

DELETE FROM `areatrigger` WHERE `entry` IN (11150, 11151);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`) VALUES
(11150, 751, -664, -3936, 239.36, 3, 0, 0, 0),
(11151, 826, 120.56, 1789.88, 43.506, 0, 32.19, 19.08, 42.06);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11150, 11151);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(11150, 'Zul''Aman (Cataclysm) - Entrance', 826, 120.706, 1759.19, 42.744, 4.712),
(11151, 'Zul''Aman (Cataclysm) - Exit', 751, -647, -3938, 238.5, 0);

-- The portal to see, in the middle of trigger 11150
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7210001 AND 7210999 AND `map` = 751;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7210074, 7400826, 751, -664, -3936, 239.36, 1, 300, 100, 1);

-- The two graveyards near Jintha'Alor. The row of the raid (917) stays; the core takes a graveyard on the map of
-- the entrance (Map.dbc), so the raid keeps 917 and this dungeon gets one of these two.
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 3805 AND `ID` IN (15113, 15132);
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15113, 3805, 67, 'Zul''Aman (826), Overlook Cliffs'),
(15132, 3805, 0, 'Zul''Aman (826), Shadra''Alor');

DELETE FROM `game_tele` WHERE `id` IN (5842004, 5842005);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842004, 120.706, 1759.19, 42.744, 4.712, 826, 'dczulaman'),
(5842005, -647, -3938, 238.5, 0, 751, 'dczulamandoor');

DELETE FROM `dc_teleporter` WHERE `id` = 814;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(814, 800, 2, 2, 'Zul''Aman (Cataclysm) (140+)', 826, 120.706, 1759.19, 42.744, 4.712);
