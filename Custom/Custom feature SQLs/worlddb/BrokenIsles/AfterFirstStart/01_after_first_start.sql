-- Broken Isles: repairs after the first start of the new program (2026-12-24)
-- Runs after RELEASE_ALL.sql (it is part of that file); may be run again. World database. Needs a restart, or no restart when it runs in the stop.
-- Every row it touches comes from RELEASE_ALL.sql, so RELEASE_ALL_undo.sql takes it back together with the rest.

-- 1. Mayor Heathrow and Penelope Heathrow (Bradensbrook, Val'sharah) let each other appear without end: the crash of 2026-12-24 14:20 CET.
-- The mayor stands there already, so Penelope only talks. He answers only to a player who is on the quest The Farmsteads.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 94408 AND `source_type` = 0 AND `id` = 1;
UPDATE `smart_scripts` SET `event_type` = 25, `comment` = 'On reset - talk' WHERE `entryorguid` = 94408 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 92619 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 92619, 0, 0, 9, 0, 38644, 0, 0, 0, 0, 0, '', 'Mayor Heathrow sees somebody - only a player who has The Farmsteads');

-- 2. The scripts that wait for a player answered to every creature walking by as well (talk, credit, spells): players only now.
UPDATE `smart_scripts` SET `event_param5` = 1 WHERE `source_type` = 0 AND `event_type` = 10 AND (`entryorguid`, `id`) IN (
(-5784045, 0), (-5784044, 0), (-5782941, 0), (88873, 0), (89048, 0), (89362, 0), (90543, 2), (90546, 0),
(90622, 0), (92619, 0), (92842, 1), (92987, 0), (93029, 0), (93253, 0), (93254, 0), (93354, 1),
(93627, 0), (93826, 0), (93841, 1), (93957, 0), (93958, 0), (94147, 3), (95041, 0), (95256, 1),
(95399, 0), (95760, 0), (95799, 1), (95906, 0), (96255, 0), (96466, 0), (96467, 0), (96932, 0),
(97140, 0), (97140, 1), (97140, 3), (97666, 4), (97695, 1), (97973, 0), (98142, 0), (98312, 0),
(98784, 1), (99755, 0), (100452, 0), (100702, 0), (100780, 0), (101499, 0), (102334, 2), (102527, 0),
(102600, 0), (102600, 5), (103458, 0), (103693, 0), (104478, 0), (104573, 0), (105759, 1), (105778, 0),
(106244, 0), (106904, 0), (107450, 0), (107632, 8), (107632, 10), (107720, 0), (107727, 0), (109225, 0),
(111622, 0), (112967, 0), (113633, 0), (113738, 0), (114470, 0), (114791, 0), (114948, 0), (114948, 3),
(114948, 7), (115247, 0), (115342, 0), (115366, 0), (115517, 0), (115521, 0), (115524, 0), (115524, 2),
(115690, 2), (115709, 0), (115736, 0), (115736, 1), (115798, 0), (115809, 0), (116118, 3), (116736, 0),
(116868, 0), (120611, 0));

-- 3. Lines the server skipped at the start: turned times, a person who is not there, an emote and a distance in the wrong place.
UPDATE `smart_scripts` SET `event_param1` = 10000, `event_param2` = 15000 WHERE `entryorguid` = 91458 AND `source_type` = 0 AND `id` = 2;
UPDATE `smart_scripts` SET `event_param3` = 15000, `event_param4` = 20000 WHERE `source_type` = 0 AND `event_param3` = 20000 AND `event_param4` = 15000 AND (`entryorguid`, `id`) IN ((112709, 1), (112718, 1), (113605, 1), (113608, 1), (117085, 0));
UPDATE `smart_scripts` SET `target_type` = 1 WHERE `source_type` = 0 AND `event_type` = 2 AND `target_type` = 7 AND (`entryorguid`, `id`) IN ((95726, 3), (95727, 3), (8455100, 2), (8455101, 2));
UPDATE `smart_scripts` SET `event_param1` = 2, `event_param2` = 5 WHERE `entryorguid` = 96932 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `action_param5` = 0 WHERE `entryorguid` = 103715 AND `source_type` = 0 AND `id` = 1;
UPDATE `smart_scripts` SET `event_param2` = 0 WHERE `entryorguid` = 115367 AND `source_type` = 0 AND `id` = 1;

-- 4. Lines that lead to maps we do not have (1463, 1514, 1583, 1616), or finish a quest that is finished by itself.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid`, `id`) IN ((93428, 0), (94179, 0), (96813, 4), (96813, 6), (104546, 0), (111826, 1));
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 96813 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 241758 AND `source_type` = 1 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 10834400 AND `source_type` = 9 AND `id` = 4;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (93428, 94179) AND `AIName` = 'SmartAI';
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 241758 AND `AIName` = 'SmartGameObjectAI';

-- 5. Conditions for things we do not have: two items of Antorus, an achievement of the anglers, a spare value.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 122367 AND `SourceEntry` IN (151742, 151745);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 4 AND `SourceEntry` = 133887 AND `ConditionTypeOrReference` = 17 AND `ConditionValue1` = 10596;
UPDATE `conditions` SET `ConditionValue2` = 0 WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 19908 AND `SourceEntry` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionValue1` = 42833 AND `ConditionValue2` = 109241;

-- 6. Items, quests, one spell script without a use, the last boss of the Violet Hold.
UPDATE `item_template` SET `HolidayId` = 0 WHERE `HolidayId` = 636 AND `entry` IN (142545, 142546, 142547, 142548, 142549, 142551);
UPDATE `item_template` SET `spellid_3` = 0, `spelltrigger_3` = 0 WHERE `entry` = 137729 AND `spelltrigger_3` = 7;
UPDATE `quest_template` SET `RewardSpell` = 0 WHERE `ID` = 42147 AND `RewardSpell` = 211168;
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` | 2 WHERE `ID` = 39775;
DELETE FROM `spell_script_names` WHERE `spell_id` = 244068 AND `ScriptName` = 'spell_antorus_look';
UPDATE `instance_encounters` SET `lastEncounterDungeon` = 0 WHERE `entry` IN (3167, 3175) AND `creditEntry` = 102446;

-- 7. Objects: a kind the game does not know, a missing picture (the moon well of the old world instead), and turns that were rounded.
DELETE FROM `gameobject` WHERE `guid` = 5724000 AND `id` = 248963;
UPDATE `gameobject_template` SET `displayId` = 1407 WHERE `entry` = 248994 AND `displayId` = 34482;
UPDATE `gameobject` SET `rotation2` = SIN(`orientation` / 2), `rotation3` = COS(`orientation` / 2) WHERE `guid` BETWEEN 5716000 AND 5716064 AND `map` = 1220 AND `rotation0` = 0 AND `rotation1` = 0;

-- 8. Teleporter: the line to Dalaran belongs into the menu 'Cities and hubs' of 2026-12-24; its old menu 500 is gone.
UPDATE `dc_teleporter` SET `parent` = 2001 WHERE `id` = 512;
