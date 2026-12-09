-- DarkChaos professions phase 7: the crafting orders board (acore_chars).
--
-- An open order and what its requester deposited (Professions/dc_professions_orders.cpp). The worldserver loads both
-- at startup, is their only writer, and gives the ids. A deposit is a count per item, not an item instance: a refund
-- (cancelled or expired order) mails the reagents anew with the tip; a filled order's product goes to the requester
-- and its tip to the crafter by mail. Every change to an order is written in one transaction with the bag, gold and
-- mail rows it moves, so an order and its deposit are never half there.
-- A deleted character's orders are deleted with it.
-- Without these tables the worldserver logs one error at startup and the board stays closed.
--
-- Also an index for the weekly "orders filled" board on dc_character_profession_week (rev_1796410922034285710.sql
-- made its `orders` column).

CREATE TABLE IF NOT EXISTS `dc_profession_order` (
  `id` INT UNSIGNED NOT NULL COMMENT 'given by the worldserver',
  `requester` INT UNSIGNED NOT NULL COMMENT 'characters.guid of the player who posted it',
  `spell` INT UNSIGNED NOT NULL COMMENT 'the recipe',
  `tip` INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'copper, for the crafter who fills it',
  `created` INT UNSIGNED NOT NULL COMMENT 'Unix time posted',
  `expires` INT UNSIGNED NOT NULL COMMENT 'Unix time it goes back to the requester',
  PRIMARY KEY (`id`),
  KEY `idx_requester` (`requester`),
  KEY `idx_expires` (`expires`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DC professions: open crafting orders';

CREATE TABLE IF NOT EXISTS `dc_profession_order_reagent` (
  `order_id` INT UNSIGNED NOT NULL COMMENT 'dc_profession_order.id',
  `item` INT UNSIGNED NOT NULL COMMENT 'item_template.entry',
  `count` INT UNSIGNED NOT NULL COMMENT 'how many the requester deposited',
  PRIMARY KEY (`order_id`, `item`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DC professions: crafting order deposits';

SET @dc_idx_exists := (SELECT 1 FROM `information_schema`.`STATISTICS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_character_profession_week' AND `INDEX_NAME` = 'idx_week_orders' LIMIT 1);
SET @dc_sql := IF(@dc_idx_exists IS NULL, 'ALTER TABLE `dc_character_profession_week` ADD KEY `idx_week_orders` (`week_start`, `orders`)', 'DO 0');
PREPARE dc_stmt FROM @dc_sql;
EXECUTE dc_stmt;
DEALLOCATE PREPARE dc_stmt;
