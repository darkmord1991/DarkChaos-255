-- Revert of 01_stuck_quests.sql. Restores the values found on 2026-12-19 and deletes the rows the file added (none of
-- them existed before: no spawns 9039101-9039103, no menus/options/conditions 12483-12489, no condition on 12353, no
-- texts for 3747923, no SAI on 206335 / 46768 / 3747923, no lists 361723801 / 3889500 / 4923000 / 4923100 / 4676800).

-- A
DELETE FROM `event_scripts` WHERE `id` = 4975 AND `command` = 7 AND `datalong` = 105056;

-- B
UPDATE `smart_scripts` SET `action_param1` = 975
    WHERE `entryorguid` = 371030700 AND `source_type` = 9 AND `id` = 4 AND `action_type` = 15
        AND `action_param1` = 100975;
UPDATE `smart_scripts` SET `action_param1` = 8447
    WHERE `entryorguid` = 371183202 AND `source_type` = 9 AND `id` = 14 AND `action_type` = 15
        AND `action_param1` = 108447;
UPDATE `smart_scripts` SET `action_param1` = 1723801
    WHERE `entryorguid` = 3617238 AND `source_type` = 0 AND `id` = 20 AND `action_type` = 80
        AND `action_param1` = 361723801;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 361723801 AND `source_type` = 9;
UPDATE `areatrigger_involvedrelation` SET `quest` = 4842 WHERE `id` = 6826 AND `quest` = 104842;
UPDATE `areatrigger_involvedrelation` SET `quest` = 5156 WHERE `id` = 6818 AND `quest` = 105156;

-- C
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 44887 AND `KillCredit1` = 44889;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 44886 AND `KillCredit1` = 44888;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 44885 AND `KillCredit1` = 44890;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` IN (9717673, 9717674, 9717675) AND `spawntimesecs` = 60;

-- D
DELETE FROM `creature` WHERE `guid` IN (9039101, 9039102, 9039103);
DELETE FROM `gossip_menu` WHERE `MenuID` BETWEEN 12483 AND 12489;
DELETE FROM `gossip_menu_option` WHERE `MenuID` BETWEEN 12483 AND 12489;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (12483, 12485, 12487) AND `SourceEntry` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3889500, 4923000, 4923100) AND `source_type` = 9;

-- E
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 206335 AND `AIName` = 'SmartGameObjectAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 206335 AND `source_type` = 1;
DELETE FROM `gameobject_questender` WHERE `id` = 206335 AND `quest` IN (27693, 27885);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46768 AND `AIName` = 'SmartAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46768 AND `source_type` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4676800 AND `source_type` = 9;

-- F
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3747923 AND `AIName` = 'SmartAI';
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0
    WHERE `MenuID` = 12353 AND `OptionID` = 0 AND `OptionType` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12353 AND `SourceEntry` = 0;
DELETE FROM `creature_text` WHERE `CreatureID` = 3747923;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3747923 AND `source_type` = 0;
