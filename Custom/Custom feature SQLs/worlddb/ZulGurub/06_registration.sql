-- Zul'Gurub (map 859): instance, doors, graveyard, boss credits, finder, keystones
--
-- Everything that the Throne of the Tides (643) has. Way in: a portal in the jungle of Un'Goro (map 752, areatrigger 11160), way out: the
-- portal behind the arrival (areatrigger 11161). Needs the rows of the port in AreaTrigger.dbc, DungeonEncounter.dbc, LFGDungeons.dbc,
-- Map.dbc and MapDifficulty.dbc of client and server. Normal from level 166, heroic from 186, Mythic and keystones from 230.
-- Credit for the Cache of Madness: Gri'lek (52258); the script reports him for the other three, because an encounter has one creature.
-- Written by tools/zg_world_make_sql.py: change the tools, not this file.

-- dc_dungeon_mythic_profile is the parent of the other two: their rows go before it is replaced
DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 859;
DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 859;

DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` = 859;
INSERT INTO `dc_dungeon_mythic_profile` (`map_id`, `name`, `heroic_enabled`, `base_health_mult`, `base_damage_mult`, `mythic_level_normal`, `mythic_level_elite`, `mythic_level_boss`, `death_budget`, `loot_ilvl`, `reward_band`, `spell_level`) VALUES
(859, 'Zul''Gurub (Cataclysm)', 0, 1.35, 1.2, 230, 231, 232, 12, 742, 1, 170);

DELETE FROM `dc_dungeon_setup` WHERE `map_id` = 859;
INSERT INTO `dc_dungeon_setup` (`map_id`, `dungeon_name`, `expansion`, `mythic_plus_enabled`, `notes`) VALUES
(859, 'Zul''Gurub (Cataclysm)', 3, 1, 'Level 230 endgame');

DELETE FROM `dc_dungeon_entrances` WHERE `dungeon_map` = 859;
INSERT INTO `dc_dungeon_entrances` (`dungeon_map`, `entrance_map`, `entrance_x`, `entrance_y`, `entrance_z`, `entrance_o`, `comment`) VALUES
(859, 752, -7434.57, -2266.4, -270.2, 1.178407, 'Zul''Gurub (Cataclysm) - in front of the portal');

DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` = 859;
INSERT INTO `dc_mplus_dungeons` (`dungeon_id`, `dungeon_name`, `short_name`, `min_level`, `base_timer`, `boss_count`, `difficulty_rating`, `teleport_x`, `teleport_y`, `teleport_z`, `teleport_o`) VALUES
(859, 'Zul''Gurub (Cataclysm)', 'ZG', 230, 2100, 6, 4, -11916, -1253.71, 92.2921, 4.71239);

-- the quest master of the server; 38126 = Bloodslayer T'ara
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 859;
INSERT INTO `dc_dungeon_npc_mapping` (`map_id`, `quest_master_entry`, `dungeon_name`, `expansion`, `min_level`, `max_level`, `display_id`) VALUES
(859, 700100, 'Zul''Gurub (Cataclysm)', 3, 166, 190, 38126);

DELETE FROM `instance_template` WHERE `map` = 859;
INSERT INTO `instance_template` (`map`, `parent`, `script`) VALUES
(859, 752, 'instance_zulgurub_zg859');

DELETE FROM `dungeon_access_template` WHERE `map_id` = 859;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(1322, 859, 0, 166, 0, 0, 'Zul''Gurub (Cataclysm)'),
(1323, 859, 1, 186, 255, 0, 'Zul''Gurub (Cataclysm) - Heroic'),
(1324, 859, 2, 230, 255, 0, 'Zul''Gurub (Cataclysm) - Mythic');

DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (333, 334);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(333, 'Zul''Gurub (Cataclysm)', -11916, -1253.71, 92.2921, 4.71239, 15595),
(334, 'Zul''Gurub (Cataclysm) (Heroic)', -11916, -1253.71, 92.2921, 4.71239, 15595);

DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3920 AND 3937;
INSERT INTO `instance_encounters` (`entry`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3920, 52155, 0, 'Zul''Gurub (Cataclysm) (normal) - High Priest Venoxis'),
(3921, 52151, 0, 'Zul''Gurub (Cataclysm) (normal) - Bloodlord Mandokir'),
(3922, 52258, 0, 'Zul''Gurub (Cataclysm) (normal) - Cache of Madness'),
(3923, 52059, 0, 'Zul''Gurub (Cataclysm) (normal) - High Priestess Kilnara'),
(3924, 52053, 0, 'Zul''Gurub (Cataclysm) (normal) - Zanzil'),
(3925, 52148, 333, 'Zul''Gurub (Cataclysm) (normal) - Jin''do the Godbreaker'),
(3926, 52155, 0, 'Zul''Gurub (Cataclysm) (heroic) - High Priest Venoxis'),
(3927, 52151, 0, 'Zul''Gurub (Cataclysm) (heroic) - Bloodlord Mandokir'),
(3928, 52258, 0, 'Zul''Gurub (Cataclysm) (heroic) - Cache of Madness'),
(3929, 52059, 0, 'Zul''Gurub (Cataclysm) (heroic) - High Priestess Kilnara'),
(3930, 52053, 0, 'Zul''Gurub (Cataclysm) (heroic) - Zanzil'),
(3931, 52148, 334, 'Zul''Gurub (Cataclysm) (heroic) - Jin''do the Godbreaker'),
(3932, 52155, 0, 'Zul''Gurub (Cataclysm) (Mythic) - High Priest Venoxis'),
(3933, 52151, 0, 'Zul''Gurub (Cataclysm) (Mythic) - Bloodlord Mandokir'),
(3934, 52258, 0, 'Zul''Gurub (Cataclysm) (Mythic) - Cache of Madness'),
(3935, 52059, 0, 'Zul''Gurub (Cataclysm) (Mythic) - High Priestess Kilnara'),
(3936, 52053, 0, 'Zul''Gurub (Cataclysm) (Mythic) - Zanzil'),
(3937, 52148, 0, 'Zul''Gurub (Cataclysm) (Mythic) - Jin''do the Godbreaker');

-- 11160 way in, 11161 way out, 11162 the foot of the ramp to Mandokir (Cataclysm has it too, nothing uses it)
DELETE FROM `areatrigger` WHERE `entry` IN (11160, 11161, 11162);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `length`, `width`, `height`, `orientation`) VALUES
(11160, 752, -7438.74, -2276.48, -265, 4, 9, 10, 1.1784),
(11161, 859, -11916.7, -1204, 95, 20, 35, 30, 0),
(11162, 859, -12067.3, -1785.23, 68, 58.43, 19.57, 15, 0.7169);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11160, 11161);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(11160, 'Zul''Gurub (Cataclysm) - Entrance', 859, -11916, -1253.71, 92.2921, 4.71239),
(11161, 'Zul''Gurub (Cataclysm) - Exit', 752, -7434.57, -2266.4, -270.2, 1.178407);

-- The portal to see, one for each difficulty that a player has chosen; the client shows the right one.
DELETE FROM `gameobject` WHERE `guid` BETWEEN 7230001 AND 7230999 AND `map` = 752 AND `id` IN (859000, 859001);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`) VALUES
(7230025, 859000, 752, -7438.39, -2275.64, -268, 1.178407, 0.555699, 0.8313836, 300, 100, 1),
(7230026, 859001, 752, -7438.39, -2275.64, -268, 1.178407, 0.555699, 0.8313836, 300, 100, 1);

-- The graveyard nearest to the way in, for both sides
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 17213 AND `ID` = 15345;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Comment`) VALUES
(15345, 17213, 'Zul''Gurub (Cataclysm) - DC752 Un''Goro Crater, The Marshlands (Cata WSL 450)');

DELETE FROM `game_tele` WHERE `id` IN (5842024, 5842025);
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`) VALUES
(5842024, -7434.57, -2266.4, -270.2, 1.178407, 752, 'ZulGurubCata'),
(5842025, -11916, -1253.71, 92.2921, 4.71239, 859, 'ZulGurubCataInside');

DELETE FROM `dc_teleporter` WHERE `id` = 178;
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `comment`, `icon`, `name`, `map`, `x`, `y`, `z`, `o`) VALUES
(178, 170, 2, 'Un''Goro, exit 11161 arrival; map 859', 2, 'Zul''Gurub (166+)', 752, -7434.57, -2266.4, -270.2, 1.178407);
