-- DarkChaos professions phase 5 fix (found testing phase 5.4, 2026-12-06): two Pandaria materials kept the on-use
-- spell of the WotLK item they were copied from, so using one destroyed it for WotLK materials.
-- Mysterious Essence 74250 (rev_1796410922034281200.sql, copy of Greater Cosmic Essence 34055) used 44122 and gave
-- 3 Lesser Cosmic Essence; Spirit of Harmony 76061 (rev_1796410922034282100.sql, copy of Eternal Life 35625) used
-- 56043 and gave Crystallized Life. Neither has a use in MoP. gen_enhancements.Plan.clone_item no longer keeps a
-- donor's use spell, so the generators write these rows without it.
-- Apply to acore_world after rev_1796410922034281200.sql and rev_1796410922034282100.sql; re-run it after
-- re-running either of them. Re-running gives the same result. No revert: the old values were the bug.
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellppmRate_1` = 0,
    `spellcooldown_1` = -1, `spellcategory_1` = 0, `spellcategorycooldown_1` = -1
    WHERE (`entry` = 74250 AND `spellid_1` = 44122) OR (`entry` = 76061 AND `spellid_1` = 56043);
