-- Undo of 24_boss_immunities.sql (world database).
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` IN (4030002, 4030003, 4030004, 4030005) AND `CreatureImmunitiesId` = -361;
UPDATE `creature_template` SET `CreatureImmunitiesId` = 0 WHERE `entry` = 4030001 AND `CreatureImmunitiesId` = -286;
