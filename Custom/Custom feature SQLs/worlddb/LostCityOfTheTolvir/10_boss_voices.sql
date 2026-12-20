-- Lost City of the Tol'vir (map 755): boss voices. Written 2026-12-17; the owner applies.
--
-- The port left these creature_text lines silent (Sound 0) although Cata voices them. The Sound ids are
-- Cata's own (broadcast_text SoundKitID, else the same line in the Cata world DBs).
-- SoundEntries 19733-21889 (15 rows, Cata ids) carry the Cata voice files (.ogg).
--
-- ORDER: the worldserver must load a SoundEntries.dbc that has these ids first (Custom/DBCs and the Windows
-- server dbc folder have them since 2026-12-17): a creature_text Sound the server DBC lacks is zeroed at load
-- with one error per line. Then `.reload creature_text` or a restart. Guarded: only lines still at Sound 0
-- change. Revert: 10_boss_voices_revert.sql.

-- 43612 High Prophet Barim
UPDATE `creature_text` SET `Sound` = 19735 WHERE `CreatureID` = 43612 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 19738 WHERE `CreatureID` = 43612 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 19736 WHERE `CreatureID` = 43612 AND `GroupID` = 1 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 19737 WHERE `CreatureID` = 43612 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 19733 WHERE `CreatureID` = 43612 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
-- 44577 General Husam
UPDATE `creature_text` SET `Sound` = 21886 WHERE `CreatureID` = 44577 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21889 WHERE `CreatureID` = 44577 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21888 WHERE `CreatureID` = 44577 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21887 WHERE `CreatureID` = 44577 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21885 WHERE `CreatureID` = 44577 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 0;
-- 44819 Siamat
UPDATE `creature_text` SET `Sound` = 20231 WHERE `CreatureID` = 44819 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20227 WHERE `CreatureID` = 44819 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20228 WHERE `CreatureID` = 44819 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20232 WHERE `CreatureID` = 44819 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20226 WHERE `CreatureID` = 44819 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
