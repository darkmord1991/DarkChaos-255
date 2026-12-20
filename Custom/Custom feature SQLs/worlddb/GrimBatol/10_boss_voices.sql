-- Grim Batol (map 670): boss voices. Written 2026-12-17; the owner applies.
--
-- The port left these creature_text lines silent (Sound 0) although Cata voices them. The Sound ids are
-- Cata's own (broadcast_text SoundKitID, else the same line in the Cata world DBs).
-- SoundEntries 18523-18949 (28 rows, Cata ids) carry the Cata voice files (.ogg).
--
-- ORDER: the worldserver must load a SoundEntries.dbc that has these ids first (Custom/DBCs and the Windows
-- server dbc folder have them since 2026-12-17): a creature_text Sound the server DBC lacks is zeroed at load
-- with one error per line. Then `.reload creature_text` or a restart. Guarded: only lines still at Sound 0
-- change. Revert: 10_boss_voices_revert.sql.

-- 39625 General Umbriss
UPDATE `creature_text` SET `Sound` = 18537 WHERE `CreatureID` = 39625 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18536 WHERE `CreatureID` = 39625 AND `GroupID` = 0 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18530 WHERE `CreatureID` = 39625 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18535 WHERE `CreatureID` = 39625 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18531 WHERE `CreatureID` = 39625 AND `GroupID` = 2 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18532 WHERE `CreatureID` = 39625 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
-- 40177 Forgemaster Throngus
UPDATE `creature_text` SET `Sound` = 18943 WHERE `CreatureID` = 40177 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18947 WHERE `CreatureID` = 40177 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18949 WHERE `CreatureID` = 40177 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18948 WHERE `CreatureID` = 40177 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18944 WHERE `CreatureID` = 40177 AND `GroupID` = 8 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18945 WHERE `CreatureID` = 40177 AND `GroupID` = 8 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18946 WHERE `CreatureID` = 40177 AND `GroupID` = 9 AND `ID` = 0 AND `Sound` = 0;
-- 40319 Drahga Shadowburner
UPDATE `creature_text` SET `Sound` = 18610 WHERE `CreatureID` = 40319 AND `GroupID` = 1 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18619 WHERE `CreatureID` = 40319 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18616 WHERE `CreatureID` = 40319 AND `GroupID` = 3 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18621 WHERE `CreatureID` = 40319 AND `GroupID` = 4 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18612 WHERE `CreatureID` = 40319 AND `GroupID` = 5 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18611 WHERE `CreatureID` = 40319 AND `GroupID` = 5 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18614 WHERE `CreatureID` = 40319 AND `GroupID` = 6 AND `ID` = 0 AND `Sound` = 0;
-- 40320 Valiona
UPDATE `creature_text` SET `Sound` = 18523 WHERE `CreatureID` = 40320 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18524 WHERE `CreatureID` = 40320 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
-- 40484 Erudax
UPDATE `creature_text` SET `Sound` = 18638 WHERE `CreatureID` = 40484 AND `GroupID` = 0 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18644 WHERE `CreatureID` = 40484 AND `GroupID` = 2 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18646 WHERE `CreatureID` = 40484 AND `GroupID` = 3 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18640 WHERE `CreatureID` = 40484 AND `GroupID` = 6 AND `ID` = 0 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18639 WHERE `CreatureID` = 40484 AND `GroupID` = 6 AND `ID` = 1 AND `Sound` = 0;
UPDATE `creature_text` SET `Sound` = 18641 WHERE `CreatureID` = 40484 AND `GroupID` = 7 AND `ID` = 0 AND `Sound` = 0;
