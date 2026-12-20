-- Grim Batol (map 670): unit_class for the two kill-credit templates of 11_quests.sql. Re-runnable.
--
-- 51182 Trogg Dweller Credit and 51184 Twilight Minion Credit were inserted without unit_class, so it stayed 0 and
-- the worldserver logged "invalid unit_class (0)" at every start (it falls back to 1 by itself). 11_quests.sql now
-- inserts 1; this sets it on a database where the old 11_ is applied.
-- Revert: 13_kill_credit_unit_class_revert.sql.

UPDATE `creature_template` SET `unit_class` = 1 WHERE `entry` IN (51182, 51184);
