-- Revert of Audit20261219 07_followups.sql (values as they were on 2026-12-19).

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (3603743, 3603750, 3623837, 3706669, 3715760, 3722834, 4101547, 4101548, 4106741);
UPDATE `smart_scripts` SET `action_param1` = 21208
    WHERE `entryorguid` = 3706669 AND `source_type` = 0 AND `id` IN (0, 1) AND `action_param1` = 3721208;
UPDATE `smart_scripts` SET `event_param1` = 21208
    WHERE `entryorguid` = 3706669 AND `source_type` = 0 AND `id` IN (2) AND `event_param1` = 3721208;
UPDATE `smart_scripts` SET `event_param1` = 36625
    WHERE `entryorguid` = 3706669 AND `source_type` = 0 AND `id` IN (5) AND `event_param1` = 15800208;
UPDATE `smart_scripts` SET `target_param1` = 36625
    WHERE `entryorguid` = 370666901 AND `source_type` = 9 AND `id` = 0 AND `target_param1` = 15800208;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 3721208;
UPDATE `smart_scripts` SET `target_param1` = 384466
    WHERE `entryorguid` = 3640148 AND `source_type` = 0 AND `id` IN (0, 7) AND `target_param1` = 9840843;
UPDATE `smart_scripts` SET `target_param1` = 384466
    WHERE `entryorguid` = 3640149 AND `source_type` = 0 AND `id` IN (4) AND `target_param1` = 9840843;
UPDATE `smart_scripts` SET `target_param1` = 49074
    WHERE `entryorguid` = 371063700 AND `source_type` = 9 AND `id` IN (1) AND `target_param1` = 15800650;
UPDATE `smart_scripts` SET `target_param1` = 48166
    WHERE `entryorguid` = 3712818 AND `source_type` = 0 AND `id` IN (0) AND `target_param1` = 15800438;
UPDATE `smart_scripts` SET `target_param2` = 178147
    WHERE `entryorguid` = 3712818 AND `source_type` = 0 AND `id` IN (0) AND `target_param2` = 4078147;
UPDATE `smart_scripts` SET `target_param1` = 32022
    WHERE `entryorguid` = 4104488 AND `source_type` = 0 AND `id` IN (0, 5, 6, 10, 14, 19)
    AND `target_param1` = 16720113;
UPDATE `smart_scripts` SET `target_type` = 10, `target_param1` = 350062, `target_param2` = 0
    WHERE `entryorguid` IN (44361, 44362) AND `source_type` = 0 AND `id` = 0 AND `target_param1` = 28332
    AND `target_type` = 19;
DELETE FROM `gameobject` WHERE `guid` IN (9012000, 9012001);
UPDATE `smart_scripts` SET `target_param1` = 15175
    WHERE `entryorguid` = 410700700 AND `source_type` = 9 AND `id` = 0 AND `target_param1` = 9012000;
UPDATE `smart_scripts` SET `target_param1` = 15176, `target_param2` = 106528
    WHERE `entryorguid` = 410700700 AND `source_type` = 9 AND `id` = 2 AND `target_param1` = 9012001;
UPDATE `creature` SET `id` = 3868
    WHERE `id` = 6403868 AND `map` = 646 AND `guid` IN (9534486, 9534487, 9534488, 9534489, 9534490, 9534491);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 6403868;
DELETE FROM `creature_template_movement` WHERE `CreatureId` = 6403868;
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 6403868;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 6403868;
DELETE FROM `creature_template` WHERE `entry` = 6403868;
DELETE FROM `creature` WHERE `guid` = 9012000;
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 3734374;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3734374;
DELETE FROM `creature_template` WHERE `entry` = 3734374;
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (401103, 401108, 401116) AND `source_type` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 400116;
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (400103, 400108, 400116);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (401103, 401108, 401116) AND `AIName` = 'SmartAI';
DELETE FROM `creature` WHERE `guid` = 10069758;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`,
    `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`,
    `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(10069758, 4210583, 752, 16882, 16915, 1, 1, 0, -6110.54,
    -1140.35, -186.866, 3.59538, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'TU-Nel 69758 phase 1');
