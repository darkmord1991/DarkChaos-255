-- Takes 2026_12_25_24_credit_at_once.sql back.

UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 88115 AND `source_type` = 0 AND `id` = 0 AND `link` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 88115 AND `source_type` = 0 AND `id` IN (1);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 97140 AND `source_type` = 0 AND `id` = 9 AND `link` = 17;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97140 AND `source_type` = 0 AND `id` IN (17);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 99563 AND `source_type` = 0 AND `id` = 0 AND `link` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99563 AND `source_type` = 0 AND `id` IN (2);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 99564 AND `source_type` = 0 AND `id` = 0 AND `link` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99564 AND `source_type` = 0 AND `id` IN (2);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 101499 AND `source_type` = 0 AND `id` = 1 AND `link` = 6;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101499 AND `source_type` = 0 AND `id` IN (6);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 107632 AND `source_type` = 0 AND `id` = 6 AND `link` = 12;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107632 AND `source_type` = 0 AND `id` IN (12);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 107961 AND `source_type` = 0 AND `id` = 0 AND `link` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107961 AND `source_type` = 0 AND `id` IN (1);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 107962 AND `source_type` = 0 AND `id` = 0 AND `link` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107962 AND `source_type` = 0 AND `id` IN (1);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 107964 AND `source_type` = 0 AND `id` = 0 AND `link` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107964 AND `source_type` = 0 AND `id` IN (1);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 108344 AND `source_type` = 0 AND `id` = 0 AND `link` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108344 AND `source_type` = 0 AND `id` IN (3);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 108345 AND `source_type` = 0 AND `id` = 0 AND `link` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108345 AND `source_type` = 0 AND `id` IN (3);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 108346 AND `source_type` = 0 AND `id` = 0 AND `link` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108346 AND `source_type` = 0 AND `id` IN (3);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 108347 AND `source_type` = 0 AND `id` = 0 AND `link` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108347 AND `source_type` = 0 AND `id` IN (3);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 110680 AND `source_type` = 0 AND `id` = 0 AND `link` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110680 AND `source_type` = 0 AND `id` IN (1);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` = 0 AND `link` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` IN (3);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` = 1 AND `link` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110698 AND `source_type` = 0 AND `id` IN (4);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 112055 AND `source_type` = 0 AND `id` = 0 AND `link` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112055 AND `source_type` = 0 AND `id` IN (4);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 115557 AND `source_type` = 0 AND `id` = 0 AND `link` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115557 AND `source_type` = 0 AND `id` IN (3, 4);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 115710 AND `source_type` = 0 AND `id` = 0 AND `link` = 14;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 115710 AND `source_type` = 0 AND `id` IN (14);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 116085 AND `source_type` = 0 AND `id` = 0 AND `link` = 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116085 AND `source_type` = 0 AND `id` IN (5);

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (10834400, 10834500, 10834600, 10834700) AND `source_type` = 9 AND `id` = 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(10834400, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 107636, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'killcredit'),
(10834500, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 107636, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'killcredit'),
(10834600, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 107636, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'killcredit'),
(10834700, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 107636, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'killcredit');
