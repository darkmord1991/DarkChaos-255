-- Emerald Sanctum: takes back 20_trash_tuning.sql

-- 1. Health, damage and money
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 4, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030101; -- Nightmare Whelp
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 4, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030102; -- Dreamscale Dryad
UPDATE `creature_template` SET `HealthModifier` = 50, `DamageModifier` = 6, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030103; -- Verdant Horror
UPDATE `creature_template` SET `HealthModifier` = 50, `DamageModifier` = 6, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030104; -- Dreamwarden
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 4, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030105; -- Fogcaller of the Dream
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 4, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030106; -- Nightmare Bloom
UPDATE `creature_template` SET `HealthModifier` = 50, `DamageModifier` = 6, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030107; -- Slumbering Drakeling
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 4, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030108; -- Dream Corrupter
UPDATE `creature_template` SET `HealthModifier` = 50, `DamageModifier` = 6, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030109; -- Rotbark Ancient
UPDATE `creature_template` SET `HealthModifier` = 25, `DamageModifier` = 4, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4030110; -- Emerald Wisp

-- 2. Spells
UPDATE `smart_scripts` SET `event_param1` = 180000, `event_param3` = 4000, `event_param4` = 12000, `action_param1` = 25297
    WHERE `source_type` = 0 AND `entryorguid` = 4030105 AND `id` = 0;
UPDATE `smart_scripts` SET `event_param1` = 7000, `event_param2` = 11000, `action_param1` = 25806, `comment` = 'Dream Corrupter - In Combat - Cast 25806'
    WHERE `source_type` = 0 AND `entryorguid` = 4030108 AND `id` = 0;
UPDATE `smart_scripts` SET `event_param1` = 3000, `event_param2` = 6000, `event_param3` = 10000, `event_param4` = 14000, `action_param1` = 27383
    WHERE `source_type` = 0 AND `entryorguid` = 4030108 AND `id` = 1;

-- Check
SELECT 'trash types with the old health (want 10)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE (`entry` = 4030101 AND ABS(`HealthModifier` - 25) < 0.01) OR (`entry` = 4030102 AND ABS(`HealthModifier` - 25) < 0.01) OR (`entry` = 4030103 AND ABS(`HealthModifier` - 50) < 0.01) OR (`entry` = 4030104 AND ABS(`HealthModifier` - 50) < 0.01) OR (`entry` = 4030105 AND ABS(`HealthModifier` - 25) < 0.01) OR (`entry` = 4030106 AND ABS(`HealthModifier` - 25) < 0.01) OR (`entry` = 4030107 AND ABS(`HealthModifier` - 50) < 0.01) OR (`entry` = 4030108 AND ABS(`HealthModifier` - 25) < 0.01) OR (`entry` = 4030109 AND ABS(`HealthModifier` - 50) < 0.01) OR (`entry` = 4030110 AND ABS(`HealthModifier` - 25) < 0.01)
UNION ALL SELECT 'changed script rows (want 3)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 4030105 AND `id` = 0 AND `action_param1` = 25297 AND `event_param1` = 180000) OR (`entryorguid` = 4030108 AND `id` = 0 AND `action_param1` = 25806 AND `event_param1` = 7000) OR (`entryorguid` = 4030108 AND `id` = 1 AND `action_param1` = 27383 AND `event_param1` = 3000));
