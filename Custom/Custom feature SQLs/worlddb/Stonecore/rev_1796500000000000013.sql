-- The Stonecore (map 725): encounters, dungeon finder, level gating, graveyard, .tele
--
-- Needs rev ...009 (the encounter credits name boss entries). instance_template, the entrance / exit area triggers
-- and the intro triggers are in rev ...007.
--
--   * instance_encounters: one row per DungeonEncounter.dbc row the 12-05 DBC pass added (normal 1056-1059, heroic
--     1579-1582, DC Mythic 1583-1586), credited by kill of the normal boss entry, as for the other dungeons here.
--     Azil is the last boss: her rows close LFG dungeon 307 (normal) / 320 (heroic).
--   * lfg_dungeon_template 307 / 320: entrance = the 6196 trigger's target inside.
--   * dungeon_access_template 221-223 (the next free ids; 1-220 are used): Cata's levels, normal 82 and heroic 85,
--     Mythic 85 like heroic; heroic / Mythic max_level 255 as in the other DC rows. These are the numbers to change
--     once Deepholm's level band is decided (LFGDungeons.dbc 307 / 320 say 82-85 too).
--   * graveyard_zone: zone 16874 had no graveyard, so a release inside sent players to the default capital one (and
--     logged "graveyard_zone incomplete"). Cata links the Stonecore to Deepholm's Temple of Earth graveyard (TC 1757),
--     which is game_graveyard 15301 here.
--   * game_tele: ".tele Stonecore" = outside the entrance in Deepholm (the exit trigger's target), ".tele
--     StonecoreInside" = the entrance inside the instance. ids = the next free ones when applied.

-- ---------------------------------------------------------------------------
-- instance_encounters
-- ---------------------------------------------------------------------------
DELETE FROM `instance_encounters` WHERE `entry` IN (1056,1057,1058,1059,1579,1580,1581,1582,1583,1584,1585,1586);
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(1056,0,43438,0,'Corborus'),
(1059,0,43214,0,'Slabhide'),
(1058,0,42188,0,'Ozruk'),
(1057,0,42333,307,'High Priestess Azil'),
(1579,0,43438,0,'Corborus (Heroic)'),
(1580,0,43214,0,'Slabhide (Heroic)'),
(1581,0,42188,0,'Ozruk (Heroic)'),
(1582,0,42333,320,'High Priestess Azil (Heroic)'),
(1583,0,43438,0,'Corborus (Mythic)'),
(1584,0,43214,0,'Slabhide (Mythic)'),
(1585,0,42188,0,'Ozruk (Mythic)'),
(1586,0,42333,0,'High Priestess Azil (Mythic)');

-- ---------------------------------------------------------------------------
-- lfg_dungeon_template
-- ---------------------------------------------------------------------------
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (307,320);
INSERT INTO `lfg_dungeon_template` (`dungeonId`, `name`, `position_x`, `position_y`, `position_z`, `orientation`, `VerifiedBuild`) VALUES
(307,'The Stonecore',851.052,986.474,317.266,0,15595),
(320,'The Stonecore (Heroic)',851.052,986.474,317.266,0,15595);

-- ---------------------------------------------------------------------------
-- dungeon_access_template (level gating)
-- ---------------------------------------------------------------------------
DELETE FROM `dungeon_access_template` WHERE `map_id` = 725;
INSERT INTO `dungeon_access_template` (`id`, `map_id`, `difficulty`, `min_level`, `max_level`, `min_avg_item_level`, `comment`) VALUES
(221,725,0,82,0,0,'The Stonecore'),
(222,725,1,85,255,0,'The Stonecore - Heroic'),
(223,725,2,85,255,0,'The Stonecore - Mythic');

-- ---------------------------------------------------------------------------
-- graveyard_zone
-- ---------------------------------------------------------------------------
DELETE FROM `graveyard_zone` WHERE `GhostZone` = 16874;
INSERT INTO `graveyard_zone` (`ID`, `GhostZone`, `Faction`, `Comment`) VALUES
(15301,16874,0,'Deepholm, Temple of Earth GY - The Stonecore');

-- ---------------------------------------------------------------------------
-- game_tele
-- ---------------------------------------------------------------------------
DELETE FROM `game_tele` WHERE `name` IN ('Stonecore','StonecoreInside');
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`)
SELECT MAX(`id`) + 1, 1023.72, 644.747, 156.672, 1.74533, 646, 'Stonecore' FROM `game_tele`;
INSERT INTO `game_tele` (`id`, `position_x`, `position_y`, `position_z`, `orientation`, `map`, `name`)
SELECT MAX(`id`) + 1, 851.052, 986.474, 317.266, 0, 725, 'StonecoreInside' FROM `game_tele`;
