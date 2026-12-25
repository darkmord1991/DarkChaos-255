-- Takes 2026_12_24_11_quest_targets.sql back. For the database acore_world. Can be run again. Takes effect at the next restart.

-- 37660 The Scythe of Souls
UPDATE `creature_template` SET `faction` = 14, `npcflag` = 0 WHERE `entry` = 90402 AND `faction` = 190 AND `npcflag` = 1;
UPDATE `creature_template` SET `faction` = 14, `npcflag` = 0 WHERE `entry` = 89276 AND `faction` = 190 AND `npcflag` = 1;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 5720291 AND `id` = 90402 AND `spawntimesecs` = 60;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 5720292 AND `id` = 89276 AND `spawntimesecs` = 60;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90402 AND `source_type` = 0 AND `id` IN (1, 2, 3);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89276 AND `source_type` = 0 AND `id` IN (1, 2, 3);
DELETE FROM `quest_poi` WHERE `QuestID` = 37660 AND `id` = 2;
DELETE FROM `quest_poi` WHERE `QuestID` = 37660 AND `id` = 3;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 37660 AND `Idx1` = 2 AND `Idx2` = 0;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 37660 AND `Idx1` = 3 AND `Idx2` = 0;

-- 37542 No Time for Tryouts
UPDATE `creature_template` SET `unit_flags` = 33024, `lootid` = 0 WHERE `entry` = 89082 AND `unit_flags` = 32768 AND `lootid` = 88888;

-- 42590 Moozy's Reunion
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96084 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 96084 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42590 AND `ConditionValue2` = 0 AND `ConditionValue3` = 1;

-- 39984 Remnants of the Past
UPDATE `gameobject` SET `state` = 0 WHERE `guid` IN (5724472, 5724479, 5724484) AND `id` IN (244717, 244718, 244720) AND `state` = 1;

-- 42447 Dances With Ravenbears
UPDATE `smart_scripts` SET `target_type` = 7, `target_param1` = 0 WHERE `entryorguid` = 10749800 AND `source_type` = 9 AND `id` IN (14, 15) AND `action_type` IN (28, 33) AND `target_type` = 18 AND `target_param1` = 40;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107544 AND `source_type` = 0 AND `id` = 3;

-- 38059 Pins and Needles
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90948 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90948 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;

-- 38857 A Favor for Mr. Shackle
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 93475 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 93487 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 93492 AND `AIName` = 'SmartAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93475 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93487 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93492 AND `source_type` = 0 AND `id` IN (0, 1);

-- 37957 Runas the Shamed
UPDATE `smart_scripts` SET `event_param1` = 50 WHERE `entryorguid` = 90372 AND `source_type` = 0 AND `id` = 5 AND `event_type` = 2 AND `event_param1` = 0;

-- 39769 The Gates of Wax (and 40339 Candle of Command)
UPDATE `creature_template` SET `faction` = 26 WHERE `entry` = 97130 AND `faction` = 35;

-- 39775 Stormforged Grapple Launcher
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 39775 AND `SpecialFlags` = 0;

-- 38644 The Farmsteads
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 93956 AND `AIName` = 'SmartAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 93956 AND `source_type` = 0 AND `id` = 0;

-- 37565 The Right Weapon for the Job
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89104 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89110 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89111 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89112 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89113 AND `source_type` = 0 AND `id` = 5;

-- 37730 The Headmistress' Keys
DELETE FROM `smart_scripts` WHERE `entryorguid` = 88859 AND `source_type` = 0 AND `id` = 6;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 7 AND `SourceEntry` = 88859 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 37730 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;

-- 42271 Their Dying Breaths
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 90880 AND `spell_id` = 180515;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180515 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180515 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180515 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 2 AND `ConditionTarget` = 0 AND `ConditionValue1` = 122292 AND `ConditionValue2` = 1 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 90880 AND `SourceEntry` = 180713 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90880 AND `source_type` = 0 AND `id` IN (1, 2);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90880 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90880 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 90880 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42271 AND `ConditionValue2` = 0 AND `ConditionValue3` = 4;

-- 42748 Emerald Sisters
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108600 AND `source_type` = 0 AND `id` IN (5, 6);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 6 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 6 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42748 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 7 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 7 AND `SourceEntry` = 108600 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 42748 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;

-- 42750 Dreamcatcher
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 108712 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 108684 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 108713 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `npcflag` = 0 WHERE `entry` = 108712 AND `npcflag` = 1;
UPDATE `creature_template` SET `unit_flags` = 33554432 WHERE `entry` = 108684 AND `unit_flags` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108712 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108684 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 108713 AND `source_type` = 0 AND `id` IN (0, 1);

-- 40045 Nature vs. Nurture
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98046 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 98046 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;

-- 38307 The Warchief Beckons (Horde)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 96683 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38307 AND `ConditionValue2` = 0 AND `ConditionValue3` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 96683 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38307 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 96683, 0, 0, 0, 48, 0, 38307, 0, 1, 0, 0, 0, '', 'Nathanos Blightcaller - option 0 once the summons of 38307 is read (DC)');
UPDATE `smart_scripts` SET `link` = 2 WHERE `entryorguid` = 96683 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 61 AND `link` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96683 AND `source_type` = 0 AND `id` = 4;

-- 38035 A Royal Summons (Alliance)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 19355 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 48 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38035 AND `ConditionValue2` = 0 AND `ConditionValue3` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 19355 AND `SourceEntry` = 0 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 9 AND `ConditionTarget` = 0 AND `ConditionValue1` = 38035 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 19355, 0, 0, 0, 48, 0, 38035, 0, 1, 0, 0, 0, '', 'Sky Admiral Rogers - option 0 once the summons of 38035 is read (DC)');
UPDATE `smart_scripts` SET `link` = 2 WHERE `entryorguid` = 96644 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 61 AND `link` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96644 AND `source_type` = 0 AND `id` = 4;

-- 42630 Bolas Bastion
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107988 AND `source_type` = 0 AND `id` = 4;

-- 37859 The Consumed
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90167 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 90167 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 102 AND `ConditionTarget` = 0 AND `ConditionValue1` = 78 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;

-- 37656 Fel Machinations
UPDATE `gameobject` SET `state` = 0 WHERE `guid` IN (5720058, 5720060, 5720061, 5720064, 5720065, 5720066, 5720069, 5720070, 5720072) AND `id` IN (240075, 240121, 240122, 240123) AND `state` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 90487 AND `source_type` = 0 AND `id` IN (1, 2);

-- 42694 Back from the Dead
UPDATE `gameobject` SET `state` = 0 WHERE `guid` = 5720372 AND `id` = 251182 AND `state` = 1;
UPDATE `creature` SET `id` = 108443 WHERE `guid` = 5741806 AND `id` = 108445;
UPDATE `creature` SET `id` = 108445 WHERE `guid` = 5741815 AND `id` = 108443;

-- 42884 Grassroots Effort
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 217165 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 109182 AND `ConditionValue3` = 0;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 109182 AND `AIName` = 'SmartAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 109182 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3, 4);
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 251434 AND `source_type` = 1 AND `id` = 0 AND `event_type` = 64 AND `link` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 251434 AND `source_type` = 1 AND `id` = 1;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 5740658 AND `id` = 109182 AND `spawntimesecs` = 45;
DELETE FROM `creature` WHERE `guid` = 6810001 AND `id` = 109182;
DELETE FROM `creature` WHERE `guid` = 6810002 AND `id` = 109182;
DELETE FROM `creature` WHERE `guid` = 6810003 AND `id` = 109182;
DELETE FROM `creature` WHERE `guid` = 6810004 AND `id` = 109182;

-- 40364 Bubble Trouble
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 196494 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 99825 AND `ConditionValue3` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99825 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 99825 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 32 AND `ConditionTarget` = 0 AND `ConditionValue1` = 16 AND `ConditionValue2` = 0 AND `ConditionValue3` = 0;

-- 39986 Magic Message
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193618 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 98266 AND `ConditionValue3` = 0;
UPDATE `smart_scripts` SET `event_param3` = 0, `event_param4` = 0 WHERE `entryorguid` = 98266 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 8 AND `event_param3` = 45000 AND `event_param4` = 45000;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98266 AND `source_type` = 0 AND `id` = 2;

-- 45062 Resisting Arrest
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230492 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 116019 AND `ConditionValue3` = 0;

-- 45063 The Felsoul Experiments
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230193 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 115964 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230193 AND `SourceId` = 0 AND `ElseGroup` = 1 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 115971 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 230193 AND `SourceId` = 0 AND `ElseGroup` = 2 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 115972 AND `ConditionValue3` = 0;

-- 40003 Stem the Tide
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193327 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 97983 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193327 AND `SourceId` = 0 AND `ElseGroup` = 1 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 97984 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 193327 AND `SourceId` = 0 AND `ElseGroup` = 2 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 97985 AND `ConditionValue3` = 0;

-- 38015 On the Brink
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 1 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107962 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 2 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107963 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 3 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107961 AND `ConditionValue3` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 214482 AND `SourceId` = 0 AND `ElseGroup` = 4 AND `ConditionTypeOrReference` = 31 AND `ConditionTarget` = 0 AND `ConditionValue1` = 3 AND `ConditionValue2` = 107964 AND `ConditionValue3` = 0;

-- 39577, 39940, 40219, 42369 and 44740: runes, braziers, portal stabilizers and a beacon stood as already used, no bot could open them
UPDATE `gameobject` SET `state` = 0 WHERE `guid` IN (5720627, 5720628, 5720629, 5720634, 5720644, 5720645, 5720646, 5720648, 5720649, 5720651, 5720652, 5721349, 5721352, 5726716, 5726722, 5759124) AND `id` IN (244706, 250361, 250916, 250978, 250979, 251031, 266009) AND `state` = 1;
