-- Two quests that could not be finished: The Firelord (Hyjal) and Finding the Source (Un'Goro)
-- (database: acore_world, 2026-12-24)
--
-- The Firelord (25551, the last quest of the Hyjal story, map 750): the quest counts a Ragnaros (40793) that was never
-- placed. The one that stands in the arena behind the portal of the spire (3641634) gave no credit and had 37 million
-- health at level 120, more than an hour of work for one player. He counts now and has the health of King Moltron, the
-- other elite of that level: 1.1 million.
-- Finding the Source (24742 and 974, map 752): the thermometer worked only on the eight stock markers, seven of which give
-- no credit. The 28 hot spots around the volcano have had their credit script from the start, but the thermometer never
-- found them. Now it does. The stock quest on the old Kalimdor map stays as it is, there are no such hot spots.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 09_firelord_and_thermometer.revert.sql

UPDATE `creature_template` SET `KillCredit1` = 40793, `HealthModifier` = 15 WHERE `entry` = 3641634;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 16378 AND `SourceId` = 0 AND `ElseGroup` = 1;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 16378, 0, 1, 31, 0, 3, 41216, 0, 0, 0, 0, '', 'Temperature Reading - Also hits the Hot Spots of map 752');
