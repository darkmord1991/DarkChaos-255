-- Undo of 10_quest_item_spells_2.sql; the spells may stay in the tables
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 58254;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 44967;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 60861;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61038;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 61302;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 64301;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 63698;
UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 64300;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3733183, 3645475, 3645695, 3748317, 3748454);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` BETWEEN 40 AND 43 AND `entryorguid` IN (42900, 3645166, 3645475, 3645695, 3733183, 3748317, 3748454);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (62506, 80351, 84973, 89892, 90114, 90156)) OR (`SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (84375, 85252));
