-- DarkChaos: Uldum - revert of 24_coin_bags.sql (both bags had no money, read from acore_world on 2026-12-14).
-- Needs a worldserver restart.

UPDATE `item_template` SET `minMoneyLoot` = 0, `maxMoneyLoot` = 0 WHERE `entry` IN (64491, 68598);
