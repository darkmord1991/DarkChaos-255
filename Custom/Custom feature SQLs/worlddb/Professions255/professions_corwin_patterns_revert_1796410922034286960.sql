-- Revert of rev_1796410922034286300.sql: Corwin Threadwell (360004) no longer sells the two spellthread patterns,
-- as before the fix.
DELETE FROM `npc_vendor` WHERE `entry` = 360004 AND `item` IN (54599, 54600);
