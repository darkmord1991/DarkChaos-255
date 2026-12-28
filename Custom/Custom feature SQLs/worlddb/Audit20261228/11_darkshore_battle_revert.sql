-- Undo of 11_darkshore_battle.sql (the cache number stays raised, so that the clients ask again)
UPDATE `item_template` SET `ItemLevel` = 323, `RequiredLevel` = 89, `stat_value1` = 110, `stat_value2` = 96, `stat_value3` = 79, `stat_value4` = 58, `armor` = 654 WHERE `entry` = 52616;
UPDATE `item_template` SET `ItemLevel` = 323, `RequiredLevel` = 89, `stat_value1` = 110, `stat_value2` = 96, `stat_value3` = 79, `stat_value4` = 58, `stat_value5` = 37, `stat_value6` = 31, `armor` = 11361
    WHERE `entry` = 52655;
UPDATE `quest_template` SET `MinLevel` = 17, `QuestLevel` = 84, `RewardMoney` = 3000, `RewardItem1` = 0, `RewardAmount1` = 0, `Flags` = 134217736 WHERE `ID` = 13897;
DELETE FROM `event_scripts` WHERE `id` = 25433;
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (3734422, 3734485, 3734486)) OR (`source_type` = 9 AND `entryorguid` = 373442200);
DELETE FROM `creature_text` WHERE `CreatureID` = 3734485;
DELETE FROM `dc_quest_phase` WHERE `map` = 750 AND `phase_mask` = 256 AND `quest` IN (13897, 13900);
DELETE FROM `creature` WHERE `guid` IN (15862542, 15862543) AND `id` IN (3734422, 3734485);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 3734486;
DELETE FROM `creature_template` WHERE `entry` = 3734486;
UPDATE `creature_template` SET `minlevel` = 20, `maxlevel` = 20, `exp` = 0, `HealthModifier` = 8, `DamageModifier` = 1, `mingold` = 0, `maxgold` = 0, `flags_extra` = 0, `AIName` = '' WHERE `entry` = 3734485;
UPDATE `creature_template` SET `unit_flags` = 0, `AIName` = '' WHERE `entry` = 3734422;
UPDATE `version` SET `cache_id` = `cache_id` + 1;
