-- Undo of 52_swarm_creatures.sql

UPDATE `creature_template` SET `HealthModifier` = 0.915, `DamageModifier` = 0.8278 WHERE `entry` = 57396;
UPDATE `creature_template` SET `HealthModifier` = 0.22, `DamageModifier` = 0.5611 WHERE `entry` = 67087;
