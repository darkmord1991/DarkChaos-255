-- Crescent Grove: takes back 20_boss_health.sql
UPDATE `creature_template` SET `HealthModifier` = 150 WHERE `entry` IN (4020001, 4020002, 4020005, 4020006);
UPDATE `creature_template` SET `HealthModifier` = 75 WHERE `entry` IN (4020003, 4020004);
UPDATE `creature_template` SET `HealthModifier` = 200 WHERE `entry` = 4020007;
UPDATE `creature_template` SET `HealthModifier` = 45 WHERE `entry` IN (4020151, 4020152, 4020153);
