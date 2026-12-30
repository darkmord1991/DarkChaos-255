-- Undo of 25_boss_swings.sql
UPDATE `creature_template` SET `DamageModifier` = 12 WHERE `entry` IN (4020001, 4020002, 4020005, 4020006);
UPDATE `creature_template` SET `DamageModifier` = 15 WHERE `entry` = 4020007;
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` IN (4020003, 4020004);
