-- The Bastion of Twilight (map 671): undo 17_t11_ref_mincount.sql (MinCount back to 1, as the old 15_ wrote it).

UPDATE `creature_loot_template` SET `MinCount` = 1
WHERE (`Entry`, `Item`) IN ((46211, 462101), (50131, 433242), (50133, 433243)) AND `Reference` = `Item`;
