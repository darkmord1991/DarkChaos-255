-- DarkChaos wearable cosmetics: take the two broken Ascension wings off sale and out of the Toy Box (2026-12-17).
-- WrathWings 125 (item 430416, spell 380416) has no texture and WrathWings 126 (item 430417, spell 380417) has no
-- model: both files are missing from Ascension itself, so neither shows anything usable in game.
-- Removed from the Skeletal Outfitter (3461022; npc_dc_paged_collection_vendor re-pages itself when the list
-- shrinks) and from dc_toy_definitions. Item, item_dbc and spell rows stay: nobody owned either toy or held the
-- item on 2026-12-17, and an item_template row costs nothing.
-- Re-running 2026_11_30_02_dc_cosmetics_ascension.sql puts both back. Revert: *_revert.sql next to this file.

DELETE FROM `npc_vendor` WHERE `entry` = 3461022 AND `item` IN (430416, 430417);
DELETE FROM `dc_toy_definitions` WHERE `item_id` IN (430416, 430417);
