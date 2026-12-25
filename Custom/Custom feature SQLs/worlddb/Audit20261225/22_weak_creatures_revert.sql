-- Way back of 22_weak_creatures.sql
--
-- Database: acore_world. Active after a restart of the worldserver.

-- Uldum and Twilight Highlands
UPDATE `creature_template` SET `HealthModifier` = 0.9115 WHERE `entry` = 40666 AND `HealthModifier` BETWEEN 0.0909 AND 0.0913; -- Duneclaw Broodling, level 160, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.994018 WHERE `entry` = 42521 AND `HealthModifier` BETWEEN 0.1986 AND 0.199; -- Jaspertip Swarmer, level 126, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.994018 WHERE `entry` = 42523 AND `HealthModifier` BETWEEN 0.0992 AND 0.0996; -- Stone Bat, level 126, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.994018 WHERE `entry` = 42543 AND `HealthModifier` BETWEEN 0.4968 AND 0.4972; -- Crystal Gorged Basilisk, level 126, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.0423 WHERE `entry` = 43578 AND `HealthModifier` BETWEEN 0.521 AND 0.5214; -- Dragonmaw Merchant, level 188, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9128 WHERE `entry` = 43941 AND `HealthModifier` BETWEEN 0.4562 AND 0.4566; -- Dragonmaw Worker, level 171, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9128 WHERE `entry` = 45187 AND `HealthModifier` BETWEEN 0.2736 AND 0.274; -- Axebite Grunt, level 171, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.9128 WHERE `entry` = 45189 AND `HealthModifier` BETWEEN 0.2736 AND 0.274; -- Highbank Skirmisher, level 171, 30 %
UPDATE `creature_template` SET `HealthModifier` = 1.01421 WHERE `entry` = 45748 AND `HealthModifier` BETWEEN 0.5069 AND 0.5073; -- Twilight Wyrmkiller, level 181, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9115 WHERE `entry` = 46126 AND `HealthModifier` BETWEEN 0.4555 AND 0.4559; -- Turquoise Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9115 WHERE `entry` = 46127 AND `HealthModifier` BETWEEN 0.4555 AND 0.4559; -- Sapphire Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9115 WHERE `entry` = 46128 AND `HealthModifier` BETWEEN 0.4555 AND 0.4559; -- Emerald Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9115 WHERE `entry` = 46129 AND `HealthModifier` BETWEEN 0.4555 AND 0.4559; -- Amethyst Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.949832 WHERE `entry` = 46526 AND `HealthModifier` BETWEEN 0.4747 AND 0.4751; -- Twilight Shadeprowler, level 176, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.949832 WHERE `entry` = 46527 AND `HealthModifier` BETWEEN 0.4747 AND 0.4751; -- Twilight Ambusher, level 176, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9115 WHERE `entry` = 46927 AND `HealthModifier` BETWEEN 0.1821 AND 0.1825; -- Cursed Expedition Member, level 160, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.9128 WHERE `entry` = 46971 AND `HealthModifier` BETWEEN 0.1824 AND 0.1828; -- Highland Doe, level 171, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.9125 WHERE `entry` = 47067 AND `HealthModifier` BETWEEN 0.4561 AND 0.4565; -- Schnottz Rifleman, level 168, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9125 WHERE `entry` = 47726 AND `HealthModifier` BETWEEN 0.4561 AND 0.4565; -- Tiger, level 168, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9125 WHERE `entry` = 47740 AND `HealthModifier` BETWEEN 0.0911 AND 0.0915; -- Viper, level 168, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.949832 WHERE `entry` = 47823 AND `HealthModifier` BETWEEN 0.0948 AND 0.0952; -- Wailing Dead, level 176, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.949832 WHERE `entry` = 47824 AND `HealthModifier` BETWEEN 0.0948 AND 0.0952; -- Tormented Dead, level 176, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.01421 WHERE `entry` = 48106 AND `HealthModifier` BETWEEN 0.2026 AND 0.203; -- Boot Spider, level 181, 20 %
UPDATE `creature_template` SET `HealthModifier` = 1.0375 WHERE `entry` = 48394 AND `HealthModifier` BETWEEN 0.3111 AND 0.3115; -- Obsidian Whelp, level 186, 30 %
UPDATE `creature_template` SET `HealthModifier` = 1.0423 WHERE `entry` = 48476 AND `HealthModifier` BETWEEN 0.2893 AND 0.2897; -- Firebeard War Gryphon, level 188, 28 %
UPDATE `creature_template` SET `HealthModifier` = 0.912 WHERE `entry` = 49159 AND `HealthModifier` BETWEEN 0.319 AND 0.3194; -- Cavern Serpent, level 164, 35 %
UPDATE `creature_template` SET `HealthModifier` = 0.912 WHERE `entry` = 49281 AND `HealthModifier` BETWEEN 0.1822 AND 0.1826; -- Neferset Scout, level 164, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.9128 WHERE `entry` = 49567 AND `HealthModifier` BETWEEN 0.4562 AND 0.4566; -- Dragonmaw Worker, level 171, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.9128 WHERE `entry` = 49569 AND `HealthModifier` BETWEEN 0.4562 AND 0.4566; -- Dragonmaw Porter, level 171, 50 %

-- Pandaria
UPDATE `creature_template` SET `HealthModifier` = 1.08861 WHERE `entry` = 56283 AND `HealthModifier` BETWEEN 0.5441 AND 0.5445; -- Tigerfly, level 194, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.16256 WHERE `entry` = 56531 AND `HealthModifier` BETWEEN 0.4648 AND 0.4652; -- Tawnyhide Doe, level 204, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.08861 WHERE `entry` = 56543 AND `HealthModifier` BETWEEN 0.5441 AND 0.5445; -- Brittle Greenstone Gorger, level 194, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.08861 WHERE `entry` = 56712 AND `HealthModifier` BETWEEN 0.2175 AND 0.2179; -- Angry Spirit, level 194, 20 %
UPDATE `creature_template` SET `HealthModifier` = 1.18112 WHERE `entry` = 57403 AND `HealthModifier` BETWEEN 0.1179 AND 0.1183; -- Hungry Silkworm, level 206, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.16256 WHERE `entry` = 58409 AND `HealthModifier` BETWEEN 0.5811 AND 0.5815; -- Essence of Despair, level 204, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.21775 WHERE `entry` = 58881 AND `HealthModifier` BETWEEN 0.6087 AND 0.6091; -- Viseclaw Scuttler, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.21775 WHERE `entry` = 58938 AND `HealthModifier` BETWEEN 0.6087 AND 0.6091; -- Sha-Haunted Tiger Cub, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.55839 WHERE `entry` = 58992 AND `HealthModifier` BETWEEN 0.1556 AND 0.156; -- Shado-Pan Trainee, level 228, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.08861 WHERE `entry` = 59103 AND `HealthModifier` BETWEEN 0.1087 AND 0.1091; -- Forest Cub, level 194, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.11813 WHERE `entry` = 59110 AND `HealthModifier` BETWEEN 0.1116 AND 0.112; -- Fox Pup, level 198, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 59680 AND `HealthModifier` BETWEEN 0.534 AND 0.5344; -- Battle Goat, level 213, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.11813 WHERE `entry` = 59748 AND `HealthModifier` BETWEEN 0.2793 AND 0.2797; -- Thunderfist Young, level 198, 25 %
UPDATE `creature_template` SET `HealthModifier` = 1.11813 WHERE `entry` = 59754 AND `HealthModifier` BETWEEN 0.5589 AND 0.5593; -- Mottled Caterpillar, level 198, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 60010 AND `HealthModifier` BETWEEN 0.534 AND 0.5344; -- Battle Goat, level 213, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.27479 WHERE `entry` = 60131 AND `HealthModifier` BETWEEN 0.3185 AND 0.3189; -- Spirit Worg, level 210, 25 %
UPDATE `creature_template` SET `HealthModifier` = 1.55839 WHERE `entry` = 60373 AND `HealthModifier` BETWEEN 0.779 AND 0.7794; -- Reanimated Quilen, level 228, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.27479 WHERE `entry` = 60511 AND `HealthModifier` BETWEEN 0.6372 AND 0.6376; -- Wild Mountain Kid, level 210, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 60748 AND `HealthModifier` BETWEEN 0.534 AND 0.5344; -- Battle Goat, level 213, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.38881 WHERE `entry` = 60756 AND `HealthModifier` BETWEEN 0.6942 AND 0.6946; -- Osul Mistbreaker, level 216, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.38881 WHERE `entry` = 60758 AND `HealthModifier` BETWEEN 0.1387 AND 0.1391; -- Small Swamp Rodent, level 216, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.14034 WHERE `entry` = 60783 AND `HealthModifier` BETWEEN 0.2279 AND 0.2283; -- Longfang Pack Wolf, level 201, 20 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 60800 AND `HealthModifier` BETWEEN 0.4005 AND 0.4009; -- Tamed Hyena, level 213, 30 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 60909 AND `HealthModifier` BETWEEN 0.4005 AND 0.4009; -- Knucklethump Spectator, level 213, 30 %
UPDATE `creature_template` SET `HealthModifier` = 1.27479 WHERE `entry` = 61070 AND `HealthModifier` BETWEEN 0.5097 AND 0.5101; -- Explosive Hatred, level 210, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.55839 WHERE `entry` = 62285 AND `HealthModifier` BETWEEN 0.3115 AND 0.3119; -- Shan'ze Ancestor, level 228, 20 %
UPDATE `creature_template` SET `HealthModifier` = 1.55839 WHERE `entry` = 62448 AND `HealthModifier` BETWEEN 0.6232 AND 0.6236; -- Onyx Stormclaw, level 228, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.51023 WHERE `entry` = 63827 AND `HealthModifier` BETWEEN 0.7549 AND 0.7553; -- Young Bluehide Mushan, level 222, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 64639 AND `HealthModifier` BETWEEN 0.6676 AND 0.668; -- Amani Outrider, level 213, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.51023 WHERE `entry` = 65330 AND `HealthModifier` BETWEEN 0.6039 AND 0.6043; -- Trained Brineshell Snapper, level 222, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.21775 WHERE `entry` = 65802 AND `HealthModifier` BETWEEN 0.6087 AND 0.6091; -- Krasari Hissing Wasp, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.16256 WHERE `entry` = 66096 AND `HealthModifier` BETWEEN 0.6392 AND 0.6396; -- Sungraze Mushan Calf, level 204, 55 %
UPDATE `creature_template` SET `HealthModifier` = 1.33553 WHERE `entry` = 66142 AND `HealthModifier` BETWEEN 0.6676 AND 0.668; -- Gurubashi Raptor, level 213, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.14034 WHERE `entry` = 66208 AND `HealthModifier` BETWEEN 0.57 AND 0.5704; -- Wild Shaghorn Calf, level 201, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.43859 WHERE `entry` = 66882 AND `HealthModifier` BETWEEN 0.7191 AND 0.7195; -- Sea Strider, level 219, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.21775 WHERE `entry` = 66892 AND `HealthModifier` BETWEEN 0.6087 AND 0.6091; -- Fallstrider, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.14034 WHERE `entry` = 66895 AND `HealthModifier` BETWEEN 0.57 AND 0.5704; -- River Strider, level 201, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.08861 WHERE `entry` = 66898 AND `HealthModifier` BETWEEN 0.5441 AND 0.5445; -- Stream Strider, level 194, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.55856 WHERE `entry` = 67704 AND `HealthModifier` BETWEEN 0.7791 AND 0.7795; -- Barbtail Beaver, level 229, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.55856 WHERE `entry` = 70422 AND `HealthModifier` BETWEEN 0.3115 AND 0.3119; -- Zandalari Fleshrender, level 229, 20 %

-- map 750
UPDATE `creature_template` SET `HealthModifier` = 1.31381 WHERE `entry` = 3611620 AND `HealthModifier` BETWEEN 0.5253 AND 0.5257; -- Spectral Marauder, level 158, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.88688 WHERE `entry` = 3633266 AND `HealthModifier` BETWEEN 0.5659 AND 0.5663; -- Wounded Mor'shan Defender, level 98, 30 %
UPDATE `creature_template` SET `HealthModifier` = 1.88688 WHERE `entry` = 3633440 AND `HealthModifier` BETWEEN 0.1885 AND 0.1889; -- Demoralized Peon, level 98, 10 %
UPDATE `creature_template` SET `HealthModifier` = 1.06468 WHERE `entry` = 3640066 AND `HealthModifier` BETWEEN 0.2127 AND 0.2131; -- Wailing Weed, level 113, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.949169 WHERE `entry` = 3652680 AND `HealthModifier` BETWEEN 0.0947 AND 0.0951; -- Cinderling, level 125, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.949169 WHERE `entry` = 3653152 AND `HealthModifier` BETWEEN 0.3795 AND 0.3799; -- Charhound, level 125, 40 %
UPDATE `creature_template` SET `HealthModifier` = 2.31969 WHERE `entry` = 3702321 AND `HealthModifier` BETWEEN 1.1596 AND 1.16; -- Foreststrider Fledgling, level 81, 50 %
UPDATE `creature_template` SET `HealthModifier` = 1.06787 WHERE `entry` = 3747369 AND `HealthModifier` BETWEEN 0.5337 AND 0.5341; -- Jadefire Imp, level 96, 50 %

-- map 751
UPDATE `creature_template` SET `HealthModifier` = 0.909676 WHERE `entry` = 4102721 AND `HealthModifier` BETWEEN 0.4546 AND 0.455; -- Forsaken Bodyguard, level 147, 50 %

-- map 753
UPDATE `creature_template` SET `HealthModifier` = 1.01421 WHERE `entry` = 4309776 AND `HealthModifier` BETWEEN 0.4055 AND 0.4059; -- Flamekin Spitter, level 181, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.0375 WHERE `entry` = 4309777 AND `HealthModifier` BETWEEN 0.4148 AND 0.4152; -- Flamekin Sprite, level 186, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.01421 WHERE `entry` = 4309778 AND `HealthModifier` BETWEEN 0.4055 AND 0.4059; -- Flamekin Torcher, level 181, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.01421 WHERE `entry` = 4309779 AND `HealthModifier` BETWEEN 0.4055 AND 0.4059; -- Flamekin Rager, level 181, 40 %

-- Cavern Serpent, damage
UPDATE `creature_template` SET `DamageModifier` = 0.8038 WHERE `entry` = 49159 AND `DamageModifier` BETWEEN 0.4017 AND 0.4021;
