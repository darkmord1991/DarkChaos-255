-- Takes 344_quest_bosses_health.sql back.

UPDATE `creature_template` SET `HealthModifier` = 30 WHERE `entry` = 3639726;
UPDATE `creature_template` SET `HealthModifier` = 10 WHERE `entry` = 3641255;
UPDATE `creature_template` SET `HealthModifier` = 15 WHERE `entry` = 3640998;
