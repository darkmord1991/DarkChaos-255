-- Takes back 19_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7749654, 7749624, 7749648, 7749665, 7749661, 7749666, 7749667, 7749664, 7749663, 7749647, 7749655, 7749538, 7749653, 7749660, 7749642, 7749662, 7749669);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42188 AND `difficulty_entry_2` = 7749654;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42333 AND `difficulty_entry_2` = 7749624;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42428 AND `difficulty_entry_2` = 7749648;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42691 AND `difficulty_entry_2` = 7749665;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42692 AND `difficulty_entry_2` = 7749661;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42695 AND `difficulty_entry_2` = 7749666;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42696 AND `difficulty_entry_2` = 7749667;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42789 AND `difficulty_entry_2` = 7749664;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42808 AND `difficulty_entry_2` = 7749663;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42810 AND `difficulty_entry_2` = 7749647;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 42845 AND `difficulty_entry_2` = 7749655;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43214 AND `difficulty_entry_2` = 7749538;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43391 AND `difficulty_entry_2` = 7749653;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43430 AND `difficulty_entry_2` = 7749660;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43438 AND `difficulty_entry_2` = 7749642;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43537 AND `difficulty_entry_2` = 7749662;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 43662 AND `difficulty_entry_2` = 7749669;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.98555362 WHERE `entry` = 42188 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- Ozruk, normal
UPDATE `creature_template` SET `DamageModifier` = 2.2351017 WHERE `entry` = 49654 AND `DamageModifier` BETWEEN 7 - 0.005 AND 7 + 0.005; -- Ozruk, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.98555362 WHERE `entry` = 42333 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- High Priestess Azil, normal
UPDATE `creature_template` SET `DamageModifier` = 2.2351017 WHERE `entry` = 49624 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- High Priestess Azil, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.290082753 WHERE `entry` = 42428 AND `DamageModifier` BETWEEN 0.5 - 0.005 AND 0.5 + 0.005; -- Devout Follower, normal
UPDATE `creature_template` SET `DamageModifier` = 0.306388855 WHERE `entry` = 49648 AND `DamageModifier` BETWEEN 0.6 - 0.005 AND 0.6 + 0.005; -- Devout Follower, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3754493 WHERE `entry` = 42691 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Stonecore Rift Conjurer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.49905384 WHERE `entry` = 49665 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Stonecore Rift Conjurer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39764094 WHERE `entry` = 42692 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Stonecore Bruiser, normal
UPDATE `creature_template` SET `DamageModifier` = 1.52393305 WHERE `entry` = 49661 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Stonecore Bruiser, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.293754131 WHERE `entry` = 42695 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Stonecore Sentry, normal
UPDATE `creature_template` SET `DamageModifier` = 0.310266614 WHERE `entry` = 49666 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Stonecore Sentry, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39764094 WHERE `entry` = 42696 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Stonecore Warbringer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.52393305 WHERE `entry` = 49667 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Stonecore Warbringer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3754493 WHERE `entry` = 42789 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Stonecore Magmalord, normal
UPDATE `creature_template` SET `DamageModifier` = 1.49905384 WHERE `entry` = 49664 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Stonecore Magmalord, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39764094 WHERE `entry` = 42808 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Stonecore Flayer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.52393305 WHERE `entry` = 49663 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Stonecore Flayer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39764094 WHERE `entry` = 42810 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Crystalspawn Giant, normal
UPDATE `creature_template` SET `DamageModifier` = 1.52393305 WHERE `entry` = 49647 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Crystalspawn Giant, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.293754131 WHERE `entry` = 42845 AND `DamageModifier` BETWEEN 0.8 - 0.005 AND 0.8 + 0.005; -- Rock Borer, normal
UPDATE `creature_template` SET `DamageModifier` = 0.310266614 WHERE `entry` = 49655 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Rock Borer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.98555362 WHERE `entry` = 43214 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Slabhide, normal
UPDATE `creature_template` SET `DamageModifier` = 2.2351017 WHERE `entry` = 49538 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Slabhide, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39711785 WHERE `entry` = 43391 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Millhouse Manastorm, normal
UPDATE `creature_template` SET `DamageModifier` = 1.5200814 WHERE `entry` = 49653 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Millhouse Manastorm, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39764094 WHERE `entry` = 43430 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Stonecore Berserker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.52393305 WHERE `entry` = 49660 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Stonecore Berserker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.98555362 WHERE `entry` = 43438 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Corborus, normal
UPDATE `creature_template` SET `DamageModifier` = 2.2351017 WHERE `entry` = 49642 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Corborus, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.39711785 WHERE `entry` = 43537 AND `DamageModifier` BETWEEN 3 - 0.005 AND 3 + 0.005; -- Stonecore Earthshaper, normal
UPDATE `creature_template` SET `DamageModifier` = 1.5200814 WHERE `entry` = 49662 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Stonecore Earthshaper, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.293754131 WHERE `entry` = 43662 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Unbound Earth Rager, normal
UPDATE `creature_template` SET `DamageModifier` = 0.310266614 WHERE `entry` = 49669 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Unbound Earth Rager, heroic
