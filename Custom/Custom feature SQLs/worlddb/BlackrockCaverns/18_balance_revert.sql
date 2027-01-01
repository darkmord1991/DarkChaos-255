-- Takes back 18_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39665 AND `difficulty_entry_2` = 7739666;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39679 AND `difficulty_entry_2` = 7739680;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39698 AND `difficulty_entry_2` = 7739699;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39700 AND `difficulty_entry_2` = 7739701;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39705 AND `difficulty_entry_2` = 7739706;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39708 AND `difficulty_entry_2` = 7739709;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39978 AND `difficulty_entry_2` = 7739979;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39980 AND `difficulty_entry_2` = 7739981;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39982 AND `difficulty_entry_2` = 7739983;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39985 AND `difficulty_entry_2` = 7739986;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39987 AND `difficulty_entry_2` = 7739988;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39990 AND `difficulty_entry_2` = 7739991;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39994 AND `difficulty_entry_2` = 7739995;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40008 AND `difficulty_entry_2` = 7740009;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40011 AND `difficulty_entry_2` = 7740012;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40013 AND `difficulty_entry_2` = 7740014;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40015 AND `difficulty_entry_2` = 7740016;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40017 AND `difficulty_entry_2` = 7740018;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40019 AND `difficulty_entry_2` = 7740020;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40021 AND `difficulty_entry_2` = 7740022;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40023 AND `difficulty_entry_2` = 7740024;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40084 AND `difficulty_entry_2` = 7740085;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40817 AND `difficulty_entry_2` = 7740818;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 50284 AND `difficulty_entry_2` = 7750285;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 50376 AND `difficulty_entry_2` = 7750376;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 50417 AND `difficulty_entry_2` = 7750417;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 2.00745225 WHERE `entry` = 39665 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Rom'ogg Bonecrusher, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 39666 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Rom'ogg Bonecrusher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.96459246 WHERE `entry` = 39679 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Corla, Herald of Twilight, normal
UPDATE `creature_template` SET `DamageModifier` = 2.36251831 WHERE `entry` = 39680 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Corla, Herald of Twilight, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00745225 WHERE `entry` = 39698 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Karsh Steelbender, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 39699 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Karsh Steelbender, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00745225 WHERE `entry` = 39700 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Beauty, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 39701 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Beauty, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00745225 WHERE `entry` = 39705 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Ascendant Lord Obsidius, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 39706 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Ascendant Lord Obsidius, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 39708 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Flame Caller, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 39709 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Twilight Flame Caller, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 39978 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Twilight Torturer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 39979 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Twilight Torturer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 39980 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Twilight Sadist, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 39981 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Twilight Sadist, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33852041 WHERE `entry` = 39982 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Crazed Mage, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 39983 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Crazed Mage, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 39985 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Mad Prisoner, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 39986 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Mad Prisoner, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 39987 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Evolved Twilight Zealot, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 39988 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Evolved Twilight Zealot, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33852041 WHERE `entry` = 39990 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Twilight Zealot, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 39991 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Zealot, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 39994 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Conflagration, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 39995 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Conflagration, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40008 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Lucky, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40009 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Lucky, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40011 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Spot, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40012 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Spot, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40013 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Buster, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40014 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Buster, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40015 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Runty, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40016 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Runty, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33852041 WHERE `entry` = 40017 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Element Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 40018 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Element Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40019 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Obsidian Borer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40020 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Obsidian Borer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40021 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Incendiary Spark, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40022 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Incendiary Spark, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36764586 WHERE `entry` = 40023 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Defiled Earth Rager, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 40024 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Defiled Earth Rager, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.285998791 WHERE `entry` = 40084 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Bellows Slave, normal
UPDATE `creature_template` SET `DamageModifier` = 0.344267815 WHERE `entry` = 40085 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Bellows Slave, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.278226048 WHERE `entry` = 40817 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Shadow of Obsidius, normal
UPDATE `creature_template` SET `DamageModifier` = 0.334911466 WHERE `entry` = 40818 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Shadow of Obsidius, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33852041 WHERE `entry` = 50284 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Twilight Zealot, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 50285 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Twilight Zealot, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.287509501 WHERE `entry` = 50376 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Angered Earth, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 0.288405269 WHERE `entry` = 50417 AND `DamageModifier` BETWEEN 2 - 0.005 AND 2 + 0.005; -- Bound Flames, every mode below Mythic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 16.8460007 WHERE `entry` = 39665 AND `HealthModifier` BETWEEN 30 - 0.005 AND 30 + 0.005; -- Rom'ogg Bonecrusher, normal
UPDATE `creature_template` SET `HealthModifier` = 20.8524914 WHERE `entry` = 39666 AND `HealthModifier` BETWEEN 42 - 0.005 AND 42 + 0.005; -- Rom'ogg Bonecrusher, heroic
UPDATE `creature_template` SET `HealthModifier` = 11.9034996 WHERE `entry` = 39679 AND `HealthModifier` BETWEEN 21 - 0.005 AND 21 + 0.005; -- Corla, Herald of Twilight, normal
UPDATE `creature_template` SET `HealthModifier` = 24.6438541 WHERE `entry` = 39680 AND `HealthModifier` BETWEEN 34 - 0.005 AND 34 + 0.005; -- Corla, Herald of Twilight, heroic
UPDATE `creature_template` SET `HealthModifier` = 17.4027996 WHERE `entry` = 39698 AND `HealthModifier` BETWEEN 26 - 0.005 AND 26 + 0.005; -- Karsh Steelbender, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7481728 WHERE `entry` = 39699 AND `HealthModifier` BETWEEN 40 - 0.005 AND 40 + 0.005; -- Karsh Steelbender, heroic
UPDATE `creature_template` SET `HealthModifier` = 17.6117001 WHERE `entry` = 39700 AND `HealthModifier` BETWEEN 30 - 0.005 AND 30 + 0.005; -- Beauty, normal
UPDATE `creature_template` SET `HealthModifier` = 18.95681 WHERE `entry` = 39701 AND `HealthModifier` BETWEEN 40 - 0.005 AND 40 + 0.005; -- Beauty, heroic
