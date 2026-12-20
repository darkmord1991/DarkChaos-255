-- DB update world: gather nodes (herbs, ore) that float over the ground
-- Source: playerbots [GatherNode] log lines 2026-12-19 18:14 .. 2026-12-19 18:42 UTC, 44 nodes
-- The worldserver measured the ground under each node (Map::GetHeight from 2 yd over the node, vmaps on).
-- Bots and players on foot cannot reach a node that floats. Each update puts the node on that ground.
-- The old height in the WHERE clause leaves a node that was moved since unchanged, and a second run too.
-- A worldserver restart loads the new heights.

-- Mountain Silversage (entry 3776640) map 750: 33.9 yd over the ground
UPDATE `gameobject` SET `position_z` = 402.930 WHERE `guid` = 15051079 AND `id` = 3776640 AND `map` = 750 AND `position_z` BETWEEN 436.776 AND 436.796;
-- Silverleaf (entry 3901617) map 750: 8.4 yd over the ground
UPDATE `gameobject` SET `position_z` = 33.159 WHERE `guid` = 15801176 AND `id` = 3901617 AND `map` = 750 AND `position_z` BETWEEN 41.499 AND 41.519;
-- Silverleaf (entry 3901617) map 750: 18.7 yd over the ground
UPDATE `gameobject` SET `position_z` = 35.341 WHERE `guid` = 15850351 AND `id` = 3901617 AND `map` = 750 AND `position_z` BETWEEN 54.008 AND 54.028;
-- Silverleaf (entry 3901617) map 750: 41.8 yd over the ground, ground under sea level: maybe shallow water
UPDATE `gameobject` SET `position_z` = -2.444 WHERE `guid` = 15850353 AND `id` = 3901617 AND `map` = 750 AND `position_z` BETWEEN 39.297 AND 39.317;
-- Stormvine (entry 3802748) map 750: 14.4 yd over the ground
UPDATE `gameobject` SET `position_z` = 16.879 WHERE `guid` = 15850354 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 31.300 AND 31.320;
-- Stormvine (entry 3802748) map 750: 13.1 yd over the ground
UPDATE `gameobject` SET `position_z` = 30.194 WHERE `guid` = 15850358 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 43.276 AND 43.296;
-- Stormvine (entry 3802748) map 750: 17.7 yd over the ground
UPDATE `gameobject` SET `position_z` = 15.676 WHERE `guid` = 15850360 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 33.412 AND 33.432;
-- Silverleaf (entry 3901617) map 750: 37.2 yd over the ground, ground under sea level: maybe shallow water
UPDATE `gameobject` SET `position_z` = -0.903 WHERE `guid` = 15850369 AND `id` = 3901617 AND `map` = 750 AND `position_z` BETWEEN 36.337 AND 36.357;
-- Azsharas Veil (entry 3802749) map 750: 26.7 yd over the ground
UPDATE `gameobject` SET `position_z` = 8.645 WHERE `guid` = 15850374 AND `id` = 3802749 AND `map` = 750 AND `position_z` BETWEEN 35.349 AND 35.369;
-- Stormvine (entry 3802748) map 750: 12.8 yd over the ground
UPDATE `gameobject` SET `position_z` = 26.055 WHERE `guid` = 15850376 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 38.884 AND 38.904;
-- Azsharas Veil (entry 3802749) map 750: 21.1 yd over the ground
UPDATE `gameobject` SET `position_z` = 12.728 WHERE `guid` = 15850378 AND `id` = 3802749 AND `map` = 750 AND `position_z` BETWEEN 33.810 AND 33.830;
-- Peacebloom (entry 3901618) map 750: 19.3 yd over the ground
UPDATE `gameobject` SET `position_z` = 13.236 WHERE `guid` = 15850379 AND `id` = 3901618 AND `map` = 750 AND `position_z` BETWEEN 32.568 AND 32.588;
-- Stormvine (entry 3802748) map 750: 28.7 yd over the ground
UPDATE `gameobject` SET `position_z` = 8.670 WHERE `guid` = 15850383 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 37.320 AND 37.340;
-- Azsharas Veil (entry 3802749) map 750: 35.1 yd over the ground
UPDATE `gameobject` SET `position_z` = 11.746 WHERE `guid` = 15850388 AND `id` = 3802749 AND `map` = 750 AND `position_z` BETWEEN 46.864 AND 46.884;
-- Earthroot (entry 3901619) map 750: 32.4 yd over the ground
UPDATE `gameobject` SET `position_z` = 8.992 WHERE `guid` = 15850396 AND `id` = 3901619 AND `map` = 750 AND `position_z` BETWEEN 41.337 AND 41.357;
-- Earthroot (entry 3901619) map 750: 30.8 yd over the ground
UPDATE `gameobject` SET `position_z` = 27.912 WHERE `guid` = 15850397 AND `id` = 3901619 AND `map` = 750 AND `position_z` BETWEEN 58.679 AND 58.699;
-- Earthroot (entry 3901619) map 750: 37.4 yd over the ground, ground under sea level: maybe shallow water
UPDATE `gameobject` SET `position_z` = -1.319 WHERE `guid` = 15850398 AND `id` = 3901619 AND `map` = 750 AND `position_z` BETWEEN 36.027 AND 36.047;
-- Earthroot (entry 3901619) map 750: 18.4 yd over the ground
UPDATE `gameobject` SET `position_z` = 17.772 WHERE `guid` = 15850400 AND `id` = 3901619 AND `map` = 750 AND `position_z` BETWEEN 36.122 AND 36.142;
-- Stormvine (entry 3802748) map 750: 17.6 yd over the ground
UPDATE `gameobject` SET `position_z` = 31.863 WHERE `guid` = 15850404 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 49.466 AND 49.486;
-- Mageroyal (entry 3901620) map 750: 18.8 yd over the ground
UPDATE `gameobject` SET `position_z` = 14.638 WHERE `guid` = 15850413 AND `id` = 3901620 AND `map` = 750 AND `position_z` BETWEEN 33.396 AND 33.416;
-- Mageroyal (entry 3901620) map 750: 30.1 yd over the ground
UPDATE `gameobject` SET `position_z` = 7.018 WHERE `guid` = 15850415 AND `id` = 3901620 AND `map` = 750 AND `position_z` BETWEEN 37.081 AND 37.101;
-- Azsharas Veil (entry 3802749) map 750: 16.6 yd over the ground
UPDATE `gameobject` SET `position_z` = 11.688 WHERE `guid` = 15850417 AND `id` = 3802749 AND `map` = 750 AND `position_z` BETWEEN 28.310 AND 28.330;
-- Mageroyal (entry 3901620) map 750: 13.5 yd over the ground
UPDATE `gameobject` SET `position_z` = 6.022 WHERE `guid` = 15850420 AND `id` = 3901620 AND `map` = 750 AND `position_z` BETWEEN 19.485 AND 19.505;
-- Mageroyal (entry 3901620) map 750: 35.0 yd over the ground
UPDATE `gameobject` SET `position_z` = 8.271 WHERE `guid` = 15850425 AND `id` = 3901620 AND `map` = 750 AND `position_z` BETWEEN 43.251 AND 43.271;
-- Mageroyal (entry 3901620) map 750: 22.9 yd over the ground
UPDATE `gameobject` SET `position_z` = 11.673 WHERE `guid` = 15850426 AND `id` = 3901620 AND `map` = 750 AND `position_z` BETWEEN 34.595 AND 34.615;
-- Stormvine (entry 3802748) map 750: 19.5 yd over the ground
UPDATE `gameobject` SET `position_z` = 10.216 WHERE `guid` = 15850428 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 29.755 AND 29.775;
-- Mageroyal (entry 3901620) map 750: 14.6 yd over the ground
UPDATE `gameobject` SET `position_z` = 5.043 WHERE `guid` = 15850431 AND `id` = 3901620 AND `map` = 750 AND `position_z` BETWEEN 19.678 AND 19.698;
-- Azsharas Veil (entry 3802749) map 750: 25.3 yd over the ground
UPDATE `gameobject` SET `position_z` = 13.706 WHERE `guid` = 15850449 AND `id` = 3802749 AND `map` = 750 AND `position_z` BETWEEN 38.987 AND 39.007;
-- Stormvine (entry 3802748) map 750: 25.0 yd over the ground
UPDATE `gameobject` SET `position_z` = 5.713 WHERE `guid` = 15850450 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 30.729 AND 30.749;
-- Stormvine (entry 3802748) map 750: 12.5 yd over the ground
UPDATE `gameobject` SET `position_z` = 10.811 WHERE `guid` = 15850451 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 23.283 AND 23.303;
-- Stormvine (entry 3802748) map 750: 17.8 yd over the ground
UPDATE `gameobject` SET `position_z` = 21.216 WHERE `guid` = 15850456 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 39.002 AND 39.022;
-- Briarthorn (entry 3901621) map 750: 25.0 yd over the ground
UPDATE `gameobject` SET `position_z` = 7.436 WHERE `guid` = 15850457 AND `id` = 3901621 AND `map` = 750 AND `position_z` BETWEEN 32.388 AND 32.408;
-- Briarthorn (entry 3901621) map 750: 29.9 yd over the ground
UPDATE `gameobject` SET `position_z` = 7.913 WHERE `guid` = 15850459 AND `id` = 3901621 AND `map` = 750 AND `position_z` BETWEEN 37.851 AND 37.871;
-- Azsharas Veil (entry 3802749) map 750: 10.5 yd over the ground
UPDATE `gameobject` SET `position_z` = 11.225 WHERE `guid` = 15850464 AND `id` = 3802749 AND `map` = 750 AND `position_z` BETWEEN 21.760 AND 21.780;
-- Briarthorn (entry 3901621) map 750: 17.9 yd over the ground
UPDATE `gameobject` SET `position_z` = 8.146 WHERE `guid` = 15850467 AND `id` = 3901621 AND `map` = 750 AND `position_z` BETWEEN 26.080 AND 26.100;
-- Stormvine (entry 3802748) map 750: 7.7 yd over the ground
UPDATE `gameobject` SET `position_z` = 27.068 WHERE `guid` = 15850471 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 34.755 AND 34.775;
-- Stormvine (entry 3802748) map 750: 41.5 yd over the ground, ground under sea level: maybe shallow water
UPDATE `gameobject` SET `position_z` = -1.046 WHERE `guid` = 15850472 AND `id` = 3802748 AND `map` = 750 AND `position_z` BETWEEN 40.490 AND 40.510;
-- Obsidium Deposit (entry 3802736) map 750: 13.1 yd over the ground
UPDATE `gameobject` SET `position_z` = 19.102 WHERE `guid` = 15850592 AND `id` = 3802736 AND `map` = 750 AND `position_z` BETWEEN 32.188 AND 32.208;
-- Rich Felslate Deposit (entry 753004) map 753: 10.7 yd over the ground
UPDATE `gameobject` SET `position_z` = 150.175 WHERE `guid` = 14000417 AND `id` = 753004 AND `map` = 753 AND `position_z` BETWEEN 160.858 AND 160.878;

-- Not moved: 5 nodes with the ground more than 5 yd under sea level.
-- They may float on water or over a sea floor. Bots skip them. Move, delete or keep them by hand.
-- guid 15850368 Silverleaf (entry 3901617) map 750 at (6989.360, -435.627, 49.101), ground -12.540
-- guid 15850387 Azsharas Veil (entry 3802749) map 750 at (6985.060, -321.506, 36.084), ground -53.479
-- guid 15850418 Mageroyal (entry 3901620) map 750 at (6472.290, 55.778, 28.811), ground -20.798
-- guid 10025059 Talador Orchid (entry 752007) map 752 at (-7016.000, -4155.000, 0.238), ground -24.864
-- guid 10025097 Frostweed (entry 752004) map 752 at (-7216.000, -4746.000, 0.054), ground -12.831
