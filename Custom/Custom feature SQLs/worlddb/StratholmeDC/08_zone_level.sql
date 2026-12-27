-- Stratholme (map 821) for level 152 to 158, the level of the Eastern Plaguelands on map 751. It was still level 55 to 62.
-- Health and melee follow the Stonecore (map 725). The templates stay at exp 0 and get higher modifiers instead: the stock spells
-- take their strength from that column, with exp 2 one Pyroblast would kill.

-- Loot lists: only the blue items of one level step, taken from the lists of the zone on map 751. A boss rolls them once or twice.
DELETE FROM `reference_loot_template` WHERE `Entry` = 752324;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752324, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 156'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752218 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;
DELETE FROM `reference_loot_template` WHERE `Entry` = 752326;
INSERT INTO `reference_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT 752326, `r`.`Item`, 0, 0, 0, 1, 1, 1, 1, 'Dungeon blues, level 152'
FROM `reference_loot_template` `r` JOIN `item_template` `i` ON `i`.`entry` = `r`.`Item`
WHERE `r`.`Entry` = 752217 AND `r`.`Reference` = 0 AND `i`.`Quality` = 3;

UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 6.792879, `DamageModifier` = 5.5339, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500000 WHERE `entry` = 5500000; -- Ravaged Cadaver
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 153, `exp` = 0, `HealthModifier` = 6.7902, `DamageModifier` = 5.5266, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500001 WHERE `entry` = 5500001; -- Mangled Cadaver
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 153, `exp` = 0, `HealthModifier` = 4.719058, `DamageModifier` = 5.5266, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500002 WHERE `entry` = 5500002; -- Spectral Citizen
UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 4.72092, `DamageModifier` = 5.5339, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500003 WHERE `entry` = 5500003; -- Ghostly Citizen
UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 0.524547, `DamageModifier` = 1.9764, `mingold` = 0, `maxgold` = 0, `lootid` = 5500004 WHERE `entry` = 5500004; -- Vengeful Phantom
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 153, `exp` = 0, `HealthModifier` = 3.069068, `DamageModifier` = 2.8575, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5500005 WHERE `entry` = 5500005; -- Skeletal Guardian
UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 2.098187, `DamageModifier` = 3.1622, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5500006 WHERE `entry` = 5500006; -- Skeletal Berserker
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 27.929004, `DamageModifier` = 8.4804, `mingold` = 26000, `maxgold` = 34000, `lootid` = 5500007 WHERE `entry` = 5500007; -- Skul
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 8.847516, `DamageModifier` = 6.7923, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500008 WHERE `entry` = 5500008; -- Black Guard Sentry
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 8.037347, `DamageModifier` = 5.9363, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500009 WHERE `entry` = 5500009; -- Thuzadin Shadowcaster
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 2.100577, `DamageModifier` = 3.1744, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5500010 WHERE `entry` = 5500010; -- Thuzadin Acolyte
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 158, `exp` = 0, `HealthModifier` = 8.046222, `DamageModifier` = 5.9445, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500011 WHERE `entry` = 5500011; -- Thuzadin Necromancer
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 6.795507, `DamageModifier` = 5.5411, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500012 WHERE `entry` = 5500012; -- Plague Ghoul
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 6.798086, `DamageModifier` = 5.5482, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500013 WHERE `entry` = 5500013; -- Ghoul Ravener
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 6.800617, `DamageModifier` = 5.5552, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500014 WHERE `entry` = 5500014; -- Fleshflayer Ghoul
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 6.7902, `DamageModifier` = 5.5266, `mingold` = 0, `maxgold` = 0, `lootid` = 5500015 WHERE `entry` = 5500015; -- Rockwing Gargoyle
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 6.798086, `DamageModifier` = 5.5482, `mingold` = 0, `maxgold` = 0, `lootid` = 5500016 WHERE `entry` = 5500016; -- Rockwing Screecher
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 0.26217, `DamageModifier` = 1.9738, `mingold` = 3500, `maxgold` = 5200, `lootid` = 5500017 WHERE `entry` = 5500017; -- Eye of Naxxramas
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 6.798086, `DamageModifier` = 5.5482, `mingold` = 0, `maxgold` = 0, `lootid` = 5500018 WHERE `entry` = 5500018; -- Crypt Crawler
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 6.800617, `DamageModifier` = 5.5552, `mingold` = 0, `maxgold` = 0, `lootid` = 5500019 WHERE `entry` = 5500019; -- Crypt Beast
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 10.494992, `DamageModifier` = 5.5411, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500020 WHERE `entry` = 5500020; -- Patchwork Horror
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 9.715167, `DamageModifier` = 5.5552, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500022 WHERE `entry` = 5500022; -- Bile Spewer
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 158, `exp` = 0, `HealthModifier` = 9.718715, `DamageModifier` = 5.562, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500023 WHERE `entry` = 5500023; -- Venom Belcher
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 6.795507, `DamageModifier` = 5.5411, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500024 WHERE `entry` = 5500024; -- Crimson Guardsman
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 8.032785, `DamageModifier` = 5.9321, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500025 WHERE `entry` = 5500025; -- Crimson Conjuror
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 8.842472, `DamageModifier` = 5.0035, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500026 WHERE `entry` = 5500026; -- Crimson Initiate
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 8.847516, `DamageModifier` = 5.0049, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500027 WHERE `entry` = 5500027; -- Crimson Defender
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 8.037347, `DamageModifier` = 5.9363, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500028 WHERE `entry` = 5500028; -- Crimson Sorcerer
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 8.037347, `DamageModifier` = 5.9363, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500029 WHERE `entry` = 5500029; -- Crimson Priest
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 8.852468, `DamageModifier` = 5.0063, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500030 WHERE `entry` = 5500030; -- Crimson Gallant
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 8.041825, `DamageModifier` = 5.9404, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500031 WHERE `entry` = 5500031; -- Crimson Battle Mage
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 8.852468, `DamageModifier` = 5.0063, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500032 WHERE `entry` = 5500032; -- Crimson Inquisitor
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 44.620642, `DamageModifier` = 7.8863, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500033 WHERE `entry` = 5500033; -- Magistrate Barthilas
UPDATE `creature_template` SET `minlevel` = 156, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 66.991651, `DamageModifier` = 7.116, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500034 WHERE `entry` = 5500034; -- Baroness Anastari
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 44.653555, `DamageModifier` = 7.906, `mingold` = 0, `maxgold` = 0, `lootid` = 5500035 WHERE `entry` = 5500035; -- Nerubenkan
UPDATE `creature_template` SET `minlevel` = 158, `maxlevel` = 158, `exp` = 0, `HealthModifier` = 52.841385, `DamageModifier` = 8.4553, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500036 WHERE `entry` = 5500036; -- Maleki the Pallid
UPDATE `creature_template` SET `minlevel` = 158, `maxlevel` = 158, `exp` = 0, `HealthModifier` = 51.501375, `DamageModifier` = 10.3421, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500037 WHERE `entry` = 5500037; -- Ramstein the Gorger
UPDATE `creature_template` SET `minlevel` = 158, `maxlevel` = 158, `exp` = 0, `HealthModifier` = 78.698231, `DamageModifier` = 7.1199, `mingold` = 36000, `maxgold` = 42000, `lootid` = 5500038 WHERE `entry` = 5500038; -- Baron Rivendare
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 0.26217, `DamageModifier` = 0.7895, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500039; -- Plagued Rat
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 0.26217, `DamageModifier` = 0.7895, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500040; -- Plagued Insect
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 6.795507, `DamageModifier` = 5.5411, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500041 WHERE `entry` = 5500041; -- Shrieking Banshee
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 156, `exp` = 0, `HealthModifier` = 6.798086, `DamageModifier` = 5.5482, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500042 WHERE `entry` = 5500042; -- Wailing Banshee
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 23.613732, `DamageModifier` = 7.9159, `mingold` = 26000, `maxgold` = 34000, `lootid` = 5500043 WHERE `entry` = 5500043; -- The Unforgiven
UPDATE `creature_template` SET `minlevel` = 152, `maxlevel` = 152, `exp` = 0, `HealthModifier` = 0.26217, `DamageModifier` = 0.7895, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500044; -- Plagued Maggot
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 20.989984, `DamageModifier` = 6.3327, `mingold` = 26000, `maxgold` = 34000, `lootid` = 5500045 WHERE `entry` = 5500045; -- Hearthsinger Forresten
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 155, `exp` = 0, `HealthModifier` = 36.746411, `DamageModifier` = 10.3038, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500046 WHERE `entry` = 5500046; -- Timmy the Cruel
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 23.640118, `DamageModifier` = 6.3566, `mingold` = 0, `maxgold` = 0, `lootid` = 5500047 WHERE `entry` = 5500047; -- Stonespine
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 54.717099, `DamageModifier` = 7.118, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500048 WHERE `entry` = 5500048; -- Archivist Galford
UPDATE `creature_template` SET `minlevel` = 158, `maxlevel` = 158, `exp` = 0, `HealthModifier` = 68.433244, `DamageModifier` = 7.1199, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500049; -- Grand Crusader Dathrohan
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 8.85733, `DamageModifier` = 5.0076, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500050; -- Aurius
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 47.280235, `DamageModifier` = 7.906, `mingold` = 32000, `maxgold` = 38000, `lootid` = 5500051 WHERE `entry` = 5500051; -- Cannon Master Willey
UPDATE `creature_template` SET `minlevel` = 153, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 0.78682, `DamageModifier` = 1.9764, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500052; -- Mindless Undead
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 41.037824, `DamageModifier` = 6.4384, `mingold` = 26000, `maxgold` = 34000, `lootid` = 5500053 WHERE `entry` = 5500053; -- Malor the Zealous
UPDATE `creature_template` SET `minlevel` = 155, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 6.798086, `DamageModifier` = 5.5482, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500054 WHERE `entry` = 5500054; -- Crimson Monk
UPDATE `creature_template` SET `minlevel` = 154, `maxlevel` = 154, `exp` = 0, `HealthModifier` = 9.707867, `DamageModifier` = 5.5411, `mingold` = 19000, `maxgold` = 27000, `lootid` = 5500055 WHERE `entry` = 5500055; -- Stratholme Courier
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 41.037824, `DamageModifier` = 7.8691, `mingold` = 26000, `maxgold` = 34000, `lootid` = 5500057 WHERE `entry` = 5500057; -- Balzaphon
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 4.728024, `DamageModifier` = 1.9864, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500059; -- Ysida Harmon
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 34.198187, `DamageModifier` = 6.4384, `mingold` = 0, `maxgold` = 0, `lootid` = 5500062 WHERE `entry` = 5500062; -- Jarien
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 30.778368, `DamageModifier` = 6.4384, `mingold` = 0, `maxgold` = 0, `lootid` = 5500063 WHERE `entry` = 5500063; -- Sothos
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 6.155674, `DamageModifier` = 1.7884, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500064; -- Spirit of Jarien
UPDATE `creature_template` SET `minlevel` = 157, `maxlevel` = 157, `exp` = 0, `HealthModifier` = 6.155674, `DamageModifier` = 1.7884, `mingold` = 0, `maxgold` = 0, `lootid` = 0 WHERE `entry` = 5500065; -- Spirit of Sothos

-- Balnazzar: Dathrohan turned into the stock creature 10813 in the middle of the fight, with level 62 values. He gets his own
-- copy. Its two texts are numbered the way the script calls them.
REPLACE INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags2`, `type`, `lootid`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RegenHealth`, `CreatureImmunitiesId`, `ScriptName`, `VerifiedBuild`) VALUES
(5500066, 'Balnazzar', 158, 158, 0, 67, 1.79, 1.14286, 20, 1, 7.1199, 2000, 2000, 1, 1, 2, 2048, 3, 5500066, 36000, 42000, '', 1, 1, 68.433244, 6, 1, 2, 1, -273, '', 12340);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5500066;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES (5500066, 0, 10691, 1, 1, 12340);
DELETE FROM `creature_template_addon` WHERE `entry` = 5500066;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES (5500066, 0, 0, 0, 0, 0, 3, NULL);
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 5500066;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(5500066, 0, 17287, 12340), (5500066, 1, 17399, 12340), (5500066, 2, 12098, 12340), (5500066, 3, 13704, 12340);
DELETE FROM `creature_template_locale` WHERE `entry` = 5500066;
INSERT INTO `creature_template_locale` (`entry`, `locale`, `Name`, `Title`, `VerifiedBuild`)
SELECT 5500066, `s`.`locale`, `s`.`Name`, `s`.`Title`, `s`.`VerifiedBuild` FROM `creature_template_locale` `s` WHERE `s`.`entry` = 10813;
DELETE FROM `creature_text` WHERE `CreatureID` = 5500066;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT 5500066, `s`.`GroupID` - 1, `s`.`ID`, `s`.`Text`, `s`.`Type`, `s`.`Language`, `s`.`Probability`, `s`.`Emote`, `s`.`Duration`, `s`.`Sound`, `s`.`BroadcastTextId`, `s`.`TextRange`, 'Balnazzar'
FROM `creature_text` `s` WHERE `s`.`CreatureID` = 10813 AND `s`.`GroupID` > 0;
DELETE FROM `creature_summon_groups` WHERE `summonerId` = 5500066 AND `summonerType` = 0;
INSERT INTO `creature_summon_groups` (`summonerId`, `summonerType`, `groupId`, `entry`, `position_x`, `position_y`, `position_z`, `orientation`, `summonType`, `summonTime`, `Comment`)
SELECT 5500066, `s`.`summonerType`, `s`.`groupId`, CASE `s`.`entry` WHEN 10390 THEN 5500005 ELSE 5500006 END, `s`.`position_x`, `s`.`position_y`, `s`.`position_z`, `s`.`orientation`, `s`.`summonType`, `s`.`summonTime`, `s`.`Comment`
FROM `creature_summon_groups` `s` WHERE `s`.`summonerId` = 10813 AND `s`.`summonerType` = 0 AND `s`.`entry` IN (10390, 10391);
UPDATE `smart_scripts` SET `action_param1` = 5500066 WHERE `entryorguid` = 5500049 AND `source_type` = 0 AND `id` = 7 AND `action_type` = 36;
UPDATE `smart_scripts` SET `action_param1` = 5500049 WHERE `entryorguid` = 5500049 AND `source_type` = 0 AND `id` = 17 AND `action_type` = 36;

-- Own loot lists. They keep what the Classic lists have (cloth, quest items, recipes, keys, bags), but not the gear of level
-- 50 to 60. The gear comes from the lists of the zone around the dungeon.
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5500000 AND 5500066;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `m`.`own`, `l`.`Item`, `l`.`Reference`, CASE WHEN `l`.`Item` IN (13508, 13509, 13514) THEN 8 ELSE `l`.`Chance` END, `l`.`QuestRequired`, `l`.`LootMode`,
    CASE WHEN `l`.`Item` IN (13508, 13509, 13514) THEN 0 ELSE `l`.`GroupId` END, `l`.`MinCount`, `l`.`MaxCount`, `l`.`Comment`
FROM (SELECT 5500000 AS `own`, 10381 AS `stock` UNION ALL SELECT 5500001, 10382 UNION ALL SELECT 5500002, 10384 UNION ALL SELECT 5500003, 10385
    UNION ALL SELECT 5500004, 10387 UNION ALL SELECT 5500005, 10390 UNION ALL SELECT 5500006, 10391 UNION ALL SELECT 5500007, 10393
    UNION ALL SELECT 5500008, 10394 UNION ALL SELECT 5500009, 10398 UNION ALL SELECT 5500010, 10399 UNION ALL SELECT 5500011, 10400
    UNION ALL SELECT 5500012, 10405 UNION ALL SELECT 5500013, 10406 UNION ALL SELECT 5500014, 10407 UNION ALL SELECT 5500015, 10408
    UNION ALL SELECT 5500016, 10409 UNION ALL SELECT 5500017, 10411 UNION ALL SELECT 5500018, 10412 UNION ALL SELECT 5500019, 10413
    UNION ALL SELECT 5500020, 10414 UNION ALL SELECT 5500022, 10416 UNION ALL SELECT 5500023, 10417 UNION ALL SELECT 5500024, 10418
    UNION ALL SELECT 5500025, 10419 UNION ALL SELECT 5500026, 10420 UNION ALL SELECT 5500027, 10421 UNION ALL SELECT 5500028, 10422
    UNION ALL SELECT 5500029, 10423 UNION ALL SELECT 5500030, 10424 UNION ALL SELECT 5500031, 10425 UNION ALL SELECT 5500032, 10426
    UNION ALL SELECT 5500033, 10435 UNION ALL SELECT 5500034, 10436 UNION ALL SELECT 5500035, 10437 UNION ALL SELECT 5500036, 10438
    UNION ALL SELECT 5500037, 10439 UNION ALL SELECT 5500038, 10440 UNION ALL SELECT 5500041, 10463 UNION ALL SELECT 5500042, 10464
    UNION ALL SELECT 5500043, 10516 UNION ALL SELECT 5500045, 10558 UNION ALL SELECT 5500046, 10808 UNION ALL SELECT 5500047, 10809
    UNION ALL SELECT 5500048, 10811 UNION ALL SELECT 5500051, 10997 UNION ALL SELECT 5500053, 11032 UNION ALL SELECT 5500054, 11043
    UNION ALL SELECT 5500055, 11082 UNION ALL SELECT 5500057, 14684 UNION ALL SELECT 5500062, 16101 UNION ALL SELECT 5500063, 16102
    UNION ALL SELECT 5500066, 10813) `m`
JOIN `creature_loot_template` `l` ON `l`.`Entry` = `m`.`stock`
LEFT JOIN `item_template` `i` ON `i`.`entry` = `l`.`Item`
WHERE (`l`.`Reference` = 0 AND `i`.`entry` IS NOT NULL AND NOT (`i`.`class` IN (2, 4) AND `i`.`Quality` >= 2 AND `i`.`InventoryType` NOT IN (0, 4, 19)))
    OR `l`.`Reference` BETWEEN 752300 AND 752303;
-- Whoever dropped Runecloth also drops the cloth of this level.
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5500000 AND 5500066 AND `Item` = 72988;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
SELECT `l`.`Entry`, 72988, 0, 30, 0, 1, 0, 1, 3, 'Windwool Cloth' FROM `creature_loot_template` `l`
WHERE `l`.`Item` = 14047 AND `l`.`Reference` = 0 AND `l`.`Entry` BETWEEN 5500000 AND 5500066;
-- Gear of the level step.
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 5500000 AND 5500066 AND `Reference` BETWEEN 752200 AND 752399 AND `Reference` NOT BETWEEN 752300 AND 752303;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(5500000, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500000, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500001, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500001, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500002, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500002, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500003, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500003, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500005, 752217, 752217, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500005, 752237, 752237, 0.1, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500006, 752217, 752217, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500006, 752237, 752237, 0.1, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500007, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500007, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500008, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500008, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500009, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500009, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500010, 752217, 752217, 2, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500010, 752237, 752237, 0.1, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500011, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500011, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500012, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500012, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500013, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500013, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500014, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500014, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500015, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500015, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500016, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500016, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500018, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500018, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500019, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500019, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500020, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500020, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500022, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500022, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500023, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500023, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500024, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500024, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500025, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500025, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500026, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500026, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500027, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500027, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500028, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500028, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500029, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500029, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500030, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500030, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500031, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500031, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500032, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500032, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500033, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500033, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500034, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500034, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500035, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500035, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500036, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500036, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500037, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500037, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500038, 752324, 752324, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 156'),
(5500038, 752238, 752238, 35, 0, 1, 0, 1, 1, 'Epics, level 156'),
(5500041, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500041, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500042, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500042, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500043, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500043, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500045, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500045, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500046, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500046, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500047, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500047, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500048, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500048, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500051, 752326, 752326, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 152'),
(5500051, 752237, 752237, 15, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500053, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500053, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500054, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500054, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500055, 752217, 752217, 6, 0, 1, 0, 1, 1, 'Greens and blues, level 152'),
(5500055, 752237, 752237, 0.3, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500057, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500057, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500062, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500062, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500063, 752326, 752326, 100, 0, 1, 0, 1, 1, 'Dungeon blues, level 152'),
(5500063, 752237, 752237, 8, 0, 1, 0, 1, 1, 'Epics, level 152'),
(5500066, 752324, 752324, 100, 0, 1, 0, 2, 2, 'Dungeon blues, level 156'),
(5500066, 752238, 752238, 35, 0, 1, 0, 1, 1, 'Epics, level 156');
-- The conditions of the kept items (scourgestones, quest items).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` BETWEEN 5500000 AND 5500066;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT 1, `l`.`Entry`, `c`.`SourceEntry`, `c`.`SourceId`, `c`.`ElseGroup`, `c`.`ConditionTypeOrReference`, `c`.`ConditionTarget`, `c`.`ConditionValue1`,
    `c`.`ConditionValue2`, `c`.`ConditionValue3`, `c`.`NegativeCondition`, `c`.`ErrorType`, `c`.`ErrorTextId`, `c`.`ScriptName`, `c`.`Comment`
FROM (SELECT 5500000 AS `own`, 10381 AS `stock` UNION ALL SELECT 5500001, 10382 UNION ALL SELECT 5500002, 10384 UNION ALL SELECT 5500003, 10385
    UNION ALL SELECT 5500004, 10387 UNION ALL SELECT 5500005, 10390 UNION ALL SELECT 5500006, 10391 UNION ALL SELECT 5500007, 10393
    UNION ALL SELECT 5500008, 10394 UNION ALL SELECT 5500009, 10398 UNION ALL SELECT 5500010, 10399 UNION ALL SELECT 5500011, 10400
    UNION ALL SELECT 5500012, 10405 UNION ALL SELECT 5500013, 10406 UNION ALL SELECT 5500014, 10407 UNION ALL SELECT 5500015, 10408
    UNION ALL SELECT 5500016, 10409 UNION ALL SELECT 5500017, 10411 UNION ALL SELECT 5500018, 10412 UNION ALL SELECT 5500019, 10413
    UNION ALL SELECT 5500020, 10414 UNION ALL SELECT 5500022, 10416 UNION ALL SELECT 5500023, 10417 UNION ALL SELECT 5500024, 10418
    UNION ALL SELECT 5500025, 10419 UNION ALL SELECT 5500026, 10420 UNION ALL SELECT 5500027, 10421 UNION ALL SELECT 5500028, 10422
    UNION ALL SELECT 5500029, 10423 UNION ALL SELECT 5500030, 10424 UNION ALL SELECT 5500031, 10425 UNION ALL SELECT 5500032, 10426
    UNION ALL SELECT 5500033, 10435 UNION ALL SELECT 5500034, 10436 UNION ALL SELECT 5500035, 10437 UNION ALL SELECT 5500036, 10438
    UNION ALL SELECT 5500037, 10439 UNION ALL SELECT 5500038, 10440 UNION ALL SELECT 5500041, 10463 UNION ALL SELECT 5500042, 10464
    UNION ALL SELECT 5500043, 10516 UNION ALL SELECT 5500045, 10558 UNION ALL SELECT 5500046, 10808 UNION ALL SELECT 5500047, 10809
    UNION ALL SELECT 5500048, 10811 UNION ALL SELECT 5500051, 10997 UNION ALL SELECT 5500053, 11032 UNION ALL SELECT 5500054, 11043
    UNION ALL SELECT 5500055, 11082 UNION ALL SELECT 5500057, 14684 UNION ALL SELECT 5500062, 16101 UNION ALL SELECT 5500063, 16102
    UNION ALL SELECT 5500066, 10813) `m`
JOIN `conditions` `c` ON `c`.`SourceTypeOrReferenceId` = 1 AND `c`.`SourceGroup` = `m`.`stock`
JOIN `creature_loot_template` `l` ON `l`.`Entry` = `m`.`own` AND `l`.`Item` = `c`.`SourceEntry` AND `l`.`Reference` = 0;

-- 205282 The Restless Souls: Egan's Blaster only worked on the ghosts of the stock map.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` = 17368 AND `ConditionTypeOrReference` = 31 AND `ConditionValue2` IN (5500002, 5500003);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 17368, 0, 3, 31, 0, 3, 5500002, 0, 0, 0, 0, '', 'Require Spectral Citizen (map 821)'),
(17, 0, 17368, 0, 4, 31, 0, 3, 5500003, 0, 0, 0, 0, '', 'Require Ghostly Citizen (map 821)');

-- Heroic is the same dungeon at level 160 to 162. Mythic stays shut until the server knows this level step (next build).
UPDATE `dungeon_access_template` SET `min_level` = 150 WHERE `id` = 161 AND `map_id` = 821;
UPDATE `dungeon_access_template` SET `min_level` = 158, `comment` = 'Stratholme (DarkChaos) - Heroic (level 160)' WHERE `id` = 216 AND `map_id` = 821;
UPDATE `dungeon_access_template` SET `min_level` = 255, `comment` = 'Stratholme (DarkChaos) - Mythic (shut)' WHERE `id` = 219 AND `map_id` = 821;
UPDATE `dc_dungeon_mythic_profile` SET `heroic_enabled` = 0, `mythic_enabled` = 0, `heroic_level_normal` = 160, `heroic_level_elite` = 161, `heroic_level_boss` = 162,
    `mythic_level_normal` = 160, `mythic_level_elite` = 161, `mythic_level_boss` = 162, `loot_ilvl` = 528 WHERE `map_id` = 821;
UPDATE `dc_dungeon_setup` SET `mythic_enabled` = 0, `notes` = 'Eastern Plaguelands band on map 751: normal 152-158, heroic 160' WHERE `map_id` = 821;
