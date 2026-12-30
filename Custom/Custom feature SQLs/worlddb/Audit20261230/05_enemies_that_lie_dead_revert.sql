-- Undo of 05_enemies_that_lie_dead.sql: the enemies lie dead again.

UPDATE `creature_template_addon` SET `auras` = '29266' WHERE `entry` IN (46205, 46713, 47401, 47406, 47407, 47409, 59105, 60188, 65841, 65842) AND `auras` = '';
UPDATE `creature_template_addon` SET `auras` = '96733' WHERE `entry` IN (58631, 58887) AND `auras` = '';
UPDATE `creature_addon` SET `auras` = '29266' WHERE `guid` BETWEEN 14227450 AND 14227474 AND `auras` = '';
UPDATE `creature_addon` SET `auras` = '29266' WHERE `guid` IN (9844272, 9844273, 9844274, 9844276, 9844278, 9844283, 9844706, 9844708, 9844710, 9844723, 9844724, 9844726, 9845012) AND `auras` = '';
UPDATE `creature` SET `MovementType` = 1, `wander_distance` = 7.786 WHERE `id` = 58631 AND `guid` IN (4418711, 4418714);
DELETE FROM `creature_addon` WHERE `guid` IN (4418711, 4418714);
