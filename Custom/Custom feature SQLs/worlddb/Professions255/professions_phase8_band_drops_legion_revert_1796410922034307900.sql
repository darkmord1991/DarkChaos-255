-- DarkChaos professions phase 8.3b: undo (generated with rev_1796410922034307100.sql)
-- Apply to acore_world.
-- Remove the zones' attachments first (skinloot 360091, rows with Reference 360092-360102, fishing holes with Data1
-- 360103): after this file they would point at nothing.
-- At generation: creature_template 0, reference rows 0, fishing holes 0.
DELETE FROM `skinning_loot_template` WHERE `Entry` = 360091;
DELETE FROM `reference_loot_template` WHERE `Entry` BETWEEN 360092 AND 360102;
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 360103;
