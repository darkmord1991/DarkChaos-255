-- Keeps map 720 (Firelands) shut for players and bots until every client has its files: a client without them crashes there.
-- Game masters may still enter. Run it before the server gets the row of map 720 in Map.dbc; without that row the server skips
-- this line with a note in its log. Opening it: 12_closed_until_clients_revert.sql, then `.reload disables`.
DELETE FROM `disables` WHERE `sourceType` = 2 AND `entry` = 720;
INSERT INTO `disables` (`sourceType`, `entry`, `flags`, `params_0`, `params_1`, `comment`) VALUES
(2, 720, 15, '', '', 'Firelands: shut until the clients have its files');
