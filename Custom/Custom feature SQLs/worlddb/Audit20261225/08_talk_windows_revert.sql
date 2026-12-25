-- Undo of 08_talk_windows.sql (acore_world)

DELETE FROM `gossip_menu` WHERE `MenuID` = 48100;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 48100;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 48100;
UPDATE `creature_template` SET `gossip_menu_id` = 0, `npcflag` = 2 WHERE `entry` IN (48099, 48100, 4309176);
UPDATE `creature_template` SET `gossip_menu_id` = 0, `npcflag` = 0 WHERE `entry` IN (43387, 44642, 44644);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
