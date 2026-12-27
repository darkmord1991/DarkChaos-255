-- Naxxramas 160 (map 2921): takes 17_leftover_values.sql back. For acore_world.
UPDATE `smart_scripts` SET `action_param4` = 249, `action_param5` = 26 WHERE `entryorguid` = 351022 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11;
UPDATE `smart_scripts` SET `action_param4` = 121 WHERE `entryorguid` IN (351059, 351077) AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11;
DELETE FROM `creature_loot_template` WHERE `Entry` = 351029;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(351029, 7910, 0, 0.11, 0, 1, 0, 1, 1, NULL),
(351029, 301070, 301070, 1, 0, 1, 2, 1, 1, NULL),
(351029, 304370, 304370, 0.025, 0, 1, 0, 1, 1, NULL);
