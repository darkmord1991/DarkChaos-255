-- Emerald Sanctum (map 824): damage of the bosses and the two rares
--
-- Why: one swing of a Wakener was 158,000 to 231,000 every 2 seconds before armor. A tank of level 130 has 100,000 to 166,000
-- health, so the first or second swing killed. Timbermaw Hold, the other raid of level 130, has 3.5 to 8.9 here.
-- Now a Wakener swings for 35,000 to 52,000 before armor. Health stays as it is.
--
-- Belongs to the build with the new boss_emerald_sanctum.cpp: there the spells of the bosses follow the swing (they still did
-- their level 60 amounts, about 1,000). Run it at the same stop. Safe to run twice. Undo: 23_boss_damage_undo.sql

-- 1. Melee
UPDATE `creature_template` SET `DamageModifier` = 7 WHERE `entry` = 4030001; -- Erennius, was 30
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 4030002; -- Ysondre the Wakener, was 40
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 4030003; -- Lethon the Wakener, was 40
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 4030004; -- Emeriss the Wakener, was 40
UPDATE `creature_template` SET `DamageModifier` = 9 WHERE `entry` = 4030005; -- Taerar the Wakener, was 40
UPDATE `creature_template` SET `DamageModifier` = 7 WHERE `entry` = 4030151; -- Vethiss the Unwaking, was 12
UPDATE `creature_template` SET `DamageModifier` = 7 WHERE `entry` = 4030152; -- Mother Rootwither, was 12

-- 2. Volatile Infection of Emeriss: its bursts take their amount from her swing. The world boss is not touched by the script.
DELETE FROM `spell_script_names` WHERE `spell_id` = 24928 AND `ScriptName` = 'spell_emerald_sanctum_volatile_infection';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(24928, 'spell_emerald_sanctum_volatile_infection');
