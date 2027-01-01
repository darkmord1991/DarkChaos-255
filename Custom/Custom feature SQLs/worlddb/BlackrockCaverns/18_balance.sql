-- Blackrock Caverns (map 645): stronger melee for all creatures, boss fights of 45 to 60 seconds, Mythic stays as it is
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Bosses 6.5 / 8, elites 4.5 / 5, those in packs of four and more 3 to 3.5 / 3.5 to 4, Beauty's puppies 2.5 / 3, small ones 2.5 / 2.8 (normal / heroic).
-- Rom'ogg, Corla, Karsh and Beauty fell in 22 to 29 seconds and get more health.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template` WHERE `entry` IN (39666, 39680, 39699, 39701, 39706, 39709, 39979, 39981, 39983, 39986, 39988, 39991, 39995, 40009, 40012, 40014, 40016, 40018, 40020, 40022, 40024, 40085, 40818, 50285, 50376, 50417);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
UPDATE `dc_mythic_copy` SET `name` = REPLACE(`name`, '(1)', '(2)'), `AIName` = '', `ScriptName` = '', `difficulty_entry_2` = 0;
DELETE FROM `creature_template` WHERE `entry` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
INSERT INTO `creature_template` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_addon` WHERE `entry` IN (39666, 39680, 39699, 39701, 39706, 39709, 39979, 39981, 39983, 39986, 39988, 39991, 39995, 40009, 40012, 40014, 40016, 40018, 40020, 40022, 40024, 40085, 40818, 50285, 50376, 50417);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
INSERT INTO `creature_template_addon` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (39666, 39680, 39699, 39701, 39706, 39709, 39979, 39981, 39983, 39986, 39988, 39991, 39995, 40009, 40012, 40014, 40016, 40018, 40020, 40022, 40024, 40085, 40818, 50285, 50376, 50417);
UPDATE `dc_mythic_copy` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
INSERT INTO `creature_template_movement` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (39666, 39680, 39699, 39701, 39706, 39709, 39979, 39981, 39983, 39986, 39988, 39991, 39995, 40009, 40012, 40014, 40016, 40018, 40020, 40022, 40024, 40085, 40818, 50285, 50376, 50417);
UPDATE `dc_mythic_copy` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7739666, 7739680, 7739699, 7739701, 7739706, 7739709, 7739979, 7739981, 7739983, 7739986, 7739988, 7739991, 7739995, 7740009, 7740012, 7740014, 7740016, 7740018, 7740020, 7740022, 7740024, 7740085, 7740818, 7750285, 7750376, 7750417);
INSERT INTO `creature_template_model` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;

UPDATE `creature_template` SET `HealthModifier` = 20.8524914, `DamageModifier` = 2.41444969 WHERE `entry` = 7739666; -- Rom'ogg Bonecrusher, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739666 WHERE `entry` = 39665;
UPDATE `creature_template` SET `HealthModifier` = 24.6438541, `DamageModifier` = 2.36251831 WHERE `entry` = 7739680; -- Corla, Herald of Twilight, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739680 WHERE `entry` = 39679;
UPDATE `creature_template` SET `HealthModifier` = 22.7481728, `DamageModifier` = 2.41444969 WHERE `entry` = 7739699; -- Karsh Steelbender, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739699 WHERE `entry` = 39698;
UPDATE `creature_template` SET `HealthModifier` = 18.95681, `DamageModifier` = 2.41444969 WHERE `entry` = 7739701; -- Beauty, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739701 WHERE `entry` = 39700;
UPDATE `creature_template` SET `HealthModifier` = 20.8524914, `DamageModifier` = 2.41444969 WHERE `entry` = 7739706; -- Ascendant Lord Obsidius, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739706 WHERE `entry` = 39705;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.64498079 WHERE `entry` = 7739709; -- Twilight Flame Caller, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739709 WHERE `entry` = 39708;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.64498079 WHERE `entry` = 7739979; -- Twilight Torturer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739979 WHERE `entry` = 39978;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.64498079 WHERE `entry` = 7739981; -- Twilight Sadist, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739981 WHERE `entry` = 39980;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.60968518 WHERE `entry` = 7739983; -- Crazed Mage, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739983 WHERE `entry` = 39982;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.64498079 WHERE `entry` = 7739986; -- Mad Prisoner, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739986 WHERE `entry` = 39985;
UPDATE `creature_template` SET `HealthModifier` = 5.08013248, `DamageModifier` = 1.64498079 WHERE `entry` = 7739988; -- Evolved Twilight Zealot, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739988 WHERE `entry` = 39987;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.60968518 WHERE `entry` = 7739991; -- Twilight Zealot, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739991 WHERE `entry` = 39990;
UPDATE `creature_template` SET `HealthModifier` = 5.44299936, `DamageModifier` = 1.64498079 WHERE `entry` = 7739995; -- Conflagration, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739995 WHERE `entry` = 39994;
UPDATE `creature_template` SET `HealthModifier` = 5.44299936, `DamageModifier` = 1.64498079 WHERE `entry` = 7740009; -- Lucky, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740009 WHERE `entry` = 40008;
UPDATE `creature_template` SET `HealthModifier` = 5.44299936, `DamageModifier` = 1.64498079 WHERE `entry` = 7740012; -- Spot, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740012 WHERE `entry` = 40011;
UPDATE `creature_template` SET `HealthModifier` = 5.44299936, `DamageModifier` = 1.64498079 WHERE `entry` = 7740014; -- Buster, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740014 WHERE `entry` = 40013;
UPDATE `creature_template` SET `HealthModifier` = 3.62866616, `DamageModifier` = 1.64498079 WHERE `entry` = 7740016; -- Runty, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740016 WHERE `entry` = 40015;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.60968518 WHERE `entry` = 7740018; -- Twilight Element Warden, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740018 WHERE `entry` = 40017;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.64498079 WHERE `entry` = 7740020; -- Twilight Obsidian Borer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740020 WHERE `entry` = 40019;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.64498079 WHERE `entry` = 7740022; -- Incendiary Spark, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740022 WHERE `entry` = 40021;
UPDATE `creature_template` SET `HealthModifier` = 5.56306791, `DamageModifier` = 1.64498079 WHERE `entry` = 7740024; -- Defiled Earth Rager, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740024 WHERE `entry` = 40023;
UPDATE `creature_template` SET `HealthModifier` = 0.473692, `DamageModifier` = 0.344267815 WHERE `entry` = 7740085; -- Bellows Slave, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740085 WHERE `entry` = 40084;
UPDATE `creature_template` SET `HealthModifier` = 0.46995765, `DamageModifier` = 0.334911466 WHERE `entry` = 7740818; -- Shadow of Obsidius, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740818 WHERE `entry` = 40817;
UPDATE `creature_template` SET `HealthModifier` = 1.894768, `DamageModifier` = 1.60968518 WHERE `entry` = 7750285; -- Twilight Zealot, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7750285 WHERE `entry` = 50284;
UPDATE `creature_template` SET `HealthModifier` = 0.362739891, `DamageModifier` = 0.287509501 WHERE `entry` = 7750376; -- Angered Earth, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7750376 WHERE `entry` = 50376;
UPDATE `creature_template` SET `HealthModifier` = 0.36286661, `DamageModifier` = 0.288405269 WHERE `entry` = 7750417; -- Bound Flames, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7750417 WHERE `entry` = 50417;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39665 AND `DamageModifier` BETWEEN 2.0075 - 0.005 AND 2.0075 + 0.005; -- Rom'ogg Bonecrusher, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 39666 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Rom'ogg Bonecrusher, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39679 AND `DamageModifier` BETWEEN 1.9646 - 0.005 AND 1.9646 + 0.005; -- Corla, Herald of Twilight, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 39680 AND `DamageModifier` BETWEEN 2.3625 - 0.005 AND 2.3625 + 0.005; -- Corla, Herald of Twilight, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39698 AND `DamageModifier` BETWEEN 2.0075 - 0.005 AND 2.0075 + 0.005; -- Karsh Steelbender, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 39699 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Karsh Steelbender, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39700 AND `DamageModifier` BETWEEN 2.0075 - 0.005 AND 2.0075 + 0.005; -- Beauty, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 39701 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Beauty, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39705 AND `DamageModifier` BETWEEN 2.0075 - 0.005 AND 2.0075 + 0.005; -- Ascendant Lord Obsidius, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 39706 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Ascendant Lord Obsidius, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39708 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Twilight Flame Caller, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 39709 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Flame Caller, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 39978 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Twilight Torturer, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 39979 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Torturer, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 39980 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Twilight Sadist, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 39981 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Sadist, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 39982 AND `DamageModifier` BETWEEN 1.3385 - 0.005 AND 1.3385 + 0.005; -- Crazed Mage, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 39983 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Crazed Mage, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 39985 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Mad Prisoner, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 39986 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Mad Prisoner, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39987 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Evolved Twilight Zealot, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 39988 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Evolved Twilight Zealot, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 39990 AND `DamageModifier` BETWEEN 1.3385 - 0.005 AND 1.3385 + 0.005; -- Twilight Zealot, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39991 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Twilight Zealot, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39994 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Conflagration, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 39995 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Conflagration, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40008 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Lucky, normal
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 40009 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Lucky, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40011 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Spot, normal
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 40012 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Spot, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40013 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Buster, normal
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 40014 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Buster, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40015 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Runty, normal
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 40016 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Runty, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40017 AND `DamageModifier` BETWEEN 1.3385 - 0.005 AND 1.3385 + 0.005; -- Twilight Element Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40018 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Twilight Element Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40019 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Twilight Obsidian Borer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40020 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Obsidian Borer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40021 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Incendiary Spark, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40022 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Incendiary Spark, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40023 AND `DamageModifier` BETWEEN 1.3676 - 0.005 AND 1.3676 + 0.005; -- Defiled Earth Rager, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 40024 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Defiled Earth Rager, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40084 AND `DamageModifier` BETWEEN 0.286 - 0.005 AND 0.286 + 0.005; -- Bellows Slave, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 40085 AND `DamageModifier` BETWEEN 0.3443 - 0.005 AND 0.3443 + 0.005; -- Bellows Slave, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40817 AND `DamageModifier` BETWEEN 0.2782 - 0.005 AND 0.2782 + 0.005; -- Shadow of Obsidius, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 40818 AND `DamageModifier` BETWEEN 0.3349 - 0.005 AND 0.3349 + 0.005; -- Shadow of Obsidius, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 50284 AND `DamageModifier` BETWEEN 1.3385 - 0.005 AND 1.3385 + 0.005; -- Twilight Zealot, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 50285 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Twilight Zealot, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 50376 AND `DamageModifier` BETWEEN 0.2875 - 0.005 AND 0.2875 + 0.005; -- Angered Earth, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 50417 AND `DamageModifier` BETWEEN 0.2884 - 0.005 AND 0.2884 + 0.005; -- Bound Flames, every mode below Mythic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 30 WHERE `entry` = 39665 AND `HealthModifier` BETWEEN 16.846 - 0.005 AND 16.846 + 0.005; -- Rom'ogg Bonecrusher, normal
UPDATE `creature_template` SET `HealthModifier` = 42 WHERE `entry` = 39666 AND `HealthModifier` BETWEEN 20.8525 - 0.005 AND 20.8525 + 0.005; -- Rom'ogg Bonecrusher, heroic
UPDATE `creature_template` SET `HealthModifier` = 21 WHERE `entry` = 39679 AND `HealthModifier` BETWEEN 11.9035 - 0.005 AND 11.9035 + 0.005; -- Corla, Herald of Twilight, normal
UPDATE `creature_template` SET `HealthModifier` = 34 WHERE `entry` = 39680 AND `HealthModifier` BETWEEN 24.6439 - 0.005 AND 24.6439 + 0.005; -- Corla, Herald of Twilight, heroic
UPDATE `creature_template` SET `HealthModifier` = 26 WHERE `entry` = 39698 AND `HealthModifier` BETWEEN 17.4028 - 0.005 AND 17.4028 + 0.005; -- Karsh Steelbender, normal
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 39699 AND `HealthModifier` BETWEEN 22.7482 - 0.005 AND 22.7482 + 0.005; -- Karsh Steelbender, heroic
UPDATE `creature_template` SET `HealthModifier` = 30 WHERE `entry` = 39700 AND `HealthModifier` BETWEEN 17.6117 - 0.005 AND 17.6117 + 0.005; -- Beauty, normal
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 39701 AND `HealthModifier` BETWEEN 18.9568 - 0.005 AND 18.9568 + 0.005; -- Beauty, heroic
