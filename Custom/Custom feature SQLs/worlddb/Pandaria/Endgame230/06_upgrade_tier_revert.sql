-- Undo 06_upgrade_tier.sql. Items upgraded in the new tier keep their upgrade rows; the tier's name and costs are gone then.
DELETE FROM `dc_item_upgrade_costs` WHERE `tier_id` = 6;
DELETE FROM `dc_item_upgrade_tiers` WHERE `tier_id` = 6 AND `season` = 1;
UPDATE `dc_item_upgrade_tiers` SET `max_ilvl` = 0 WHERE `tier_id` = 5 AND `season` = 1;
