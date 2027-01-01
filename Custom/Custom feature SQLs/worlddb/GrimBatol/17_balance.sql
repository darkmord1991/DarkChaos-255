-- Grim Batol (map 670): stronger melee for all creatures, boss fights of 45 to 60 seconds, Mythic stays as it is
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Erudax 6.5 / 8; Umbriss, Drahga and Valiona 5 / 6 (Umbriss rages at the end, the other two strike together); Throngus 4 / 5 (his mace triples his blows).
-- Elites that stand alone 4.5 / 5, those in packs 4 / 4.5, called ones 1.5 to 2.8, the trogg swarms 1 / 1.2 (normal / heroic).
-- Umbriss, Throngus and Erudax fell in 15 to 21 seconds and get more health.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template` WHERE `entry` IN (48654, 48818, 48652, 48676, 48677, 48509, 48337, 48682, 48661, 48745, 48748, 48754, 48595, 48680, 48669, 48666, 48597, 48350, 48693, 48695, 48702, 48744, 48750, 48751, 48753, 48653, 48746, 48610, 48784, 48801, 48785, 48667, 48822, 48828, 48611, 48348, 48845);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
UPDATE `dc_mythic_copy` SET `name` = REPLACE(`name`, '(1)', '(2)'), `AIName` = '', `ScriptName` = '', `difficulty_entry_2` = 0;
DELETE FROM `creature_template` WHERE `entry` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
INSERT INTO `creature_template` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_addon` WHERE `entry` IN (48654, 48818, 48652, 48676, 48677, 48509, 48337, 48682, 48661, 48745, 48748, 48754, 48595, 48680, 48669, 48666, 48597, 48350, 48693, 48695, 48702, 48744, 48750, 48751, 48753, 48653, 48746, 48610, 48784, 48801, 48785, 48667, 48822, 48828, 48611, 48348, 48845);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
INSERT INTO `creature_template_addon` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (48654, 48818, 48652, 48676, 48677, 48509, 48337, 48682, 48661, 48745, 48748, 48754, 48595, 48680, 48669, 48666, 48597, 48350, 48693, 48695, 48702, 48744, 48750, 48751, 48753, 48653, 48746, 48610, 48784, 48801, 48785, 48667, 48822, 48828, 48611, 48348, 48845);
UPDATE `dc_mythic_copy` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
INSERT INTO `creature_template_movement` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (48654, 48818, 48652, 48676, 48677, 48509, 48337, 48682, 48661, 48745, 48748, 48754, 48595, 48680, 48669, 48666, 48597, 48350, 48693, 48695, 48702, 48744, 48750, 48751, 48753, 48653, 48746, 48610, 48784, 48801, 48785, 48667, 48822, 48828, 48611, 48348, 48845);
UPDATE `dc_mythic_copy` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
INSERT INTO `creature_template_model` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;

UPDATE `creature_template` SET `HealthModifier` = 2.13039374, `DamageModifier` = 1.64498079 WHERE `entry` = 7748654; -- Crimsonborne Guardian, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748654 WHERE `entry` = 39381;
UPDATE `creature_template` SET `HealthModifier` = 3.26579952, `DamageModifier` = 1.64498079 WHERE `entry` = 7748818; -- Faceless Corruptor, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748818 WHERE `entry` = 39392;
UPDATE `creature_template` SET `HealthModifier` = 2.1738987, `DamageModifier` = 1.60108376 WHERE `entry` = 7748652; -- Crimsonborne Seer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748652 WHERE `entry` = 39405;
UPDATE `creature_template` SET `HealthModifier` = 2.54006624, `DamageModifier` = 1.64498079 WHERE `entry` = 7748676; -- Ascended Windwalker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748676 WHERE `entry` = 39414;
UPDATE `creature_template` SET `HealthModifier` = 2.64681911, `DamageModifier` = 1.60968518 WHERE `entry` = 7748677; -- Ascended Flameseeker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748677 WHERE `entry` = 39415;
UPDATE `creature_template` SET `HealthModifier` = 0.266299218, `DamageModifier` = 0.338208973 WHERE `entry` = 7748509; -- Trogg Dweller, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748509 WHERE `entry` = 39450;
UPDATE `creature_template` SET `HealthModifier` = 18.95681, `DamageModifier` = 2.41444969 WHERE `entry` = 7748337; -- General Umbriss, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748337 WHERE `entry` = 39625;
UPDATE `creature_template` SET `HealthModifier` = 2.17719984, `DamageModifier` = 1.64498079 WHERE `entry` = 7748682; -- Crimsonborne Warlord, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748682 WHERE `entry` = 39626;
UPDATE `creature_template` SET `HealthModifier` = 2.13039374, `DamageModifier` = 1.64498079 WHERE `entry` = 7748661; -- Azureborne Guardian, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748661 WHERE `entry` = 39854;
UPDATE `creature_template` SET `HealthModifier` = 2.12700295, `DamageModifier` = 1.60108376 WHERE `entry` = 7748745; -- Azureborne Seer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748745 WHERE `entry` = 39855;
UPDATE `creature_template` SET `HealthModifier` = 2.1738987, `DamageModifier` = 1.60108376 WHERE `entry` = 7748748; -- Twilight Firecatcher, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748748 WHERE `entry` = 39870;
UPDATE `creature_template` SET `HealthModifier` = 3.9915328, `DamageModifier` = 1.64498079 WHERE `entry` = 7748754; -- Twilight Wyrmcaller, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748754 WHERE `entry` = 39873;
UPDATE `creature_template` SET `HealthModifier` = 2.12700295, `DamageModifier` = 1.60108376 WHERE `entry` = 7748595; -- Twilight Earthshaper, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748595 WHERE `entry` = 39890;
UPDATE `creature_template` SET `HealthModifier` = 2.17719984, `DamageModifier` = 1.64498079 WHERE `entry` = 7748680; -- Azureborne Warlord, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748680 WHERE `entry` = 39909;
UPDATE `creature_template` SET `HealthModifier` = 2.1738987, `DamageModifier` = 1.60108376 WHERE `entry` = 7748669; -- Twilight Shadow Weaver, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748669 WHERE `entry` = 39954;
UPDATE `creature_template` SET `HealthModifier` = 2.13039374, `DamageModifier` = 1.64498079 WHERE `entry` = 7748666; -- Twilight Enforcer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748666 WHERE `entry` = 39956;
UPDATE `creature_template` SET `HealthModifier` = 2.12700295, `DamageModifier` = 1.60108376 WHERE `entry` = 7748597; -- Twilight Stormbreaker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748597 WHERE `entry` = 39962;
UPDATE `creature_template` SET `HealthModifier` = 0.359503955, `DamageModifier` = 0.338208973 WHERE `entry` = 7748350; -- Malignant Trogg, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748350 WHERE `entry` = 39984;
UPDATE `creature_template` SET `HealthModifier` = 3.9915328, `DamageModifier` = 1.64498079 WHERE `entry` = 7748693; -- Enslaved Gronn Brute, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748693 WHERE `entry` = 40166;
UPDATE `creature_template` SET `HealthModifier` = 2.1738987, `DamageModifier` = 1.60108376 WHERE `entry` = 7748695; -- Twilight Beguiler, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748695 WHERE `entry` = 40167;
UPDATE `creature_template` SET `HealthModifier` = 22.7481728, `DamageModifier` = 2.41444969 WHERE `entry` = 7748702; -- Forgemaster Throngus, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748702 WHERE `entry` = 40177;
UPDATE `creature_template` SET `HealthModifier` = 2.26870227, `DamageModifier` = 1.60968518 WHERE `entry` = 7748744; -- Twilight War-Mage, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748744 WHERE `entry` = 40268;
UPDATE `creature_template` SET `HealthModifier` = 2.1738987, `DamageModifier` = 1.60108376 WHERE `entry` = 7748750; -- Twilight Thundercaller, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748750 WHERE `entry` = 40270;
UPDATE `creature_template` SET `HealthModifier` = 2.54006624, `DamageModifier` = 1.64498079 WHERE `entry` = 7748751; -- Ascended Rockbreaker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748751 WHERE `entry` = 40272;
UPDATE `creature_template` SET `HealthModifier` = 2.64681911, `DamageModifier` = 1.60968518 WHERE `entry` = 7748753; -- Ascended Waterlasher, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748753 WHERE `entry` = 40273;
UPDATE `creature_template` SET `HealthModifier` = 2.1738987, `DamageModifier` = 1.60108376 WHERE `entry` = 7748653; -- Crimsonborne Seer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748653 WHERE `entry` = 40290;
UPDATE `creature_template` SET `HealthModifier` = 2.12700295, `DamageModifier` = 1.60108376 WHERE `entry` = 7748746; -- Azureborne Seer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748746 WHERE `entry` = 40291;
UPDATE `creature_template` SET `HealthModifier` = 2.13039374, `DamageModifier` = 1.64498079 WHERE `entry` = 7748610; -- Twilight Armsmaster, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748610 WHERE `entry` = 40306;
UPDATE `creature_template` SET `HealthModifier` = 4.00574589, `DamageModifier` = 2.36251831 WHERE `entry` = 7748784; -- Drahga Shadowburner, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748784 WHERE `entry` = 40319;
UPDATE `creature_template` SET `HealthModifier` = 18.95681, `DamageModifier` = 2.41444969 WHERE `entry` = 7748801; -- Valiona, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748801 WHERE `entry` = 40320;
UPDATE `creature_template` SET `HealthModifier` = 0.36286661, `DamageModifier` = 0.338208973 WHERE `entry` = 7748785; -- Invoked Flaming Spirit, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748785 WHERE `entry` = 40357;
UPDATE `creature_template` SET `HealthModifier` = 2.17719984, `DamageModifier` = 1.64498079 WHERE `entry` = 7748667; -- Twilight Enforcer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748667 WHERE `entry` = 40448;
UPDATE `creature_template` SET `HealthModifier` = 28.435215, `DamageModifier` = 2.41444969 WHERE `entry` = 7748822; -- Erudax, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748822 WHERE `entry` = 40484;
UPDATE `creature_template` SET `HealthModifier` = 0.958677232, `DamageModifier` = 0.338208973 WHERE `entry` = 7748828; -- Faceless Corruptor, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748828 WHERE `entry` = 40600;
UPDATE `creature_template` SET `HealthModifier` = 2.13039374, `DamageModifier` = 1.64498079 WHERE `entry` = 7748611; -- Twilight Armsmaster, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748611 WHERE `entry` = 41073;
UPDATE `creature_template` SET `HealthModifier` = 0.359503955, `DamageModifier` = 0.338208973 WHERE `entry` = 7748348; -- Trogg Dweller, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748348 WHERE `entry` = 45467;
UPDATE `creature_template` SET `HealthModifier` = 0.958677232, `DamageModifier` = 0.338208973 WHERE `entry` = 7748845; -- Faceless Corruptor, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748845 WHERE `entry` = 48844;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39381 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Crimsonborne Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48654 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Crimsonborne Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39392 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Faceless Corruptor, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48818 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Faceless Corruptor, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39405 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Crimsonborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48652 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Crimsonborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39414 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Ascended Windwalker, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48676 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Ascended Windwalker, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39415 AND `DamageModifier` BETWEEN 1.3355 - 0.005 AND 1.3355 + 0.005; -- Ascended Flameseeker, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48677 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Ascended Flameseeker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 39450 AND `DamageModifier` BETWEEN 0.2803 - 0.005 AND 0.2803 + 0.005; -- Trogg Dweller, normal
UPDATE `creature_template` SET `DamageModifier` = 1.2 WHERE `entry` = 48509 AND `DamageModifier` BETWEEN 0.3382 - 0.005 AND 0.3382 + 0.005; -- Trogg Dweller, heroic
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 39625 AND `DamageModifier` BETWEEN 2.0027 - 0.005 AND 2.0027 + 0.005; -- General Umbriss, normal
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 48337 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- General Umbriss, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39626 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Crimsonborne Warlord, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48682 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Crimsonborne Warlord, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39854 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Azureborne Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48661 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Azureborne Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39855 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Azureborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48745 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Azureborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39870 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Twilight Firecatcher, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48748 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Twilight Firecatcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39873 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Twilight Wyrmcaller, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48754 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Wyrmcaller, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39890 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Twilight Earthshaper, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48595 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Twilight Earthshaper, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39909 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Azureborne Warlord, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48680 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Azureborne Warlord, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39954 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Twilight Shadow Weaver, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48669 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Twilight Shadow Weaver, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39956 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Twilight Enforcer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48666 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Enforcer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 39962 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Twilight Stormbreaker, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48597 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Twilight Stormbreaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 39984 AND `DamageModifier` BETWEEN 0.2803 - 0.005 AND 0.2803 + 0.005; -- Malignant Trogg, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 48350 AND `DamageModifier` BETWEEN 0.3382 - 0.005 AND 0.3382 + 0.005; -- Malignant Trogg, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40166 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Enslaved Gronn Brute, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48693 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Enslaved Gronn Brute, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40167 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Twilight Beguiler, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48695 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Twilight Beguiler, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40177 AND `DamageModifier` BETWEEN 2.0027 - 0.005 AND 2.0027 + 0.005; -- Forgemaster Throngus, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48702 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Forgemaster Throngus, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40268 AND `DamageModifier` BETWEEN 1.3355 - 0.005 AND 1.3355 + 0.005; -- Twilight War-Mage, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48744 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Twilight War-Mage, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40270 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Twilight Thundercaller, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48750 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Twilight Thundercaller, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40272 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Ascended Rockbreaker, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48751 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Ascended Rockbreaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40273 AND `DamageModifier` BETWEEN 1.3355 - 0.005 AND 1.3355 + 0.005; -- Ascended Waterlasher, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48753 AND `DamageModifier` BETWEEN 1.6097 - 0.005 AND 1.6097 + 0.005; -- Ascended Waterlasher, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40290 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Crimsonborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48653 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Crimsonborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40291 AND `DamageModifier` BETWEEN 1.33 - 0.005 AND 1.33 + 0.005; -- Azureborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48746 AND `DamageModifier` BETWEEN 1.6011 - 0.005 AND 1.6011 + 0.005; -- Azureborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40306 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Twilight Armsmaster, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48610 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Armsmaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 40319 AND `DamageModifier` BETWEEN 1.9602 - 0.005 AND 1.9602 + 0.005; -- Drahga Shadowburner, normal
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 48784 AND `DamageModifier` BETWEEN 2.3625 - 0.005 AND 2.3625 + 0.005; -- Drahga Shadowburner, heroic
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 40320 AND `DamageModifier` BETWEEN 2.0027 - 0.005 AND 2.0027 + 0.005; -- Valiona, normal
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 48801 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Valiona, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 40357 AND `DamageModifier` BETWEEN 0.2803 - 0.005 AND 0.2803 + 0.005; -- Invoked Flaming Spirit, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 48785 AND `DamageModifier` BETWEEN 0.3382 - 0.005 AND 0.3382 + 0.005; -- Invoked Flaming Spirit, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40448 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Twilight Enforcer, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48667 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Enforcer, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 40484 AND `DamageModifier` BETWEEN 2.0027 - 0.005 AND 2.0027 + 0.005; -- Erudax, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 48822 AND `DamageModifier` BETWEEN 2.4144 - 0.005 AND 2.4144 + 0.005; -- Erudax, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40600 AND `DamageModifier` BETWEEN 0.2803 - 0.005 AND 0.2803 + 0.005; -- Faceless Corruptor, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 48828 AND `DamageModifier` BETWEEN 0.3382 - 0.005 AND 0.3382 + 0.005; -- Faceless Corruptor, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 41073 AND `DamageModifier` BETWEEN 1.3643 - 0.005 AND 1.3643 + 0.005; -- Twilight Armsmaster, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48611 AND `DamageModifier` BETWEEN 1.645 - 0.005 AND 1.645 + 0.005; -- Twilight Armsmaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 45467 AND `DamageModifier` BETWEEN 0.2803 - 0.005 AND 0.2803 + 0.005; -- Trogg Dweller, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 48348 AND `DamageModifier` BETWEEN 0.3382 - 0.005 AND 0.3382 + 0.005; -- Trogg Dweller, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 48844 AND `DamageModifier` BETWEEN 0.2803 - 0.005 AND 0.2803 + 0.005; -- Faceless Corruptor, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 48845 AND `DamageModifier` BETWEEN 0.3382 - 0.005 AND 0.3382 + 0.005; -- Faceless Corruptor, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 30 WHERE `entry` = 39625 AND `HealthModifier` BETWEEN 17.275 - 0.005 AND 17.275 + 0.005; -- General Umbriss, normal
UPDATE `creature_template` SET `HealthModifier` = 42 WHERE `entry` = 48337 AND `HealthModifier` BETWEEN 18.9568 - 0.005 AND 18.9568 + 0.005; -- General Umbriss, heroic
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 40177 AND `HealthModifier` BETWEEN 17.2379 - 0.005 AND 17.2379 + 0.005; -- Forgemaster Throngus, normal
UPDATE `creature_template` SET `HealthModifier` = 45 WHERE `entry` = 48702 AND `HealthModifier` BETWEEN 22.7482 - 0.005 AND 22.7482 + 0.005; -- Forgemaster Throngus, heroic
UPDATE `creature_template` SET `HealthModifier` = 32 WHERE `entry` = 40484 AND `HealthModifier` BETWEEN 17.2565 - 0.005 AND 17.2565 + 0.005; -- Erudax, normal
UPDATE `creature_template` SET `HealthModifier` = 44 WHERE `entry` = 48822 AND `HealthModifier` BETWEEN 28.4352 - 0.005 AND 28.4352 + 0.005; -- Erudax, heroic
