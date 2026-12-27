-- Emerald Sanctum (map 824): health, damage and spells of the 10 trash types that existed before
-- Made by tools/gen_trash_824.py. Do not edit by hand.
--
-- Why: 25 and 50 times the base health was set when the health table for level 130 was a third of today. A Verdant
-- Horror had 5.4 million health, the trash of Timbermaw Hold (the same level) has 1.1 to 1.8 million.
-- The bosses are NOT changed here.
-- Order: after 19_trash_spawns.sql. Safe to run twice. Undo: 20_trash_tuning_undo.sql

-- 1. Health, damage and money
UPDATE `creature_template` SET `HealthModifier` = 3.5, `DamageModifier` = 1.6, `mingold` = 8000, `maxgold` = 14000 WHERE `entry` = 4030101; -- Nightmare Whelp
UPDATE `creature_template` SET `HealthModifier` = 4, `DamageModifier` = 1.6, `mingold` = 8000, `maxgold` = 14000 WHERE `entry` = 4030102; -- Dreamscale Dryad
UPDATE `creature_template` SET `HealthModifier` = 11.5, `DamageModifier` = 4.5, `mingold` = 25000, `maxgold` = 45000 WHERE `entry` = 4030103; -- Verdant Horror
UPDATE `creature_template` SET `HealthModifier` = 11.5, `DamageModifier` = 4.5, `mingold` = 25000, `maxgold` = 45000 WHERE `entry` = 4030104; -- Dreamwarden
UPDATE `creature_template` SET `HealthModifier` = 4.5, `DamageModifier` = 1.4, `mingold` = 8000, `maxgold` = 14000 WHERE `entry` = 4030105; -- Fogcaller of the Dream
UPDATE `creature_template` SET `HealthModifier` = 3, `DamageModifier` = 1.5, `mingold` = 8000, `maxgold` = 14000 WHERE `entry` = 4030106; -- Nightmare Bloom
UPDATE `creature_template` SET `HealthModifier` = 10, `DamageModifier` = 4, `mingold` = 25000, `maxgold` = 45000 WHERE `entry` = 4030107; -- Slumbering Drakeling
UPDATE `creature_template` SET `HealthModifier` = 4.5, `DamageModifier` = 1.4, `mingold` = 8000, `maxgold` = 14000 WHERE `entry` = 4030108; -- Dream Corrupter
UPDATE `creature_template` SET `HealthModifier` = 13, `DamageModifier` = 5, `mingold` = 25000, `maxgold` = 45000 WHERE `entry` = 4030109; -- Rotbark Ancient
UPDATE `creature_template` SET `HealthModifier` = 3, `DamageModifier` = 1.4, `mingold` = 8000, `maxgold` = 14000 WHERE `entry` = 4030110; -- Emerald Wisp

-- 2. Spells
-- healed 2,150 on creatures with 400,000 health and more. Now about 66,500, from 90,000 lost health on
UPDATE `smart_scripts` SET `event_param1` = 90000, `event_param3` = 9000, `event_param4` = 14000, `action_param1` = 15982
    WHERE `source_type` = 0 AND `entryorguid` = 4030105 AND `id` = 0;
-- took over a random player for 30 seconds with three times the damage, up to four Corrupters at once. Now Sleep for 10 seconds
UPDATE `smart_scripts` SET `event_param1` = 7000, `event_param2` = 11000, `action_param1` = 15970, `comment` = 'Dream Corrupter - In Combat - Cast 15970'
    WHERE `source_type` = 0 AND `entryorguid` = 4030108 AND `id` = 0;
-- Shadow Bolt Volley takes 29 % of the health of every player in 30 yards: every 18 to 26 seconds instead of 10 to 14
UPDATE `smart_scripts` SET `event_param1` = 6000, `event_param2` = 11000, `event_param3` = 18000, `event_param4` = 26000, `action_param1` = 27383
    WHERE `source_type` = 0 AND `entryorguid` = 4030108 AND `id` = 1;

-- Check
SELECT 'trash types with the new health (want 10)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE (`entry` = 4030101 AND ABS(`HealthModifier` - 3.5) < 0.01) OR (`entry` = 4030102 AND ABS(`HealthModifier` - 4) < 0.01) OR (`entry` = 4030103 AND ABS(`HealthModifier` - 11.5) < 0.01) OR (`entry` = 4030104 AND ABS(`HealthModifier` - 11.5) < 0.01) OR (`entry` = 4030105 AND ABS(`HealthModifier` - 4.5) < 0.01) OR (`entry` = 4030106 AND ABS(`HealthModifier` - 3) < 0.01) OR (`entry` = 4030107 AND ABS(`HealthModifier` - 10) < 0.01) OR (`entry` = 4030108 AND ABS(`HealthModifier` - 4.5) < 0.01) OR (`entry` = 4030109 AND ABS(`HealthModifier` - 13) < 0.01) OR (`entry` = 4030110 AND ABS(`HealthModifier` - 3) < 0.01)
UNION ALL SELECT 'changed script rows (want 3)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 4030105 AND `id` = 0 AND `action_param1` = 15982 AND `event_param1` = 90000) OR (`entryorguid` = 4030108 AND `id` = 0 AND `action_param1` = 15970 AND `event_param1` = 7000) OR (`entryorguid` = 4030108 AND `id` = 1 AND `action_param1` = 27383 AND `event_param1` = 6000));
