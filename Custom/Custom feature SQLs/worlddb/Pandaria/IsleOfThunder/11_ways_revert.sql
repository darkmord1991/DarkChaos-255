-- Undo 11_ways.sql (every key was free before it).
DELETE FROM `game_tele` WHERE `name` IN ('IsleOfThunder', 'IsleOfThunderVioletRise', 'IsleOfThunderDawnseeker');
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (8886, 8887);
DELETE FROM `areatrigger` WHERE `entry` IN (8886, 8887);
DELETE FROM `graveyard_zone` WHERE `ID` IN (4473, 4474, 4475, 4476, 4477, 4478, 4480, 4490, 4509) AND `GhostZone` IN (6507, 6580, 6583, 6584, 6587, 6588, 6589, 6590, 6591, 6592, 6593, 6622, 6726, 6727);
DELETE FROM `game_graveyard` WHERE `ID` IN (4473, 4474, 4475, 4476, 4477, 4478, 4480, 4490, 4509);
DELETE FROM `gameobject` WHERE `guid` IN (3880010, 3880011);
DELETE FROM `creature` WHERE `guid` IN (3880010, 3880011, 3880020, 3880021, 3880022, 3880023, 3880024, 3880025, 3880026, 3880027, 3880028);
