-- Lost City of the Tol'vir (map 755): stronger melee for all creatures, boss fights of 45 to 60 seconds, Mythic stays as it is
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Siamat 6.5 / 8, Lockmaw 6 / 7.5, Husam 5.5 / 6.5 and Barim 5 / 6 (their fist and whip attacks strike several times), Augh 3.2 (he rages from the start).
-- Elites 4.5 / 5, helpers of the bosses 3.5 / 4, small ones 2.5 / 2.8, called ones 1.5 to 2.3 (normal / heroic).
-- Heroic Lockmaw, Husam and Augh get more health, all other bosses took 37 to 70 seconds and stay.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template` WHERE `entry` IN (48951, 49043, 48953, 48954, 49315, 48932, 49260, 51088, 49317, 49318, 49320, 49319, 49321, 49322, 49323, 49324, 49325, 49326, 49327, 49328, 49330, 45096, 49333, 49334, 49256, 49257, 49258, 45377, 45379, 48906, 49045);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
UPDATE `dc_mythic_copy` SET `name` = REPLACE(`name`, '(1)', '(2)'), `AIName` = '', `ScriptName` = '', `difficulty_entry_2` = 0;
DELETE FROM `creature_template` WHERE `entry` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
INSERT INTO `creature_template` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_addon` WHERE `entry` IN (48951, 49043, 48953, 48954, 49315, 48932, 49260, 51088, 49317, 49318, 49320, 49319, 49321, 49322, 49323, 49324, 49325, 49326, 49327, 49328, 49330, 45096, 49333, 49334, 49256, 49257, 49258, 45377, 45379, 48906, 49045);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
INSERT INTO `creature_template_addon` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (48951, 49043, 48953, 48954, 49315, 48932, 49260, 51088, 49317, 49318, 49320, 49319, 49321, 49322, 49323, 49324, 49325, 49326, 49327, 49328, 49330, 45096, 49333, 49334, 49256, 49257, 49258, 45377, 45379, 48906, 49045);
UPDATE `dc_mythic_copy` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
INSERT INTO `creature_template_movement` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (48951, 49043, 48953, 48954, 49315, 48932, 49260, 51088, 49317, 49318, 49320, 49319, 49321, 49322, 49323, 49324, 49325, 49326, 49327, 49328, 49330, 45096, 49333, 49334, 49256, 49257, 49258, 45377, 45379, 48906, 49045);
UPDATE `dc_mythic_copy` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
INSERT INTO `creature_template_model` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;

UPDATE `creature_template` SET `HealthModifier` = 17.0277634, `DamageModifier` = 2.32475495 WHERE `entry` = 7748951; -- High Prophet Barim, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748951 WHERE `entry` = 43612;
UPDATE `creature_template` SET `HealthModifier` = 28.7768993, `DamageModifier` = 2.32475495 WHERE `entry` = 7749043; -- Lockmaw, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749043 WHERE `entry` = 43614;
UPDATE `creature_template` SET `HealthModifier` = 5.67526436, `DamageModifier` = 1.61628389 WHERE `entry` = 7748953; -- Harbinger of Darkness, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748953 WHERE `entry` = 43927;
UPDATE `creature_template` SET `HealthModifier` = 0.362102896, `DamageModifier` = 0.331965804 WHERE `entry` = 7748954; -- Soul Fragment, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748954 WHERE `entry` = 43934;
UPDATE `creature_template` SET `HealthModifier` = 0.724291086, `DamageModifier` = 1.61628389 WHERE `entry` = 7749315; -- Sharptalon Eagle, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749315 WHERE `entry` = 44261;
UPDATE `creature_template` SET `HealthModifier` = 24.7658997, `DamageModifier` = 2.37296009 WHERE `entry` = 7748932; -- General Husam, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748932 WHERE `entry` = 44577;
UPDATE `creature_template` SET `HealthModifier` = 1.38693392, `DamageModifier` = 0.328729153 WHERE `entry` = 7749260; -- Minion of Siamat, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749260 WHERE `entry` = 44704;
UPDATE `creature_template` SET `HealthModifier` = 12.493475, `DamageModifier` = 2.32475495 WHERE `entry` = 7751088; -- Siamat, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7751088 WHERE `entry` = 44819;
UPDATE `creature_template` SET `HealthModifier` = 1.91065502, `DamageModifier` = 1.58223736 WHERE `entry` = 7749317; -- Pygmy Brute, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749317 WHERE `entry` = 44896;
UPDATE `creature_template` SET `HealthModifier` = 1.91065502, `DamageModifier` = 1.58223736 WHERE `entry` = 7749318; -- Pygmy Scout, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749318 WHERE `entry` = 44897;
UPDATE `creature_template` SET `HealthModifier` = 1.91065502, `DamageModifier` = 1.58223736 WHERE `entry` = 7749320; -- Pygmy Firebreather, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749320 WHERE `entry` = 44898;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.61628389 WHERE `entry` = 7749319; -- Oathsworn Axemaster, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749319 WHERE `entry` = 44922;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.61628389 WHERE `entry` = 7749321; -- Oathsworn Myrmidon, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749321 WHERE `entry` = 44924;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.61628389 WHERE `entry` = 7749322; -- Oathsworn Wanderer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749322 WHERE `entry` = 44926;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.61628389 WHERE `entry` = 7749323; -- Oathsworn Pathfinder, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749323 WHERE `entry` = 44932;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.58356237 WHERE `entry` = 7749324; -- Neferset Plaguebringer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749324 WHERE `entry` = 44976;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.58356237 WHERE `entry` = 7749325; -- Neferset Torturer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749325 WHERE `entry` = 44977;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.58356237 WHERE `entry` = 7749326; -- Neferset Theurgist, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749326 WHERE `entry` = 44980;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.61628389 WHERE `entry` = 7749327; -- Oathsworn Skinner, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749327 WHERE `entry` = 44981;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.58356237 WHERE `entry` = 7749328; -- Neferset Darkcaster, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749328 WHERE `entry` = 44982;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.58356237 WHERE `entry` = 7749330; -- Oathsworn Scorpid Keeper, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749330 WHERE `entry` = 45062;
UPDATE `creature_template` SET `HealthModifier` = 0.35418871, `DamageModifier` = 1.3412075 WHERE `entry` = 7745096; -- Tamed Tol'vir Prowler, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745096 WHERE `entry` = 45096;
UPDATE `creature_template` SET `HealthModifier` = 1.9135443, `DamageModifier` = 1.61628389 WHERE `entry` = 7749333; -- Oathsworn Tamer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749333 WHERE `entry` = 45097;
UPDATE `creature_template` SET `HealthModifier` = 5.5520134, `DamageModifier` = 1.61628389 WHERE `entry` = 7749334; -- Oathsworn Captain, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749334 WHERE `entry` = 45122;
UPDATE `creature_template` SET `HealthModifier` = 2.17287326, `DamageModifier` = 1.61628389 WHERE `entry` = 7749256; -- Servant of Siamat, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749256 WHERE `entry` = 45259;
UPDATE `creature_template` SET `HealthModifier` = 2.17287326, `DamageModifier` = 1.61628389 WHERE `entry` = 7749257; -- Servant of Siamat, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749257 WHERE `entry` = 45268;
UPDATE `creature_template` SET `HealthModifier` = 2.17287326, `DamageModifier` = 1.61628389 WHERE `entry` = 7749258; -- Servant of Siamat, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749258 WHERE `entry` = 45269;
UPDATE `creature_template` SET `HealthModifier` = 4.53801632, `DamageModifier` = 1.3412075 WHERE `entry` = 7745377; -- Augh, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745377 WHERE `entry` = 45377;
UPDATE `creature_template` SET `HealthModifier` = 4.53801632, `DamageModifier` = 1.3412075 WHERE `entry` = 7745379; -- Augh, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745379 WHERE `entry` = 45379;
UPDATE `creature_template` SET `HealthModifier` = 2.64684153, `DamageModifier` = 0.295662105 WHERE `entry` = 7748906; -- Blaze of the Heavens, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748906 WHERE `entry` = 48906;
UPDATE `creature_template` SET `HealthModifier` = 9.45986843, `DamageModifier` = 2.37296009 WHERE `entry` = 7749045; -- Augh, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749045 WHERE `entry` = 49045;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 43612 AND `DamageModifier` BETWEEN 1.9298 - 0.005 AND 1.9298 + 0.005; -- High Prophet Barim, normal
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 48951 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- High Prophet Barim, heroic
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 43614 AND `DamageModifier` BETWEEN 1.9298 - 0.005 AND 1.9298 + 0.005; -- Lockmaw, normal
UPDATE `creature_template` SET `DamageModifier` = 7.5 WHERE `entry` = 49043 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Lockmaw, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 43927 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Harbinger of Darkness, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 48953 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Harbinger of Darkness, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 43934 AND `DamageModifier` BETWEEN 0.2754 - 0.005 AND 0.2754 + 0.005; -- Soul Fragment, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 48954 AND `DamageModifier` BETWEEN 0.332 - 0.005 AND 0.332 + 0.005; -- Soul Fragment, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 44261 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Sharptalon Eagle, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 49315 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Sharptalon Eagle, heroic
UPDATE `creature_template` SET `DamageModifier` = 5.5 WHERE `entry` = 44577 AND `DamageModifier` BETWEEN 1.9692 - 0.005 AND 1.9692 + 0.005; -- General Husam, normal
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 48932 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- General Husam, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 44704 AND `DamageModifier` BETWEEN 0.2728 - 0.005 AND 0.2728 + 0.005; -- Minion of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 2.3 WHERE `entry` = 49260 AND `DamageModifier` BETWEEN 0.3287 - 0.005 AND 0.3287 + 0.005; -- Minion of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 44819 AND `DamageModifier` BETWEEN 1.9298 - 0.005 AND 1.9298 + 0.005; -- Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 51088 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44896 AND `DamageModifier` BETWEEN 1.3148 - 0.005 AND 1.3148 + 0.005; -- Pygmy Brute, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49317 AND `DamageModifier` BETWEEN 1.5822 - 0.005 AND 1.5822 + 0.005; -- Pygmy Brute, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44897 AND `DamageModifier` BETWEEN 1.3148 - 0.005 AND 1.3148 + 0.005; -- Pygmy Scout, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49318 AND `DamageModifier` BETWEEN 1.5822 - 0.005 AND 1.5822 + 0.005; -- Pygmy Scout, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44898 AND `DamageModifier` BETWEEN 1.3148 - 0.005 AND 1.3148 + 0.005; -- Pygmy Firebreather, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49320 AND `DamageModifier` BETWEEN 1.5822 - 0.005 AND 1.5822 + 0.005; -- Pygmy Firebreather, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44922 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Axemaster, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49319 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Axemaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44924 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Myrmidon, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49321 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Myrmidon, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44926 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Wanderer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49322 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Wanderer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44932 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Pathfinder, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49323 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Pathfinder, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44976 AND `DamageModifier` BETWEEN 1.3144 - 0.005 AND 1.3144 + 0.005; -- Neferset Plaguebringer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49324 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Neferset Plaguebringer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44977 AND `DamageModifier` BETWEEN 1.3144 - 0.005 AND 1.3144 + 0.005; -- Neferset Torturer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49325 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Neferset Torturer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44980 AND `DamageModifier` BETWEEN 1.3144 - 0.005 AND 1.3144 + 0.005; -- Neferset Theurgist, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49326 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Neferset Theurgist, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44981 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Skinner, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49327 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Skinner, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 44982 AND `DamageModifier` BETWEEN 1.3144 - 0.005 AND 1.3144 + 0.005; -- Neferset Darkcaster, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49328 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Neferset Darkcaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45062 AND `DamageModifier` BETWEEN 1.3144 - 0.005 AND 1.3144 + 0.005; -- Oathsworn Scorpid Keeper, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49330 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Oathsworn Scorpid Keeper, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 45096 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Tamed Tol'vir Prowler, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45097 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Tamer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49333 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Tamer, heroic
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45122 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Oathsworn Captain, normal
UPDATE `creature_template` SET `DamageModifier` = 5.5 WHERE `entry` = 49334 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Oathsworn Captain, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 45259 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Servant of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49256 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Servant of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 45268 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Servant of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49257 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Servant of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 45269 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Servant of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49258 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Servant of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45377 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Augh, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45379 AND `DamageModifier` BETWEEN 1.3412 - 0.005 AND 1.3412 + 0.005; -- Augh, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 48906 AND `DamageModifier` BETWEEN 0.2957 - 0.005 AND 0.2957 + 0.005; -- Blaze of the Heavens, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 3.2 WHERE `entry` = 49045 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- Augh, every mode below Mythic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 36 WHERE `entry` = 49043 AND `HealthModifier` BETWEEN 28.7769 - 0.005 AND 28.7769 + 0.005; -- Lockmaw, heroic
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 48932 AND `HealthModifier` BETWEEN 24.7659 - 0.005 AND 24.7659 + 0.005; -- General Husam, heroic
UPDATE `creature_template` SET `HealthModifier` = 24 WHERE `entry` = 49045 AND `HealthModifier` BETWEEN 9.4599 - 0.005 AND 9.4599 + 0.005; -- Augh, every mode below Mythic
