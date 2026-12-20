-- DarkChaos: quest and error-log fixes from the 2026-12-20 log check
--
-- Source: minipc Server.log / Errors.log 12-19 18:00 .. 12-20 16:52 CET, playerbots_quest_stats.json of the
-- 14:35 CET run, and acore_chars quest status (held vs ever rewarded), compared with Project Neltharion (4.3.4).
-- Needs a worldserver restart (creature and gameobject templates, SmartAI and conditions load at startup).
-- Re-runnable. Revert: 01_log_check_fixes.revert.sql (run it alone).
--
-- 28213 Hazzard Disposal and 26411 Apply and Flash Dry are no longer here: the owner chose the original mechanics,
-- so 02_cata_spell_ports.sql ports Kitty's Eartag (89297) and the Explosive Bonding Compound (80413/80417) instead of
-- the workarounds this file first carried (Winna attackable from the start, a walk-up credit on Flint).

-- 27744 Rune Ruination (map 753): the three Twilight Runes 206312-206314 cast spell 86947 on use, which this
--    Spell.dbc lacks (138 "unknown spell id 86947" errors since 12-19 18:00 CET). The credit comes from the use
--    itself (16 rewarded), so the spell goes and the error with it.
UPDATE `gameobject_template` SET `Data10` = 0 WHERE `entry` IN (206312, 206313, 206314) AND `Data10` = 86947;

-- Twisted Reflection of Narain 44722 (map 752): aggro row 2 links to row 12, which is an aggro row of its own (event 4,
--    not 61), so every pull logs "Link Event 12 found but has wrong type". Row 12 still fires on aggro by itself.
UPDATE `smart_scripts` SET `link` = 0 WHERE `entryorguid` = 44722 AND `source_type` = 0 AND `id` = 2 AND `link` = 12;
