-- Uldum (map 752): drop the recipes that teach nothing on this server from Uldum's creature loot
-- Written by hand 2026-12-12 (the professions session found them); safe to re-run (DELETE only).
--
-- Needs 06_loot.sql applied first. These recipe items drop from the loot 06_ writes, but their taught spell is 0
-- or missing from this server's Spell.dbc, so a player who learns one gets nothing:
--   52376 Design: Fine Hessonite (teaches nothing: spell 0)
--   52377 Design: Keen Hessonite (teaches nothing: spell 0)
--   52388 Design: Zen Jasper (teaches nothing: spell 0)
--   52494 Design: Jeweler's Ruby Monocle (teaches nothing: spell 0)
--   52495 Design: Jeweler's Sapphire Monocle (teaches nothing: spell 0)
--   52496 Design: Jeweler's Amber Monocle (teaches nothing: spell 0)
--   65651 Technique: Origami Beetle (teaches spell 86646, which this server lacks)
-- 06_ was generated before the filter existed: tools/gen_uldum_import.py now leaves these items out of loot and
-- vendors, and this file removes the 345 rows the applied 06_ wrote (80 loot entries, all Uldum's own).
-- Uldum's vendors and reference loot carry none of them. The same items also drop outside Uldum (other imported
-- zones); those rows are not touched here.

DELETE FROM `creature_loot_template` WHERE `Item` IN (52376,52377,52388,52494,52495,52496,65651) AND `Entry` IN (
45190,45202,45204,45205,45302,45321,45353,45755,45859,45905,45949,46280,46281,46311,46315,46317,46340,46432,46590,
46868,46871,46979,46993,47014,47032,47190,47202,47220,47227,47283,47291,47306,47567,47690,47722,47725,47726,47727,
47729,47730,47738,47741,47742,47755,47760,47762,47801,47803,47978,47980,47981,47982,48204,48205,48267,48518,48625,
48626,48627,48629,48631,48668,49148,49156,49214,50063,51193,51217,51613,51671,51672,51673,51674,51675,51676,51712,
51713,51753,51759,51760);
