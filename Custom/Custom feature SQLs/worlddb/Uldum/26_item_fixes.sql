-- DarkChaos: Uldum / Twilight Highlands item fixes, 2026-12-13 (from the 23_ / TH 21_ import sweep). The two loot
-- items drop on both maps (31 creatures); the cogwheel was sold on 753. Nothing here needs a DBC: every spell or
-- loot row named below already exists on the server.
-- Re-runnable: each statement is guarded by the old value. Revert: 26_item_fixes_revert.sql.
-- Takes effect after a worldserver restart; players may need to clear their WDB cache to see the new tooltips.

-- 1. Abyssal Clam 52340 used Cata spell 73500 "Open" (absent from our Spell.dbc), so it could not be opened. It is
--    now an openable item like Brooding Darkwater Clam 44700 (flag 0x4 = has loot, no spell), with Cata's
--    spell_loot 73500 as its item loot: Blood Shrimp 62791 at 100 %. The two rare Cata drops 52338 / 52339 have no
--    item_template here and are left out.
UPDATE `item_template` SET `Flags` = `Flags` | 4, `spellid_1` = 0 WHERE `entry` = 52340 AND `spellid_1` = 73500;
DELETE FROM `item_loot_template` WHERE `Entry` = 52340 AND `Item` = 62791;
INSERT INTO `item_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(52340, 62791, 0, 100, 0, 1, 0, 1, 1, 'Abyssal Clam - Blood Shrimp (Cata spell_loot 73500)');

-- 2. Greasy Whale Milk 59029 used Cata drink 80166 (absent), so it could not be drunk. It now uses 920005 "Drink",
--    the percent-based drink of the 80+ consumables (4 % mana per second, Category 59), the drink counterpart of
--    the ported Cata foods 80168 / 80169.
UPDATE `item_template` SET `spellid_1` = 920005 WHERE `entry` = 59029 AND `spellid_1` = 80166;

-- 3. Mystic Cogwheel 68660 names GemProperties 1854, which our GemProperties.dbc lacks (load error), and 3.3.5 has
--    no Cogwheel socket, so it can never be socketed. Frank Natale 49702 and Zim Bamzabble 50460 sold it; it is
--    removed from both vendors and its dead GemProperties cleared. (The other 8 cogwheels 59477-59496 name
--    1824-1831, also absent; they have no source, so they are left as they are.)
DELETE FROM `npc_vendor` WHERE `entry` IN (49702, 50460) AND `item` = 68660;
UPDATE `item_template` SET `GemProperties` = 0 WHERE `entry` = 68660 AND `GemProperties` = 1854;
