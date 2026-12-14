-- Revert of 23_import_sweep.sql (map 752): restores the values read from the live DB on 2026-12-13.

UPDATE `smart_scripts` SET `action_param1` = 1 WHERE `entryorguid` = 53524 AND `source_type` = 0 AND `id` = 0
    AND `action_type` = 62 AND `action_param1` = 752;
UPDATE `smart_scripts` SET `action_param1` = 1 WHERE `entryorguid` = 4486000 AND `source_type` = 9 AND `id` = 3
    AND `action_type` = 62 AND `action_param1` = 752;
UPDATE `smart_scripts` SET `action_param1` = 1 WHERE `entryorguid` = 7506800 AND `source_type` = 9 AND `id` = 2
    AND `action_type` = 62 AND `action_param1` = 752;
UPDATE `smart_scripts` SET `action_param1` = 1 WHERE `entryorguid` = 7507100 AND `source_type` = 9 AND `id` = 1
    AND `action_type` = 62 AND `action_param1` = 752;
UPDATE `creature` SET `MovementType` = 0 WHERE `id` = 46402 AND `guid` = 7726105 AND `MovementType` = 2;
UPDATE `creature` SET `MovementType` = 0 WHERE `id` = 48631 AND `guid` IN (7736993, 7737000) AND `MovementType` = 2;
UPDATE `creature_template` SET `gossip_menu_id` = 9848 WHERE `entry` IN (48617, 49409) AND `gossip_menu_id` = 0;
UPDATE `creature_template` SET `npcflag` = 16777216 WHERE `entry` = 47213;
DELETE FROM `npc_vendor` WHERE `entry` = 48617 AND `item` IN (63044, 63045);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(48617, 17, 63044, 0, 0, 0, 15595),
(48617, 16, 63045, 0, 0, 0, 15595);
