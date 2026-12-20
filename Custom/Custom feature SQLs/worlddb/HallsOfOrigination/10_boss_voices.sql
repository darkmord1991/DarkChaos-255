-- Halls of Origination (map 644): boss voices. Written 2026-12-17; the owner applies.
--
-- The port left these creature_text lines silent (Sound 0) although Cata voices them. The Sound ids are
-- Cata's own (broadcast_text SoundKitID, else the same line in the Cata world DBs).
-- SoundEntries 18552-23710 (48 rows, Cata ids) carry the Cata voice files (.ogg).
--
-- ORDER: the worldserver must load a SoundEntries.dbc that has these ids first (Custom/DBCs and the Windows
-- server dbc folder have them since 2026-12-17): a creature_text Sound the server DBC lacks is zeroed at load
-- with one error per line. Then `.reload creature_text` or a restart. Guarded: only lines still at Sound 0
-- change. Revert: 10_boss_voices_revert.sql.

-- 39378 Rajh
UPDATE `creature_text` SET `Sound` = 18911 WHERE `CreatureID` = 39378 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18912 WHERE `CreatureID` = 39378 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18913 WHERE `CreatureID` = 39378 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18914 WHERE `CreatureID` = 39378 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18910 WHERE `CreatureID` = 39378 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
-- 39425 Temple Guardian Anhuur
UPDATE `creature_text` SET `Sound` = 18580 WHERE `CreatureID` = 39425 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18581 WHERE `CreatureID` = 39425 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18582 WHERE `CreatureID` = 39425 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18579 WHERE `CreatureID` = 39425 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 0;
-- 39428 Earthrager Ptah
UPDATE `creature_text` SET `Sound` = 18905 WHERE `CreatureID` = 39428 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18906 WHERE `CreatureID` = 39428 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18907 WHERE `CreatureID` = 39428 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18908 WHERE `CreatureID` = 39428 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
-- 39587 Isiset
UPDATE `creature_text` SET `Sound` = 18843 WHERE `CreatureID` = 39587 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18845 WHERE `CreatureID` = 39587 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18847 WHERE `CreatureID` = 39587 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18846 WHERE `CreatureID` = 39587 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18842 WHERE `CreatureID` = 39587 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18844 WHERE `CreatureID` = 39587 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 0;
-- 39731 Ammunae
UPDATE `creature_text` SET `Sound` = 18571 WHERE `CreatureID` = 39731 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18572 WHERE `CreatureID` = 39731 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18569 WHERE `CreatureID` = 39731 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18573 WHERE `CreatureID` = 39731 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18574 WHERE `CreatureID` = 39731 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 0;
-- 39732 Setesh
UPDATE `creature_text` SET `Sound` = 18553 WHERE `CreatureID` = 39732 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18554 WHERE `CreatureID` = 39732 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18556 WHERE `CreatureID` = 39732 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18555 WHERE `CreatureID` = 39732 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18552 WHERE `CreatureID` = 39732 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
-- 39788 Anraphet
UPDATE `creature_text` SET `Sound` = 20857 WHERE `CreatureID` = 39788 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20862 WHERE `CreatureID` = 39788 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20861 WHERE `CreatureID` = 39788 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20859 WHERE `CreatureID` = 39788 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20858 WHERE `CreatureID` = 39788 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20856 WHERE `CreatureID` = 39788 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
-- 39908 Brann Bronzebeard
UPDATE `creature_text` SET `Sound` = 20897 WHERE `CreatureID` = 39908 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20898 WHERE `CreatureID` = 39908 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20899 WHERE `CreatureID` = 39908 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20900 WHERE `CreatureID` = 39908 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20902 WHERE `CreatureID` = 39908 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20901 WHERE `CreatureID` = 39908 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20903 WHERE `CreatureID` = 39908 AND `GroupID` = 6 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20904 WHERE `CreatureID` = 39908 AND `GroupID` = 7 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20905 WHERE `CreatureID` = 39908 AND `GroupID` = 8 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20906 WHERE `CreatureID` = 39908 AND `GroupID` = 9 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 20907 WHERE `CreatureID` = 39908 AND `GroupID` = 10 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 23709 WHERE `CreatureID` = 39908 AND `GroupID` = 11 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 23710 WHERE `CreatureID` = 39908 AND `GroupID` = 12 AND `ID` = 0 AND `Sound` = 0;
