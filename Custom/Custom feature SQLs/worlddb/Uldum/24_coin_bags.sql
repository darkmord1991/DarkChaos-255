-- DarkChaos: Uldum (map 752) fix 24 - the two coin bags that opened empty, 2026-12-14
--
-- Both are money-only items, but neither cata_world nor nelt_world carries their money, so they opened with nothing
-- and Errors.log logged "loot id #... used but it doesn't have records" each time (43 in the night of 2026-12-13/14).
-- The core rolls an item's minMoneyLoot..maxMoneyLoot when it is opened and then skips that error, so no
-- item_loot_template rows are needed (like A Bulging Coin Purse 10456).
--
-- Item money is multiplied by Rate.Drop.Money, which is 5 on this server (worldserver.conf); the values below are
-- before that rate. If the rate changes, so do the payouts.
--
--   64491 Royal Reward            choice reward of 28112 Escape From the Lost City (or the Ramkahen Badge of Valor).
--                                 Its tooltip reads "200 gold. Your cut of the reward for freeing Prince Nadun.":
--                                 400,000 copper x 5 = exactly 200 gold. Uldum quest gold is Cata's unchanged.
--   68598 Very Fat Sack of Coins  12.5% drop of Sultan Oogah (45205, one spawn, 5 min respawn). Its Cata amount is
--                                 not in any source here. Set to 5-15 gold (25-75 gold paid), Fat Sack of Coins'
--                                 1:3 spread at 3-6x the gold of a level-160 mob (1.6-2.8 gold before the rate).
--
-- Needs a worldserver restart (item templates load at startup). Re-runnable. Re-apply after a regenerated
-- 03_items.sql. Revert: 24_coin_bags_revert.sql.

UPDATE `item_template` SET `minMoneyLoot` = 400000, `maxMoneyLoot` = 400000 WHERE `entry` = 64491;
UPDATE `item_template` SET `minMoneyLoot` = 50000, `maxMoneyLoot` = 150000 WHERE `entry` = 68598;
