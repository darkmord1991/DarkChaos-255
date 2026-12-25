-- Takes 09_firelord_and_thermometer.sql back (database: acore_world, 2026-12-24)

UPDATE `creature_template` SET `KillCredit1` = 0, `HealthModifier` = 500 WHERE `entry` = 3641634;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 16378 AND `SourceId` = 0 AND `ElseGroup` = 1;
