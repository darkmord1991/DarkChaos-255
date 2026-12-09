-- DarkChaos professions, phase 5.4 follow-up: removes the 64 skinning loot entries no creature uses any more
--
-- Phase 5.4 (rev_1796410922034283500.sql) pointed the skinnable 751 beasts of levels 130-160 at the band
-- entries 360004-360007 and kept their old entries (the creature's own id) for its revert. Since then the
-- worldserver logs each of them at every start ("skinning_loot_template Entry N isn't creature skinning id ...
-- useless"). This deletes those 64 entries (200 rows of 17 items), but only an entry no
-- creature_template.skinloot points at, so it changes nothing after the phase 5.4 revert.
-- professions_phase5_gathering_revert_1796410922034283900.sql puts the rows back before it re-points the beasts.
-- Re-running gives the same result. Undo: professions_phase5_skinloot_cleanup_revert_1796410922034283920.sql.
-- Apply to acore_world after rev_1796410922034283500.sql, then restart the worldserver (or
-- .reload skinning_loot_template).

DELETE FROM `skinning_loot_template` WHERE `Entry` IN (830332, 3601815, 3601817, 3608596, 3608597, 3608598, 3608600,
    3608601, 3608602, 3610667, 3611710, 3611885, 3611896, 3611897, 3616117, 4101513, 4101547, 4101548, 4101549,
    4101553, 4101554, 4101765, 4101766, 4101778, 4101797, 4102173, 4102248, 4102250, 4102251, 4102356, 4102385,
    4102408, 4102452, 4102473, 4102474, 4102505, 4102559, 4102560, 4102561, 4102565, 4102657, 4102658, 4102659,
    4102680, 4102681, 4102923, 4102924, 4102925, 4102926, 4105185, 4106033, 4107977, 4108211, 4108213, 4108276,
    4110136, 4110356, 4110357, 4112123, 4112124, 4112431, 4114222, 4114223, 4114280) AND `Entry` NOT IN (SELECT
    `skinloot` FROM `creature_template`);
