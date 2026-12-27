-- Emerald Sanctum (map 824): takes 23_boss_damage.sql back.

UPDATE `creature_template` SET `DamageModifier` = 30 WHERE `entry` = 4030001; -- Erennius
UPDATE `creature_template` SET `DamageModifier` = 40 WHERE `entry` = 4030002; -- Ysondre the Wakener
UPDATE `creature_template` SET `DamageModifier` = 40 WHERE `entry` = 4030003; -- Lethon the Wakener
UPDATE `creature_template` SET `DamageModifier` = 40 WHERE `entry` = 4030004; -- Emeriss the Wakener
UPDATE `creature_template` SET `DamageModifier` = 40 WHERE `entry` = 4030005; -- Taerar the Wakener
UPDATE `creature_template` SET `DamageModifier` = 12 WHERE `entry` = 4030151; -- Vethiss the Unwaking
UPDATE `creature_template` SET `DamageModifier` = 12 WHERE `entry` = 4030152; -- Mother Rootwither

DELETE FROM `spell_script_names` WHERE `spell_id` = 24928 AND `ScriptName` = 'spell_emerald_sanctum_volatile_infection';
