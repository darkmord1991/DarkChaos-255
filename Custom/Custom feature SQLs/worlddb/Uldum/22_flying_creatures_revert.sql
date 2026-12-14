-- Revert of 22_flying_creatures.sql (map 752): restores the values read from the live DB at generation time.

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 47202;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 53516;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 53530;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 53987;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 46896;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 47065;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 47562;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 47813;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 53518;
