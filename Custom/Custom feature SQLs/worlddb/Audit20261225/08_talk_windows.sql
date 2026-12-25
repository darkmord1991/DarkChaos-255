-- Six creatures whose scripted answer nobody could choose, because their talk window was missing (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 08_talk_windows_revert.sql
--
-- Strategic Cuts (28246 Alliance, 28434 Horde, Burning Steppes on map 753) could not be finished: Worgmistress Othana, Voodooist Timan
-- and Gorlop have the script for "Use the Razor-Sharp Scorpid Barb.", but neither the line nor the window. Both come from the Cataclysm data.
-- Dragonmaw Worker (Insurrection 26621, map 753), Stormcaller Mylra and Hargoth Dimblaze (Rallying the Earthen Ring 26827, Deepholm)
-- had lost the link to a window that is there; other creatures of these two quests worked. The last line makes the clients read them again.

DELETE FROM `gossip_menu` WHERE `MenuID` = 48100;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(48100, 68);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 48100;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(48100, 0, 0, 'Use the Razor-Sharp Scorpid Barb.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0),
(48100, 1, 0, 'Use the Razor-Sharp Scorpid Barb.', 0, 1, 1, 0, 0, 0, 0, '', 0, 0);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 48100;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 48100, 0, 0, 0, 9, 0, 28434, 0, 0, 0, 0, 0, '', 'Scorpid Barb: while on Strategic Cuts (Horde)'),
(15, 48100, 1, 0, 0, 9, 0, 28246, 0, 0, 0, 0, 0, '', 'Scorpid Barb: while on Strategic Cuts (Alliance)');

UPDATE `creature_template` SET `gossip_menu_id` = 48100, `npcflag` = 3 WHERE `entry` IN (48099, 48100, 4309176);
UPDATE `creature_template` SET `gossip_menu_id` = 11758, `npcflag` = 1 WHERE `entry` = 43387;
UPDATE `creature_template` SET `gossip_menu_id` = 11872, `npcflag` = 1 WHERE `entry` = 44642;
UPDATE `creature_template` SET `gossip_menu_id` = 11873, `npcflag` = 1 WHERE `entry` = 44644;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
