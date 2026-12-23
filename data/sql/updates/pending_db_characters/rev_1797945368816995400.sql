-- DB update for acore_chars: old rows and unused indexes
-- Run it with the worldserver stopped. A second run changes nothing.
--
-- 1. Rows of random bots (accounts RNDBOT%) that nothing reads. The server no longer writes them:
--    dc_transmog_collection (1,416,560 of 1,421,498), dc_item_upgrade_log (546,572 of 546,854),
--    dc_heirloom_upgrade_log (109,169 of 109,255).
-- 2. Upgrades of items that no longer exist: dc_item_upgrades (355,650 of 366,172),
--    dc_heirloom_upgrades (29,711 of 31,816). The server now does the same at each start.
-- 3. Rows of deleted characters (1,669). A new character can get the guid of a deleted one and would
--    inherit them. The server now removes them together with the character.
-- 4. Indexes that repeat another index, or whose column has one or two different values.
--
-- Counts are from 2026-12-22.

-- ---------------------------------------------------------------------------------------------------------------
-- 1. Rows of random bots
-- ---------------------------------------------------------------------------------------------------------------
DELETE `t` FROM `dc_transmog_collection` `t`
  JOIN `acore_logon`.`account` `a` ON `a`.`id` = `t`.`account_id`
  WHERE `a`.`username` LIKE 'RNDBOT%';

DELETE `l` FROM `dc_item_upgrade_log` `l`
  JOIN `characters` `c` ON `c`.`guid` = `l`.`player_guid`
  JOIN `acore_logon`.`account` `a` ON `a`.`id` = `c`.`account`
  WHERE `a`.`username` LIKE 'RNDBOT%';

DELETE `l` FROM `dc_heirloom_upgrade_log` `l`
  JOIN `characters` `c` ON `c`.`guid` = `l`.`player_guid`
  JOIN `acore_logon`.`account` `a` ON `a`.`id` = `c`.`account`
  WHERE `a`.`username` LIKE 'RNDBOT%';

-- ---------------------------------------------------------------------------------------------------------------
-- 2. Upgrades of items that no longer exist
-- ---------------------------------------------------------------------------------------------------------------
DELETE `u` FROM `dc_item_upgrades` `u`
  LEFT JOIN `item_instance` `i` ON `i`.`guid` = `u`.`item_guid`
  WHERE `i`.`guid` IS NULL;

DELETE `u` FROM `dc_heirloom_upgrades` `u`
  LEFT JOIN `item_instance` `i` ON `i`.`guid` = `u`.`item_guid`
  WHERE `i`.`guid` IS NULL;

DELETE `u` FROM `dc_item_random_enchant_rerolls` `u`
  LEFT JOIN `item_instance` `i` ON `i`.`guid` = `u`.`item_guid`
  WHERE `i`.`guid` IS NULL;

-- ---------------------------------------------------------------------------------------------------------------
-- 3. Rows of deleted characters
-- ---------------------------------------------------------------------------------------------------------------
DELETE `x` FROM `dc_character_challenge_modes` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_prestige` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_prestige_talents` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_prestige_challenges` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_prestige_challenge_rewards` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_dungeon_progress` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_dungeon_quests_completed` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_dungeon_statistics` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_difficulty_completions` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_first_craft` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_profession_week` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_seasonal_stats` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_seasonal_chests` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_season_data` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_artifact_discoveries` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_artifact_mastery` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_weekly_cap_snapshot` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_keystones` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_mythic_weekly_best` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_mplus_scores` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`character_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_mplus_runs` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`character_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_weekly_vault` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`character_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_vault_reward_pool` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`character_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_vault_pvp_wins` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`character_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_vault_raid_kills` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`character_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_spectator_settings` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_hlbg_player_stats` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_duel_statistics` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_group_finder_listings` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`leader_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_group_finder_scheduled_events` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`leader_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_group_finder_applications` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_group_finder_event_signups` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_group_finder_rewards` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_transmog` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_enchant_visual` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_character_shapeshift_form` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_qos_settings` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_welcome` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_player_seen_features` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_aoeloot_preferences` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_aoeloot_detailed_stats` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_aoeloot_accumulated` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`player_guid` WHERE `c`.`guid` IS NULL;
DELETE `x` FROM `dc_account_social_friends` `x` LEFT JOIN `characters` `c` ON `c`.`guid` = `x`.`friend_guid` WHERE `c`.`guid` IS NULL;

-- ---------------------------------------------------------------------------------------------------------------
-- 4. Indexes
-- ---------------------------------------------------------------------------------------------------------------
-- dc_item_upgrade_log: both are the start of idx_dc_item_upgrade_log_player_timestamp, which also serves the foreign key
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrade_log' AND `INDEX_NAME` = 'idx_player') AND EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrade_log' AND `INDEX_NAME` = 'idx_dc_item_upgrade_log_player_timestamp'), 'ALTER TABLE `dc_item_upgrade_log` DROP INDEX `idx_player`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrade_log' AND `INDEX_NAME` = 'idx_player_timestamp') AND EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrade_log' AND `INDEX_NAME` = 'idx_dc_item_upgrade_log_player_timestamp'), 'ALTER TABLE `dc_item_upgrade_log` DROP INDEX `idx_player_timestamp`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- dc_item_upgrades: same as the unique index item_guid
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrades' AND `INDEX_NAME` = 'k_item_guid') AND EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrades' AND `INDEX_NAME` = 'item_guid'), 'ALTER TABLE `dc_item_upgrades` DROP INDEX `k_item_guid`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- dc_item_upgrades: same as idx_tier
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrades' AND `INDEX_NAME` = 'k_tier') AND EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_item_upgrades' AND `INDEX_NAME` = 'idx_tier'), 'ALTER TABLE `dc_item_upgrades` DROP INDEX `k_tier`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- dc_token_transaction_log: one value in the whole table
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_token_transaction_log' AND `INDEX_NAME` = 'idx_transaction_type'), 'ALTER TABLE `dc_token_transaction_log` DROP INDEX `idx_transaction_type`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- dc_transmog_collection: no query uses it
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_transmog_collection' AND `INDEX_NAME` = 'idx_obtained_by'), 'ALTER TABLE `dc_transmog_collection` DROP INDEX `idx_obtained_by`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- dc_reward_transactions: one and two values
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_reward_transactions' AND `INDEX_NAME` = 'idx_season_id'), 'ALTER TABLE `dc_reward_transactions` DROP INDEX `idx_season_id`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;
SET @ddl := IF(EXISTS (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_reward_transactions' AND `INDEX_NAME` = 'idx_transaction_type'), 'ALTER TABLE `dc_reward_transactions` DROP INDEX `idx_transaction_type`', 'DO 0');
PREPARE `stmt` FROM @ddl;
EXECUTE `stmt`;
DEALLOCATE PREPARE `stmt`;

-- ---------------------------------------------------------------------------------------------------------------
-- Give the space back to the disk
-- ---------------------------------------------------------------------------------------------------------------
OPTIMIZE TABLE `dc_transmog_collection`, `dc_item_upgrade_log`, `dc_heirloom_upgrade_log`, `dc_item_upgrades`, `dc_heirloom_upgrades`;
