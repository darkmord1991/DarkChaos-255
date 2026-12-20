-- DarkChaos: REVERT of 02_cata_spell_ports.sql (puts back the values read on 2026-12-20 before the change).
-- Run alone, then restart the worldserver.

UPDATE `creature_template_addon` SET `auras` = '84160' WHERE `entry` = 42522 AND `auras` = '';

DELETE FROM `smart_scripts` WHERE `entryorguid` = 42522 AND `source_type` = 0 AND `id` IN (0, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4252200 AND `source_type` = 9 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43586 AND `source_type` = 0 AND `id` IN (0);
UPDATE `smart_scripts` SET `action_param1` = 1
    WHERE `entryorguid` = 4252200 AND `source_type` = 9 AND `id` = 4 AND `action_type` = 48 AND `action_param1` = 0;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 142522 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4252201 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 142522;
DELETE FROM `creature_template` WHERE `entry` = 142522;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
    AND `SourceEntry` = 81632 AND `SourceId` = 0;

UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 63284 AND `spellid_1` = 89297;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3747679 AND `source_type` = 0 AND `id` IN (3);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
    AND `SourceEntry` = 89297 AND `SourceId` = 0;

UPDATE `item_template` SET `spellid_1` = 0, `spellcooldown_1` = -1
    WHERE `entry` = 58502 AND `spellid_1` = 80413 AND `spellcooldown_1` = 1000;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 43036 AND `AIName` = 'SmartAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43036 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0
    AND `SourceEntry` = 80413 AND `SourceId` = 0;

UPDATE `item_template` SET `spellid_2` = 88748 WHERE `entry` = 63044 AND `spellid_2` = 350203;
UPDATE `item_template` SET `spellid_2` = 88749 WHERE `entry` = 63045 AND `spellid_2` = 350202;

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (50162, 42330, 51632);
DELETE FROM `creature_template` WHERE `entry` IN (50162, 42330, 51632);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 48434 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2
    AND `SourceEntry` = 48434 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0
    AND `SourceEntry` = 90079 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
    AND `SourceEntry` = 90068 AND `SourceId` = 0;
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 48434;
DELETE FROM `creature_template_addon` WHERE `entry` = 48434;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 48434;
DELETE FROM `creature_template` WHERE `entry` = 48434;
