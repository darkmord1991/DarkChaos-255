-- The Vortex Pinnacle (map 657): boss voices. Written 2026-12-17; the owner applies.
--
-- The port left these creature_text lines silent (Sound 0) although Cata voices them. The Sound ids are
-- Cata's own (broadcast_text SoundKitID, else the same line in the Cata world DBs).
-- 20869 was already in SoundEntries.dbc (the VP port added it); only this text never named it.
--
-- ORDER: the worldserver must load a SoundEntries.dbc that has these ids first (Custom/DBCs and the Windows
-- server dbc folder have them since 2026-12-17): a creature_text Sound the server DBC lacks is zeroed at load
-- with one error per line. Then `.reload creature_text` or a restart. Guarded: only lines still at Sound 0
-- change. Revert: 10_boss_voices_revert.sql.

-- 43875 Asaad
UPDATE `creature_text` SET `Sound` = 20869 WHERE `CreatureID` = 43875 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
