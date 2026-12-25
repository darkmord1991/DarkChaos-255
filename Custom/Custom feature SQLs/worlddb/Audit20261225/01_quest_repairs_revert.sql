-- Undo of 01_quest_repairs.sql

UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 52708;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 52717;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 56207;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 60490;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 60849;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 62899;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 0 WHERE `entry` = 69235;

DELETE FROM `creature_template` WHERE `entry` = 3640857;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3640857;
DELETE FROM `creature` WHERE `id` = 3640857 AND `guid` = 7762803;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3640857;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3640857;

DELETE FROM `creature_loot_template` WHERE (`Entry` = 4145734 AND `Item` = 61312) OR (`Entry` = 4142877 AND `Item` = 58241) OR (`Entry` = 3732985 AND `Item` = 44868) OR (`Entry` = 45765 AND `Item` = 61321);
DELETE FROM `creature_template` WHERE `entry` = 45765;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 45765;
DELETE FROM `creature` WHERE `id` = 45765 AND `guid` IN (7762801, 7762802);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (59421, 60038);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (59421, 60038);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (59421, 60038, 3652791, 3652794);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(60038, 0, 1, 0, 1, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 60038, 0, 0, 0, 0, 0, 21, 15, 0, 0, 0, 0, 0, 0, 0, 'Credit Kill');
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 59421;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = 'SmartAI' WHERE `entry` = 60038;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3652791;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3652794;
