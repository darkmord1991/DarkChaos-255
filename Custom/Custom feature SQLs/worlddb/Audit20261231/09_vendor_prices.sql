-- Vendors sold 52 goods for nothing, or for less than they buy them back: endless gold (a Crusader Orb cost nothing and sold for 6 gold).
-- Now they cost what Blizzard asks everywhere: four times the price the vendor pays. The goods stay in the shops, their selling price stays.
-- Works from the next restart of the server.
-- Light Leather
UPDATE `item_template` SET `BuyPrice` = 60 WHERE `entry` = 2318 AND `BuyPrice` = 0;
-- Boar Ribs
UPDATE `item_template` SET `BuyPrice` = 300 WHERE `entry` = 2677 AND `BuyPrice` = 60;
-- Feathered Arrow
UPDATE `item_template` SET `BuyPrice` = 6400 WHERE `entry` = 3464 AND `BuyPrice` = 35;
-- Exploding Shot
UPDATE `item_template` SET `BuyPrice` = 7200 WHERE `entry` = 3465 AND `BuyPrice` = 36;
-- Flash Pellet
UPDATE `item_template` SET `BuyPrice` = 9600 WHERE `entry` = 4960 AND `BuyPrice` = 50;
-- Smooth Pebble
UPDATE `item_template` SET `BuyPrice` = 3200 WHERE `entry` = 5568 AND `BuyPrice` = 16;
-- Precision Arrow
UPDATE `item_template` SET `BuyPrice` = 2400 WHERE `entry` = 9399 AND `BuyPrice` = 15;
-- Rockshard Pellets
UPDATE `item_template` SET `BuyPrice` = 4000 WHERE `entry` = 11630 AND `BuyPrice` = 20;
-- Doomshot
UPDATE `item_template` SET `BuyPrice` = 49600 WHERE `entry` = 12654 AND `BuyPrice` = 250;
-- Miniature Cannon Balls
UPDATE `item_template` SET `BuyPrice` = 5600 WHERE `entry` = 13377 AND `BuyPrice` = 30;
-- Shiny Fish Scales
UPDATE `item_template` SET `BuyPrice` = 28 WHERE `entry` = 17057 AND `BuyPrice` = 0;
-- Fish Oil
UPDATE `item_template` SET `BuyPrice` = 28 WHERE `entry` = 17058 AND `BuyPrice` = 0;
-- Turtle Egg (Loggerhead)
UPDATE `item_template` SET `BuyPrice` = 4000 WHERE `entry` = 18964 AND `BuyPrice` = 0;
-- Baby Shark
UPDATE `item_template` SET `BuyPrice` = 6000 WHERE `entry` = 21168 AND `BuyPrice` = 0;
-- Crystal Infused Leather
UPDATE `item_template` SET `BuyPrice` = 5000 WHERE `entry` = 25699 AND `BuyPrice` = 0;
-- Fel Scales
UPDATE `item_template` SET `BuyPrice` = 5000 WHERE `entry` = 25700 AND `BuyPrice` = 0;
-- Cobra Scales
UPDATE `item_template` SET `BuyPrice` = 5000 WHERE `entry` = 29539 AND `BuyPrice` = 0;
-- Wind Scales
UPDATE `item_template` SET `BuyPrice` = 5000 WHERE `entry` = 29547 AND `BuyPrice` = 0;
-- Nether Dragonscales
UPDATE `item_template` SET `BuyPrice` = 8000 WHERE `entry` = 29548 AND `BuyPrice` = 0;
-- The Macho Gnomes Arrow
UPDATE `item_template` SET `BuyPrice` = 16000 WHERE `entry` = 32760 AND `BuyPrice` = 100;
-- Ogrila Tabard
UPDATE `item_template` SET `BuyPrice` = 9200 WHERE `entry` = 32828 AND `BuyPrice` = 0;
-- Massacre Sword
UPDATE `item_template` SET `BuyPrice` = 255872 WHERE `entry` = 34661 AND `BuyPrice` = 0;
-- Azurite Bar
UPDATE `item_template` SET `BuyPrice` = 12000 WHERE `entry` = 36914 AND `BuyPrice` = 0;
-- Froststeel Bar
UPDATE `item_template` SET `BuyPrice` = 10000 WHERE `entry` = 36915 AND `BuyPrice` = 0;
-- Silver Ink
UPDATE `item_template` SET `BuyPrice` = 48 WHERE `entry` = 37100 AND `BuyPrice` = 0;
-- Ivory Ink
UPDATE `item_template` SET `BuyPrice` = 48 WHERE `entry` = 37101 AND `BuyPrice` = 0;
-- Hardened Saronite Bar
UPDATE `item_template` SET `BuyPrice` = 12000 WHERE `entry` = 37706 AND `BuyPrice` = 0;
-- Nerubian Chitin
UPDATE `item_template` SET `BuyPrice` = 4400 WHERE `entry` = 38558 AND `BuyPrice` = 0;
-- Moonglow Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 39469 AND `BuyPrice` = 0;
-- Recipe: Kungaloosh
UPDATE `item_template` SET `BuyPrice` = 5000 WHERE `entry` = 39644 AND `BuyPrice` = 0;
-- Recipe: Succulent Orca Stew
UPDATE `item_template` SET `BuyPrice` = 1600 WHERE `entry` = 39692 AND `BuyPrice` = 0;
-- Midnight Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 39774 AND `BuyPrice` = 0;
-- Cobalt Rod
UPDATE `item_template` SET `BuyPrice` = 46000 WHERE `entry` = 41741 AND `BuyPrice` = 0;
-- Frozen Orb
UPDATE `item_template` SET `BuyPrice` = 200000 WHERE `entry` = 43102 AND `BuyPrice` = 0;
-- Lions Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 43116 AND `BuyPrice` = 0;
-- Jadefire Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 43118 AND `BuyPrice` = 0;
-- Celestial Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 43120 AND `BuyPrice` = 0;
-- Shimmering Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 43122 AND `BuyPrice` = 0;
-- Ethereal Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 43124 AND `BuyPrice` = 0;
-- Snowfall Ink
UPDATE `item_template` SET `BuyPrice` = 2000 WHERE `entry` = 43127 AND `BuyPrice` = 0;
-- Schematic: Cluster Launcher
UPDATE `item_template` SET `BuyPrice` = 16000 WHERE `entry` = 44918 AND `BuyPrice` = 0;
-- Schematic: Firework Launcher
UPDATE `item_template` SET `BuyPrice` = 3500 WHERE `entry` = 44919 AND `BuyPrice` = 0;
-- Runed Orb
UPDATE `item_template` SET `BuyPrice` = 200000 WHERE `entry` = 45087 AND `BuyPrice` = 0;
-- XS-001 Constructor Bot
UPDATE `item_template` SET `BuyPrice` = 6000 WHERE `entry` = 45942 AND `BuyPrice` = 0;
-- Crusader Orb
UPDATE `item_template` SET `BuyPrice` = 240000 WHERE `entry` = 47556 AND `BuyPrice` = 0;
-- Black Pepper
UPDATE `item_template` SET `BuyPrice` = 10000 WHERE `entry` = 74661 AND `BuyPrice` = 2500;
-- Rice Flour
UPDATE `item_template` SET `BuyPrice` = 10000 WHERE `entry` = 74662 AND `BuyPrice` = 2500;
-- Ginseng
UPDATE `item_template` SET `BuyPrice` = 35000 WHERE `entry` = 74845 AND `BuyPrice` = 2500;
-- Rice
UPDATE `item_template` SET `BuyPrice` = 14000 WHERE `entry` = 74851 AND `BuyPrice` = 2500;
-- Yak Milk
UPDATE `item_template` SET `BuyPrice` = 16000 WHERE `entry` = 74852 AND `BuyPrice` = 2500;
-- 100 Year Soy Sauce
UPDATE `item_template` SET `BuyPrice` = 10000 WHERE `entry` = 74853 AND `BuyPrice` = 2500;
-- Silkworm Pupa
UPDATE `item_template` SET `BuyPrice` = 17000 WHERE `entry` = 85584 AND `BuyPrice` = 2500;
