-- Quests nobody could finish, and one without its target.

-- 105056 Shy-Rotam (map 750): the kill is all it asks for, as in the Cataclysm data. The flag also waits for
-- the event of the Classic altar.
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` & ~2 WHERE `ID` = 105056;

-- 27153 The Good People of Hearthglen (map 751): the four townspeople give the credit on their question, which
-- shows only with the quest. Two of them also sell.
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1, `ActionMenuID` = 0
WHERE `MenuID` IN (11934, 11936, 11938, 11940) AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 3, `OptionNpcFlag` = 128
WHERE `MenuID` IN (11934, 11936) AND `OptionID` = 1;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (11934, 11936, 11938, 11940) AND `SourceEntry` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(15, 11934, 0, 0, 0, 9, 0, 27153, 0, 0, 0, 0, 0, '', 'Morris Vant - Show the question only with quest 27153'),
(15, 11936, 0, 0, 0, 9, 0, 27153, 0, 0, 0, 0, 0, '', 'Outfitter Mendelev - Show the question only with quest 27153'),
(15, 11938, 0, 0, 0, 9, 0, 27153, 0, 0, 0, 0, 0, '', 'Bree Ironstock - Show the question only with quest 27153'),
(15, 11940, 0, 0, 0, 9, 0, 27153, 0, 0, 0, 0, 0, '', 'High Cleric Alphus - Show the question only with quest 27153');

-- 27089 Ace in the Hole (map 751): finding Thassarian means talking to him.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (3645148, 3645149, 3645150, 3645151, 3644453) AND `ScriptName` = '';

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (3645148, 3645149, 3645150, 3645151, 3644453);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3645148, 0, 0, 1, 62, 0, 100, 0, 11934, 0, 0, 0, 0, 0, 33, 3645148, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Morris Vant - On Gossip Option 0 Selected - Quest Credit ''The Good People of Hearthglen'''),
(3645148, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Morris Vant - On Gossip Option 0 Selected - Close Gossip'),
(3645149, 0, 0, 1, 62, 0, 100, 0, 11936, 0, 0, 0, 0, 0, 33, 3645149, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Outfitter Mendelev - On Gossip Option 0 Selected - Quest Credit ''The Good People of Hearthglen'''),
(3645149, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Outfitter Mendelev - On Gossip Option 0 Selected - Close Gossip'),
(3645150, 0, 0, 1, 62, 0, 100, 0, 11938, 0, 0, 0, 0, 0, 33, 3645150, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bree Ironstock - On Gossip Option 0 Selected - Quest Credit ''The Good People of Hearthglen'''),
(3645150, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bree Ironstock - On Gossip Option 0 Selected - Close Gossip'),
(3645151, 0, 0, 1, 62, 0, 100, 0, 11940, 0, 0, 0, 0, 0, 33, 3645151, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'High Cleric Alphus - On Gossip Option 0 Selected - Quest Credit ''The Good People of Hearthglen'''),
(3645151, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'High Cleric Alphus - On Gossip Option 0 Selected - Close Gossip'),
(3644453, 0, 0, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3644453, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Thassarian - On Gossip Hello - Quest Credit ''Ace in the Hole''');

-- 7816 Gammerita, Mon!: the stock spawn of the turtle, which was missing. Its path is still there.
DELETE FROM `creature` WHERE `guid` = 93683 AND `id` = 7977;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `curhealth`, `MovementType`) VALUES
(93683, 7977, 0, 1, 1, 0, -27.8003, -4670.38, 10.3255, 0.687028, 350, 0, 2370, 2);
DELETE FROM `creature_addon` WHERE `guid` = 93683;
INSERT INTO `creature_addon` (`guid`, `path_id`) VALUES
(93683, 936830);
