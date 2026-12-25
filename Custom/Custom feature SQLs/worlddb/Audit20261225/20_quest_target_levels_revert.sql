-- Way back of 20_quest_target_levels.sql

UPDATE `creature_template` SET `minlevel` = 188, `maxlevel` = 188, `HealthModifier` = 1.0423, `DamageModifier` = 0.8219 WHERE `entry` = 48197;
UPDATE `creature_template` SET `minlevel` = 176, `maxlevel` = 178 WHERE `entry` IN (43654, 45192, 45580, 45581, 45767, 45998, 46108, 46109, 46551);
UPDATE `creature_template` SET `minlevel` = 181, `maxlevel` = 183 WHERE `entry` IN (47416, 48712, 48762);
UPDATE `creature_template` SET `minlevel` = 168, `maxlevel` = 169 WHERE `entry` = 48757;
UPDATE `creature_template` SET `minlevel` = 164, `maxlevel` = 166 WHERE `entry` = 51199;
