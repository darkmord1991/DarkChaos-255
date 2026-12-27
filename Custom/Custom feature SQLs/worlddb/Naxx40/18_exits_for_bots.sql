-- Naxxramas 160 (map 2921): the four exits in the middle of the hub get the usual exit rows. For acore_world. No build.
-- Bot run of 2026-12-26, 20:54 CET: on the way from the Spider Wing to the Plague Wing the tank walked through the block in the hub and was
-- sent outside, four times, and the run ended. The bot runs leave a trigger alone when it has a row here. These four had a script only.
-- For players nothing changes: the script (naxx_exit_trigger) still comes first and leads to the same place.
-- Works at once after `.reload areatrigger_teleport`, or from the next server start.
-- Safe to run twice. Way back: 18_exits_for_bots_undo.sql
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (6951, 6952, 6953, 6954);
INSERT INTO `areatrigger_teleport` (`ID`, `Name`, `target_map`, `target_position_x`, `target_position_y`, `target_position_z`, `target_orientation`) VALUES
(6951, 'Naxxramas 160 - Exit 1', 751, 3113, -3870.5, 138.6, 3.2),
(6952, 'Naxxramas 160 - Exit 2', 751, 3113, -3870.5, 138.6, 3.2),
(6953, 'Naxxramas 160 - Exit 3', 751, 3113, -3870.5, 138.6, 3.2),
(6954, 'Naxxramas 160 - Exit 4', 751, 3113, -3870.5, 138.6, 3.2);
