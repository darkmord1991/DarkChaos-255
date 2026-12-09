-- DarkChaos professions phase 5 (2026-12-06): Blood Spirit at the Artisan Quartermaster for one Artisan's Token
--
-- The 18 MoP epic recipes of phase 5.3a (rev_1796410922034282100.sql: Unyielding Bloodplate, Chestguard of
-- Nemeses, Robe of Eternal Rule and the others) need 5-8 Blood Spirits (80433) each, and nothing gave them: no
-- map 751 boss suits the 130-160 band. Hesper Brightanvil (360000) sells it for one Artisan's Token
-- (ItemExtendedCost 14110), as Serpent's Eye, Chimera's Eye and the volatiles; the tokens come from the
-- profession dailies and the supply quests.
-- Apply to acore_world after rev_1796410922034281100.sql, then restart the worldserver (or .reload npc_vendor).
-- Re-running gives the same result. Undo: professions_phase5_blood_spirit_revert_1796410922034284910.sql.
-- rev_1796410922034267200.sql rebuilds the Quartermaster whole: after re-running it, re-run this file too.

DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` = 80433;
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(360000, 53, 80433, 0, 0, 14110, 0);
