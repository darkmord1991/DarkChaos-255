-- Undo of 05_hot_spots_and_soldiers.sql

UPDATE `creature_template` SET `unit_flags` = 0, `flags_extra` = 0 WHERE `entry` = 41216;
UPDATE `creature_template` SET `HealthModifier` = 1, `DamageModifier` = 1 WHERE `entry` = 48713;
UPDATE `creature_template` SET `HealthModifier` = 2.9202, `DamageModifier` = 1.3469 WHERE `entry` = 48631;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` = 48720;
