-- Three portals in Dalaran (to Azsuna, down to the Chamber of the Guardian and back up) used a model that the client does not have; they get the clickable portal of the original game.
-- For the database acore_world. Only the rows that differ from the live tables of 2026-12-24 17:15 CET. Can be run again.
-- Undo: 2026_12_24_04_portal_looks_undo.sql

SET NAMES utf8mb4 COLLATE utf8mb4_unicode_ci;

-- gameobject_template: 3 rows
DELETE FROM `gameobject_template` WHERE `entry` IN (4102001, 4102004, 4102005);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(4102001, 22, 9320, 'Portal to Azsuna', '', '', '', 1.0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', '', 0),
(4102004, 22, 9320, 'Chamber of the Guardian', '', '', '', 1.0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', '', 0),
(4102005, 22, 9320, 'Portal to the city', '', '', '', 1.0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartGameObjectAI', '', 0);
