-- The Stonecore (map 725): stronger melee for all creatures, Mythic stays as it is
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Bosses 6.5 / 8 (Ozruk 6 / 7, he rages at the end), elites that stand alone 4.5 / 5, those in packs 4 / 4.5 to 3 / 3.5 (four to nine at once),
-- small ones 1.5 / 1.8, rock borers 0.8 / 1, Azil's followers (twenty and more at once) 0.5 / 0.6 (normal / heroic).
-- The health of the bosses stays: there is no recorded fight of a group of this level yet.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template` WHERE `entry` IN (49654, 49624, 49648, 49665, 49661, 49666, 49667, 49664, 49663, 49647, 49655, 49538, 49653, 49660, 49642, 49662, 49669);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
UPDATE `dc_mythic_copy` SET `name` = REPLACE(`name`, '(1)', '(2)'), `AIName` = '', `ScriptName` = '', `difficulty_entry_2` = 0;
DELETE FROM `creature_template` WHERE `entry` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
INSERT INTO `creature_template` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_addon` WHERE `entry` IN (49654, 49624, 49648, 49665, 49661, 49666, 49667, 49664, 49663, 49647, 49655, 49538, 49653, 49660, 49642, 49662, 49669);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
INSERT INTO `creature_template_addon` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (49654, 49624, 49648, 49665, 49661, 49666, 49667, 49664, 49663, 49647, 49655, 49538, 49653, 49660, 49642, 49662, 49669);
UPDATE `dc_mythic_copy` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
INSERT INTO `creature_template_movement` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (49654, 49624, 49648, 49665, 49661, 49666, 49667, 49664, 49663, 49647, 49655, 49538, 49653, 49660, 49642, 49662, 49669);
UPDATE `dc_mythic_copy` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
INSERT INTO `creature_template_model` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;

UPDATE `creature_template` SET `HealthModifier` = 20.9426994, `DamageModifier` = 2.2351017 WHERE `entry` = 7749654; -- Ozruk, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749654 WHERE `entry` = 42188;
UPDATE `creature_template` SET `HealthModifier` = 21.0235004, `DamageModifier` = 2.2351017 WHERE `entry` = 7749624; -- High Priestess Azil, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749624 WHERE `entry` = 42333;
UPDATE `creature_template` SET `HealthModifier` = 0.0929871649, `DamageModifier` = 0.306388855 WHERE `entry` = 7749648; -- Devout Follower, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749648 WHERE `entry` = 42428;
UPDATE `creature_template` SET `HealthModifier` = 3.26065755, `DamageModifier` = 1.49905384 WHERE `entry` = 7749665; -- Stonecore Rift Conjurer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749665 WHERE `entry` = 42691;
UPDATE `creature_template` SET `HealthModifier` = 5.51394987, `DamageModifier` = 1.52393305 WHERE `entry` = 7749661; -- Stonecore Bruiser, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749661 WHERE `entry` = 42692;
UPDATE `creature_template` SET `HealthModifier` = 0.0698712394, `DamageModifier` = 0.310266614 WHERE `entry` = 7749666; -- Stonecore Sentry, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749666 WHERE `entry` = 42695;
UPDATE `creature_template` SET `HealthModifier` = 3.26065755, `DamageModifier` = 1.52393305 WHERE `entry` = 7749667; -- Stonecore Warbringer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749667 WHERE `entry` = 42696;
UPDATE `creature_template` SET `HealthModifier` = 3.26065755, `DamageModifier` = 1.49905384 WHERE `entry` = 7749664; -- Stonecore Magmalord, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749664 WHERE `entry` = 42789;
UPDATE `creature_template` SET `HealthModifier` = 3.26065755, `DamageModifier` = 1.52393305 WHERE `entry` = 7749663; -- Stonecore Flayer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749663 WHERE `entry` = 42808;
UPDATE `creature_template` SET `HealthModifier` = 5.51394987, `DamageModifier` = 1.52393305 WHERE `entry` = 7749647; -- Crystalspawn Giant, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749647 WHERE `entry` = 42810;
UPDATE `creature_template` SET `HealthModifier` = 0.0539494157, `DamageModifier` = 0.310266614 WHERE `entry` = 7749655; -- Rock Borer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749655 WHERE `entry` = 42845;
UPDATE `creature_template` SET `HealthModifier` = 21.0424004, `DamageModifier` = 2.2351017 WHERE `entry` = 7749538; -- Slabhide, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749538 WHERE `entry` = 43214;
UPDATE `creature_template` SET `HealthModifier` = 4.17892885, `DamageModifier` = 1.5200814 WHERE `entry` = 7749653; -- Millhouse Manastorm, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749653 WHERE `entry` = 43391;
UPDATE `creature_template` SET `HealthModifier` = 3.26065755, `DamageModifier` = 1.52393305 WHERE `entry` = 7749660; -- Stonecore Berserker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749660 WHERE `entry` = 43430;
UPDATE `creature_template` SET `HealthModifier` = 21.0424004, `DamageModifier` = 2.2351017 WHERE `entry` = 7749642; -- Corborus, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749642 WHERE `entry` = 43438;
UPDATE `creature_template` SET `HealthModifier` = 3.25613523, `DamageModifier` = 1.5200814 WHERE `entry` = 7749662; -- Stonecore Earthshaper, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749662 WHERE `entry` = 43537;
UPDATE `creature_template` SET `HealthModifier` = 0.359662741, `DamageModifier` = 0.310266614 WHERE `entry` = 7749669; -- Unbound Earth Rager, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749669 WHERE `entry` = 43662;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 6 WHERE `entry` = 42188 AND `DamageModifier` BETWEEN 1.9856 - 0.005 AND 1.9856 + 0.005; -- Ozruk, normal
UPDATE `creature_template` SET `DamageModifier` = 7 WHERE `entry` = 49654 AND `DamageModifier` BETWEEN 2.2351 - 0.005 AND 2.2351 + 0.005; -- Ozruk, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 42333 AND `DamageModifier` BETWEEN 1.9856 - 0.005 AND 1.9856 + 0.005; -- High Priestess Azil, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49624 AND `DamageModifier` BETWEEN 2.2351 - 0.005 AND 2.2351 + 0.005; -- High Priestess Azil, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.5 WHERE `entry` = 42428 AND `DamageModifier` BETWEEN 0.2901 - 0.005 AND 0.2901 + 0.005; -- Devout Follower, normal
UPDATE `creature_template` SET `DamageModifier` = 0.6 WHERE `entry` = 49648 AND `DamageModifier` BETWEEN 0.3064 - 0.005 AND 0.3064 + 0.005; -- Devout Follower, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 42691 AND `DamageModifier` BETWEEN 1.3754 - 0.005 AND 1.3754 + 0.005; -- Stonecore Rift Conjurer, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 49665 AND `DamageModifier` BETWEEN 1.4991 - 0.005 AND 1.4991 + 0.005; -- Stonecore Rift Conjurer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 42692 AND `DamageModifier` BETWEEN 1.3976 - 0.005 AND 1.3976 + 0.005; -- Stonecore Bruiser, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 49661 AND `DamageModifier` BETWEEN 1.5239 - 0.005 AND 1.5239 + 0.005; -- Stonecore Bruiser, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 42695 AND `DamageModifier` BETWEEN 0.2938 - 0.005 AND 0.2938 + 0.005; -- Stonecore Sentry, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 49666 AND `DamageModifier` BETWEEN 0.3103 - 0.005 AND 0.3103 + 0.005; -- Stonecore Sentry, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 42696 AND `DamageModifier` BETWEEN 1.3976 - 0.005 AND 1.3976 + 0.005; -- Stonecore Warbringer, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 49667 AND `DamageModifier` BETWEEN 1.5239 - 0.005 AND 1.5239 + 0.005; -- Stonecore Warbringer, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 42789 AND `DamageModifier` BETWEEN 1.3754 - 0.005 AND 1.3754 + 0.005; -- Stonecore Magmalord, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 49664 AND `DamageModifier` BETWEEN 1.4991 - 0.005 AND 1.4991 + 0.005; -- Stonecore Magmalord, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 42808 AND `DamageModifier` BETWEEN 1.3976 - 0.005 AND 1.3976 + 0.005; -- Stonecore Flayer, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49663 AND `DamageModifier` BETWEEN 1.5239 - 0.005 AND 1.5239 + 0.005; -- Stonecore Flayer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 42810 AND `DamageModifier` BETWEEN 1.3976 - 0.005 AND 1.3976 + 0.005; -- Crystalspawn Giant, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49647 AND `DamageModifier` BETWEEN 1.5239 - 0.005 AND 1.5239 + 0.005; -- Crystalspawn Giant, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.8 WHERE `entry` = 42845 AND `DamageModifier` BETWEEN 0.2938 - 0.005 AND 0.2938 + 0.005; -- Rock Borer, normal
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 49655 AND `DamageModifier` BETWEEN 0.3103 - 0.005 AND 0.3103 + 0.005; -- Rock Borer, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 43214 AND `DamageModifier` BETWEEN 1.9856 - 0.005 AND 1.9856 + 0.005; -- Slabhide, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49538 AND `DamageModifier` BETWEEN 2.2351 - 0.005 AND 2.2351 + 0.005; -- Slabhide, heroic
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 43391 AND `DamageModifier` BETWEEN 1.3971 - 0.005 AND 1.3971 + 0.005; -- Millhouse Manastorm, normal
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 49653 AND `DamageModifier` BETWEEN 1.5201 - 0.005 AND 1.5201 + 0.005; -- Millhouse Manastorm, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 43430 AND `DamageModifier` BETWEEN 1.3976 - 0.005 AND 1.3976 + 0.005; -- Stonecore Berserker, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 49660 AND `DamageModifier` BETWEEN 1.5239 - 0.005 AND 1.5239 + 0.005; -- Stonecore Berserker, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 43438 AND `DamageModifier` BETWEEN 1.9856 - 0.005 AND 1.9856 + 0.005; -- Corborus, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49642 AND `DamageModifier` BETWEEN 2.2351 - 0.005 AND 2.2351 + 0.005; -- Corborus, heroic
UPDATE `creature_template` SET `DamageModifier` = 3 WHERE `entry` = 43537 AND `DamageModifier` BETWEEN 1.3971 - 0.005 AND 1.3971 + 0.005; -- Stonecore Earthshaper, normal
UPDATE `creature_template` SET `DamageModifier` = 3.5 WHERE `entry` = 49662 AND `DamageModifier` BETWEEN 1.5201 - 0.005 AND 1.5201 + 0.005; -- Stonecore Earthshaper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 43662 AND `DamageModifier` BETWEEN 0.2938 - 0.005 AND 0.2938 + 0.005; -- Unbound Earth Rager, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 49669 AND `DamageModifier` BETWEEN 0.3103 - 0.005 AND 0.3103 + 0.005; -- Unbound Earth Rager, heroic
