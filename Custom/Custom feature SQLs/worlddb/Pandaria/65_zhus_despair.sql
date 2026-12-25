-- Pandaria 65: quest 30090 "Zhu's Despair" can be finished, and six spawns far below the map are removed
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 65_zhus_despair_revert.sql
--
-- Why: Ken-Ken's Mask calls the Quintessence of Despair (58360) out of Yi-Mo Longbrow (58410). It came as a friendly creature
-- without a script, so nobody could fight it and the quest never got its second goal. The quest blocks 30133 and 30178.
-- Now it is hostile, its death gives the goal to the players who fought it, and Yi-Mo leaves the well.
-- The two spells of the original script are not in our Spell.dbc, so the goal is given without them.

UPDATE `creature_template` SET `faction` = 14, `AIName` = 'SmartAI' WHERE `entry` = 58360;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 58360 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(58360, 0, 0, 1, 6, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 58410, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Quintessence of Despair - On Death - Quest Credit Yi-Mo Longbrow (30090)'),
(58360, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 45, 1, 1, 0, 0, 0, 0, 11, 58410, 40, 0, 0, 0, 0, 0, 0, 'Quintessence of Despair - Linked - Set Data 1 1 (Yi-Mo Longbrow)');

-- Five creatures and one fishing pool stand between 2000 yards and a number without meaning below the ground (already so in the source).
DELETE FROM `creature` WHERE `id` = 40217 AND `guid` IN (4405704, 4411897);
DELETE FROM `creature` WHERE `id` = 62277 AND `guid` IN (4400075, 4401561, 4403820);
DELETE FROM `gameobject` WHERE `id` = 212177 AND `guid` = 4400014;
