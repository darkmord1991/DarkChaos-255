-- Quests of the Broken Isles that could not be finished or that kept the rest of a story closed.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Turn the Keys (38778): the runestones now give the credit to the player. Each stone cast the spell on itself, so the
-- credit went to the stone and nobody could finish the quest. 15 more quests of Stormheim wait behind it.
UPDATE `npc_spellclick_spells` SET `cast_flags` = 1 WHERE `npc_entry` IN (93182, 93342, 93343) AND `spell_id` = 184579;

-- Lyana Darksorrow (40297): the Soul Harvester is a machine to be destroyed with a click. It was an enemy, so a click
-- attacked it and killing it gave no credit.
UPDATE `creature_template` SET `faction` = 35, `unit_flags` = 768 WHERE `entry` = 99470;

-- Built to Scale: a dead Stormwing Drake gave everybody the quest of the Alliance (38337). Now the Horde gets its own
-- version (38616), which it can also hand in.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 91202 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(91202, 0, 2, 0, 6, 0, 100, 0, 7, 38616, 1, 7, 'Stormwing Drake - On Death - Add Quest ''Built to Scale'' of the Horde (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 91202 AND `SourceId` = 0 AND `SourceGroup` IN (2, 3);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 91202, 0, 0, 14, 0, 38337, 0, 0, 0, 0, 0, '', 'Stormwing Drake: gives the quest Built to Scale only to those who never had it'),
(22, 2, 91202, 0, 0, 16, 0, 908069965, 0, 0, 0, 0, 0, '', 'Stormwing Drake: this version is for the Alliance'),
(22, 3, 91202, 0, 0, 14, 0, 38616, 0, 0, 0, 0, 0, '', 'Stormwing Drake: gives the quest Built to Scale only to those who never had it'),
(22, 3, 91202, 0, 0, 16, 0, 1237320626, 0, 0, 0, 0, 0, '', 'Stormwing Drake: this version is for the Horde');

-- Four story quests of Suramar were marked as group quests. Three of them have only normal enemies, the fourth asks for
-- the loot of elites that stand alone. The mark goes, so bots take them too. More than 80 quests wait behind them.
UPDATE `quest_template` SET `QuestInfoID` = 0 WHERE `ID` IN (43312, 43313, 43315, 43563) AND `QuestInfoID` = 1;
