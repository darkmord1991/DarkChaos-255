-- Deepholm (map 646): takes 51_living_and_dead.sql back.

UPDATE `creature_template` SET `unit_flags` = 537166592, `unit_flags2` = 33556481, `dynamicflags` = 32 WHERE `entry` = 42916;
UPDATE `creature_template` SET `unit_flags` = 570721024, `unit_flags2` = 33556481, `dynamicflags` = 32 WHERE `entry` IN (43234, 43250, 43995);
UPDATE `creature_template` SET `HealthModifier` = 1, `DamageModifier` = 4.97102, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 42916;
UPDATE `creature_template` SET `HealthModifier` = 1, `DamageModifier` = 6.27537, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 43234;
UPDATE `creature_template` SET `HealthModifier` = 1, `DamageModifier` = 5.78632, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 43250;
UPDATE `creature_template` SET `HealthModifier` = 1, `DamageModifier` = 5.5118, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 43995;
UPDATE `creature_template_addon` SET `auras` = '29266' WHERE `entry` IN (42916, 43228, 43234, 43250, 43995, 44886);
UPDATE `creature_template_addon` SET `auras` = '83004 29266' WHERE `entry` = 44885;
UPDATE `creature` SET `dynamicflags` = 0 WHERE `map` = 646 AND ((`id` = 42916 AND `unit_flags` = 536904448) OR (`id` IN (43250, 43995) AND `unit_flags` = 570458880));
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid` SET a.`bytes1` = 0
WHERE c.`map` = 646 AND ((c.`id` = 42916 AND c.`unit_flags` = 536904448) OR (c.`id` = 43250 AND c.`unit_flags` = 570458880));
DELETE FROM `creature_addon` WHERE `guid` = 9805229;
