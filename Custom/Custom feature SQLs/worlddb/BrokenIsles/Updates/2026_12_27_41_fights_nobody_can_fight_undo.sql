-- Undo of 2026_12_27_41_fights_nobody_can_fight.sql (world database).
UPDATE `creature_template` SET `flags_extra` = 2 WHERE `entry` IN (92792, 106751);
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 93151;
UPDATE `creature_template` SET `flags_extra` = 0 WHERE `entry` IN (94109, 96174, 97675, 102206, 102837, 104531, 104642, 106349, 109022, 111228, 113629);
