-- The Vortex Pinnacle (map 657): stronger melee for all creatures, boss fights of 45 to 60 seconds, Mythic stays as it is
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Bosses 6.5 / 8, elites 4.5 / 5, the Skyfall Stars (eight at once) 1.5 / 1.8 (normal / heroic).
-- Ertan and Altairus fell in 27 to 30 seconds and get more health, in heroic also Asaad.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template` WHERE `entry` IN (43874, 43876, 43879, 45478, 46450, 45913, 45916, 45918, 45920, 45923, 45925, 45927, 45929, 45931, 45933, 45936, 52020);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
UPDATE `dc_mythic_copy` SET `name` = REPLACE(`name`, '(1)', '(2)'), `AIName` = '', `ScriptName` = '', `difficulty_entry_2` = 0;
DELETE FROM `creature_template` WHERE `entry` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
INSERT INTO `creature_template` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_addon` WHERE `entry` IN (43874, 43876, 43879, 45478, 46450, 45913, 45916, 45918, 45920, 45923, 45925, 45927, 45929, 45931, 45933, 45936, 52020);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
INSERT INTO `creature_template_addon` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (43874, 43876, 43879, 45478, 46450, 45913, 45916, 45918, 45920, 45923, 45925, 45927, 45929, 45931, 45933, 45936, 52020);
UPDATE `dc_mythic_copy` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
INSERT INTO `creature_template_movement` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (43874, 43876, 43879, 45478, 46450, 45913, 45916, 45918, 45920, 45923, 45925, 45927, 45929, 45931, 45933, 45936, 52020);
UPDATE `dc_mythic_copy` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
INSERT INTO `creature_template_model` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;

UPDATE `creature_template` SET `HealthModifier` = 30.2715797, `DamageModifier` = 2.37296009 WHERE `entry` = 7743874; -- Altairus, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7743874 WHERE `entry` = 43873;
UPDATE `creature_template` SET `HealthModifier` = 26.9720001, `DamageModifier` = 2.32475495 WHERE `entry` = 7743876; -- Asaad, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7743876 WHERE `entry` = 43875;
UPDATE `creature_template` SET `HealthModifier` = 26.9605999, `DamageModifier` = 2.32475495 WHERE `entry` = 7743879; -- Grand Vizier Ertan, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7743879 WHERE `entry` = 43878;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.61628389 WHERE `entry` = 7745478; -- Gust Soldier, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745478 WHERE `entry` = 45477;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.61628389 WHERE `entry` = 7746450; -- Lurking Tempest, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7746450 WHERE `entry` = 45704;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.58356237 WHERE `entry` = 7745913; -- Wild Vortex, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745913 WHERE `entry` = 45912;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.61628389 WHERE `entry` = 7745916; -- Armored Mistral, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745916 WHERE `entry` = 45915;
UPDATE `creature_template` SET `HealthModifier` = 5.66048479, `DamageModifier` = 1.58356237 WHERE `entry` = 7745918; -- Cloud Prince, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745918 WHERE `entry` = 45917;
UPDATE `creature_template` SET `HealthModifier` = 5.43218279, `DamageModifier` = 1.61628389 WHERE `entry` = 7745920; -- Young Storm Dragon, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745920 WHERE `entry` = 45919;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.61628389 WHERE `entry` = 7745923; -- Empyrean Assassin, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745923 WHERE `entry` = 45922;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.58356237 WHERE `entry` = 7745925; -- Turbulent Squall, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745925 WHERE `entry` = 45924;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.58356237 WHERE `entry` = 7745927; -- Servant of Asaad, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745927 WHERE `entry` = 45926;
UPDATE `creature_template` SET `HealthModifier` = 2.34511876, `DamageModifier` = 1.61628389 WHERE `entry` = 7745929; -- Executor of the Caliph, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745929 WHERE `entry` = 45928;
UPDATE `creature_template` SET `HealthModifier` = 2.3412056, `DamageModifier` = 1.58223736 WHERE `entry` = 7745931; -- Minister of Air, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745931 WHERE `entry` = 45930;
UPDATE `creature_template` SET `HealthModifier` = 0.37517482, `DamageModifier` = 0.328729153 WHERE `entry` = 7745933; -- Skyfall Star, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745933 WHERE `entry` = 45932;
UPDATE `creature_template` SET `HealthModifier` = 2.3412056, `DamageModifier` = 1.58223736 WHERE `entry` = 7745936; -- Temple Adept, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7745936 WHERE `entry` = 45935;
UPDATE `creature_template` SET `HealthModifier` = 0.37517482, `DamageModifier` = 0.328729153 WHERE `entry` = 7752020; -- Skyfall Star, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7752020 WHERE `entry` = 52019;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 43873 AND `DamageModifier` BETWEEN 1.9627 - 0.005 AND 1.9627 + 0.005; -- Altairus, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 43874 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- Altairus, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 43875 AND `DamageModifier` BETWEEN 1.9239 - 0.005 AND 1.9239 + 0.005; -- Asaad, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 43876 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Asaad, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 43878 AND `DamageModifier` BETWEEN 1.9239 - 0.005 AND 1.9239 + 0.005; -- Grand Vizier Ertan, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 43879 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Grand Vizier Ertan, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45477 AND `DamageModifier` BETWEEN 1.3367 - 0.005 AND 1.3367 + 0.005; -- Gust Soldier, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45478 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Gust Soldier, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45704 AND `DamageModifier` BETWEEN 1.3367 - 0.005 AND 1.3367 + 0.005; -- Lurking Tempest, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 46450 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Lurking Tempest, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45912 AND `DamageModifier` BETWEEN 1.3103 - 0.005 AND 1.3103 + 0.005; -- Wild Vortex, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45913 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Wild Vortex, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45915 AND `DamageModifier` BETWEEN 1.3367 - 0.005 AND 1.3367 + 0.005; -- Armored Mistral, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45916 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Armored Mistral, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45917 AND `DamageModifier` BETWEEN 1.3103 - 0.005 AND 1.3103 + 0.005; -- Cloud Prince, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45918 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Cloud Prince, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45919 AND `DamageModifier` BETWEEN 1.3367 - 0.005 AND 1.3367 + 0.005; -- Young Storm Dragon, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45920 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Young Storm Dragon, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45922 AND `DamageModifier` BETWEEN 1.3367 - 0.005 AND 1.3367 + 0.005; -- Empyrean Assassin, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45923 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Empyrean Assassin, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45924 AND `DamageModifier` BETWEEN 1.3103 - 0.005 AND 1.3103 + 0.005; -- Turbulent Squall, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45925 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Turbulent Squall, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45926 AND `DamageModifier` BETWEEN 1.3103 - 0.005 AND 1.3103 + 0.005; -- Servant of Asaad, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45927 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Servant of Asaad, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45928 AND `DamageModifier` BETWEEN 1.3367 - 0.005 AND 1.3367 + 0.005; -- Executor of the Caliph, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45929 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Executor of the Caliph, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45930 AND `DamageModifier` BETWEEN 1.3118 - 0.005 AND 1.3118 + 0.005; -- Minister of Air, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45931 AND `DamageModifier` BETWEEN 1.5822 - 0.005 AND 1.5822 + 0.005; -- Minister of Air, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 45932 AND `DamageModifier` BETWEEN 0.2718 - 0.005 AND 0.2718 + 0.005; -- Skyfall Star, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 45933 AND `DamageModifier` BETWEEN 0.3287 - 0.005 AND 0.3287 + 0.005; -- Skyfall Star, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 45935 AND `DamageModifier` BETWEEN 1.3118 - 0.005 AND 1.3118 + 0.005; -- Temple Adept, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 45936 AND `DamageModifier` BETWEEN 1.5822 - 0.005 AND 1.5822 + 0.005; -- Temple Adept, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 52019 AND `DamageModifier` BETWEEN 0.2718 - 0.005 AND 0.2718 + 0.005; -- Skyfall Star, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 52020 AND `DamageModifier` BETWEEN 0.3287 - 0.005 AND 0.3287 + 0.005; -- Skyfall Star, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 34 WHERE `entry` = 43873 AND `HealthModifier` BETWEEN 24.9179 - 0.005 AND 24.9179 + 0.005; -- Altairus, normal
UPDATE `creature_template` SET `HealthModifier` = 44 WHERE `entry` = 43874 AND `HealthModifier` BETWEEN 30.2716 - 0.005 AND 30.2716 + 0.005; -- Altairus, heroic
UPDATE `creature_template` SET `HealthModifier` = 38 WHERE `entry` = 43876 AND `HealthModifier` BETWEEN 26.972 - 0.005 AND 26.972 + 0.005; -- Asaad, heroic
UPDATE `creature_template` SET `HealthModifier` = 36 WHERE `entry` = 43878 AND `HealthModifier` BETWEEN 24.886 - 0.005 AND 24.886 + 0.005; -- Grand Vizier Ertan, normal
UPDATE `creature_template` SET `HealthModifier` = 44 WHERE `entry` = 43879 AND `HealthModifier` BETWEEN 26.9606 - 0.005 AND 26.9606 + 0.005; -- Grand Vizier Ertan, heroic
