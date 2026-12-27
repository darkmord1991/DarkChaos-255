-- Crescent Grove: takes back 19_trash_tuning.sql

-- 1. Health, damage and money
UPDATE `creature_template` SET `HealthModifier` = 30, `DamageModifier` = 5, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020101; -- Shadowleaf Satyr
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020102; -- Shadowleaf Trickster
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020103; -- Shadowleaf Soothsayer
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020104; -- Shadowleaf Bloodpriest
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020105; -- Vilethorn Lasher
UPDATE `creature_template` SET `HealthModifier` = 30, `DamageModifier` = 5, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020106; -- Vilethorn Ancient
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020107; -- Grove Dryad
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020108; -- Wildkin of the Crescent
UPDATE `creature_template` SET `HealthModifier` = 30, `DamageModifier` = 5, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020109; -- Crescent Furbolg
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020110; -- Moonwell Guardian
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020111; -- Felbound Houndmaster
UPDATE `creature_template` SET `HealthModifier` = 15, `DamageModifier` = 3, `mingold` = 0, `maxgold` = 0 WHERE `entry` = 4020112; -- Corrupted Treant

-- 2. Spells
UPDATE `smart_scripts` SET `event_param1` = 10000, `event_param2` = 14000, `action_param1` = 26070, `target_type` = 1, `comment` = 'Shadowleaf Trickster - In Combat - Cast 26070'
    WHERE `source_type` = 0 AND `entryorguid` = 4020102 AND `id` = 0;
UPDATE `smart_scripts` SET `event_param1` = 8000, `event_param2` = 11000, `event_param3` = 14000, `event_param4` = 19000, `action_param1` = 27383
    WHERE `source_type` = 0 AND `entryorguid` = 4020103 AND `id` = 1;
UPDATE `smart_scripts` SET `event_param1` = 60000, `event_param3` = 4000, `event_param4` = 12000, `action_param1` = 25297
    WHERE `source_type` = 0 AND `entryorguid` = 4020104 AND `id` = 0;

-- 3. Models that did not fit the name
UPDATE `creature_template_model` SET `CreatureDisplayID` = 27572, `DisplayScale` = 1 WHERE `CreatureID` = 4020108 AND `Idx` = 0; -- Wildkin of the Crescent
UPDATE `creature_template_model` SET `CreatureDisplayID` = 2012, `DisplayScale` = 1 WHERE `CreatureID` = 4020112 AND `Idx` = 0; -- Corrupted Treant

-- 4. Loot
UPDATE `creature_loot_template` SET `Chance` = 35, `MaxCount` = 3 WHERE `Entry` IN (4020101, 4020102, 4020103, 4020104, 4020105, 4020106, 4020107, 4020108, 4020109, 4020110, 4020111, 4020112) AND `Item` = 300311;
DELETE FROM `creature_loot_template` WHERE `Entry` IN (4020101, 4020102, 4020103, 4020104, 4020105, 4020106, 4020107, 4020108, 4020109, 4020110, 4020111, 4020112) AND `Item` IN (750088, 53010);

-- Check
SELECT 'trash types with the old health (want 12)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE (`entry` = 4020101 AND ABS(`HealthModifier` - 30) < 0.01) OR (`entry` = 4020102 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020103 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020104 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020105 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020106 AND ABS(`HealthModifier` - 30) < 0.01) OR (`entry` = 4020107 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020108 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020109 AND ABS(`HealthModifier` - 30) < 0.01) OR (`entry` = 4020110 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020111 AND ABS(`HealthModifier` - 15) < 0.01) OR (`entry` = 4020112 AND ABS(`HealthModifier` - 15) < 0.01)
UNION ALL SELECT 'changed script rows (want 3)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 4020102 AND `id` = 0 AND `action_param1` = 26070 AND `event_param1` = 10000) OR (`entryorguid` = 4020103 AND `id` = 1 AND `action_param1` = 27383 AND `event_param1` = 8000) OR (`entryorguid` = 4020104 AND `id` = 0 AND `action_param1` = 25297 AND `event_param1` = 60000));
