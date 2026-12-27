-- Way back of 10_behaviour_and_boss_credits.sql.
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3799 AND 3837;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` = 5700000;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND ((`SourceEntry` IN (17179, 17190, 27201) AND `ElseGroup` = 20) OR (`SourceEntry` = 27203 AND `ElseGroup` = 21));
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` IN (5700003, 5700004) AND `id` IN (9, 10)) OR (`entryorguid` = 5700009 AND `id` = 7));
