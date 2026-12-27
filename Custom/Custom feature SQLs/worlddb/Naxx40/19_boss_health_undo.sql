-- Takes 19_boss_health.sql back. For acore_world.
UPDATE `creature_template` SET `HealthModifier` = 326.1529 WHERE `entry` = 351009; -- Anub'Rekhan
UPDATE `creature_template` SET `HealthModifier` = 260.9224 WHERE `entry` = 351007; -- Faerlina
UPDATE `creature_template` SET `HealthModifier` = 293.5376 WHERE `entry` = 351006; -- Maexxna
UPDATE `creature_template` SET `HealthModifier` = 326.1529 WHERE `entry` = 351008; -- Noth
UPDATE `creature_template` SET `HealthModifier` = 358.7682 WHERE `entry` = 351005; -- Heigan
UPDATE `creature_template` SET `HealthModifier` = 1043.6894 WHERE `entry` = 351020; -- Loatheb
UPDATE `creature_template` SET `HealthModifier` = 391.3835 WHERE `entry` = 351036; -- Razuvious
UPDATE `creature_template` SET `HealthModifier` = 782.7671 WHERE `entry` = 351028; -- Patchwerk
UPDATE `creature_template` SET `HealthModifier` = 423.9988 WHERE `entry` = 351003; -- Grobbulus
UPDATE `creature_template` SET `HealthModifier` = 326.1529 WHERE `entry` = 351004; -- Gluth
UPDATE `creature_template` SET `HealthModifier` = 619.6906 WHERE `entry` = 351018; -- Sapphiron

UPDATE `smart_scripts` SET `event_param1` = 3000, `event_param2` = 3000, `event_param3` = 5000, `event_param4` = 5000,
  `action_type` = 11, `action_param2` = 0, `action_param3` = 0
WHERE `entryorguid` = 351016 AND `source_type` = 0 AND `id` = 0 AND `action_param1` = 947059;
