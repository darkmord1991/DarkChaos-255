-- Undo of 59_talk_options.sql (database: acore_world)

START TRANSACTION;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 15569 AND `SourceEntry` = 0;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 70358 AND `id` IN (3, 4);
UPDATE `creature_template` SET `npcflag` = 67108865 WHERE `entry` = 73629 AND `npcflag` = 67108864;
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 9821 AND `OptionID` = 2;

DELETE FROM `gossip_menu_option` WHERE (`MenuID` IN (15406, 15516) AND `OptionID` IN (0, 1, 2, 3)) OR (`MenuID` = 14379 AND `OptionID` = 2);
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `VerifiedBuild`) VALUES
(14379, 2, 0, 'I''m ready to discover the secret ingredient in the Lin family''s secret ingredient noodle soup!', 0, 1, 1, 18414),
(15406, 0, 0, 'I am ready! [Queue for solo instance.]', 0, 1, 1, 18414),
(15406, 1, 0, 'I''m ready to tear down the wall! [Queue for solo instance.]', 0, 1, 1, 18414),
(15406, 2, 0, 'I am ready! [Queue for solo instance.]', 0, 1, 1, 18414),
(15406, 3, 0, 'I am ready to launch the assault [Queue for solo instance.]', 0, 1, 1, 18414),
(15516, 0, 0, 'I am ready! [Queue for solo instance.]', 0, 1, 1, 18414),
(15516, 1, 0, 'I''m ready to tear down the wall! [Queue for solo instance.]', 0, 1, 1, 18414),
(15516, 2, 0, 'I am ready! [Queue for solo instance.]', 0, 1, 1, 18414),
(15516, 3, 0, 'I am ready to launch the assault [Queue for solo instance.]', 0, 1, 1, 18414);

COMMIT;
