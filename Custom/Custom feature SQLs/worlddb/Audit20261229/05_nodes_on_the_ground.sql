-- Maps 750 and 751: ore veins and herbs that hung in the air or lay under the ground
--
-- These 196 nodes still had the height of the old ground of Kalimdor and the Eastern Kingdoms. Cataclysm's land is higher or lower there,
-- so 93 hung in the air (up to 90 yards) and 95 were buried (up to 55 yards), where nobody can see or reach them.
-- 188 get the height of the ground (server map files). 8 go: land herbs in the open sea, and one inside a mountain.
-- Can be run again. Works from the next server start. Undo: 05_nodes_on_the_ground_revert.sql.

-- Map 750
UPDATE `gameobject` SET `position_z` = 1257.41 WHERE `guid` = 9735147 AND `id` = 3802703; -- Bitterblossom, was 1256.3
UPDATE `gameobject` SET `position_z` = 899.71 WHERE `guid` = 12517015 AND `id` = 3601735; -- Iron Deposit, was 912.5
UPDATE `gameobject` SET `position_z` = 1149.82 WHERE `guid` = 12611127 AND `id` = 3802747; -- Cinderbloom, was 1148.5
UPDATE `gameobject` SET `position_z` = 23.36 WHERE `guid` = 15050066 AND `id` = 3601622; -- Bruiseweed, was 32.0
UPDATE `gameobject` SET `position_z` = 15.36 WHERE `guid` = 15050079 AND `id` = 3802749; -- Azshara's Veil, was 35.4
UPDATE `gameobject` SET `position_z` = -5.64 WHERE `guid` = 15050351 AND `id` = 3602045; -- Stranglekelp, was -10.3
UPDATE `gameobject` SET `position_z` = 911.01 WHERE `guid` = 15050666 AND `id` = 3775404; -- Rich Thorium Vein, was 912.4
UPDATE `gameobject` SET `position_z` = 567.58 WHERE `guid` = 15051063 AND `id` = 3802750; -- Heartblossom, was 580.5
UPDATE `gameobject` SET `position_z` = 554.23 WHERE `guid` = 15051064 AND `id` = 3802750; -- Heartblossom, was 551.9
UPDATE `gameobject` SET `position_z` = 486.91 WHERE `guid` = 15051078 AND `id` = 3776639; -- Dreamfoil, was 485.7
UPDATE `gameobject` SET `position_z` = 567.99 WHERE `guid` = 15051090 AND `id` = 3802747; -- Cinderbloom, was 575.9
UPDATE `gameobject` SET `position_z` = 565.23 WHERE `guid` = 15051092 AND `id` = 3776641; -- Plaguebloom, was 563.8
UPDATE `gameobject` SET `position_z` = 1130.41 WHERE `guid` = 15051093 AND `id` = 3802751; -- Twilight Jasmine, was 1127.0
UPDATE `gameobject` SET `position_z` = 23.63 WHERE `guid` = 15801178 AND `id` = 3901617; -- Silverleaf, was 25.1
UPDATE `gameobject` SET `position_z` = 24.3 WHERE `guid` = 15801179 AND `id` = 3802748; -- Stormvine, was 51.3
UPDATE `gameobject` SET `position_z` = 21.72 WHERE `guid` = 15801181 AND `id` = 3901617; -- Silverleaf, was 18.8
UPDATE `gameobject` SET `position_z` = 39.53 WHERE `guid` = 15801182 AND `id` = 3802749; -- Azshara's Veil, was 37.3
UPDATE `gameobject` SET `position_z` = 52.03 WHERE `guid` = 15801193 AND `id` = 3802748; -- Stormvine, was 45.1
UPDATE `gameobject` SET `position_z` = 49.67 WHERE `guid` = 15801220 AND `id` = 3901731; -- Copper Vein, was 47.9
UPDATE `gameobject` SET `position_z` = 1.66 WHERE `guid` = 15801224 AND `id` = 3901731; -- Copper Vein, was 3.5
UPDATE `gameobject` SET `position_z` = 433.86 WHERE `guid` = 15801268 AND `id` = 4076636; -- Sungrass, was 438.9
UPDATE `gameobject` SET `position_z` = 335.54 WHERE `guid` = 15801271 AND `id` = 4076637; -- Gromsblood, was 333.4
UPDATE `gameobject` SET `position_z` = 397.41 WHERE `guid` = 15801310 AND `id` = 4076640; -- Mountain Silversage, was 411.4
UPDATE `gameobject` SET `position_z` = 237.1 WHERE `guid` = 15801318 AND `id` = 3802750; -- Heartblossom, was 239.4
UPDATE `gameobject` SET `position_z` = 419.94 WHERE `guid` = 15801328 AND `id` = 3802747; -- Cinderbloom, was 416.5
UPDATE `gameobject` SET `position_z` = 437.48 WHERE `guid` = 15801348 AND `id` = 3802750; -- Heartblossom, was 433.9
UPDATE `gameobject` SET `position_z` = 231.56 WHERE `guid` = 15801380 AND `id` = 4076645; -- Mithril Deposit, was 230.4
UPDATE `gameobject` SET `position_z` = 231.56 WHERE `guid` = 15801403 AND `id` = 3802738; -- Elementium Vein, was 230.4
UPDATE `gameobject` SET `position_z` = 877.45 WHERE `guid` = 15801449 AND `id` = 3802752; -- Whiptail, was 874.8
UPDATE `gameobject` SET `position_z` = 176.81 WHERE `guid` = 15801660 AND `id` = 3802748; -- Stormvine, was 175.2
UPDATE `gameobject` SET `position_z` = 15.4 WHERE `guid` = 15850201 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.9
UPDATE `gameobject` SET `position_z` = 13.95 WHERE `guid` = 15850202 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.7
UPDATE `gameobject` SET `position_z` = 14.49 WHERE `guid` = 15850203 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.8
UPDATE `gameobject` SET `position_z` = 2.69 WHERE `guid` = 15850207 AND `id` = 4077750; -- Lunar Fungal Bloom, was 26.0
UPDATE `gameobject` SET `position_z` = 13.08 WHERE `guid` = 15850210 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.1
UPDATE `gameobject` SET `position_z` = 11.06 WHERE `guid` = 15850212 AND `id` = 4077750; -- Lunar Fungal Bloom, was 21.9
UPDATE `gameobject` SET `position_z` = 19.41 WHERE `guid` = 15850220 AND `id` = 4077750; -- Lunar Fungal Bloom, was 31.1
UPDATE `gameobject` SET `position_z` = 18.91 WHERE `guid` = 15850350 AND `id` = 3901617; -- Silverleaf, was 46.8
UPDATE `gameobject` SET `position_z` = 28.4 WHERE `guid` = 15850355 AND `id` = 3901617; -- Silverleaf, was 32.4
UPDATE `gameobject` SET `position_z` = 58.07 WHERE `guid` = 15850356 AND `id` = 3901617; -- Silverleaf, was 28.3
UPDATE `gameobject` SET `position_z` = 21.5 WHERE `guid` = 15850358 AND `id` = 3802748; -- Stormvine, was 30.2
UPDATE `gameobject` SET `position_z` = 27.22 WHERE `guid` = 15850359 AND `id` = 3901617; -- Silverleaf, was 33.2
UPDATE `gameobject` SET `position_z` = -7.14 WHERE `guid` = 15850361 AND `id` = 3802749; -- Azshara's Veil, was 40.1
UPDATE `gameobject` SET `position_z` = 0.45 WHERE `guid` = 15850363 AND `id` = 3802748; -- Stormvine, was 37.3
UPDATE `gameobject` SET `position_z` = 17.73 WHERE `guid` = 15850366 AND `id` = 3901617; -- Silverleaf, was 31.3
UPDATE `gameobject` SET `position_z` = 44.67 WHERE `guid` = 15850367 AND `id` = 3901617; -- Silverleaf, was 51.0
UPDATE `gameobject` SET `position_z` = 32.66 WHERE `guid` = 15850377 AND `id` = 3802748; -- Stormvine, was 37.6
UPDATE `gameobject` SET `position_z` = 0.91 WHERE `guid` = 15850380 AND `id` = 3901618; -- Peacebloom, was 36.9
UPDATE `gameobject` SET `position_z` = 26.23 WHERE `guid` = 15850382 AND `id` = 3802748; -- Stormvine, was 30.8
UPDATE `gameobject` SET `position_z` = 59.48 WHERE `guid` = 15850385 AND `id` = 3901618; -- Peacebloom, was 58.4
UPDATE `gameobject` SET `position_z` = 22.62 WHERE `guid` = 15850386 AND `id` = 3802748; -- Stormvine, was 34.2
UPDATE `gameobject` SET `position_z` = -53.48 WHERE `guid` = 15850387 AND `id` = 3802749; -- Azshara's Veil, was 36.1
UPDATE `gameobject` SET `position_z` = 0.43 WHERE `guid` = 15850389 AND `id` = 3802749; -- Azshara's Veil, was 40.5
UPDATE `gameobject` SET `position_z` = 0.25 WHERE `guid` = 15850393 AND `id` = 3901619; -- Earthroot, was 24.4
UPDATE `gameobject` SET `position_z` = 68.16 WHERE `guid` = 15850394 AND `id` = 3802748; -- Stormvine, was 71.7
UPDATE `gameobject` SET `position_z` = 0.82 WHERE `guid` = 15850395 AND `id` = 3901619; -- Earthroot, was 29.9
UPDATE `gameobject` SET `position_z` = 37.47 WHERE `guid` = 15850399 AND `id` = 3802748; -- Stormvine, was 41.4
UPDATE `gameobject` SET `position_z` = 17.14 WHERE `guid` = 15850401 AND `id` = 3802749; -- Azshara's Veil, was 44.6
UPDATE `gameobject` SET `position_z` = 84.36 WHERE `guid` = 15850403 AND `id` = 3802748; -- Stormvine, was 88.5
UPDATE `gameobject` SET `position_z` = 36.46 WHERE `guid` = 15850408 AND `id` = 3802748; -- Stormvine, was 47.8
UPDATE `gameobject` SET `position_z` = 2.76 WHERE `guid` = 15850409 AND `id` = 3802748; -- Stormvine, was 21.6
UPDATE `gameobject` SET `position_z` = 3.43 WHERE `guid` = 15850410 AND `id` = 3802749; -- Azshara's Veil, was 4.5
UPDATE `gameobject` SET `position_z` = -0.95 WHERE `guid` = 15850411 AND `id` = 3901620; -- Mageroyal, was 11.8
UPDATE `gameobject` SET `position_z` = -1.05 WHERE `guid` = 15850412 AND `id` = 3802748; -- Stormvine, was 16.2
UPDATE `gameobject` SET `position_z` = 24.07 WHERE `guid` = 15850414 AND `id` = 3901620; -- Mageroyal, was 13.3
UPDATE `gameobject` SET `position_z` = 10.16 WHERE `guid` = 15850416 AND `id` = 3901620; -- Mageroyal, was 16.1
UPDATE `gameobject` SET `position_z` = 2.93 WHERE `guid` = 15850419 AND `id` = 3802749; -- Azshara's Veil, was 20.1
UPDATE `gameobject` SET `position_z` = 4.88 WHERE `guid` = 15850421 AND `id` = 3802749; -- Azshara's Veil, was 15.3
UPDATE `gameobject` SET `position_z` = 67.69 WHERE `guid` = 15850422 AND `id` = 3802748; -- Stormvine, was 31.1
UPDATE `gameobject` SET `position_z` = 6.48 WHERE `guid` = 15850429 AND `id` = 3901620; -- Mageroyal, was 14.6
UPDATE `gameobject` SET `position_z` = 29.36 WHERE `guid` = 15850433 AND `id` = 3802748; -- Stormvine, was 33.7
UPDATE `gameobject` SET `position_z` = 6.14 WHERE `guid` = 15850435 AND `id` = 3901620; -- Mageroyal, was 7.2
UPDATE `gameobject` SET `position_z` = 15.08 WHERE `guid` = 15850436 AND `id` = 3802749; -- Azshara's Veil, was 17.7
UPDATE `gameobject` SET `position_z` = 19.98 WHERE `guid` = 15850437 AND `id` = 3901620; -- Mageroyal, was 24.1
UPDATE `gameobject` SET `position_z` = 11.33 WHERE `guid` = 15850438 AND `id` = 3802749; -- Azshara's Veil, was 14.3
UPDATE `gameobject` SET `position_z` = 2.44 WHERE `guid` = 15850441 AND `id` = 3901620; -- Mageroyal, was 41.9
UPDATE `gameobject` SET `position_z` = -3.92 WHERE `guid` = 15850442 AND `id` = 3802749; -- Azshara's Veil, was 28.8
UPDATE `gameobject` SET `position_z` = 68.84 WHERE `guid` = 15850444 AND `id` = 3802748; -- Stormvine, was 62.6
UPDATE `gameobject` SET `position_z` = 31.09 WHERE `guid` = 15850445 AND `id` = 3802748; -- Stormvine, was 38.8
UPDATE `gameobject` SET `position_z` = 34.42 WHERE `guid` = 15850446 AND `id` = 3802749; -- Azshara's Veil, was 32.9
UPDATE `gameobject` SET `position_z` = 4.0 WHERE `guid` = 15850447 AND `id` = 3802748; -- Stormvine, was 31.3
UPDATE `gameobject` SET `position_z` = 12.73 WHERE `guid` = 15850448 AND `id` = 3901621; -- Briarthorn, was 22.4
UPDATE `gameobject` SET `position_z` = 14.4 WHERE `guid` = 15850453 AND `id` = 3802749; -- Azshara's Veil, was 31.5
UPDATE `gameobject` SET `position_z` = -48.52 WHERE `guid` = 15850454 AND `id` = 3802748; -- Stormvine, was 45.3
UPDATE `gameobject` SET `position_z` = 17.22 WHERE `guid` = 15850458 AND `id` = 3802748; -- Stormvine, was 37.0
UPDATE `gameobject` SET `position_z` = 47.18 WHERE `guid` = 15850462 AND `id` = 3802748; -- Stormvine, was 52.2
UPDATE `gameobject` SET `position_z` = 42.84 WHERE `guid` = 15850465 AND `id` = 3802748; -- Stormvine, was 41.4
UPDATE `gameobject` SET `position_z` = 11.96 WHERE `guid` = 15850468 AND `id` = 3802748; -- Stormvine, was 21.0
UPDATE `gameobject` SET `position_z` = 20.61 WHERE `guid` = 15850469 AND `id` = 3802748; -- Stormvine, was 23.9
UPDATE `gameobject` SET `position_z` = 27.83 WHERE `guid` = 15850475 AND `id` = 3802749; -- Azshara's Veil, was 33.0
UPDATE `gameobject` SET `position_z` = 27.43 WHERE `guid` = 15850477 AND `id` = 3901622; -- Bruiseweed, was 33.7
UPDATE `gameobject` SET `position_z` = 1.72 WHERE `guid` = 15850478 AND `id` = 3802749; -- Azshara's Veil, was 3.2
UPDATE `gameobject` SET `position_z` = 24.1 WHERE `guid` = 15850479 AND `id` = 3802748; -- Stormvine, was 31.7
UPDATE `gameobject` SET `position_z` = -3.91 WHERE `guid` = 15850481 AND `id` = 3802749; -- Azshara's Veil, was -12.1
UPDATE `gameobject` SET `position_z` = -1.9 WHERE `guid` = 15850482 AND `id` = 3802749; -- Azshara's Veil, was -4.4
UPDATE `gameobject` SET `position_z` = -9.73 WHERE `guid` = 15850485 AND `id` = 3802748; -- Stormvine, was -15.8
UPDATE `gameobject` SET `position_z` = -0.88 WHERE `guid` = 15850486 AND `id` = 3802748; -- Stormvine, was -14.3
UPDATE `gameobject` SET `position_z` = 3.46 WHERE `guid` = 15850487 AND `id` = 3802749; -- Azshara's Veil, was -10.8
UPDATE `gameobject` SET `position_z` = 4.94 WHERE `guid` = 15850488 AND `id` = 3902045; -- Stranglekelp, was -8.5
UPDATE `gameobject` SET `position_z` = -8.7 WHERE `guid` = 15850489 AND `id` = 3802748; -- Stormvine, was -2.6
UPDATE `gameobject` SET `position_z` = -10.28 WHERE `guid` = 15850492 AND `id` = 3902045; -- Stranglekelp, was -16.7
UPDATE `gameobject` SET `position_z` = 2.39 WHERE `guid` = 15850493 AND `id` = 3802748; -- Stormvine, was -35.4
UPDATE `gameobject` SET `position_z` = -22.3 WHERE `guid` = 15850494 AND `id` = 3802748; -- Stormvine, was -38.6
UPDATE `gameobject` SET `position_z` = 10.7 WHERE `guid` = 15850495 AND `id` = 3802748; -- Stormvine, was -36.6
UPDATE `gameobject` SET `position_z` = -2.92 WHERE `guid` = 15850496 AND `id` = 3802749; -- Azshara's Veil, was -13.2
UPDATE `gameobject` SET `position_z` = -15.74 WHERE `guid` = 15850497 AND `id` = 3902045; -- Stranglekelp, was -14.2
UPDATE `gameobject` SET `position_z` = -1.73 WHERE `guid` = 15850499 AND `id` = 3902045; -- Stranglekelp, was -9.5
UPDATE `gameobject` SET `position_z` = -32.34 WHERE `guid` = 15850500 AND `id` = 3802748; -- Stormvine, was -34.9
UPDATE `gameobject` SET `position_z` = -10.19 WHERE `guid` = 15850502 AND `id` = 3902045; -- Stranglekelp, was -8.9
UPDATE `gameobject` SET `position_z` = 37.1 WHERE `guid` = 15850506 AND `id` = 3802748; -- Stormvine, was -6.9
UPDATE `gameobject` SET `position_z` = 8.15 WHERE `guid` = 15850507 AND `id` = 3802748; -- Stormvine, was -8.5
UPDATE `gameobject` SET `position_z` = 5.81 WHERE `guid` = 15850508 AND `id` = 3802748; -- Stormvine, was -3.7
UPDATE `gameobject` SET `position_z` = 0.43 WHERE `guid` = 15850511 AND `id` = 3802748; -- Stormvine, was -6.9
UPDATE `gameobject` SET `position_z` = -4.9 WHERE `guid` = 15850515 AND `id` = 3802748; -- Stormvine, was -7.7
UPDATE `gameobject` SET `position_z` = -3.37 WHERE `guid` = 15850526 AND `id` = 3802739; -- Rich Obsidium Deposit, was -1.8
UPDATE `gameobject` SET `position_z` = 5.0 WHERE `guid` = 15850534 AND `id` = 3901731; -- Copper Vein, was 6.4
UPDATE `gameobject` SET `position_z` = 37.7 WHERE `guid` = 15850543 AND `id` = 3901731; -- Copper Vein, was 41.6
UPDATE `gameobject` SET `position_z` = 50.5 WHERE `guid` = 15850560 AND `id` = 3901731; -- Copper Vein, was 47.6
UPDATE `gameobject` SET `position_z` = 13.02 WHERE `guid` = 15850585 AND `id` = 3802739; -- Rich Obsidium Deposit, was 32.3
UPDATE `gameobject` SET `position_z` = 7.09 WHERE `guid` = 15850652 AND `id` = 3802747; -- Cinderbloom, was 5.6
UPDATE `gameobject` SET `position_z` = 16.88 WHERE `guid` = 15850653 AND `id` = 3802747; -- Cinderbloom, was 7.4
UPDATE `gameobject` SET `position_z` = 5.06 WHERE `guid` = 15850658 AND `id` = 3901621; -- Briarthorn, was 3.7
UPDATE `gameobject` SET `position_z` = 8.08 WHERE `guid` = 15850670 AND `id` = 3901622; -- Bruiseweed, was 7.0
UPDATE `gameobject` SET `position_z` = 3.9 WHERE `guid` = 15850673 AND `id` = 3802748; -- Stormvine, was -1.4
UPDATE `gameobject` SET `position_z` = 4.07 WHERE `guid` = 15850684 AND `id` = 3802747; -- Cinderbloom, was 2.2
UPDATE `gameobject` SET `position_z` = 138.49 WHERE `guid` = 15850703 AND `id` = 3802739; -- Rich Obsidium Deposit, was 136.9
UPDATE `gameobject` SET `position_z` = 12.17 WHERE `guid` = 15850710 AND `id` = 3802739; -- Rich Obsidium Deposit, was 11.0
UPDATE `gameobject` SET `position_z` = 12.17 WHERE `guid` = 15850726 AND `id` = 3901733; -- Silver Vein, was 11.0

-- Map 751
UPDATE `gameobject` SET `position_z` = 110.82 WHERE `guid` = 15050008 AND `id` = 209313; -- Trillium Vein, was 112.0
UPDATE `gameobject` SET `position_z` = 111.75 WHERE `guid` = 15050019 AND `id` = 3600324; -- Small Thorium Vein, was 123.0
UPDATE `gameobject` SET `position_z` = 102.53 WHERE `guid` = 15050056 AND `id` = 209329; -- Rich Kyparite Deposit, was 96.1
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050131 AND `id` = 3601734; -- Gold Vein, was 77.3
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050183 AND `id` = 3601735; -- Iron Deposit, was 77.3
UPDATE `gameobject` SET `position_z` = 55.21 WHERE `guid` = 15050229 AND `id` = 209330; -- Rich Trillium Vein, was 53.7
UPDATE `gameobject` SET `position_z` = 57.75 WHERE `guid` = 15050230 AND `id` = 209330; -- Rich Trillium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 78.36 WHERE `guid` = 15050231 AND `id` = 209330; -- Rich Trillium Vein, was 56.6
UPDATE `gameobject` SET `position_z` = 61.81 WHERE `guid` = 15050232 AND `id` = 3602040; -- Mithril Deposit, was 53.9
UPDATE `gameobject` SET `position_z` = 73.51 WHERE `guid` = 15050233 AND `id` = 3602040; -- Mithril Deposit, was 55.0
UPDATE `gameobject` SET `position_z` = 69.77 WHERE `guid` = 15050241 AND `id` = 209313; -- Trillium Vein, was 27.2
UPDATE `gameobject` SET `position_z` = 76.02 WHERE `guid` = 15050242 AND `id` = 209313; -- Trillium Vein, was 20.8
UPDATE `gameobject` SET `position_z` = 76.19 WHERE `guid` = 15050243 AND `id` = 209330; -- Rich Trillium Vein, was 26.2
UPDATE `gameobject` SET `position_z` = 64.44 WHERE `guid` = 15050261 AND `id` = 209313; -- Trillium Vein, was 58.3
UPDATE `gameobject` SET `position_z` = 111.75 WHERE `guid` = 15050281 AND `id` = 3602040; -- Mithril Deposit, was 123.0
UPDATE `gameobject` SET `position_z` = 110.82 WHERE `guid` = 15050295 AND `id` = 209313; -- Trillium Vein, was 112.0
UPDATE `gameobject` SET `position_z` = 102.53 WHERE `guid` = 15050297 AND `id` = 209312; -- Kyparite Deposit, was 96.1
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050328 AND `id` = 3602040; -- Mithril Deposit, was 77.3
UPDATE `gameobject` SET `position_z` = 69.15 WHERE `guid` = 15050401 AND `id` = 3602047; -- Truesilver Deposit, was 77.3
UPDATE `gameobject` SET `position_z` = 55.21 WHERE `guid` = 15050425 AND `id` = 209313; -- Trillium Vein, was 53.7
UPDATE `gameobject` SET `position_z` = 57.75 WHERE `guid` = 15050426 AND `id` = 209313; -- Trillium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 78.36 WHERE `guid` = 15050427 AND `id` = 209313; -- Trillium Vein, was 56.6
UPDATE `gameobject` SET `position_z` = 61.81 WHERE `guid` = 15050428 AND `id` = 3602047; -- Truesilver Deposit, was 53.9
UPDATE `gameobject` SET `position_z` = 73.51 WHERE `guid` = 15050429 AND `id` = 3602047; -- Truesilver Deposit, was 55.0
UPDATE `gameobject` SET `position_z` = 69.77 WHERE `guid` = 15050437 AND `id` = 209330; -- Rich Trillium Vein, was 27.2
UPDATE `gameobject` SET `position_z` = 76.02 WHERE `guid` = 15050438 AND `id` = 209330; -- Rich Trillium Vein, was 20.8
UPDATE `gameobject` SET `position_z` = 76.19 WHERE `guid` = 15050439 AND `id` = 209330; -- Rich Trillium Vein, was 26.2
UPDATE `gameobject` SET `position_z` = 64.44 WHERE `guid` = 15050457 AND `id` = 209330; -- Rich Trillium Vein, was 58.3
UPDATE `gameobject` SET `position_z` = 111.75 WHERE `guid` = 15050477 AND `id` = 3602047; -- Truesilver Deposit, was 123.0
UPDATE `gameobject` SET `position_z` = 110.82 WHERE `guid` = 15050491 AND `id` = 209313; -- Trillium Vein, was 112.0
UPDATE `gameobject` SET `position_z` = 102.53 WHERE `guid` = 15050493 AND `id` = 209312; -- Kyparite Deposit, was 96.1
UPDATE `gameobject` SET `position_z` = 91.47 WHERE `guid` = 15050538 AND `id` = 209355; -- Fool's Cap, was 94.4
UPDATE `gameobject` SET `position_z` = 83.37 WHERE `guid` = 15050547 AND `id` = 209355; -- Fool's Cap, was 85.1
UPDATE `gameobject` SET `position_z` = 68.02 WHERE `guid` = 15050569 AND `id` = 209355; -- Fool's Cap, was 66.9
UPDATE `gameobject` SET `position_z` = 105.08 WHERE `guid` = 15050614 AND `id` = 209355; -- Fool's Cap, was 101.8
UPDATE `gameobject` SET `position_z` = 105.77 WHERE `guid` = 15050636 AND `id` = 209351; -- Snow Lily, was 107.1
UPDATE `gameobject` SET `position_z` = 100.0 WHERE `guid` = 15050638 AND `id` = 3742142; -- Sungrass, was 101.7
UPDATE `gameobject` SET `position_z` = 55.21 WHERE `guid` = 15050689 AND `id` = 209330; -- Rich Trillium Vein, was 53.7
UPDATE `gameobject` SET `position_z` = 57.75 WHERE `guid` = 15050690 AND `id` = 209313; -- Trillium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 78.36 WHERE `guid` = 15050691 AND `id` = 209313; -- Trillium Vein, was 56.6
UPDATE `gameobject` SET `position_z` = 61.81 WHERE `guid` = 15050692 AND `id` = 3775404; -- Rich Thorium Vein, was 53.9
UPDATE `gameobject` SET `position_z` = 73.51 WHERE `guid` = 15050693 AND `id` = 3775404; -- Rich Thorium Vein, was 55.0
UPDATE `gameobject` SET `position_z` = 69.77 WHERE `guid` = 15050701 AND `id` = 209313; -- Trillium Vein, was 27.2
UPDATE `gameobject` SET `position_z` = 76.02 WHERE `guid` = 15050702 AND `id` = 209313; -- Trillium Vein, was 20.8
UPDATE `gameobject` SET `position_z` = 76.19 WHERE `guid` = 15050703 AND `id` = 209313; -- Trillium Vein, was 26.2
UPDATE `gameobject` SET `position_z` = 64.44 WHERE `guid` = 15050719 AND `id` = 209313; -- Trillium Vein, was 58.3
UPDATE `gameobject` SET `position_z` = 126.93 WHERE `guid` = 15050757 AND `id` = 209355; -- Fool's Cap, was 112.1
UPDATE `gameobject` SET `position_z` = 125.69 WHERE `guid` = 15050759 AND `id` = 209355; -- Fool's Cap, was 122.7
UPDATE `gameobject` SET `position_z` = 73.95 WHERE `guid` = 15050763 AND `id` = 209355; -- Fool's Cap, was 75.6
UPDATE `gameobject` SET `position_z` = 128.59 WHERE `guid` = 15050773 AND `id` = 209355; -- Fool's Cap, was 107.0
UPDATE `gameobject` SET `position_z` = 133.45 WHERE `guid` = 15050855 AND `id` = 209355; -- Fool's Cap, was 138.2
UPDATE `gameobject` SET `position_z` = 92.94 WHERE `guid` = 15050866 AND `id` = 3776586; -- Mountain Silversage, was 91.1
UPDATE `gameobject` SET `position_z` = 111.73 WHERE `guid` = 15050869 AND `id` = 3776586; -- Mountain Silversage, was 132.3
UPDATE `gameobject` SET `position_z` = 122.37 WHERE `guid` = 15050924 AND `id` = 209355; -- Fool's Cap, was 102.4
UPDATE `gameobject` SET `position_z` = 129.19 WHERE `guid` = 15050936 AND `id` = 209355; -- Fool's Cap, was 125.6
UPDATE `gameobject` SET `position_z` = 76.97 WHERE `guid` = 15050957 AND `id` = 3776587; -- Plaguebloom, was 75.0
UPDATE `gameobject` SET `position_z` = 110.96 WHERE `guid` = 15050961 AND `id` = 209355; -- Fool's Cap, was 99.3
UPDATE `gameobject` SET `position_z` = 78.31 WHERE `guid` = 15050966 AND `id` = 209355; -- Fool's Cap, was 75.7
UPDATE `gameobject` SET `position_z` = 106.42 WHERE `guid` = 15051001 AND `id` = 3776587; -- Plaguebloom, was 103.7
UPDATE `gameobject` SET `position_z` = 103.2 WHERE `guid` = 15051003 AND `id` = 209355; -- Fool's Cap, was 108.4

-- 1 Cinderbloom, 5 Lunar Fungal Bloom, 1 Silverleaf, 1 Mageroyal
DELETE FROM `gameobject` WHERE `guid` IN (15801661, 15850204, 15850206, 15850208, 15850209, 15850211, 15850368, 15850418) AND `map` = 750;
