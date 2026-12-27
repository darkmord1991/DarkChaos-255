-- Crescent Grove (map 823): health, damage, spells and loot of the 12 trash types that existed before
-- Made by tools/gen_trash_823.py. Do not edit by hand.
--
-- Why: 15 and 30 times the base health was set when the health table was lower and is far above the Stonecore (2.6).
-- One satyr had 775,000 health at level 95. The bosses are NOT changed here.
-- Order: after 18_trash_spawns.sql. Safe to run twice. Undo: 19_trash_tuning_undo.sql

-- 1. Health, damage and money
UPDATE `creature_template` SET `HealthModifier` = 2.6, `DamageModifier` = 2.4, `mingold` = 5000, `maxgold` = 9000 WHERE `entry` = 4020101; -- Shadowleaf Satyr
UPDATE `creature_template` SET `HealthModifier` = 2.0, `DamageModifier` = 1.8, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020102; -- Shadowleaf Trickster
UPDATE `creature_template` SET `HealthModifier` = 2.2, `DamageModifier` = 1.2, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020103; -- Shadowleaf Soothsayer
UPDATE `creature_template` SET `HealthModifier` = 2.0, `DamageModifier` = 1.2, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020104; -- Shadowleaf Bloodpriest
UPDATE `creature_template` SET `HealthModifier` = 1.2, `DamageModifier` = 1.2, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020105; -- Vilethorn Lasher
UPDATE `creature_template` SET `HealthModifier` = 3.7, `DamageModifier` = 3.0, `mingold` = 5000, `maxgold` = 9000 WHERE `entry` = 4020106; -- Vilethorn Ancient
UPDATE `creature_template` SET `HealthModifier` = 1.8, `DamageModifier` = 1.4, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020107; -- Grove Dryad
UPDATE `creature_template` SET `HealthModifier` = 1.8, `DamageModifier` = 1.8, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020108; -- Wildkin of the Crescent
UPDATE `creature_template` SET `HealthModifier` = 2.6, `DamageModifier` = 2.4, `mingold` = 5000, `maxgold` = 9000 WHERE `entry` = 4020109; -- Crescent Furbolg
UPDATE `creature_template` SET `HealthModifier` = 1.8, `DamageModifier` = 1.4, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020110; -- Moonwell Guardian
UPDATE `creature_template` SET `HealthModifier` = 2.2, `DamageModifier` = 1.8, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020111; -- Felbound Houndmaster
UPDATE `creature_template` SET `HealthModifier` = 2.0, `DamageModifier` = 1.8, `mingold` = 2500, `maxgold` = 5000 WHERE `entry` = 4020112; -- Corrupted Treant

-- 2. Spells
-- Fear on everybody within 10 yards for 8 seconds, on the most common satyr of an open zone: runs the group into other packs. Now Poison on the tank
UPDATE `smart_scripts` SET `event_param1` = 5000, `event_param2` = 8000, `action_param1` = 744, `target_type` = 2, `comment` = 'Shadowleaf Trickster - In Combat - Cast 744'
    WHERE `source_type` = 0 AND `entryorguid` = 4020102 AND `id` = 0;
-- Shadow Bolt Volley takes 22 % of the health of every player in 30 yards at 95 (29 % at 128): one cast per fight instead of two or three
UPDATE `smart_scripts` SET `event_param1` = 10000, `event_param2` = 16000, `event_param3` = 20000, `event_param4` = 28000, `action_param1` = 27383
    WHERE `source_type` = 0 AND `entryorguid` = 4020103 AND `id` = 1;
-- waited until a friend had lost 60,000 health (nobody has that much to lose now) and healed 2,150. Now 12,000 and about 12,200
UPDATE `smart_scripts` SET `event_param1` = 12000, `event_param3` = 9000, `event_param4` = 14000, `action_param1` = 11431
    WHERE `source_type` = 0 AND `entryorguid` = 4020104 AND `id` = 0;

-- 3. Models that did not fit the name
UPDATE `creature_template_model` SET `CreatureDisplayID` = 12236, `DisplayScale` = 1 WHERE `CreatureID` = 4020108 AND `Idx` = 0; -- Wildkin of the Crescent
UPDATE `creature_template_model` SET `CreatureDisplayID` = 6351, `DisplayScale` = 0.7 WHERE `CreatureID` = 4020112 AND `Idx` = 0; -- Corrupted Treant

-- 4. Loot
UPDATE `creature_loot_template` SET `Chance` = 10, `MaxCount` = 1 WHERE `Entry` IN (4020101, 4020102, 4020103, 4020104, 4020105, 4020106, 4020107, 4020108, 4020109, 4020110, 4020111, 4020112) AND `Item` = 300311;
DELETE FROM `creature_loot_template` WHERE `Entry` IN (4020101, 4020102, 4020103, 4020104, 4020105, 4020106, 4020107, 4020108, 4020109, 4020110, 4020111, 4020112) AND `Item` IN (750088, 53010);
INSERT INTO `creature_loot_template`
    (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
    (4020101, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020101, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020102, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020102, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020103, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020103, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020104, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020104, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020105, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020106, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020107, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020107, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020108, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020109, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020109, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020110, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020110, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020111, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set'),
    (4020111, 53010, 0, 30, 0, 1, 0, 1, 3, 'trash - cloth'),
    (4020112, 750088, 750088, 0.5, 0, 1, 0, 1, 1, 'trash - Ashenvale themed set');

-- Check
SELECT 'trash types with the new health (want 12)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE (`entry` = 4020101 AND ABS(`HealthModifier` - 2.6) < 0.01) OR (`entry` = 4020102 AND ABS(`HealthModifier` - 2.0) < 0.01) OR (`entry` = 4020103 AND ABS(`HealthModifier` - 2.2) < 0.01) OR (`entry` = 4020104 AND ABS(`HealthModifier` - 2.0) < 0.01) OR (`entry` = 4020105 AND ABS(`HealthModifier` - 1.2) < 0.01) OR (`entry` = 4020106 AND ABS(`HealthModifier` - 3.7) < 0.01) OR (`entry` = 4020107 AND ABS(`HealthModifier` - 1.8) < 0.01) OR (`entry` = 4020108 AND ABS(`HealthModifier` - 1.8) < 0.01) OR (`entry` = 4020109 AND ABS(`HealthModifier` - 2.6) < 0.01) OR (`entry` = 4020110 AND ABS(`HealthModifier` - 1.8) < 0.01) OR (`entry` = 4020111 AND ABS(`HealthModifier` - 2.2) < 0.01) OR (`entry` = 4020112 AND ABS(`HealthModifier` - 2.0) < 0.01)
UNION ALL SELECT 'changed script rows (want 3)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 4020102 AND `id` = 0 AND `action_param1` = 744 AND `event_param1` = 5000) OR (`entryorguid` = 4020103 AND `id` = 1 AND `action_param1` = 27383 AND `event_param1` = 10000) OR (`entryorguid` = 4020104 AND `id` = 0 AND `action_param1` = 11431 AND `event_param1` = 12000));
