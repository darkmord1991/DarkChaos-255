-- Menu options that did nothing when clicked, Pandaria (database: acore_world)
--
--  * Lor'themar Theron (67990) and Lady Jaina Proudmoore (67992) on the Isle of Thunder: four "Queue for solo instance"
--    lines each. The solo scenarios of MoP are not part of this server, so the lines go. Their quests stay as they are.
--  * Sungshin Ironpaw (64231): the line about the secret noodle soup, also a solo scenario, goes. Training and shop stay.
--  * Scout Captain Elsia (70358): "I'm ready to go." now takes the player to the Isle of Thunder again, to the same place
--    as her quest 32680 The Storm Gathers does, and shows only once that quest was taken or done.
--  * Hopswift (73629), the mail courier on the Timeless Isle: a click now opens the mailbox at once. The 3.3.5 client does
--    this by itself for a person who has the mailbox flag and no menu.
--  * The menu of the stable masters (9821) gets a shop line. It shows only for those who are also vendors, among them Teve
--    Dawnchaser, Kama the Beast Tamer and Tracker Lang in Pandaria. Until now nobody could open their shop. Stable masters
--    of the original game are not vendors, nothing changes for them.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 59_talk_options_revert.sql

START TRANSACTION;

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (15406, 15516) AND `OptionID` IN (0, 1, 2, 3)
    AND `OptionText` LIKE '%[Queue for solo instance.]';
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 14379 AND `OptionID` = 2;

UPDATE `creature_template` SET `npcflag` = 67108864 WHERE `entry` = 73629 AND `npcflag` = 67108865;

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 9821 AND `OptionID` = 2;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `VerifiedBuild`) VALUES
(9821, 2, 1, 'Let me browse your goods.', 8097, 3, 128, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 70358 AND `id` IN (3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`,
    `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(70358, 0, 3, 4, 62, 0, 100, 0, 15569, 0, 72, 0, 7, 0, 0, 0, 0, 'Scout Captain Elsia - On gossip menu 15569 option 0 selected - Close gossip menu (DC)'),
(70358, 0, 4, 0, 61, 0, 100, 0, 0, 0, 62, 1064, 7, 7248.8, 6278.8, 19.45, 1.6, 'Scout Captain Elsia - On gossip menu 15569 option 0 selected - Teleport to the isle (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 15569 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 15569, 0, 0, 0, 47, 0, 32680, 74, 0, 0, 0, 0, '', 'Scout Captain Elsia - way to the isle once The Storm Gathers was taken or done (DC)');

COMMIT;
