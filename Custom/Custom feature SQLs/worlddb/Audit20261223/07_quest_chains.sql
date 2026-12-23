-- 107 quests of the maps 646, 750, 751, 753 and 870 can be taken again (2026-12-23)
--
-- They waited for a quest that nobody can take: a letter from a notice board, a talk in a capital, a quest whose giver is missing.
-- Among them the whole main story of Mount Hyjal (from As Hyjal Burns, 25316), Deepholm from Deathwing's Fall on, the rescue in Darkshore (13518) and the Horde story in the Krasarang Wilds after Life (30131).
-- Stay closed, because they cannot be finished: 25945, 26294, 28324, 29326, 108735, 108736, 110965. 25464 can be taken but not finished before the next spell release.
-- Needs 05_quest_credits.sql. Works after a restart. Undo: 07_quest_chains.revert.sql

-- 1. links: the quest before it cannot be taken by anybody; the nearest earlier quest that can be done, or none
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` IN (13640, 13874, 13935, 24455, 24993, 25039, 25664, 26258, 26374, 26575, 27173, 100966, 103909, 104084, 104441, 104809, 104842, 105063, 105067, 105068, 105086, 105124, 105161, 105204, 105252, 106845, 107634, 107635, 107636, 108447, 113074);
UPDATE `quest_template_addon` SET `PrevQuestID` = 14129 WHERE `ID` IN (14155); -- after Runaway Shredder!
UPDATE `quest_template_addon` SET `PrevQuestID` = 25009 WHERE `ID` IN (25011); -- after At War With The Scarlet Crusade
UPDATE `quest_template_addon` SET `PrevQuestID` = 25323 WHERE `ID` IN (25430); -- after Flamebreaker
UPDATE `quest_template_addon` SET `PrevQuestID` = 25408 WHERE `ID` IN (25428); -- after Seeds of Their Demise
UPDATE `quest_template_addon` SET `PrevQuestID` = 27887 WHERE `ID` IN (27888); -- after Ancient Protectors
UPDATE `quest_template_addon` SET `PrevQuestID` = 28100 WHERE `ID` IN (28396); -- after A Talking Totem
UPDATE `quest_template_addon` SET `PrevQuestID` = 28119 WHERE `ID` IN (28155); -- after Purity From Corruption
UPDATE `quest_template_addon` SET `PrevQuestID` = 28335 WHERE `ID` IN (28373, 28392); -- after Turn It Off! Turn It Off!
UPDATE `quest_template_addon` SET `PrevQuestID` = 100966 WHERE `ID` IN (101143); -- after The Tower of Althalaxx
UPDATE `quest_template_addon` SET `PrevQuestID` = 105087 WHERE `ID` IN (105128); -- after Winterfall Runners
UPDATE `quest_template_addon` SET `PrevQuestID` = 105157 WHERE `ID` IN (105165); -- after Collection of the Corrupt Water
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (13921, 25275, 26139, 26383, 26385, 27721, 28490, 28496, 28542, 28543, 28573);

-- 2. takers: Sunwalker Dezco takes Life (30131) back, Admiral Stonefist in the Twilight Highlands Twilight Skies (26388)
DELETE FROM `creature_questender` WHERE (`id` = 58113 AND `quest` = 30131) OR (`id` = 42978 AND `quest` = 26388);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(58113, 30131),
(42978, 26388);

-- these two end in Stormwind and Orgrimmar, where nobody takes them back: no longer offered
DELETE FROM `creature_queststarter` WHERE `id` = 3640772 AND `quest` IN (27398, 27399);

-- 3. copied characters whose scripts waited for the quest number of the original
UPDATE `smart_scripts` SET `event_param1` = 104442 WHERE `entryorguid` = 3709116 AND `source_type` = 0 AND `id` = 2 AND `event_type` = 19 AND `event_param1` = 4442; -- Purified!
UPDATE `smart_scripts` SET `event_param1` = 100975 WHERE `entryorguid` = 3710307 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 19 AND `event_param1` = 975; -- Cache of Mau'ari
UPDATE `smart_scripts` SET `event_param1` = 105248 WHERE `entryorguid` = 3710684 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 20 AND `event_param1` = 5248; -- Tormented By the Past
UPDATE `smart_scripts` SET `event_param1` = 113074 WHERE `entryorguid` = 3711832 AND `source_type` = 0 AND `id` = 3 AND `event_type` = 19 AND `event_param1` = 13074; -- Hope Within the Emerald Nightmare
UPDATE `smart_scripts` SET `event_param1` = 108447 WHERE `entryorguid` = 3711832 AND `source_type` = 0 AND `id` = 37 AND `event_type` = 19 AND `event_param1` = 8447; -- Waking Legends
UPDATE `smart_scripts` SET `event_param1` = 107603 WHERE `entryorguid` = 3714469 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 20 AND `event_param1` = 7603; -- Kroshius' Infernal Core
UPDATE `smart_scripts` SET `event_param1` = 110964 WHERE `entryorguid` = 3722834 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 20 AND `event_param1` = 10964; -- Waking the Sleeper
UPDATE `smart_scripts` SET `event_param1` = 110965 WHERE `entryorguid` = 3722834 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 19 AND `event_param1` = 10965; -- No Mere Dream

-- 4. Life (30131): a word with Dezco starts the birth, the credit comes about 23 seconds later (own lines, no source has them)
-- Arborcide (14155) and Combat Training (27174): the opponent was friendly and could not be attacked
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 58113;
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (13380, 11953) AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(13380, 0, 0, 'I am here, Dezco. I will wait with you.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(11953, 0, 0, 'I challenge you, Gory. Show me how a champion of the Scourge fights!', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (13380, 11953) AND `SourceEntry` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 12 AND `SourceEntry` = 3635198 AND `SourceId` = 0);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 13380, 0, 0, 0, 9, 0, 30131, 0, 0, 0, 0, 0, '', 'Sunwalker Dezco - Show Option 0 if quest Life (30131) is in the log'),
(15, 11953, 0, 0, 0, 9, 0, 27174, 0, 0, 0, 0, 0, '', 'Gory - Show Option 0 if quest Combat Training (27174) is in the log'),
(22, 12, 3635198, 0, 0, 9, 0, 14155, 0, 0, 0, 0, 0, '', 'Talrendis Ancient - Gossip Hello only if quest Arborcide (14155) is in the log');
DELETE FROM `creature_text` WHERE `CreatureID` = 58113;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(58113, 0, 0, 'Leza, hold on to me. An''she, give her strength.', 12, 0, 100, 1, 0, 0, 0, 0, 'Sunwalker Dezco - Life (DC)'),
(58113, 1, 0, 'She is so cold... Stay with me, my love. I can hear our child!', 12, 0, 100, 1, 0, 0, 0, 0, 'Sunwalker Dezco - Life (DC)'),
(58113, 2, 0, 'Two cries. Leza... we have two sons.', 12, 0, 100, 18, 0, 0, 0, 0, 'Sunwalker Dezco - Life (DC)');
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 58113 AND `source_type` = 0) OR (`entryorguid` = 5811300 AND `source_type` = 9) OR (`entryorguid` IN (3635198, 3645212) AND `source_type` = 0 AND `id` BETWEEN 10 AND 14);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(58113, 0, 0, 1, 62, 0, 100, 0, 13380, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunwalker Dezco - On Gossip Option 0 Selected - Close Gossip (DC)'),
(58113, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 80, 5811300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunwalker Dezco - On Link - Run Script ''Life'' (DC)'),
(5811300, 9, 0, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunwalker Dezco - On Script - Say Line 0 (DC)'),
(5811300, 9, 1, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunwalker Dezco - On Script - Say Line 1 (DC)'),
(5811300, 9, 2, 0, 0, 0, 100, 0, 9000, 9000, 0, 0, 0, 0, 1, 2, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Sunwalker Dezco - On Script - Say Line 2 (DC)'),
(5811300, 9, 3, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 0, 0, 33, 58585, 0, 0, 0, 0, 0, 18, 40, 0, 0, 0, 0, 0, 0, 0, 'Sunwalker Dezco - On Script - Quest Credit ''Life'' for players within 40 yd (DC)'),
(3635198, 0, 10, 12, 19, 0, 100, 0, 14155, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Ancient - On Quest ''Arborcide'' Taken - Set Faction 14 (DC)'),
(3635198, 0, 11, 12, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Ancient - On Gossip Hello, Quest ''Arborcide'' In The Log - Set Faction 14 (DC)'),
(3635198, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Ancient - On Link - Start Attacking (DC)'),
(3635198, 0, 13, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Ancient - On Evade - Restore Faction (DC)'),
(3635198, 0, 14, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Talrendis Ancient - On Respawn - Restore Faction (DC)'),
(3645212, 0, 10, 11, 62, 0, 100, 0, 11953, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gory - On Gossip Option 0 Selected - Close Gossip (DC)'),
(3645212, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 14, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gory - On Link - Set Faction 14 (DC)'),
(3645212, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gory - On Link - Start Attacking (DC)'),
(3645212, 0, 13, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gory - On Evade - Restore Faction (DC)'),
(3645212, 0, 14, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Gory - On Respawn - Restore Faction (DC)');
