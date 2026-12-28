-- Takes 05_short_supply.sql back.

UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3632856 AND `guid` IN (16600285, 16600286, 16600287, 16600288, 16600289, 16600290, 16600291, 16600292, 16600293, 16600294);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 3634492 AND `guid` IN (16605156, 16605158, 16605160, 16605162);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 43575 AND `guid` IN (8212006, 8212007, 8212008, 8212009, 8212010);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` = 43394 AND `guid` IN (8211678, 8211679, 8211680, 8211681);
DELETE FROM `creature` WHERE `id` IN (3632850, 3634390, 3634492) AND `guid` BETWEEN 15862510 AND 15862538;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3632850;
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 3634390;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3632850, 3634390);
DELETE FROM `creature_template` WHERE `entry` IN (3632850, 3634390);
