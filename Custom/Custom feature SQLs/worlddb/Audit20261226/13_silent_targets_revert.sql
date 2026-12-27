-- Way back for 13_silent_targets.sql

-- Helcular's Rod Giveth... (28331): a Dark Ranger hit by the rod says a line and counts
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4148269 AND `source_type` = 0 AND `id` IN (3, 4);
DELETE FROM `creature_text` WHERE `CreatureID` = 4148269 AND `GroupID` = 0;

-- Slap and Cap (28336): a Panicking Worker can be slapped with a click, says a line, counts and is back after 45 seconds
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 3748331;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 3748331;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 3748331 AND `SourceEntry` = 129604;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3748331 AND `source_type` = 0 AND `id` BETWEEN 2 AND 6;
DELETE FROM `creature_text` WHERE `CreatureID` = 3748331 AND `GroupID` = 0;

-- Playing With Felfire (13730): the credit of the canister went to the fire itself instead of the player
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3633736;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3633736 AND `source_type` = 0;
