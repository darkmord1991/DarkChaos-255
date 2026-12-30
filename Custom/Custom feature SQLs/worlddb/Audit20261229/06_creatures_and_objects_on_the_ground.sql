-- Maps 750 and 751: creatures and objects that hung in the air or lay under the ground
--
-- The same fault as in 05_nodes_on_the_ground.sql, for 79 creatures and 58 objects: they still had the height of the old ground.
-- Among them the seven people of the Emerald Sanctuary in Felwood (3 to 9 yards up) and a spirit healer (25 yards up).
-- The new height keeps the old distance to the ground, so signs on one post stay in order.
-- Can be run again. Works from the next server start. Undo: 06_creatures_and_objects_on_the_ground_revert.sql.

-- Map 750, creatures
UPDATE `creature` SET `position_z` = 132.52 WHERE `guid` = 9020414 AND `id` = 6491; -- Spirit Healer, was 157.8
UPDATE `creature` SET `position_z` = 1561.28 WHERE `guid` = 9840474 AND `id` = 3649844; -- Silky Moth, was 1563.6
UPDATE `creature` SET `position_z` = 1558.39 WHERE `guid` = 9840766 AND `id` = 3649844; -- Silky Moth, was 1561.0
UPDATE `creature` SET `position_z` = 1487.0 WHERE `guid` = 9840894 AND `id` = 3649844; -- Silky Moth, was 1489.9
UPDATE `creature` SET `position_z` = 849.66 WHERE `guid` = 15600001 AND `id` = 3707428; -- Frostmaul Giant, was 844.9
UPDATE `creature` SET `position_z` = 245.74 WHERE `guid` = 15700022 AND `id` = 3711019; -- Jessir Moonbow, was 253.6
UPDATE `creature` SET `position_z` = 245.69 WHERE `guid` = 15700023 AND `id` = 3711024; -- Della, was 253.8
UPDATE `creature` SET `position_z` = 246.03 WHERE `guid` = 15700027 AND `id` = 3710920; -- Kelek Skykeeper, was 254.3
UPDATE `creature` SET `position_z` = 244.67 WHERE `guid` = 15700028 AND `id` = 3710922; -- Greta Mosshoof, was 251.2
UPDATE `creature` SET `position_z` = 238.99 WHERE `guid` = 15700030 AND `id` = 3710923; -- Tenell Leafrunner, was 241.5
UPDATE `creature` SET `position_z` = 246.03 WHERE `guid` = 15700031 AND `id` = 3710924; -- Ivy Leafrunner, was 254.4
UPDATE `creature` SET `position_z` = 245.45 WHERE `guid` = 15700032 AND `id` = 3722931; -- Gorrim, was 251.1
UPDATE `creature` SET `position_z` = 211.62 WHERE `guid` = 15700071 AND `id` = 3707097; -- Ironbeak Owl, was 215.2
UPDATE `creature` SET `position_z` = 211.67 WHERE `guid` = 15700081 AND `id` = 3708959; -- Felpaw Wolf, was 214.8
UPDATE `creature` SET `position_z` = 1.04 WHERE `guid` = 15800209 AND `id` = 3706669; -- The Threshwackonator 4100, was 3.4
UPDATE `creature` SET `position_z` = 32.7 WHERE `guid` = 15800210 AND `id` = 3702322; -- Foreststrider, was 44.8
UPDATE `creature` SET `position_z` = 2.29 WHERE `guid` = 15800211 AND `id` = 3702322; -- Foreststrider, was 49.7
UPDATE `creature` SET `position_z` = 35.34 WHERE `guid` = 15800212 AND `id` = 3702322; -- Foreststrider, was 38.7
UPDATE `creature` SET `position_z` = 26.84 WHERE `guid` = 15800217 AND `id` = 3702323; -- Giant Foreststrider, was 40.1
UPDATE `creature` SET `position_z` = 32.97 WHERE `guid` = 15800228 AND `id` = 3702069; -- Moonstalker, was 41.1
UPDATE `creature` SET `position_z` = 35.33 WHERE `guid` = 15800229 AND `id` = 3702069; -- Moonstalker, was 44.3
UPDATE `creature` SET `position_z` = 26.19 WHERE `guid` = 15800231 AND `id` = 3702071; -- Moonstalker Matriarch, was 38.1
UPDATE `creature` SET `position_z` = 34.93 WHERE `guid` = 15800232 AND `id` = 3702071; -- Moonstalker Matriarch, was 32.4
UPDATE `creature` SET `position_z` = 50.61 WHERE `guid` = 15800255 AND `id` = 3702336; -- Dark Strand Fanatic, was 46.0
UPDATE `creature` SET `position_z` = 50.82 WHERE `guid` = 15800256 AND `id` = 3702336; -- Dark Strand Fanatic, was 46.0
UPDATE `creature` SET `position_z` = 29.95 WHERE `guid` = 15800273 AND `id` = 3703661; -- Balthule Shadowstrike, was 34.6
UPDATE `creature` SET `position_z` = 32.15 WHERE `guid` = 15800279 AND `id` = 3702164; -- Rabid Thistle Bear, was 44.3
UPDATE `creature` SET `position_z` = 36.41 WHERE `guid` = 15800280 AND `id` = 3702164; -- Rabid Thistle Bear, was 51.5
UPDATE `creature` SET `position_z` = 35.82 WHERE `guid` = 15800281 AND `id` = 3702164; -- Rabid Thistle Bear, was 39.8
UPDATE `creature` SET `position_z` = 3.63 WHERE `guid` = 15800282 AND `id` = 3702168; -- Blackwood Warrior, was 43.1
UPDATE `creature` SET `position_z` = 43.07 WHERE `guid` = 15800373 AND `id` = 3702182; -- Stormscale Sorceress, was 38.4
UPDATE `creature` SET `position_z` = 50.02 WHERE `guid` = 15800378 AND `id` = 3702183; -- Stormscale Warrior, was 42.9
UPDATE `creature` SET `position_z` = 3.86 WHERE `guid` = 15800417 AND `id` = 3702236; -- Raging Reef Crawler, was 7.1
UPDATE `creature` SET `position_z` = 1.31 WHERE `guid` = 15800422 AND `id` = 3702236; -- Raging Reef Crawler, was 4.0
UPDATE `creature` SET `position_z` = 454.69 WHERE `guid` = 15800456 AND `id` = 3707098; -- Ironbeak Screecher, was 457.2
UPDATE `creature` SET `position_z` = 436.75 WHERE `guid` = 15800465 AND `id` = 3710017; -- Tainted Cockroach, was 439.3
UPDATE `creature` SET `position_z` = 402.8 WHERE `guid` = 15800490 AND `id` = 3708960; -- Felpaw Scavenger, was 407.7
UPDATE `creature` SET `position_z` = 381.25 WHERE `guid` = 15800513 AND `id` = 3710017; -- Tainted Cockroach, was 388.0
UPDATE `creature` SET `position_z` = 395.61 WHERE `guid` = 15800527 AND `id` = 3710017; -- Tainted Cockroach, was 399.2
UPDATE `creature` SET `position_z` = 403.65 WHERE `guid` = 15800550 AND `id` = 3710017; -- Tainted Cockroach, was 406.6
UPDATE `creature` SET `position_z` = 381.28 WHERE `guid` = 15800558 AND `id` = 3710016; -- Tainted Rat, was 394.4
UPDATE `creature` SET `position_z` = 344.49 WHERE `guid` = 15800581 AND `id` = 3707099; -- Ironbeak Hunter, was 346.5
UPDATE `creature` SET `position_z` = 449.27 WHERE `guid` = 15800587 AND `id` = 3708958; -- Angerclaw Mauler, was 440.3
UPDATE `creature` SET `position_z` = 480.13 WHERE `guid` = 15800615 AND `id` = 3708957; -- Angerclaw Grizzly, was 477.7
UPDATE `creature` SET `position_z` = 455.76 WHERE `guid` = 15800621 AND `id` = 3708961; -- Felpaw Ravager, was 462.4
UPDATE `creature` SET `position_z` = 444.93 WHERE `guid` = 15800623 AND `id` = 3708957; -- Angerclaw Grizzly, was 453.6
UPDATE `creature` SET `position_z` = 336.52 WHERE `guid` = 15800632 AND `id` = 3707092; -- Tainted Ooze, was 338.5
UPDATE `creature` SET `position_z` = 436.51 WHERE `guid` = 15800637 AND `id` = 3708957; -- Angerclaw Grizzly, was 439.9
UPDATE `creature` SET `position_z` = 237.47 WHERE `guid` = 15800719 AND `id` = 3708956; -- Angerclaw Bear, was 241.2
UPDATE `creature` SET `position_z` = 304.55 WHERE `guid` = 15800760 AND `id` = 3707105; -- Jadefire Satyr, was 301.8
UPDATE `creature` SET `position_z` = 304.11 WHERE `guid` = 15800763 AND `id` = 3707105; -- Jadefire Satyr, was 300.4
UPDATE `creature` SET `position_z` = 475.64 WHERE `guid` = 15800821 AND `id` = 3708961; -- Felpaw Ravager, was 477.7
UPDATE `creature` SET `position_z` = 407.99 WHERE `guid` = 15800858 AND `id` = 3708958; -- Angerclaw Mauler, was 411.0
UPDATE `creature` SET `position_z` = 415.06 WHERE `guid` = 15800860 AND `id` = 3708960; -- Felpaw Scavenger, was 423.8
UPDATE `creature` SET `position_z` = 434.14 WHERE `guid` = 15800876 AND `id` = 3707100; -- Warpwood Moss Flayer, was 438.6
UPDATE `creature` SET `position_z` = 460.06 WHERE `guid` = 15800909 AND `id` = 3707107; -- Jadefire Trickster, was 463.8
UPDATE `creature` SET `position_z` = 433.87 WHERE `guid` = 15800921 AND `id` = 3707100; -- Warpwood Moss Flayer, was 438.7
UPDATE `creature` SET `position_z` = 381.15 WHERE `guid` = 15800979 AND `id` = 3707139; -- Irontree Stomper, was 386.4
UPDATE `creature` SET `position_z` = 381.31 WHERE `guid` = 15800980 AND `id` = 3707139; -- Irontree Stomper, was 386.0
UPDATE `creature` SET `position_z` = 380.6 WHERE `guid` = 15800981 AND `id` = 3707139; -- Irontree Stomper, was 383.1
UPDATE `creature` SET `position_z` = 342.74 WHERE `guid` = 15801024 AND `id` = 3707092; -- Tainted Ooze, was 345.3
UPDATE `creature` SET `position_z` = 333.3 WHERE `guid` = 15801036 AND `id` = 3708960; -- Felpaw Scavenger, was 329.3
UPDATE `creature` SET `position_z` = 225.41 WHERE `guid` = 15801131 AND `id` = 3707153; -- Deadwood Warrior, was 222.0
UPDATE `creature` SET `position_z` = 339.68 WHERE `guid` = 15801157 AND `id` = 3708958; -- Angerclaw Mauler, was 325.3
UPDATE `creature` SET `position_z` = 477.41 WHERE `guid` = 15802686 AND `id` = 3714343; -- Olm the Wise, was 474.6
UPDATE `creature` SET `position_z` = 58.36 WHERE `guid` = 15861710 AND `id` = 3734306; -- Darkshore Wisp, was 60.1
UPDATE `creature` SET `position_z` = 31.69 WHERE `guid` = 15861719 AND `id` = 3734306; -- Darkshore Wisp, was 34.8
UPDATE `creature` SET `position_z` = 25.39 WHERE `guid` = 16370265 AND `id` = 3733407; -- Goblin Operator, was 28.5

-- Map 751, creatures
UPDATE `creature` SET `position_z` = 75.9 WHERE `guid` = 13063742 AND `id` = 3608607; -- Rotting Sludge, was 9.9
UPDATE `creature` SET `position_z` = 76.23 WHERE `guid` = 13071552 AND `id` = 3611620; -- Spectral Marauder, was 14.9
UPDATE `creature` SET `position_z` = 76.23 WHERE `guid` = 13071553 AND `id` = 3611620; -- Spectral Marauder, was 19.4
UPDATE `creature` SET `position_z` = 75.32 WHERE `guid` = 13071554 AND `id` = 3611620; -- Spectral Marauder, was 9.6
UPDATE `creature` SET `position_z` = 75.99 WHERE `guid` = 13071555 AND `id` = 3611620; -- Spectral Marauder, was 11.0
UPDATE `creature` SET `position_z` = 75.95 WHERE `guid` = 13071566 AND `id` = 3611621; -- Spectral Corpse, was 11.4
UPDATE `creature` SET `position_z` = 75.84 WHERE `guid` = 13071567 AND `id` = 3611621; -- Spectral Corpse, was 10.4
UPDATE `creature` SET `position_z` = 76.1 WHERE `guid` = 13071568 AND `id` = 3611621; -- Spectral Corpse, was 19.3
UPDATE `creature` SET `position_z` = 73.98 WHERE `guid` = 13071569 AND `id` = 3611621; -- Spectral Corpse, was 8.8
UPDATE `creature` SET `position_z` = 76.11 WHERE `guid` = 13071570 AND `id` = 3611621; -- Spectral Corpse, was 20.4
UPDATE `creature` SET `position_z` = 76.11 WHERE `guid` = 13071571 AND `id` = 3611621; -- Spectral Corpse, was 20.2

-- Map 750, objects
UPDATE `gameobject` SET `position_z` = 1.86 WHERE `guid` = 6900116 AND `id` = 5000169; -- Old Ship Wheel, was 32.2
UPDATE `gameobject` SET `position_z` = 50.86 WHERE `guid` = 6900117 AND `id` = 5000162; -- Frayed Cuffs, was 33.7
UPDATE `gameobject` SET `position_z` = 1152.04 WHERE `guid` = 9735317 AND `id` = 3802884; -- Scorched Soil, was 1154.6
UPDATE `gameobject` SET `position_z` = 1197.55 WHERE `guid` = 9735320 AND `id` = 3802884; -- Scorched Soil, was 1195.2
UPDATE `gameobject` SET `position_z` = 1154.07 WHERE `guid` = 9735382 AND `id` = 3802902; -- Flameward, was 1151.1
UPDATE `gameobject` SET `position_z` = 1156.29 WHERE `guid` = 9735448 AND `id` = 3802884; -- Scorched Soil, was 1152.8
UPDATE `gameobject` SET `position_z` = 245.89 WHERE `guid` = 15700069 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 253.1
UPDATE `gameobject` SET `position_z` = 158.6 WHERE `guid` = 15800419 AND `id` = 3903695; -- Food Crate, was 161.7
UPDATE `gameobject` SET `position_z` = 51.15 WHERE `guid` = 15800477 AND `id` = 4076294; -- Bonfire, was 45.9
UPDATE `gameobject` SET `position_z` = -12.74 WHERE `guid` = 15800528 AND `id` = 3919017; -- Giant Clam, was -10.7
UPDATE `gameobject` SET `position_z` = 224.43 WHERE `guid` = 15800540 AND `id` = 3903639; -- Campfire, was 221.7
UPDATE `gameobject` SET `position_z` = 21.21 WHERE `guid` = 15850126 AND `id` = 4080523; -- Apple Bob, was 8.9
UPDATE `gameobject` SET `position_z` = 1.76 WHERE `guid` = 15850170 AND `id` = 3961927; -- Bonfire, was 5.1
UPDATE `gameobject` SET `position_z` = 7.94 WHERE `guid` = 15850174 AND `id` = 4076198; -- Beached Sea Turtle, was 2.0
UPDATE `gameobject` SET `position_z` = 6.86 WHERE `guid` = 15850175 AND `id` = 3903662; -- Food Crate, was 0.1
UPDATE `gameobject` SET `position_z` = 18.96 WHERE `guid` = 15850182 AND `id` = 3902849; -- Battered Chest, was 33.7
UPDATE `gameobject` SET `position_z` = 29.15 WHERE `guid` = 15850183 AND `id` = 3961928; -- Bonfire, was 36.8
UPDATE `gameobject` SET `position_z` = 27.49 WHERE `guid` = 15850184 AND `id` = 4006319; -- Battered Chest, was 36.8
UPDATE `gameobject` SET `position_z` = 5.6 WHERE `guid` = 15850187 AND `id` = 4075226; -- Beached Sea Creature, was 0.3
UPDATE `gameobject` SET `position_z` = 6.11 WHERE `guid` = 15850189 AND `id` = 4076190; -- Beached Sea Turtle, was 3.0
UPDATE `gameobject` SET `position_z` = 8.05 WHERE `guid` = 15850190 AND `id` = 3903662; -- Food Crate, was -0.1
UPDATE `gameobject` SET `position_z` = 18.35 WHERE `guid` = 15850196 AND `id` = 3903705; -- Barrel of Milk, was 21.4
UPDATE `gameobject` SET `position_z` = 14.24 WHERE `guid` = 15850197 AND `id` = 3912903; -- Mathystra, was 23.7
UPDATE `gameobject` SET `position_z` = 14.79 WHERE `guid` = 15850198 AND `id` = 3912902; -- Bashal'Aran, was 24.2
UPDATE `gameobject` SET `position_z` = 14.8 WHERE `guid` = 15850199 AND `id` = 3912904; -- Ashenvale, was 24.2
UPDATE `gameobject` SET `position_z` = 27.27 WHERE `guid` = 15850222 AND `id` = 3991738; -- Campfire, was 34.8
UPDATE `gameobject` SET `position_z` = 4.16 WHERE `guid` = 15850232 AND `id` = 4077187; -- Tharnarun's Cure, was 11.7
UPDATE `gameobject` SET `position_z` = 17.57 WHERE `guid` = 15850233 AND `id` = 4075320; -- WANTED: Murkdeep!, was 8.1
UPDATE `gameobject` SET `position_z` = 16.78 WHERE `guid` = 15850234 AND `id` = 4077274; -- Moonwell, was 7.7
UPDATE `gameobject` SET `position_z` = 22.72 WHERE `guid` = 15850235 AND `id` = 4042111; -- Mailbox, was 7.7
UPDATE `gameobject` SET `position_z` = 16.53 WHERE `guid` = 15850236 AND `id` = 4077280; -- Moonwell, was 7.5
UPDATE `gameobject` SET `position_z` = 3.4 WHERE `guid` = 15850238 AND `id` = 3992490; -- Forge, was 7.5
UPDATE `gameobject` SET `position_z` = 2.94 WHERE `guid` = 15850240 AND `id` = 3992489; -- Anvil, was 7.6
UPDATE `gameobject` SET `position_z` = -16.29 WHERE `guid` = 15850249 AND `id` = 3986492; -- Crate of Elunite, was -37.0
UPDATE `gameobject` SET `position_z` = 4.95 WHERE `guid` = 15850250 AND `id` = 3919017; -- Giant Clam, was -3.7
UPDATE `gameobject` SET `position_z` = -32.92 WHERE `guid` = 15850268 AND `id` = 3986492; -- Crate of Elunite, was -39.8
UPDATE `gameobject` SET `position_z` = 16.78 WHERE `guid` = 15850305 AND `id` = 4074795; -- Auberdine Moonwell, was 8.0
UPDATE `gameobject` SET `position_z` = 363.96 WHERE `guid` = 15850311 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 368.4
UPDATE `gameobject` SET `position_z` = 10.97 WHERE `guid` = 15850312 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 18.6
UPDATE `gameobject` SET `position_z` = 9.09 WHERE `guid` = 15850313 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 15.9
UPDATE `gameobject` SET `position_z` = 10.41 WHERE `guid` = 15850314 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 15.2
UPDATE `gameobject` SET `position_z` = 11.5 WHERE `guid` = 15850315 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 18.2
UPDATE `gameobject` SET `position_z` = 10.7 WHERE `guid` = 15850316 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 16.3
UPDATE `gameobject` SET `position_z` = 9.69 WHERE `guid` = 15850317 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 18.0
UPDATE `gameobject` SET `position_z` = 8.72 WHERE `guid` = 15850318 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 17.1
UPDATE `gameobject` SET `position_z` = 8.57 WHERE `guid` = 15850321 AND `id` = 4081355; -- Standing, Exterior, Medium - MFF, was 17.4
UPDATE `gameobject` SET `position_z` = 22.88 WHERE `guid` = 15900656 AND `id` = 3716393; -- Ancient Flame, was 32.3
UPDATE `gameobject` SET `position_z` = 195.85 WHERE `guid` = 16329342 AND `id` = 3619025; -- Ancient Inscription, was 192.6

-- Map 751, objects
UPDATE `gameobject` SET `position_z` = 77.61 WHERE `guid` = 6900264 AND `id` = 5000045; -- Buried Shotgun, was 83.9
UPDATE `gameobject` SET `position_z` = 14.79 WHERE `guid` = 16401258 AND `id` = 4622563; -- Cozy Fire, was 17.3
UPDATE `gameobject` SET `position_z` = 14.77 WHERE `guid` = 16401259 AND `id` = 4622566; -- Cozy Fire, was 17.3
UPDATE `gameobject` SET `position_z` = 14.82 WHERE `guid` = 16401260 AND `id` = 4622565; -- Cozy Fire, was 17.3
UPDATE `gameobject` SET `position_z` = 40.94 WHERE `guid` = 16401569 AND `id` = 4602005; -- Campfire, was 38.8
UPDATE `gameobject` SET `position_z` = 39.21 WHERE `guid` = 16402330 AND `id` = 4601713; -- Hillsbrad Plains, was 35.6
UPDATE `gameobject` SET `position_z` = 39.71 WHERE `guid` = 16402331 AND `id` = 4601712; -- Ambermill, was 36.1
UPDATE `gameobject` SET `position_z` = 39.7 WHERE `guid` = 16402332 AND `id` = 4601711; -- Gilneas, was 36.1
UPDATE `gameobject` SET `position_z` = 39.69 WHERE `guid` = 16402333 AND `id` = 4601714; -- Pyrewood Village, was 36.1
UPDATE `gameobject` SET `position_z` = 39.19 WHERE `guid` = 16402334 AND `id` = 4601715; -- Shadowfang Keep, was 35.6
