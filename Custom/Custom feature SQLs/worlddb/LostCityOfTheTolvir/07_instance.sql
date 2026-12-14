-- Lost City of the Tol'vir (map 755): instance, entrance / exit, encounters, LFG, access, graveyard, .tele
--
-- Needs 03_ (the encounter credits name boss entries). Ids match the step-2 DBC rows:
--   * instance_template: script instance_lost_city_of_the_tolvir (src/server/scripts/DC/LostCityOfTheTolvir).
--   * areatrigger + areatrigger_teleport: 6620 is the entrance box on Uldum (752), 6488 the exit box inside. This core
--     reads trigger shapes from the world table `areatrigger`, not from AreaTrigger.dbc.
--   * instance_encounters: DungeonEncounter 1052-1055 (normal), 1587-1590 (heroic), 1591-1594 (DC Mythic). Credit is
--     the normal boss entry (heroic kills report the base entry); the last boss carries the LFG dungeon on normal
--     (312) and heroic (325).
--   * lfg_dungeon_template 312 / 325: entrance = the 6620 trigger's target inside.
--   * dungeon_access_template: the band's levels, normal 164, heroic and Mythic 168. Ids are the next free ones.
--   * graveyard_zone: Cata links the zone to Uldum graveyard 1820, which is game_graveyard 1820 here (Uldum 752).
--   * game_tele: ".tele LostCity" = outside the entrance on Uldum (the exit trigger's target), ".tele LostCityInside"
--     = the entrance inside. Ids are the next free ones.

-- ---------------------------------------------------------------------------
-- instance_template
-- ---------------------------------------------------------------------------
DELETE FROM `instance_template` WHERE `map` = 755;
INSERT INTO `instance_template` (`map`, `parent`, `script`, `allowMount`) VALUES
(755,0,'instance_lost_city_of_the_tolvir',0);

-- ---------------------------------------------------------------------------
-- areatrigger + areatrigger_teleport
-- ---------------------------------------------------------------------------
DELETE FROM `areatrigger` WHERE `entry` IN (6488,6620);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(6620,752,-10688,-1309.1,17.6616,0,5,10,10,0.218),
(6488,755,-10685.1,-1307.53,18.1523,0,10,20,20,0.2456);

DELETE FROM `areatrigger_teleport` WHERE `ID` IN (6488,6620);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`,
    `target_position_z`, `target_orientation`) VALUES
(6620,'Lost City of the Tol''vir - Entrance',755,-10700.4,-1312.69,17.6029,3.45575),
(6488,'Lost City of the Tol''vir - Exit',752,-10679.7,-1307.1,17.3427,0.349066);

-- ---------------------------------------------------------------------------
-- instance_encounters
-- ---------------------------------------------------------------------------
DELETE FROM `instance_encounters` WHERE `entry` IN (1052,1053,1054,1055,1587,1588,1589,1590,1591,1592,1593,1594);
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(1052,0,44577,0,'General Husam'),
(1053,0,43612,0,'High Prophet Barim'),
(1054,0,43614,0,'Lockmaw'),
(1055,0,44819,312,'Siamat'),
(1587,0,44577,0,'General Husam (Heroic)'),
(1588,0,43612,0,'High Prophet Barim (Heroic)'),
(1589,0,43614,0,'Lockmaw (Heroic)'),
(1590,0,44819,325,'Siamat (Heroic)'),
(1591,0,44577,0,'General Husam (Mythic)'),
(1592,0,43612,0,'High Prophet Barim (Mythic)'),
(1593,0,43614,0,'Lockmaw (Mythic)'),
(1594,0,44819,0,'Siamat (Mythic)');

-- ---------------------------------------------------------------------------
-- lfg_dungeon_template
-- ---------------------------------------------------------------------------
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (312,325);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(312,'Lost City of the Tol''vir',-10700.4,-1312.69,17.6029,3.45575,15595),
(325,'Lost City of the Tol''vir (Heroic)',-10700.4,-1312.69,17.6029,3.45575,15595);

-- ---------------------------------------------------------------------------
-- dungeon_access_template (level gating)
-- ---------------------------------------------------------------------------
DELETE FROM `dungeon_access_template` WHERE `map_id` = 755;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`)
SELECT MAX(`id`) + 1, 755, 0, 164, 0, 0, 'Lost City of the Tol''vir' FROM `dungeon_access_template`;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`)
SELECT MAX(`id`) + 1, 755, 1, 168, 255, 0, 'Lost City of the Tol''vir - Heroic' FROM `dungeon_access_template`;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`)
SELECT MAX(`id`) + 1, 755, 2, 168, 255, 0, 'Lost City of the Tol''vir - Mythic' FROM `dungeon_access_template`;

-- ---------------------------------------------------------------------------
-- graveyard_zone
-- ---------------------------------------------------------------------------
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 5396;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(1820,5396,0,'Uldum, Graveyard 002 - Lost City of the Tol''vir');

-- ---------------------------------------------------------------------------
-- game_tele
-- ---------------------------------------------------------------------------
DELETE FROM `game_tele` WHERE `name` IN ('LostCity','LostCityInside');
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`)
SELECT MAX(`id`) + 1, -10679.7, -1307.1, 17.3427, 0.349066, 752, 'LostCity' FROM `game_tele`;
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`)
SELECT MAX(`id`) + 1, -10700.4, -1312.69, 17.6029, 3.45575, 755, 'LostCityInside' FROM `game_tele`;
