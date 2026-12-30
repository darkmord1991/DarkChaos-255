-- Undo of 03_maruut_visible_and_safe_invisibility.sql. World DB only. Active from the next start of the worldserver.

UPDATE `creature_template_addon` SET `auras` = '84957' WHERE `entry` IN (43065, 44361, 44362) AND `auras` = '';

UPDATE `creature_template_addon` SET `auras` = '83323' WHERE `entry` IN (42470, 43405) AND `auras` = '60921';
UPDATE `creature_template_addon` SET `auras` = '80852 81032' WHERE `entry` = 42732 AND `auras` = '60921 81032';
UPDATE `creature_template_addon` SET `auras` = '80852' WHERE `entry` = 43807 AND `auras` = '60921';
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459 84667' WHERE `entry` IN (45035, 45039) AND `auras` = '78148 78150 42459 60921';
UPDATE `creature_template_addon` SET `auras` = '84667 79949' WHERE `entry` IN (45037, 45038) AND `auras` = '60921 79949';
UPDATE `creature_addon` SET `auras` = '82358' WHERE `guid` IN (9549023, 9549024, 9549025, 9715279, 9736431) AND `auras` = '60921';

UPDATE `creature_template_addon` SET `auras` = '92292' WHERE `entry` = 49476 AND `auras` = '60921';
UPDATE `creature_template_addon` SET `auras` = '92282 92290' WHERE `entry` = 49531 AND `auras` = '60921';

UPDATE `creature_template_addon` SET `auras` = '92181' WHERE `entry` IN (3649444, 3649445) AND `auras` = '60921';
UPDATE `creature_template_addon` SET `auras` = '84020' WHERE `entry` = 3646022 AND `auras` = '60921';
UPDATE `creature_addon` SET `auras` = '80852' WHERE `guid` = 13084069 AND `auras` = '60921';
UPDATE `creature_addon` SET `auras` = '77064 82358' WHERE `guid` = 13198906 AND `auras` = '77064 60921';

UPDATE `spell_proc` SET `SpellPhaseMask` = 2 WHERE `SpellId` IN (99252, 99256, 100230, 100231, 100232) AND `SpellPhaseMask` = 0;
