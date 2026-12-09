-- Deepholm: SmartAI cleanup for the first version of rev_1796500000000000002 (startup errors after 21:41 UTC 12-05)
--
-- The regenerated rev_...002 already has all of this; this file brings a database that applied the first version
-- to the same state. Apply after rev_...005.
--
-- 1. 15 rows call action lists that lost every row in the conversion (the lists need creatures this server lacks),
--    so they do nothing: Waygate Controller 205161 -> 20516100 (all need 41200), Crystalline Barrier spawns
--    -9718835..-9718852 -> 4519102/4519103, 44835 -> 4483500-4483503, spawn -9736431 -> 4467900.
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` = 205161 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 44835 AND `id` = 0 AND `action_type` = 88;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `id` = 2 AND `action_type` = 88
AND `entryorguid` IN (-9718835,-9718836,-9718837,-9718838,-9718839,-9718840,-9718841,-9718842,-9718843,-9718844,
-9718845,-9718852);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = -9736431 AND `id` = 4 AND `action_type` = 80;

-- 2. Event params this core does not read must be 0, or SmartAIMgr skips the row ("has unused event_paramN"):
--    42923 on AGGRO and 44619/44649 on RESET carried Neltharion timers.
UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 0, `event_param3` = 0, `event_param4` = 0
WHERE `source_type` = 0 AND ((`entryorguid` = 42923 AND `id` = 4 AND `event_type` = 4)
OR (`entryorguid` IN (44619,44649) AND `id` = 1 AND `event_type` = 25));

-- 3. Owners left without rows go back to the AIName they had before rev_...002 (all empty, per the generator's
--    acore_state.json snapshot), which ends "has SmartAI enabled but no SmartAI entries" for these 24 + 205161.
UPDATE `creature_template` SET `AIName` = '' WHERE `AIName` = 'SmartAI' AND `entry` IN (42467,42479,42521,42525,
42732,42926,43032,43036,43048,43181,43370,43395,43971,43981,44076,44220,44425,44667,47071,47072,49824,49865,49866,
49867);
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 205161 AND `AIName` = 'SmartGameObjectAI';
