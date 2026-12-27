-- Scholomance (map 822) for level 148 to 153, the level of the Western Plaguelands on map 751. It was still level 57 to 62.
-- Health and melee follow the Stonecore (map 725). The templates stay at exp 0 and get higher modifiers instead: the stock spells
-- take their strength from that column, with exp 2 one Pyroblast would kill.

-- Loot lists: only the blue items of one level step, taken from the lists of the zone on map 751. A boss rolls them once or twice.
DELETE FROM `reference_loot_template` WHERE `Entry` = 752322;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752322, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 148'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752216 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;
DELETE FROM `reference_loot_template` WHERE `Entry` = 752323;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752323, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 152'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752217 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;

UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 153, `exp` = 0, `HealthModifier` = 78.478245, `DamageModifier` = 6.4312, `mingold` = 34000, `maxgold` = 40000, `lootid` = 5700000 WHERE `entry` = 5700000; -- Darkmaster Gandling
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 40.89618, `DamageModifier` = 6.4275, `mingold` = 24000, `maxgold` = 32000, `lootid` = 5700003 WHERE `entry` = 5700003; -- Vectus
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 149, `exp` = 0, `HealthModifier` = 40.845273, `DamageModifier` = 6.4235, `mingold` = 24000, `maxgold` = 32000, `lootid` = 5700004 WHERE `entry` = 5700004; -- Marduk Blackpool
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700005 WHERE `entry` = 5700005; -- Scholomance Adept
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 149, `exp` = 0, `HealthModifier` = 8.003519, `DamageModifier` = 5.9054, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700006 WHERE `entry` = 5700006; -- Scholomance Neophyte
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 149, `exp` = 0, `HealthModifier` = 8.810115, `DamageModifier` = 4.9945, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700007 WHERE `entry` = 5700007; -- Scholomance Acolyte
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700008 WHERE `entry` = 5700008; -- Scholomance Occultist
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 10.735732, `DamageModifier` = 5.5041, `mingold` = 0, `maxgold` = 0, `lootid` = 5700009 WHERE `entry` = 5700009; -- Scholomance Student
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 149, `exp` = 0, `HealthModifier` = 8.810115, `DamageModifier` = 4.9945, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700010 WHERE `entry` = 5700010; -- Scholomance Necrolyte
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700011 WHERE `entry` = 5700011; -- Scholomance Necromancer
UPDATE `creature_template` SET `minlevel` = 150, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 6.784682, `DamageModifier` = 5.5117, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700012 WHERE `entry` = 5700012; -- Splintered Skeleton
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 2.356624, `DamageModifier` = 3.1452, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5700013 WHERE `entry` = 5700013; -- Unstable Corpse
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 0.916465, `DamageModifier` = 2.3589, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5700014 WHERE `entry` = 5700014; -- Reanimated Corpse
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 149, `exp` = 0, `HealthModifier` = 1.308676, `DamageModifier` = 2.7481, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5700015 WHERE `entry` = 5700015; -- Risen Aberration
UPDATE `creature_template` SET `minlevel` = 150, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 9.692403, `DamageModifier` = 5.5117, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700016 WHERE `entry` = 5700016; -- Risen Warrior
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700017 WHERE `entry` = 5700017; -- Risen Protector
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 9.688344, `DamageModifier` = 5.5041, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700018 WHERE `entry` = 5700018; -- Risen Construct
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 6.778942, `DamageModifier` = 5.4963, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700019 WHERE `entry` = 5700019; -- Risen Guard
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700020 WHERE `entry` = 5700020; -- Risen Bonewarder
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 6.781841, `DamageModifier` = 5.5041, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700021 WHERE `entry` = 5700021; -- Diseased Ghoul
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700022 WHERE `entry` = 5700022; -- Spectral Tutor
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700023 WHERE `entry` = 5700023; -- Spectral Researcher
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700024 WHERE `entry` = 5700024; -- Spectral Teacher
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 54.52824, `DamageModifier` = 6.7845, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700025 WHERE `entry` = 5700025; -- Lady Illucia Barov
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 57.971287, `DamageModifier` = 7.108, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700026 WHERE `entry` = 5700026; -- Jandice Barov
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 41.930304, `DamageModifier` = 7.8452, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700027 WHERE `entry` = 5700027; -- Lord Alexei Barov
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 61.34427, `DamageModifier` = 7.1059, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700028 WHERE `entry` = 5700028; -- Instructor Malicia
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 57.936255, `DamageModifier` = 9.2841, `mingold` = 0, `maxgold` = 0, `lootid` = 5700029 WHERE `entry` = 5700029; -- Kirtonos the Herald
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 44.550948, `DamageModifier` = 7.8452, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700030 WHERE `entry` = 5700030; -- The Ravenian
UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 153, `exp` = 0, `HealthModifier` = 66.877113, `DamageModifier` = 7.1101, `mingold` = 34000, `maxgold` = 40000, `lootid` = 5700031 WHERE `entry` = 5700031; -- Ras Frostwhisper
UPDATE `creature_template` SET `minlevel` = 148, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 2.355617, `DamageModifier` = 3.1407, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5700032 WHERE `entry` = 5700032; -- Plagued Hatchling
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 39.30966, `DamageModifier` = 7.8452, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700033 WHERE `entry` = 5700033; -- Lorekeeper Polkelt
UPDATE `creature_template` SET `minlevel` = 150, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 8.821318, `DamageModifier` = 4.9976, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700034 WHERE `entry` = 5700034; -- Scholomance Handler
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 44.550948, `DamageModifier` = 7.8452, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700035 WHERE `entry` = 5700035; -- Doctor Theolen Krastinov
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 3.930966, `DamageModifier` = 4.7308, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700036 WHERE `entry` = 5700036; -- Dark Shade
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 6.781841, `DamageModifier` = 5.5041, `mingold` = 0, `maxgold` = 0, `lootid` = 5700037 WHERE `entry` = 5700037; -- Necrofiend
UPDATE `creature_template` SET `minlevel` = 149, `maxlevel` = 150, `exp` = 0, `HealthModifier` = 8.815771, `DamageModifier` = 4.9961, `mingold` = 18000, `maxgold` = 26000, `lootid` = 5700038 WHERE `entry` = 5700038; -- Scholomance Dark Summoner
UPDATE `creature_template` SET `minlevel` = 150, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 0.681183, `DamageModifier` = 2.1418, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5700039 WHERE `entry` = 5700039; -- Risen Guardian
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 66.837483, `DamageModifier` = 7.108, `mingold` = 30000, `maxgold` = 36000, `lootid` = 5700040 WHERE `entry` = 5700040; -- Rattlegore
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 31.447728, `DamageModifier` = 8.673, `mingold` = 24000, `maxgold` = 32000, `lootid` = 5700041 WHERE `entry` = 5700041; -- Lord Blackwood
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 30.690681, `DamageModifier` = 6.4294, `mingold` = 24000, `maxgold` = 32000, `lootid` = 5700042 WHERE `entry` = 5700042; -- Blood Steward of Kirtonos
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 57.936255, `DamageModifier` = 8.5699, `mingold` = 0, `maxgold` = 0, `lootid` = 5700044 WHERE `entry` = 5700044; -- Kormok
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 0.786193, `DamageModifier` = 1.9711, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5700045; -- Bone Minion
UPDATE `creature_template` SET `minlevel` = 151, `maxlevel` = 151, `exp` = 0, `HealthModifier` = 5.112022, `DamageModifier` = 5.3562, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5700046; -- Bone Mage

-- Own loot lists. They keep what the Classic lists have (cloth, quest items, recipes, keys, bags), but not the gear of level
-- 50 to 60. The gear comes from the lists of the zone around the dungeon.
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5700000 AND 5700046;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `m`.`own`, `l`.`Item`, `l`.`Reference`, CASE WHEN `l`.`Item` IN (13508, 13509, 13514) THEN 8 ELSE `l`.`Chance` END, `l`.`QuestRequired`, `l`.`LootMode`,
    CASE WHEN `l`.`Item` IN (13508, 13509, 13514) THEN 0 ELSE `l`.`GroupId` END, `l`.`MinCount`, `l`.`MaxCount`, `l`.`Comment`
FROM (SELECT 5700000 AS `own`, 1853 AS `stock` UNION ALL SELECT 5700003, 10432 UNION ALL SELECT 5700004, 10433 UNION ALL SELECT 5700005, 10469
    UNION ALL SELECT 5700006, 10470 UNION ALL SELECT 5700007, 10471 UNION ALL SELECT 5700008, 10472 UNION ALL SELECT 5700009, 10475
    UNION ALL SELECT 5700010, 10476 UNION ALL SELECT 5700011, 10477 UNION ALL SELECT 5700012, 10478 UNION ALL SELECT 5700013, 10480
    UNION ALL SELECT 5700014, 10481 UNION ALL SELECT 5700015, 10485 UNION ALL SELECT 5700016, 10486 UNION ALL SELECT 5700017, 10487
    UNION ALL SELECT 5700018, 10488 UNION ALL SELECT 5700019, 10489 UNION ALL SELECT 5700020, 10491 UNION ALL SELECT 5700021, 10495
    UNION ALL SELECT 5700022, 10498 UNION ALL SELECT 5700023, 10499 UNION ALL SELECT 5700024, 10500 UNION ALL SELECT 5700025, 10502
    UNION ALL SELECT 5700026, 10503 UNION ALL SELECT 5700027, 10504 UNION ALL SELECT 5700028, 10505 UNION ALL SELECT 5700029, 10506
    UNION ALL SELECT 5700030, 10507 UNION ALL SELECT 5700031, 10508 UNION ALL SELECT 5700032, 10678 UNION ALL SELECT 5700033, 10901
    UNION ALL SELECT 5700034, 11257 UNION ALL SELECT 5700035, 11261 UNION ALL SELECT 5700036, 11284 UNION ALL SELECT 5700037, 11551
    UNION ALL SELECT 5700038, 11582 UNION ALL SELECT 5700039, 11598 UNION ALL SELECT 5700040, 11622 UNION ALL SELECT 5700041, 14695
    UNION ALL SELECT 5700042, 14861 UNION ALL SELECT 5700044, 16118) `m`
JOIN `creature_loot_template` `l` ON `l`.`Entry` = `m`.`stock`
LEFT JOIN `item_template` `i` ON `i`.`entry` = `l`.`Item`
WHERE (`l`.`Reference` = 0 AND `i`.`entry` IS NOT NULL AND NOT (`i`.`class` IN (2, 4) AND `i`.`Quality` >= 2 AND `i`.`InventoryType` NOT IN (0, 4, 19)))
    OR `l`.`Reference` BETWEEN 752300 AND 752303;
-- Whoever dropped Runecloth also drops the cloth of this level.
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5700000 AND 5700046 AND `Item` = 72988;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `l`.`Entry`, 72988, 0, 30, 0, 1, 0, 1, 3, 'Windwool Cloth' FROM `creature_loot_template` `l`
WHERE `l`.`Item` = 14047 AND `l`.`Reference` = 0 AND `l`.`Entry` BETWEEN 5700000 AND 5700046;
-- Gear of the level step.
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5700000 AND 5700046 AND `Reference` BETWEEN 752200 AND 752399 AND `Reference` NOT BETWEEN 752300 AND 752303;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(5700000, 752323, 752323, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5700000, 752237, 752237, 35, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5700003, 752322, 752322, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 148'),
(5700003, 752236, 752236, 8, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700004, 752322, 752322, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 148'),
(5700004, 752236, 752236, 8, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700005, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700005, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700006, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700006, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700007, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700007, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700008, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700008, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700009, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700009, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700010, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700010, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700011, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700011, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700012, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700012, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700013, 752216, 752216, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700013, 752236, 752236, 0.1, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700014, 752216, 752216, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700014, 752236, 752236, 0.1, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700015, 752216, 752216, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700015, 752236, 752236, 0.1, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700016, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700016, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700017, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700017, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700018, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700018, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700019, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700019, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700020, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700020, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700021, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700021, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700022, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700022, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700023, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700023, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700024, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700024, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700025, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700025, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700026, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700026, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700027, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700027, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700028, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700028, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700029, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700029, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700030, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700030, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700031, 752323, 752323, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5700031, 752237, 752237, 35, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5700032, 752216, 752216, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700032, 752236, 752236, 0.1, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700033, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700033, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700034, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700034, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700035, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700035, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700036, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700036, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700037, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700037, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700038, 752216, 752216, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 148'),
(5700038, 752236, 752236, 0.3, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700040, 752322, 752322, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 148'),
(5700040, 752236, 752236, 15, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700041, 752322, 752322, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 148'),
(5700041, 752236, 752236, 8, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700042, 752322, 752322, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 148'),
(5700042, 752236, 752236, 8, 0, 1, 0, 1, 1, 'Epics, level 148'),
(5700044, 752322, 752322, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 148'),
(5700044, 752236, 752236, 8, 0, 1, 0, 1, 1, 'Epics, level 148');
-- The conditions of the kept items (scourgestones, quest items).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` BETWEEN 5700000 AND 5700046;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT 1, `l`.`Entry`, `c`.`SourceEntry`, `c`.`SourceId`, `c`.`ElseGroup`, `c`.`ConditionTypeOrReference`, `c`.`ConditionTarget`, `c`.`ConditionValue1`,
    `c`.`ConditionValue2`, `c`.`ConditionValue3`, `c`.`NegativeCondition`, `c`.`ErrorType`, `c`.`ErrorTextId`, `c`.`ScriptName`, `c`.`Comment`
FROM (SELECT 5700000 AS `own`, 1853 AS `stock` UNION ALL SELECT 5700003, 10432 UNION ALL SELECT 5700004, 10433 UNION ALL SELECT 5700005, 10469
    UNION ALL SELECT 5700006, 10470 UNION ALL SELECT 5700007, 10471 UNION ALL SELECT 5700008, 10472 UNION ALL SELECT 5700009, 10475
    UNION ALL SELECT 5700010, 10476 UNION ALL SELECT 5700011, 10477 UNION ALL SELECT 5700012, 10478 UNION ALL SELECT 5700013, 10480
    UNION ALL SELECT 5700014, 10481 UNION ALL SELECT 5700015, 10485 UNION ALL SELECT 5700016, 10486 UNION ALL SELECT 5700017, 10487
    UNION ALL SELECT 5700018, 10488 UNION ALL SELECT 5700019, 10489 UNION ALL SELECT 5700020, 10491 UNION ALL SELECT 5700021, 10495
    UNION ALL SELECT 5700022, 10498 UNION ALL SELECT 5700023, 10499 UNION ALL SELECT 5700024, 10500 UNION ALL SELECT 5700025, 10502
    UNION ALL SELECT 5700026, 10503 UNION ALL SELECT 5700027, 10504 UNION ALL SELECT 5700028, 10505 UNION ALL SELECT 5700029, 10506
    UNION ALL SELECT 5700030, 10507 UNION ALL SELECT 5700031, 10508 UNION ALL SELECT 5700032, 10678 UNION ALL SELECT 5700033, 10901
    UNION ALL SELECT 5700034, 11257 UNION ALL SELECT 5700035, 11261 UNION ALL SELECT 5700036, 11284 UNION ALL SELECT 5700037, 11551
    UNION ALL SELECT 5700038, 11582 UNION ALL SELECT 5700039, 11598 UNION ALL SELECT 5700040, 11622 UNION ALL SELECT 5700041, 14695
    UNION ALL SELECT 5700042, 14861 UNION ALL SELECT 5700044, 16118) `m`
JOIN `conditions` `c` ON `c`.`SourceTypeOrReferenceId` = 1 AND `c`.`SourceGroup` = `m`.`stock`
JOIN `creature_loot_template` `l` ON `l`.`Entry` = `m`.`own` AND `l`.`Item` = `c`.`SourceEntry` AND `l`.`Reference` = 0;

-- 205382 Doctor Theolen Krastinov, the Butcher: the two remains have other ids in our copy, so nobody could finish it.
UPDATE `quest_template` SET `RequiredNpcOrGo2` = -5800036, `RequiredNpcOrGo3` = -5800037 WHERE `ID` = 205382;

-- Heroic is the same dungeon at level 160 to 162. Mythic stays shut until the server knows this level step (next build).
UPDATE `dungeon_access_template` SET `min_level` = 146 WHERE `id` = 162 AND `map_id` = 822;
UPDATE `dungeon_access_template` SET `min_level` = 158, `comment` = 'Scholomance (DarkChaos) - Heroic (level 160)' WHERE `id` = 215 AND `map_id` = 822;
UPDATE `dungeon_access_template` SET `min_level` = 255, `comment` = 'Scholomance (DarkChaos) - Mythic (shut)' WHERE `id` = 218 AND `map_id` = 822;
UPDATE `dc_dungeon_mythic_profile` SET `heroic_enabled` = 0, `mythic_enabled` = 0, `heroic_level_normal` = 160, `heroic_level_elite` = 161, `heroic_level_boss` = 162,
    `mythic_level_normal` = 160, `mythic_level_elite` = 161, `mythic_level_boss` = 162, `loot_ilvl` = 528 WHERE `map_id` = 822;
UPDATE `dc_dungeon_setup` SET `mythic_enabled` = 0, `notes` = 'Western Plaguelands band on map 751: normal 148-153, heroic 160' WHERE `map_id` = 822;
