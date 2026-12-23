-- Undo of 11_quest_drops.sql
UPDATE `creature_template` SET `unit_flags` = 256 WHERE `entry` = 3733041;
UPDATE `creature_template` SET `unit_flags` = 33536 WHERE `entry` = 44289;
UPDATE `creature_template` SET `faction` = 2587 WHERE `entry` = 58363;
DELETE FROM `creature_loot_template` WHERE (`Entry` = 3603758 AND `Item` = 5508) OR (`Entry` = 3603759 AND `Item` = 5508) OR (`Entry` = 3603762 AND `Item` = 5508) OR (`Entry` = 3603763 AND `Item` = 5508) OR (`Entry` = 3636131 AND `Item` = 49172) OR (`Entry` = 3640340 AND `Item` = 54745) OR (`Entry` = 3640107 AND `Item` = 53454) OR (`Entry` = 4145405 AND `Item` = 60977) OR (`Entry` = 4111022 AND `Item` = 13470) OR (`Entry` = 4307039 AND `Item` = 63333) OR (`Entry` = 4307039 AND `Item` = 63334) OR (`Entry` = 4307039 AND `Item` = 63335) OR (`Entry` = 4307039 AND `Item` = 63336);
DELETE FROM `skinning_loot_template` WHERE `Entry` IN (360000, 360001) AND `Item` = 11512;
DELETE FROM `fishing_loot_template` WHERE (`Entry` = 4940 AND `Item` = 69901) OR (`Entry` = 4940 AND `Item` = 69911) OR (`Entry` = 4933 AND `Item` = 69905) OR (`Entry` = 4933 AND `Item` = 69909);
DELETE FROM `creature_template` WHERE `entry` IN (3640107, 4145405, 4111022, 3636297);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3640107, 4145405, 4111022, 3636297);
DELETE FROM `creature` WHERE `guid` BETWEEN 3886301 AND 3886304 AND `id` IN (3640107, 4145405, 4111022, 3636297);
DELETE FROM `gameobject_template` WHERE `entry` IN (3896462, 4107389);
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (3896462, 4107389);
DELETE FROM `gameobject` WHERE `guid` BETWEEN 3886301 AND 3886327 AND `id` IN (2705, 103819, 175802, 177747, 178206, 181629, 192676, 3896462, 4107389);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3639997, 3639998, 48671, 3642644, 3639619);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES (3639619, 90102, 1, 0);
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` IN (3639997, 3639998, 48671, 3642644);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3639997, 3639998, 48671, 3642644, 3639619);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (48671, 3636297, 3639619, 3639997, 3639998, 3642644) AND `id` IN (30, 31, 32);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 56685 AND `SourceGroup` IN (3639997, 3639998, 48671, 3642644, 3639619)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` = 3636297);
