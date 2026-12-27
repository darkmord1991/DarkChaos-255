-- Naxxramas 160 (map 2921): two repairs after the start of 2026-12-26, 20:21 CET. For acore_world. No build.
-- 1. The Bile Retcher (351022) had no ability: 11_level_160_trash_spells.sql left two old amounts in its row, and the server
--    skips such a row. Bile Vomit (947022) works again after this. The two gargoyles carry the same leftover, without harm.
-- 2. Three loot rows of the Sludge Belcher (351029) that nothing uses: since 15_level_160_loot.sql it shares the loot of 351022.
-- Works from the next server start, or at once for a new instance after `.reload smart_scripts`.
-- Safe to run twice. Way back: 17_leftover_values_undo.sql
UPDATE `smart_scripts` SET `action_param4` = 0, `action_param5` = 0 WHERE `entryorguid` = 351022 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11;
UPDATE `smart_scripts` SET `action_param4` = 0 WHERE `entryorguid` IN (351059, 351077) AND `source_type` = 0 AND `id` = 0 AND `action_type` = 11;
DELETE FROM `creature_loot_template` WHERE `Entry` = 351029;
