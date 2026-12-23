-- Pandaria, patch 5.1 landfall: takes back 11_items.sql

DELETE FROM `item_template` WHERE `entry` IN (91902,93009,93026,93180,93187);
