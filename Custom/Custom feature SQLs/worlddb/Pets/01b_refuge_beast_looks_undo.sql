-- Takes 01b_refuge_beast_looks.sql out again: the eight beasts do not appear any more.
-- Database: acore_world, works from the next server start on.
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` BETWEEN 880201 AND 880239;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 880010;
DELETE FROM `creature_template_model` WHERE (`CreatureID` = 880010 OR `CreatureID` BETWEEN 880201 AND 880239);
DELETE FROM `creature_template` WHERE `entry` BETWEEN 880201 AND 880239;
