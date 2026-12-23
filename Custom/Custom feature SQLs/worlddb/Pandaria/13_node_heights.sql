-- Pandaria: six ore and herb nodes (five at Winds' Edge, one in the Bamboo Wilds) get the height of the rock under them.
-- They stood on ground that lies in a terrain hole of the original. Run it together with the terrain holes of map 870 (client tiles, maps and
-- mmaps of 2026-12-22), not before: until then the ground is still there. Needs a restart.
UPDATE `gameobject` SET `position_z` = 62.3 WHERE `guid` = 4403344 AND `id` = 241726;
UPDATE `gameobject` SET `position_z` = 47.1 WHERE `guid` = 4413155 AND `id` = 276234;
UPDATE `gameobject` SET `position_z` = 53.3 WHERE `guid` = 4413159 AND `id` = 276234;
UPDATE `gameobject` SET `position_z` = 151.8 WHERE `guid` = 4413166 AND `id` = 276234;
UPDATE `gameobject` SET `position_z` = 35 WHERE `guid` = 4415958 AND `id` = 276236;
UPDATE `gameobject` SET `position_z` = 32.6 WHERE `guid` = 4415959 AND `id` = 276234;
