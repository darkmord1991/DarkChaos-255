-- Timbermaw Hold (819) and Emerald Sanctum (824): weapon damage and armour of their items
--
-- The items of the two level 130 raids kept old damage and armour values when the rest of the band moved to the Cataclysm curves:
-- a two-handed axe of item level 450 did 502 damage per second, an ordinary dungeon axe of item level 446 does 1402 (even one for
-- level 113 does 948). Cloth had about a third of the armour of other cloth, leather and mail about half.
-- 41 weapons and 116 pieces of armour now follow the same curve as every other item of the band. Stats stay as they are.
-- Items that players already own change as well. Can be run again. Works from the next server start.
-- Undo: 04_level130_raid_items_revert.sql.

UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410000; -- Ursine Cowl
UPDATE `item_template` SET `armor` = 1989 WHERE `entry` = 410001; -- Bonecarved Helm
UPDATE `item_template` SET `armor` = 2714 WHERE `entry` = 410002; -- Denwarden's Faceguard
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410004; -- Ursine Mantle
UPDATE `item_template` SET `armor` = 1836 WHERE `entry` = 410005; -- Bonecarved Spaulders
UPDATE `item_template` SET `armor` = 2505 WHERE `entry` = 410006; -- Denwarden's Shoulderguards
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410008; -- Ursine Robes
UPDATE `item_template` SET `armor` = 2448 WHERE `entry` = 410009; -- Bonecarved Vest
UPDATE `item_template` SET `armor` = 3341 WHERE `entry` = 410010; -- Denwarden's Hauberk
UPDATE `item_template` SET `armor` = 1102 WHERE `entry` = 410012; -- Ursine Cord
UPDATE `item_template` SET `armor` = 1377 WHERE `entry` = 410013; -- Bonecarved Belt
UPDATE `item_template` SET `armor` = 1879 WHERE `entry` = 410014; -- Denwarden's Girdle
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410016; -- Ursine Leggings
UPDATE `item_template` SET `armor` = 2142 WHERE `entry` = 410017; -- Bonecarved Britches
UPDATE `item_template` SET `armor` = 2923 WHERE `entry` = 410018; -- Denwarden's Greaves
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410020; -- Ursine Slippers
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410021; -- Bonecarved Boots
UPDATE `item_template` SET `armor` = 2297 WHERE `entry` = 410022; -- Denwarden's Sabatons
UPDATE `item_template` SET `armor` = 857 WHERE `entry` = 410024; -- Ursine Cuffs
UPDATE `item_template` SET `armor` = 1071 WHERE `entry` = 410025; -- Bonecarved Bracers
UPDATE `item_template` SET `armor` = 1462 WHERE `entry` = 410026; -- Denwarden's Wristguards
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410028; -- Ursine Gloves
UPDATE `item_template` SET `armor` = 1530 WHERE `entry` = 410029; -- Bonecarved Grips
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410030; -- Denwarden's Gauntlets
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410033; -- Ursine Cloak
UPDATE `item_template` SET `dmg_min1` = 1134, `dmg_max1` = 2104 WHERE `entry` = 410038; -- Denwarden's Axe
UPDATE `item_template` SET `dmg_min1` = 1283, `dmg_max1` = 2387 WHERE `entry` = 410039; -- Denwarden's Mace
UPDATE `item_template` SET `dmg_min1` = 1965, `dmg_max1` = 3648 WHERE `entry` = 410040; -- Ursine Blade
UPDATE `item_template` SET `dmg_min1` = 1358, `dmg_max1` = 2528 WHERE `entry` = 410041; -- Denwarden's Dagger
UPDATE `item_template` SET `dmg_min1` = 2245, `dmg_max1` = 3368 WHERE `entry` = 410042; -- Nightmare-Bound Claw
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410043; -- Bonecarved Greataxe
UPDATE `item_template` SET `dmg_min1` = 4188, `dmg_max1` = 6290 WHERE `entry` = 410044; -- Nightmare-Bound Maul
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410045; -- Ursine Halberd
UPDATE `item_template` SET `dmg_min1` = 3954, `dmg_max1` = 5942 WHERE `entry` = 410046; -- Ursine Greatsword
UPDATE `item_template` SET `dmg_min1` = 797, `dmg_max1` = 1470 WHERE `entry` = 410047; -- Ursine Staff
UPDATE `item_template` SET `dmg_min1` = 3193, `dmg_max1` = 5248 WHERE `entry` = 410050; -- Denwarden's Longbow
UPDATE `item_template` SET `dmg_min1` = 2319, `dmg_max1` = 3793 WHERE `entry` = 410051; -- Ursine Rifle
UPDATE `item_template` SET `dmg_min1` = 3688, `dmg_max1` = 5044 WHERE `entry` = 410052; -- Denwarden's Crossbow
UPDATE `item_template` SET `dmg_min1` = 3167, `dmg_max1` = 5882 WHERE `entry` = 410053; -- Ursine Wand
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410100; -- Verdant Cowl
UPDATE `item_template` SET `armor` = 1989 WHERE `entry` = 410101; -- Dreamscale Helm
UPDATE `item_template` SET `armor` = 2714 WHERE `entry` = 410102; -- Wakener's Faceguard
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410104; -- Verdant Mantle
UPDATE `item_template` SET `armor` = 1836 WHERE `entry` = 410105; -- Dreamscale Spaulders
UPDATE `item_template` SET `armor` = 2505 WHERE `entry` = 410106; -- Wakener's Shoulderguards
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410108; -- Verdant Robes
UPDATE `item_template` SET `armor` = 2448 WHERE `entry` = 410109; -- Dreamscale Vest
UPDATE `item_template` SET `armor` = 3341 WHERE `entry` = 410110; -- Wakener's Hauberk
UPDATE `item_template` SET `armor` = 1102 WHERE `entry` = 410112; -- Verdant Cord
UPDATE `item_template` SET `armor` = 1377 WHERE `entry` = 410113; -- Dreamscale Belt
UPDATE `item_template` SET `armor` = 1879 WHERE `entry` = 410114; -- Wakener's Girdle
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410116; -- Verdant Leggings
UPDATE `item_template` SET `armor` = 2142 WHERE `entry` = 410117; -- Dreamscale Britches
UPDATE `item_template` SET `armor` = 2923 WHERE `entry` = 410118; -- Wakener's Greaves
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410120; -- Verdant Slippers
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410121; -- Dreamscale Boots
UPDATE `item_template` SET `armor` = 2297 WHERE `entry` = 410122; -- Wakener's Sabatons
UPDATE `item_template` SET `armor` = 857 WHERE `entry` = 410124; -- Verdant Cuffs
UPDATE `item_template` SET `armor` = 1071 WHERE `entry` = 410125; -- Dreamscale Bracers
UPDATE `item_template` SET `armor` = 1462 WHERE `entry` = 410126; -- Wakener's Wristguards
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410128; -- Verdant Gloves
UPDATE `item_template` SET `armor` = 1530 WHERE `entry` = 410129; -- Dreamscale Grips
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410130; -- Wakener's Gauntlets
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410133; -- Verdant Cloak
UPDATE `item_template` SET `dmg_min1` = 1134, `dmg_max1` = 2104 WHERE `entry` = 410138; -- Wakener's Axe
UPDATE `item_template` SET `dmg_min1` = 1283, `dmg_max1` = 2387 WHERE `entry` = 410139; -- Wakener's Mace
UPDATE `item_template` SET `dmg_min1` = 1965, `dmg_max1` = 3648 WHERE `entry` = 410140; -- Verdant Blade
UPDATE `item_template` SET `dmg_min1` = 1358, `dmg_max1` = 2528 WHERE `entry` = 410141; -- Wakener's Dagger
UPDATE `item_template` SET `dmg_min1` = 2245, `dmg_max1` = 3368 WHERE `entry` = 410142; -- Emerald Claw
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410143; -- Dreamscale Greataxe
UPDATE `item_template` SET `dmg_min1` = 4188, `dmg_max1` = 6290 WHERE `entry` = 410144; -- Emerald Maul
UPDATE `item_template` SET `dmg_min1` = 4074, `dmg_max1` = 6114 WHERE `entry` = 410145; -- Verdant Halberd
UPDATE `item_template` SET `dmg_min1` = 3954, `dmg_max1` = 5942 WHERE `entry` = 410146; -- Verdant Greatsword
UPDATE `item_template` SET `dmg_min1` = 797, `dmg_max1` = 1470 WHERE `entry` = 410147; -- Verdant Staff
UPDATE `item_template` SET `dmg_min1` = 3193, `dmg_max1` = 5248 WHERE `entry` = 410150; -- Wakener's Longbow
UPDATE `item_template` SET `dmg_min1` = 2319, `dmg_max1` = 3793 WHERE `entry` = 410151; -- Verdant Rifle
UPDATE `item_template` SET `dmg_min1` = 3688, `dmg_max1` = 5044 WHERE `entry` = 410152; -- Wakener's Crossbow
UPDATE `item_template` SET `dmg_min1` = 3167, `dmg_max1` = 5882 WHERE `entry` = 410153; -- Verdant Wand
UPDATE `item_template` SET `armor` = 3094 WHERE `entry` = 410202; -- Timbermaw Defenders
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410204; -- Weaponmaster's Gauntlets
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410205; -- Furbolg Medicine Handwraps
UPDATE `item_template` SET `armor` = 2415 WHERE `entry` = 410206; -- Bramblehide Breastplate
UPDATE `item_template` SET `dmg_min1` = 1525, `dmg_max1` = 2843 WHERE `entry` = 410207; -- Claw of Reckless Abandon
UPDATE `item_template` SET `armor` = 1462 WHERE `entry` = 410208; -- Relentless Tracker's Wristguards
UPDATE `item_template` SET `armor` = 1377 WHERE `entry` = 410210; -- Tealeaf Waistwrap
UPDATE `item_template` SET `dmg_min1` = 25, `dmg_max1` = 7789 WHERE `entry` = 410211; -- Twig of Untamed Magics
UPDATE `item_template` SET `dmg_min1` = 1525, `dmg_max1` = 2843 WHERE `entry` = 410212; -- Denrender, Hatchet of the Subterranean Hunter
UPDATE `item_template` SET `armor` = 2566 WHERE `entry` = 410215; -- Spore-laden Girdle
UPDATE `item_template` SET `armor` = 993 WHERE `entry` = 410216; -- Drape of Contagion
UPDATE `item_template` SET `armor` = 1706 WHERE `entry` = 410217; -- Hazardous Environment Stompers
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410220; -- Leggings of Pulsating Pustules
UPDATE `item_template` SET `dmg_min1` = 4199, `dmg_max1` = 6279 WHERE `entry` = 410221; -- Corrosion
UPDATE `item_template` SET `armor` = 2751 WHERE `entry` = 410223; -- Visor of the Mending Cracks
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410226; -- Crown of Draenic Corruption
UPDATE `item_template` SET `armor` = 1366 WHERE `entry` = 410229; -- Furbolg Medicine Footwraps
UPDATE `item_template` SET `armor` = 993 WHERE `entry` = 410230; -- Drape of Bestial Ferocity
UPDATE `item_template` SET `armor` = 2540 WHERE `entry` = 410232; -- Mantle of the Den Watcher
UPDATE `item_template` SET `dmg_min1` = 1294, `dmg_max1` = 2160 WHERE `entry` = 410233; -- Beacon of the Emerald Dream
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410235; -- Slumberweave Cloak
UPDATE `item_template` SET `armor` = 1242 WHERE `entry` = 410237; -- Earth Warder's Grasp
UPDATE `item_template` SET `armor` = 1396 WHERE `entry` = 410238; -- Sash of the Pathfinder
UPDATE `item_template` SET `armor` = 1861 WHERE `entry` = 410239; -- Moonblessed Spaulders
UPDATE `item_template` SET `dmg_min1` = 4048, `dmg_max1` = 6721 WHERE `entry` = 410243; -- Maw of Gluttony
UPDATE `item_template` SET `armor` = 1861 WHERE `entry` = 410244; -- Pauldrons of Sinister Intent
UPDATE `item_template` SET `armor` = 1366 WHERE `entry` = 410245; -- Treads of the Blighted Messenger
UPDATE `item_template` SET `dmg_min1` = 472, `dmg_max1` = 1147 WHERE `entry` = 410248; -- Fang of the First Called
UPDATE `item_template` SET `dmg_min1` = 3278, `dmg_max1` = 5745 WHERE `entry` = 410250; -- Recurve of the Last Stand
UPDATE `item_template` SET `armor` = 1879 WHERE `entry` = 410251; -- Crystal Encrusted Girdle
UPDATE `item_template` SET `armor` = 980 WHERE `entry` = 410253; -- Cloak of the Unfortunate
UPDATE `item_template` SET `armor` = 3422 WHERE `entry` = 410254; -- Digested Slayer's Pauldrons
UPDATE `item_template` SET `armor` = 1118 WHERE `entry` = 410255; -- Igniter's Scorchcloth
UPDATE `item_template` SET `dmg_min1` = 4071, `dmg_max1` = 6116 WHERE `entry` = 410256; -- Pysan's New Greatsword
UPDATE `item_template` SET `dmg_min1` = 2594, `dmg_max1` = 4809 WHERE `entry` = 410257; -- Elberetha's Scepter of Agitation
UPDATE `item_template` SET `dmg_min1` = 1884, `dmg_max1` = 3355 WHERE `entry` = 410258; -- Trifang Shredders
UPDATE `item_template` SET `armor` = 2409 WHERE `entry` = 410262; -- Dreamwind Threads
UPDATE `item_template` SET `armor` = 899 WHERE `entry` = 410263; -- Cuffs of the Enlightened
UPDATE `item_template` SET `dmg_min1` = 3476, `dmg_max1` = 6428 WHERE `entry` = 410264; -- Maw of Spewing Malignity
UPDATE `item_template` SET `armor` = 1926 WHERE `entry` = 410266; -- Spaulders of Unresolved Regrets
UPDATE `item_template` SET `armor` = 1285 WHERE `entry` = 410268; -- Gloves of Sudden Betrayal
UPDATE `item_template` SET `armor` = 1028 WHERE `entry` = 410269; -- Ironweave Chaincloak
UPDATE `item_template` SET `dmg_min1` = 4024, `dmg_max1` = 7478 WHERE `entry` = 410270; -- Vor'ethil, the Broken Shadow
UPDATE `item_template` SET `armor` = 3273 WHERE `entry` = 410271; -- Breastplate of the Wild God
UPDATE `item_template` SET `armor` = 1949 WHERE `entry` = 410272; -- Helmet of Natural Benevolence
UPDATE `item_template` SET `armor` = 2099 WHERE `entry` = 410273; -- Leggings of Untamed Strength
UPDATE `item_template` SET `armor` = 869 WHERE `entry` = 410277; -- Furbolg Medicine Wristwraps
UPDATE `item_template` SET `armor` = 2851 WHERE `entry` = 410278; -- Timbermaw Protectors
UPDATE `item_template` SET `armor` = 2963 WHERE `entry` = 410286; -- Legguards of the Den Watcher
UPDATE `item_template` SET `armor` = 1614 WHERE `entry` = 410287; -- Earth Warder's Visage
UPDATE `item_template` SET `armor` = 1086 WHERE `entry` = 410288; -- Moonblessed Bracers
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410289; -- Treads of the Pathfinder
UPDATE `item_template` SET `armor` = 1432 WHERE `entry` = 410292; -- Bracelet of the Visionary
UPDATE `item_template` SET `armor` = 1050 WHERE `entry` = 410293; -- Bracelet of the Ravager
UPDATE `item_template` SET `armor` = 840 WHERE `entry` = 410294; -- Bracelet of the Oracle
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410295; -- Guile of the Stag
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410296; -- Burden of the Stag
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410297; -- Embrace of the Stag
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410298; -- Grasp of the Stag
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410299; -- Vigor of the Stag
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410300; -- Path of the Stag
UPDATE `item_template` SET `armor` = 1989 WHERE `entry` = 410301; -- Guile of the Ursa
UPDATE `item_template` SET `armor` = 1836 WHERE `entry` = 410302; -- Burden of the Ursa
UPDATE `item_template` SET `armor` = 2448 WHERE `entry` = 410303; -- Embrace of the Ursa
UPDATE `item_template` SET `armor` = 1530 WHERE `entry` = 410304; -- Grasp of the Ursa
UPDATE `item_template` SET `armor` = 2142 WHERE `entry` = 410305; -- Vigor of the Ursa
UPDATE `item_template` SET `armor` = 1683 WHERE `entry` = 410306; -- Path of the Ursa
UPDATE `item_template` SET `armor` = 2714 WHERE `entry` = 410307; -- Guile of the Hippogryph
UPDATE `item_template` SET `armor` = 2505 WHERE `entry` = 410308; -- Burden of the Hippogryph
UPDATE `item_template` SET `armor` = 3341 WHERE `entry` = 410309; -- Embrace of the Hippogryph
UPDATE `item_template` SET `armor` = 2088 WHERE `entry` = 410310; -- Grasp of the Hippogryph
UPDATE `item_template` SET `armor` = 2923 WHERE `entry` = 410311; -- Vigor of the Hippogryph
UPDATE `item_template` SET `armor` = 2297 WHERE `entry` = 410312; -- Path of the Hippogryph
UPDATE `item_template` SET `armor` = 1592 WHERE `entry` = 410319; -- Guile of the Deer
UPDATE `item_template` SET `armor` = 1470 WHERE `entry` = 410320; -- Burden of the Deer
UPDATE `item_template` SET `armor` = 1960 WHERE `entry` = 410321; -- Embrace of the Deer
UPDATE `item_template` SET `armor` = 1225 WHERE `entry` = 410322; -- Grasp of the Deer
UPDATE `item_template` SET `armor` = 1715 WHERE `entry` = 410323; -- Vigor of the Deer
UPDATE `item_template` SET `armor` = 1347 WHERE `entry` = 410324; -- Path of the Deer

UPDATE `version` SET `cache_id` = `cache_id` + 1;
