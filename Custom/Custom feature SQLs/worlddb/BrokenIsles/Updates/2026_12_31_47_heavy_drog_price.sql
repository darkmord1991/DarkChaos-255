-- Heavy Drog (Broken Isles, sold by Sakrul the Brewbrul and Heavy Brewbrul) sells for 2 gold 50 instead of 10 gold (world database, one item).
--
-- It cost 10 gold and sold for 10 gold, so a character with a reputation discount earned up to 2 gold on each one. The usual rule is purchase
-- price = four times the selling price. The other 51 goods with this fault are in worlddb/Audit20261231/09_vendor_prices.sql.
-- A rerun of Zones/Highmountain/03_items.sql or Zones/Suramar/03_items.sql brings the old price back: run this file again then.
-- Active after the next start of the server. Undo: 2026_12_31_47_heavy_drog_price_undo.sql

UPDATE `item_template` SET `SellPrice` = 25000 WHERE `entry` = 133985;
