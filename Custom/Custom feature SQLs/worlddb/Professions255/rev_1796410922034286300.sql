-- DarkChaos professions: Corwin Threadwell (360004, the Tailoring pattern vendor of the Jade Forest trainer ring)
-- sells the two phase 4.2b spellthread patterns again.
-- Phase 4.2b (rev_1796410922034272200.sql) put them in his slots 2 and 3. A later re-run of phase 4.2
-- (rev_1796410922034272100.sql, which clears all of his goods first) took them off again, and phase 4.4a
-- (rev_1796410922034285100.sql) then used slots 2-6. No trainer teaches these two recipes, so since then nobody
-- could learn Powerful Enchanted Spellthread (75309) or Powerful Ghostly Spellthread (75310).
-- Apply after rev_1796410922034285100.sql. Re-running rev_1796410922034272100.sql takes them off again, together
-- with the 4.4a patterns. Revert: professions_corwin_patterns_revert_1796410922034286960.sql.
DELETE FROM `npc_vendor` WHERE `entry` = 360004 AND `item` IN (54599, 54600);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360004, 7, 54599, 0, 0, 0, 0),
(360004, 8, 54600, 0, 0, 0, 0);
