-- DarkChaos: The Stonecore (map 725) - entry levels for the 120-130 band
--
-- Rev ...020 put the dungeon's creatures at 126-128 (normal) and 130 (heroic), but entry kept Cata's levels: 82 for
-- normal and 85 for heroic and DC Mythic (rev ...013), and the dungeon finder offered it at 82-85 only. Nobody had
-- entered it by 2026-12-09. Owner's choice 2026-12-09: normal 126-130, heroic 130.
--
--   id   difficulty   min_level    max_level
--   221  normal       82 -> 126    0 (no limit)
--   222  heroic       85 -> 130    255
--   223  DC Mythic    85 -> 130    255 (as heroic)
--
-- max_level stays, so a player above 130 can still walk in through the portal. The upper bound of 130 belongs to the
-- dungeon finder, which reads it from LFGDungeons.dbc, not from this table: Custom/CSV DBC/LFGDungeons.csv rows 307
-- (MinLevel 126, MaxLevel 130, Target_Level 128, recommended 126-130) and 320 (all five 130).
-- Revert: min_level back to 82 (221) and 85 (222, 223). Apply to acore_world, then restart the worldserver.

UPDATE `dungeon_access_template` SET `min_level` = 126 WHERE `id` = 221 AND `map_id` = 725;
UPDATE `dungeon_access_template` SET `min_level` = 130 WHERE `id` IN (222,223) AND `map_id` = 725;
