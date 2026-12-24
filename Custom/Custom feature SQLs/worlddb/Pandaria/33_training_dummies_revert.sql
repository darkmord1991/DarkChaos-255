UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~256 WHERE `entry` IN (60197, 64446, 70245);
UPDATE `creature` SET `unit_flags` = 0 WHERE `guid` BETWEEN 4459029 AND 4459038 AND `id` = 32666 AND `map` = 1136;
