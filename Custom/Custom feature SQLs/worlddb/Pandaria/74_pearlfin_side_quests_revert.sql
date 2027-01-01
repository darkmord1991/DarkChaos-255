-- Undo of Pandaria 74 (two missing side quests at Pearlfin Village)

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (55333, 59554) AND `source_type` = 0;

UPDATE `creature_template` SET `faction` = 35, `AIName` = '' WHERE `entry` = 59554;

DELETE FROM `creature_questender` WHERE `id` IN (55333, 59550) AND `quest` IN (29733, 30565);
DELETE FROM `creature_queststarter` WHERE `id` IN (55333, 59550) AND `quest` IN (29733, 30565);
DELETE FROM `creature` WHERE `id` IN (55333, 59550) AND `guid` IN (15862547, 15862548);
DELETE FROM `creature_template_addon` WHERE `entry` IN (55333, 59550);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (55333, 59550);
DELETE FROM `creature_template` WHERE `entry` IN (55333, 59550);
