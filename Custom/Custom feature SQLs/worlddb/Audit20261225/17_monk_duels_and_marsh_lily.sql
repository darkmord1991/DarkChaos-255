-- Three quests nobody can finish, and one map marker (2026-12-25)
--
-- 1. Zhi-Zhi, the Dextrous 29633 and Husshun, the Wizened 29634 (Jade Forest, Tian Monastery): both monks carry the flag
--    "players cannot attack" and nothing takes it away, so the duel never starts. They get the flags of Xiao, the third monk, whose
--    duel works. Zhi-Zhi now also turns hostile only for a player who has the quest, as the other two do.
-- 2. Learn and Grow V 30257 (Valley of the Four Winds): the Marsh Lily lies in every Dark Soil for a player with the quest, no
--    longer in 3 of 100.
-- 3. The Savior of Stoneplow 30627 (Krasarang Wilds): the map marker stands on the Ik'thik Colossus itself, no longer 18 yards behind it.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 17_monk_duels_and_marsh_lily_revert.sql

UPDATE `creature_template` SET `unit_flags` = 32768 WHERE `entry` IN (54924, 54925);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 54924 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 54924, 0, 0, 9, 0, 29633, 0, 0, 0, 0, 0, '', 'Zhi-Zhi - the duel starts only for a player with Zhi-Zhi, the Dextrous 29633');

UPDATE `gameobject_loot_template` SET `Chance` = 100 WHERE `Entry` = 41367 AND `Item` = 79269;

UPDATE `quest_poi_points` SET `X` = -356, `Y` = 2423 WHERE `QuestID` = 30627 AND `Idx1` = 1 AND `Idx2` = 0;
