-- DarkChaos professions: fishing skill per zone on maps 750, 751 and 861
--
-- No 750/751/861 zone had a row, so every cast logged "Fishable areaId ... not properly defined" and caught
-- with any skill. A zone's value is the skill at which a cast can start to miss; at value + 95 it never
-- misses. The values follow the profession cap at the zone's first level (450 up to level 100, then 525 /
-- 600 / 675 at 100 / 120 / 140): value + 95 is about that cap, so a player with the cap of the zone's
-- level always catches something, one rank behind misses some of the time.
--   355 (no miss at 450)  Moonglade, Darkshore, Azshara, Ashenvale, Durotar, Orgrimmar, Northern Barrens, Stonetalon (80-98)
--   380 (no miss at 475)  Felwood (96-106)
--   405 (no miss at 500)  Winterspring (104-115)
--   430 (no miss at 525)  Hyjal Frontier (113-130)
--   480 (no miss at 575)  The Molten Front (124-130)
--   505 (no miss at 600)  Tirisfal Glades, Silverpine Forest, Ruins of Gilneas, Undercity (130-140)
--   530 (no miss at 625)  Hillsbrad Foothills, Arathi Highlands, Wetlands, Twilight Highlands (138-147)
--   555 (no miss at 650)  The Hinterlands, Western Plaguelands (145-153)
--   580 (no miss at 675)  Eastern Plaguelands (152-158)
-- Fishing loot exists for seven 750 zones only; the other zones get theirs with the gathering phases.
-- Re-running gives the same result. Apply to acore_world, then restart the worldserver.

DELETE FROM `skill_fishing_base_level` WHERE `entry` IN (4923, 4924, 4925, 4926, 4927, 4928, 4929, 4930, 4931, 4932, 4933, 4935, 4936, 4937, 4938, 4939, 4940, 16819, 16833, 16841, 16849, 16858, 16859);
INSERT INTO `skill_fishing_base_level` (`entry`, `skill`) VALUES
(4923, 430),
(4924, 580),
(4925, 480),
(4926, 405),
(4927, 380),
(4928, 355),
(4929, 355),
(4930, 355),
(4931, 355),
(4932, 555),
(4933, 505),
(4935, 505),
(4936, 530),
(4937, 555),
(4938, 530),
(4939, 505),
(4940, 505),
(16819, 355),
(16833, 355),
(16841, 355),
(16849, 355),
(16858, 530),
(16859, 530);
