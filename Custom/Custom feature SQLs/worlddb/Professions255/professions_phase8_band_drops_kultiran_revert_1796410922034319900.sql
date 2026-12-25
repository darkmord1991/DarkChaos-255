-- DarkChaos professions phase 8.3b: undo (generated with rev_1796410922034319100.sql)
-- Apply to acore_world.
-- Remove the zones' attachments first (skinloot 360135, rows with Reference 360136-360147): after this file
-- they would point at nothing.
-- At generation: creature_template 0, reference rows 0.
DELETE FROM `skinning_loot_template` WHERE `Entry` = 360135;
DELETE FROM `reference_loot_template` WHERE `Entry` BETWEEN 360136 AND 360147;
