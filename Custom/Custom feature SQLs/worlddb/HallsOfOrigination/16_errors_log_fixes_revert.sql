-- Halls of Origination: undo 16_errors_log_fixes.sql (values as live on 2026-12-17).
UPDATE `creature_template` SET `family` = 53 WHERE `entry` IN (39440, 49286, 40310, 49294, 40458, 42556, 49297, 49306);
DELETE FROM `gossip_menu` WHERE `MenuID` = 12518 AND `TextID` = 17606;
UPDATE `creature_template` SET `npcflag` = 2 WHERE `entry` = 49941;
