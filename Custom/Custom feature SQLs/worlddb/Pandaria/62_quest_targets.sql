-- Two Pandaria quests nobody could finish, and a closed way in Throne of Thunder (database: acore_world)
--
--  * 29624 Attention (Jade Forest): the left training bag (55183) had the script and the shield of a practice dummy, which
--    never dies. Both bags (55183, 55184) can be beaten until they burst now, and they do not hit back. Their health goes
--    from 15 to 3 times the base value of the level.
--  * 30627 The Savior of Stoneplow (Valley of the Four Winds): the Ik'thik Colossus (56703) had 86 million health at level
--    206, a hundred times an elite of the zone. It has 1.7 million now. Miss Fanny (59857) had no menu line although the
--    quest sends the player to her: with the quest in the log she kicks the player over to the colossus.
--  * Throne of Thunder: two doors (213313) on the way from Megaera to Ji-Kun stayed shut for good. In the original they
--    open once the trash before them is dead; no script does that here, so they stand open from the start.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 62_quest_targets_revert.sql

START TRANSACTION;

UPDATE `creature_template` SET `ScriptName` = '', `AIName` = 'PassiveAI', `unit_flags` = 4, `HealthModifier` = 3
WHERE `entry` = 55183 AND `ScriptName` = 'npc_training_dummy';
UPDATE `creature_template` SET `AIName` = 'PassiveAI', `HealthModifier` = 3 WHERE `entry` = 55184 AND `AIName` = '';
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 55183 AND `auras` = '103079';

UPDATE `creature_template` SET `HealthModifier` = 8 WHERE `entry` = 56703 AND `HealthModifier` BETWEEN 405 AND 406;

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 59857 AND `AIName` = '';

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 13665 AND `OptionID` = 0;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`,
    `OptionNpcFlag`, `VerifiedBuild`) VALUES
(13665, 0, 0, 'Give me your best kick, Miss Fanny! Send me to that colossus!', 0, 1, 1, 0);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 59857 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `action_type`, `action_param1`, `target_type`,
    `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(59857, 0, 0, 1, 62, 0, 100, 0, 13665, 0, 72, 0, 7, 0, 0, 0, 0, 'Miss Fanny - On gossip menu 13665 option 0 selected - Close gossip menu (DC)'),
(59857, 0, 1, 0, 61, 0, 100, 0, 0, 0, 62, 870, 7, -340, 2392, 140.6, 2.04, 'Miss Fanny - On gossip menu 13665 option 0 selected - Teleport to the colossus (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 13665 AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 13665, 0, 0, 0, 9, 0, 30627, 0, 0, 0, 0, 0, '', 'Miss Fanny - kick to the colossus only with The Savior of Stoneplow in the log (DC)');

UPDATE `gameobject` SET `state` = 0 WHERE `id` = 213313 AND `guid` IN (4438872, 4438898) AND `state` = 1;

COMMIT;
