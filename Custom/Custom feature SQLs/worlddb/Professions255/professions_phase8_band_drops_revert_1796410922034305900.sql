-- DarkChaos professions phase 8.3b: undo (generated with rev_1796410922034305100.sql)
-- Apply to acore_world.
-- Remove the zones' attachments first (skinloot 360079, rows with Reference 360080-360089, fishing holes with Data1
-- 360090): after this file they would point at nothing.
-- At generation: creature_template 0, reference rows 0, fishing holes 0.
DELETE FROM `skinning_loot_template` WHERE `Entry` = 360079;
DELETE FROM `reference_loot_template` WHERE `Entry` IN (360080, 360081, 360082, 360083, 360084, 360085, 360086, 360087, 360088, 360089);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360090;
