-- Revert of 31_stuck_quest_credits.sql: restores the values found on 2026-12-19 (run it alone, then restart).
-- The rows the fix added did not exist before (46416 SAI ids 1-6, all 49910 SAI, condition 22/1/49910).

-- 1. 27648
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 46527 AND `KillCredit2` = 46174;

-- 2. 27702 / 27703
UPDATE `creature_template` SET `unit_flags` = 768 WHERE `entry` = 46416 AND `unit_flags` = 512;
UPDATE `creature_template_addon` SET `bytes1` = 50331648 WHERE `entry` = 46416 AND `bytes1` = 3;
UPDATE `creature` SET `position_z` = 340.956 WHERE `guid` = 8226221 AND `position_z` > 326.1 AND `position_z` < 326.3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46416 AND `source_type` = 0 AND `id` BETWEEN 1 AND 6;

-- 3. 27787 / 27788
UPDATE `creature_template` SET `HealthModifier` = 54.4206 WHERE `entry` = 46732 AND `HealthModifier` = 15;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` = 8227487 AND `id` = 46732 AND `spawntimesecs` = 120;

-- 4. 28758
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49910 AND `AIName` = 'SmartAI';
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 49910 AND `KillCredit1` = 49873;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49910 AND `source_type` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49910;
UPDATE `quest_poi_points` SET `X` = -3903, `Y` = -3576
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -2623 AND `Y` = -3175;
UPDATE `quest_poi_points` SET `X` = -3853, `Y` = -3568
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 1 AND `X` = -2636 AND `Y` = -3143;
UPDATE `quest_poi_points` SET `X` = -3789, `Y` = -3505
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 2 AND `X` = -2668 AND `Y` = -3130;
UPDATE `quest_poi_points` SET `X` = -3812, `Y` = -3410
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 3 AND `X` = -2700 AND `Y` = -3143;
UPDATE `quest_poi_points` SET `X` = -3910, `Y` = -3381
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 4 AND `X` = -2713 AND `Y` = -3175;
UPDATE `quest_poi_points` SET `X` = -3988, `Y` = -3465
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 5 AND `X` = -2700 AND `Y` = -3207;
UPDATE `quest_poi_points` SET `X` = -3975, `Y` = -3520
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 6 AND `X` = -2668 AND `Y` = -3220;
UPDATE `quest_poi_points` SET `X` = -3937, `Y` = -3558
    WHERE `QuestID` = 28758 AND `Idx1` = 0 AND `Idx2` = 7 AND `X` = -2636 AND `Y` = -3207;
