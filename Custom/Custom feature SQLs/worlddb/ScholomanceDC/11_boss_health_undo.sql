-- Scholomance (map 822): takes 11_boss_health.sql back. For acore_world.
UPDATE `creature_template` SET `HealthModifier` = 41.9303 WHERE `entry` = 5700027;
UPDATE `creature_template` SET `HealthModifier` = 44.5509 WHERE `entry` IN (5700030, 5700035);
UPDATE `creature_template` SET `HealthModifier` = 39.3097 WHERE `entry` = 5700033;
UPDATE `creature_template` SET `HealthModifier` = 54.5282 WHERE `entry` = 5700025;
