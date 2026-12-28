-- Takes 02_twilight_flight.sql back.
UPDATE `smart_scripts` SET `link` = 0 WHERE (`entryorguid` = 42918) AND (`source_type` = 0) AND (`id` = 10);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 42918) AND (`source_type` = 0) AND (`id` = 21);
