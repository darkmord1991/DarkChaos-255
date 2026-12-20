-- The Stonecore (map 725): boss voices. Written 2026-12-17; the owner applies.
--
-- The port left these creature_text lines silent (Sound 0) although Cata voices them. The Sound ids are
-- Cata's own (broadcast_text SoundKitID, else the same line in the Cata world DBs).
-- SoundEntries 21628-21922 (13 rows, Cata ids) carry the Cata voice files (.ogg).
--
-- ORDER: the worldserver must load a SoundEntries.dbc that has these ids first (Custom/DBCs and the Windows
-- server dbc folder have them since 2026-12-17): a creature_text Sound the server DBC lacks is zeroed at load
-- with one error per line. Then `.reload creature_text` or a restart. Guarded: only lines still at Sound 0
-- change. Revert: 10_boss_voices_revert.sql.

-- 42188 Ozruk
UPDATE `creature_text` SET `Sound` = 21919 WHERE `CreatureID` = 42188 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21921 WHERE `CreatureID` = 42188 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21922 WHERE `CreatureID` = 42188 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
-- 42333 High Priestess Azil
UPDATE `creature_text` SET `Sound` = 21634 WHERE `CreatureID` = 42333 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21628 WHERE `CreatureID` = 42333 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21633 WHERE `CreatureID` = 42333 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
-- 43391 Millhouse Manastorm
UPDATE `creature_text` SET `Sound` = 21783 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21784 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 2 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21785 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 3 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21786 WHERE `CreatureID` = 43391 AND `GroupID` = 0 AND `ID` = 4 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21787 WHERE `CreatureID` = 43391 AND `GroupID` = 1 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21788 WHERE `CreatureID` = 43391 AND `GroupID` = 1 AND `ID` = 2 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 21789 WHERE `CreatureID` = 43391 AND `GroupID` = 1 AND `ID` = 3 AND `Sound` = 0;
