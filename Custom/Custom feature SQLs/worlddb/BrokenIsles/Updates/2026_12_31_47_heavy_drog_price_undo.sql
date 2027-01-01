-- Undo of 2026_12_31_47_heavy_drog_price.sql (world database): the price as it was on 12-31, 17:22 CET.

UPDATE `item_template` SET `SellPrice` = 100000 WHERE `entry` = 133985;
