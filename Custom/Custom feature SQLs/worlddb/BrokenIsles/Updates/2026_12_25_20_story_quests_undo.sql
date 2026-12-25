-- Takes back 2026_12_25_20_story_quests.sql. For the database acore_world.
UPDATE `npc_spellclick_spells` SET `cast_flags` = 0 WHERE `npc_entry` IN (93182, 93342, 93343) AND `spell_id` = 184579;
UPDATE `creature_template` SET `faction` = 14, `unit_flags` = 512 WHERE `entry` = 99470;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91202 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 91202 AND `SourceId` = 0 AND `SourceGroup` IN (2, 3);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 91202, 0, 0, 14, 0, 38337, 0, 0, 0, 0, 0, '', 'Stormwing Drake: gives the quest Built to Scale only to those who never had it');
UPDATE `quest_template` SET `QuestInfoID` = 1 WHERE `ID` IN (43312, 43313, 43315, 43563) AND `QuestInfoID` = 0;
