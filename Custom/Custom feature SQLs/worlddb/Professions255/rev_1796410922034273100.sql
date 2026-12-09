-- DarkChaos professions, phase 2 follow-up: removes the 127 skinning loot entries no creature uses any more
--
-- Phase 2 (rev_1796410922034266500.sql) pointed the skinnable 750/751/861 beasts at the band entries
-- 360000-360003 and kept their old entries (the creature's own id) for its revert. Since then the worldserver
-- logs each of them at every start ("skinning_loot_template Entry N isn't creature skinning id ... useless").
-- This deletes those 127 entries (476 rows of 21 items: Classic leathers, hides and scales, 4 rows of
-- Savage Leather), but only an entry no creature_template.skinloot points at, so it changes nothing after the
-- phase 2 revert.
-- professions_phase2_revert_1796410922034266900.sql puts the rows back before it re-points the beasts.
-- Re-running gives the same result. Undo: professions_phase2_skinloot_cleanup_revert_1796410922034279900.sql.
-- Apply to acore_world, then restart the worldserver (or .reload skinning_loot_template).

DELETE FROM `skinning_loot_template` WHERE `Entry` IN (3603721, 3603774, 3603809, 3603810, 3603815, 3603816,
    3603817, 3603818, 3603823, 3603824, 3603825, 3603888, 3603915, 3605314, 3606352, 3606375, 3606377, 3606648,
    3607430, 3607432, 3607433, 3607434, 3607446, 3607458, 3607459, 3607460, 3608660, 3608761, 3608764, 3610619,
    3610737, 3612037, 3612123, 3612474, 3612475, 3612476, 3612498, 3612676, 3612677, 3612678, 3612723, 3613896,
    3652648, 3652981, 3653240, 3653656, 3702071, 3702165, 3702172, 3702175, 3702237, 3702321, 3703792, 3703809,
    3703816, 3703825, 3707125, 3707126, 3707430, 3707431, 3707432, 3707433, 3707434, 3707435, 3707436, 3707437,
    3707443, 3707444, 3707445, 3707446, 3707447, 3707448, 3707449, 3707457, 3707458, 3707459, 3707460, 3708956,
    3708957, 3708958, 3708959, 3708960, 3708961, 3710147, 3710196, 3710197, 3710200, 3710202, 3710659, 3710660,
    3710661, 3710662, 3710663, 3710664, 3710806, 3710807, 3712474, 3712475, 3712476, 3712498, 3714887, 3732997,
    3733009, 3733127, 3733311, 3733903, 3733905, 3733978, 3734302, 3734318, 3734350, 3734351, 3734417, 3747687,
    3748455, 3748456, 3748765, 3748918, 3749161, 3749235, 3749347, 3749565, 3750313, 3750320, 3800001, 3800003,
    3800010) AND `Entry` NOT IN (SELECT `skinloot` FROM `creature_template`);
