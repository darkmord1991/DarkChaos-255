-- Takes back 17_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7743874, 7743876, 7743879, 7745478, 7746450, 7745913, 7745916, 7745918, 7745920, 7745923, 7745925, 7745927, 7745929, 7745931, 7745933, 7745936, 7752020);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43873 AND `difficulty_entry_2` = 7743874;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43875 AND `difficulty_entry_2` = 7743876;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43878 AND `difficulty_entry_2` = 7743879;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45477 AND `difficulty_entry_2` = 7745478;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45704 AND `difficulty_entry_2` = 7746450;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45912 AND `difficulty_entry_2` = 7745913;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45915 AND `difficulty_entry_2` = 7745916;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45917 AND `difficulty_entry_2` = 7745918;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45919 AND `difficulty_entry_2` = 7745920;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45922 AND `difficulty_entry_2` = 7745923;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45924 AND `difficulty_entry_2` = 7745925;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45926 AND `difficulty_entry_2` = 7745927;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45928 AND `difficulty_entry_2` = 7745929;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45930 AND `difficulty_entry_2` = 7745931;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45932 AND `difficulty_entry_2` = 7745933;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45935 AND `difficulty_entry_2` = 7745936;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 52019 AND `difficulty_entry_2` = 7752020;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.9627248 WHERE `entry` = 43873 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Altairus, normal
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 43874 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Altairus, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.92385411 WHERE `entry` = 43875 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Asaad, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 43876 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Asaad, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.92385411 WHERE `entry` = 43878 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Grand Vizier Ertan, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 43879 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Grand Vizier Ertan, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33669209 WHERE `entry` = 45477 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Gust Soldier, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 45478 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Gust Soldier, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33669209 WHERE `entry` = 45704 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Lurking Tempest, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 46450 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Lurking Tempest, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31032336 WHERE `entry` = 45912 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Wild Vortex, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 45913 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Wild Vortex, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33669209 WHERE `entry` = 45915 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Armored Mistral, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 45916 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Armored Mistral, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31032336 WHERE `entry` = 45917 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Cloud Prince, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 45918 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Cloud Prince, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33669209 WHERE `entry` = 45919 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Young Storm Dragon, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 45920 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Young Storm Dragon, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33669209 WHERE `entry` = 45922 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Empyrean Assassin, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 45923 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Empyrean Assassin, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31032336 WHERE `entry` = 45924 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Turbulent Squall, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 45925 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Turbulent Squall, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31032336 WHERE `entry` = 45926 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Servant of Asaad, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 45927 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Servant of Asaad, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33669209 WHERE `entry` = 45928 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Executor of the Caliph, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 45929 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Executor of the Caliph, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3117696 WHERE `entry` = 45930 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Minister of Air, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58223736 WHERE `entry` = 45931 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Minister of Air, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.271828562 WHERE `entry` = 45932 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Skyfall Star, normal
UPDATE `creature_template` SET `DamageModifier` = 0.328729153 WHERE `entry` = 45933 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Skyfall Star, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3117696 WHERE `entry` = 45935 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Temple Adept, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58223736 WHERE `entry` = 45936 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Temple Adept, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.271828562 WHERE `entry` = 52019 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Skyfall Star, normal
UPDATE `creature_template` SET `DamageModifier` = 0.328729153 WHERE `entry` = 52020 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Skyfall Star, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 24.9179001 WHERE `entry` = 43873 AND `HealthModifier` BETWEEN 34 - 0.005 AND 34 + 0.005; -- Altairus, normal
UPDATE `creature_template` SET `HealthModifier` = 30.2715797 WHERE `entry` = 43874 AND `HealthModifier` BETWEEN 44 - 0.005 AND 44 + 0.005; -- Altairus, heroic
UPDATE `creature_template` SET `HealthModifier` = 26.9720001 WHERE `entry` = 43876 AND `HealthModifier` BETWEEN 38 - 0.005 AND 38 + 0.005; -- Asaad, heroic
UPDATE `creature_template` SET `HealthModifier` = 24.8859997 WHERE `entry` = 43878 AND `HealthModifier` BETWEEN 36 - 0.005 AND 36 + 0.005; -- Grand Vizier Ertan, normal
UPDATE `creature_template` SET `HealthModifier` = 26.9605999 WHERE `entry` = 43879 AND `HealthModifier` BETWEEN 44 - 0.005 AND 44 + 0.005; -- Grand Vizier Ertan, heroic
