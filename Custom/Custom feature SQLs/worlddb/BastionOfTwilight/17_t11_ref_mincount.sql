-- The Bastion of Twilight (map 671): MinCount = MaxCount on the three 25-man T11 reference rows of 15_. Re-runnable.
--
-- 15_raid_band_loot.sql rolled refs 462101 (Halfus 25H), 433242 (Cho'gall 25N) and 433243 (Cho'gall 25H) three times
-- with MinCount 1 / MaxCount 3. A reference rolls MaxCount times either way (LootMgr ignores MinCount there), so the
-- loot was right, but the worldserver logged "minCount != maxCount" for each at every start. 15_ and its generator
-- now write 3 / 3; this sets it on a database where the old 15_ is applied.
-- Revert: 17_t11_ref_mincount_revert.sql.

UPDATE `creature_loot_template` SET `MinCount` = `MaxCount`
WHERE (`Entry`, `Item`) IN ((46211, 462101), (50131, 433242), (50133, 433243)) AND `Reference` = `Item`;
