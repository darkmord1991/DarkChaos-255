-- Takes back 17_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7748951, 7749043, 7748953, 7748954, 7749315, 7748932, 7749260, 7751088, 7749317, 7749318, 7749320, 7749319, 7749321, 7749322, 7749323, 7749324, 7749325, 7749326, 7749327, 7749328, 7749330, 7745096, 7749333, 7749334, 7749256, 7749257, 7749258, 7745377, 7745379, 7748906, 7749045);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43612 AND `difficulty_entry_2` = 7748951;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43614 AND `difficulty_entry_2` = 7749043;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43927 AND `difficulty_entry_2` = 7748953;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43934 AND `difficulty_entry_2` = 7748954;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44261 AND `difficulty_entry_2` = 7749315;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44577 AND `difficulty_entry_2` = 7748932;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44704 AND `difficulty_entry_2` = 7749260;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44819 AND `difficulty_entry_2` = 7751088;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44896 AND `difficulty_entry_2` = 7749317;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44897 AND `difficulty_entry_2` = 7749318;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44898 AND `difficulty_entry_2` = 7749320;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44922 AND `difficulty_entry_2` = 7749319;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44924 AND `difficulty_entry_2` = 7749321;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44926 AND `difficulty_entry_2` = 7749322;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44932 AND `difficulty_entry_2` = 7749323;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44976 AND `difficulty_entry_2` = 7749324;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44977 AND `difficulty_entry_2` = 7749325;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44980 AND `difficulty_entry_2` = 7749326;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44981 AND `difficulty_entry_2` = 7749327;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44982 AND `difficulty_entry_2` = 7749328;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45062 AND `difficulty_entry_2` = 7749330;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45096 AND `difficulty_entry_2` = 7745096;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45097 AND `difficulty_entry_2` = 7749333;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45122 AND `difficulty_entry_2` = 7749334;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45259 AND `difficulty_entry_2` = 7749256;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45268 AND `difficulty_entry_2` = 7749257;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45269 AND `difficulty_entry_2` = 7749258;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45377 AND `difficulty_entry_2` = 7745377;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45379 AND `difficulty_entry_2` = 7745379;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 48906 AND `difficulty_entry_2` = 7748906;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 49045 AND `difficulty_entry_2` = 7749045;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.92979848 WHERE `entry` = 43612 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- High Prophet Barim, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 48951 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- High Prophet Barim, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.92979848 WHERE `entry` = 43614 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- Lockmaw, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 49043 AND `DamageModifier` BETWEEN 7.5 - 0.005 AND 7.5 + 0.005; -- Lockmaw, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 43927 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Harbinger of Darkness, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 48953 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Harbinger of Darkness, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.275448531 WHERE `entry` = 43934 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Soul Fragment, normal
UPDATE `creature_template` SET `DamageModifier` = 0.331965804 WHERE `entry` = 48954 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Soul Fragment, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 44261 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Sharptalon Eagle, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49315 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Sharptalon Eagle, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.96924222 WHERE `entry` = 44577 AND `DamageModifier` BETWEEN 5.5 - 0.005 AND 5.5 + 0.005; -- General Husam, normal
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 48932 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- General Husam, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.272762924 WHERE `entry` = 44704 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Minion of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 0.328729153 WHERE `entry` = 49260 AND `DamageModifier` BETWEEN 2.3 - 0.005 AND 2.3 + 0.005; -- Minion of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.92979848 WHERE `entry` = 44819 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 51088 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31476378 WHERE `entry` = 44896 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Pygmy Brute, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58223736 WHERE `entry` = 49317 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Pygmy Brute, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31476378 WHERE `entry` = 44897 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Pygmy Scout, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58223736 WHERE `entry` = 49318 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Pygmy Scout, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.31476378 WHERE `entry` = 44898 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Pygmy Firebreather, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58223736 WHERE `entry` = 49320 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Pygmy Firebreather, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 44922 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Axemaster, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49319 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Axemaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 44924 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Myrmidon, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49321 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Myrmidon, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 44926 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Wanderer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49322 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Wanderer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 44932 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Pathfinder, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49323 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Pathfinder, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3144424 WHERE `entry` = 44976 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Neferset Plaguebringer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49324 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Neferset Plaguebringer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3144424 WHERE `entry` = 44977 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Neferset Torturer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49325 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Neferset Torturer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3144424 WHERE `entry` = 44980 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Neferset Theurgist, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49326 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Neferset Theurgist, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 44981 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Skinner, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49327 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Skinner, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3144424 WHERE `entry` = 44982 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Neferset Darkcaster, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49328 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Neferset Darkcaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3144424 WHERE `entry` = 45062 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Scorpid Keeper, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49330 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Scorpid Keeper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45096 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Tamed Tol'vir Prowler, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45097 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Oathsworn Tamer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49333 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Tamer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45122 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Oathsworn Captain, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49334 AND `DamageModifier` BETWEEN 5.5 - 0.005 AND 5.5 + 0.005; -- Oathsworn Captain, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45259 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Servant of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49256 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Servant of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45268 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Servant of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49257 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Servant of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45269 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Servant of Siamat, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49258 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Servant of Siamat, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45377 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Augh, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 1.3412075 WHERE `entry` = 45379 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Augh, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 0.295662105 WHERE `entry` = 48906 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Blaze of the Heavens, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 49045 AND `DamageModifier` BETWEEN 3.2 - 0.005 AND 3.2 + 0.005; -- Augh, every mode below Mythic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 28.7768993 WHERE `entry` = 49043 AND `HealthModifier` BETWEEN 36 - 0.005 AND 36 + 0.005; -- Lockmaw, heroic
UPDATE `creature_template` SET `HealthModifier` = 24.7658997 WHERE `entry` = 48932 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- General Husam, heroic
UPDATE `creature_template` SET `HealthModifier` = 9.45986843 WHERE `entry` = 49045 AND `HealthModifier` BETWEEN 24 - 0.005 AND 24 + 0.005; -- Augh, every mode below Mythic
