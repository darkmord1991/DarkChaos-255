-- DarkChaos professions, phase 4: Deepsea Scale from skinning (levels 100-135)
--
-- Three phase 4.2 Leatherworking recipes need Deepsea Scale 52982 (Hardened Scale Cloak 78405 x8, Tsunami Shoulders
-- 78415 x20, Tsunami Chestguard 78423 x60), but no loot table, vendor or quest gave it: the phase 2 skinning bands
-- never had it, and maps 750/861 have only two scaled sea beasts (both level 90-92). Here it is an extra roll on the
-- skinning loot of the two bands those recipes belong to, beside the band's leather (group 0, independent, like the
-- Rimefur Pelt rows), so the leather yield is unchanged:
--   360001 (beasts 100-114) and 360002 (115-135): 25%, 1-3 scales = 0.5 per corpse on average (about 16 corpses for
--   the cloak, 40 for the shoulders, 120 for the chestguard)
-- Re-running the phase 2 drops file (rev_1796410922034266500.sql) rewrites these loot entries and drops the rows:
-- re-run this file after it. Checked by tools/professions/check_professions.py ("reagents of recipes above 450
-- can be obtained"). Re-running gives the same result. Undo: professions_phase4_deepsea_revert_1796410922034275900.sql.
-- Apply to acore_world, then restart the worldserver (or .reload skinning_loot_template).

DELETE FROM `skinning_loot_template` WHERE `Item` = 52982 AND `Entry` IN (360001, 360002);
INSERT INTO `skinning_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(360001, 52982, 0, 25.0, 0, 1, 0, 1, 3, 'Deepsea Scale'),
(360002, 52982, 0, 25.0, 0, 1, 0, 1, 3, 'Deepsea Scale');
