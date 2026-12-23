-- Pandaria, patch 5.1 landfall: takes back 11b_item_uses.sql

UPDATE `item_template` SET `spellid_1` = 133505 WHERE `entry` = 92019;

UPDATE `item_template` SET `spellid_1` = 0 WHERE `entry` = 92493;
