-- Reverts 2026_12_17_00_dc_cosmetic_broken_wings_remove.sql: WrathWings 125/126 back on the Skeletal Outfitter
-- and in the Toy Box, with the rows as they were on 2026-12-17.

DELETE FROM `npc_vendor` WHERE `entry` = 3461022 AND `item` IN (430416, 430417);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(3461022, 411, 430416, 0, 0, 0, 0),
(3461022, 412, 430417, 0, 0, 0, 0);

DELETE FROM `dc_toy_definitions` WHERE `item_id` IN (430416, 430417);
INSERT INTO `dc_toy_definitions` (`item_id`, `name`, `category`, `source`, `cooldown`, `icon`, `rarity`, `expansion`, `flags`) VALUES
(430416, 'WrathWings 125', 'Cosmetics', '{"type":"vendor","npc":"Skeletal Outfitter","npcEntry":3461022,"itemId":430416,"text":"Ascension cosmetic"}', 0, 'INV_Misc_QuestionMark', 5, 2, 0),
(430417, 'WrathWings 126', 'Cosmetics', '{"type":"vendor","npc":"Skeletal Outfitter","npcEntry":3461022,"itemId":430417,"text":"Ascension cosmetic"}', 0, 'INV_Misc_QuestionMark', 5, 2, 0);
