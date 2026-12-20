-- Grim Batol (map 670): undo 11_quests.sql
-- Removes the three quests, their texts and givers, the two items, the missive drop and the two credit entries,
-- and clears the KillCredit1 the file set (only where it still holds the file's value). The Item.dbc rows of
-- 66927 / 66943 stay (a DBC row without an item_template row is harmless). Rewards 66933-66938: undo
-- 11_quest_reward_items.sql with 11_quest_reward_items_revert.sql.
-- =====================================================================

DELETE FROM `creature_queststarter` WHERE `quest` IN (28852, 28853, 28854);
DELETE FROM `creature_questender` WHERE `quest` IN (28852, 28853, 28854);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28852, 28853, 28854);
DELETE FROM `quest_request_items` WHERE `ID` IN (28852, 28853, 28854);
DELETE FROM `quest_details` WHERE `ID` IN (28852, 28853, 28854);
DELETE FROM `quest_template` WHERE `ID` IN (28852, 28853, 28854);

DELETE FROM `creature_loot_template` WHERE `Entry` IN (40319, 48784) AND `Item` = 66927;
DELETE FROM `item_template` WHERE `entry` IN (66927, 66943);

UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` IN (39450, 48509) AND `KillCredit1` = 51182;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `KillCredit1` = 51184 AND `entry` IN (
40167, 48695, 40448, 48667, 39956, 48666, 39890, 48595, 39962, 48597, 40268, 48744, 41073, 48611, 40306, 48610,
40270, 48750, 39870, 48748, 39954, 48669, 39873, 48754, 40273, 48753, 40272, 48751, 39414, 48676, 39415, 48677);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (51182, 51184);
DELETE FROM `creature_template` WHERE `entry` IN (51182, 51184);

UPDATE `version` SET `cache_id` = `cache_id` + 1;
