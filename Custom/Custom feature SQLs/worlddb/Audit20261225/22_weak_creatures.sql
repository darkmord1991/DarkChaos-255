-- Weak creatures get their weak health back, and the serpents of Dark Ritualist Zakahn stop killing everybody
--
-- In the original these creatures have a tenth to 60 % of the health of a normal one: summoned helpers, pups, spirits that come in
-- packs. The import of Uldum, the Twilight Highlands, Pandaria and a few places of the maps 750, 751 and 753 gave all of them the
-- health of a normal creature. New value = value of today x the factor of the original (at least a tenth).
-- Quest 28611 "The Defilers' Ritual" (Uldum): Zakahn calls five Cavern Serpents at 75 % of his health and five more at 35 %. As full
-- creatures they killed 39 of the 62 bots that fought him since 12-24. They get 35 % of the health, and half the damage, as ten come.
-- Not touched: elites and bosses, critters, friendly creatures, creatures of dungeons and raids, everything up to level 80.
--
-- Database: acore_world. Can be run again. Active after a restart of the worldserver.
-- Way back: 22_weak_creatures_revert.sql

-- Uldum and Twilight Highlands
UPDATE `creature_template` SET `HealthModifier` = 0.0911 WHERE `entry` = 40666 AND `HealthModifier` BETWEEN 0.9113 AND 0.9117; -- Duneclaw Broodling, level 160, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.1988 WHERE `entry` = 42521 AND `HealthModifier` BETWEEN 0.993818 AND 0.994218; -- Jaspertip Swarmer, level 126, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.0994 WHERE `entry` = 42523 AND `HealthModifier` BETWEEN 0.993818 AND 0.994218; -- Stone Bat, level 126, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.497 WHERE `entry` = 42543 AND `HealthModifier` BETWEEN 0.993818 AND 0.994218; -- Crystal Gorged Basilisk, level 126, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5212 WHERE `entry` = 43578 AND `HealthModifier` BETWEEN 1.0421 AND 1.0425; -- Dragonmaw Merchant, level 188, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4564 WHERE `entry` = 43941 AND `HealthModifier` BETWEEN 0.9126 AND 0.913; -- Dragonmaw Worker, level 171, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.2738 WHERE `entry` = 45187 AND `HealthModifier` BETWEEN 0.9126 AND 0.913; -- Axebite Grunt, level 171, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.2738 WHERE `entry` = 45189 AND `HealthModifier` BETWEEN 0.9126 AND 0.913; -- Highbank Skirmisher, level 171, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.5071 WHERE `entry` = 45748 AND `HealthModifier` BETWEEN 1.01401 AND 1.01441; -- Twilight Wyrmkiller, level 181, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4557 WHERE `entry` = 46126 AND `HealthModifier` BETWEEN 0.9113 AND 0.9117; -- Turquoise Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4557 WHERE `entry` = 46127 AND `HealthModifier` BETWEEN 0.9113 AND 0.9117; -- Sapphire Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4557 WHERE `entry` = 46128 AND `HealthModifier` BETWEEN 0.9113 AND 0.9117; -- Emerald Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4557 WHERE `entry` = 46129 AND `HealthModifier` BETWEEN 0.9113 AND 0.9117; -- Amethyst Scarab, level 160, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4749 WHERE `entry` = 46526 AND `HealthModifier` BETWEEN 0.949632 AND 0.950032; -- Twilight Shadeprowler, level 176, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4749 WHERE `entry` = 46527 AND `HealthModifier` BETWEEN 0.949632 AND 0.950032; -- Twilight Ambusher, level 176, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.1823 WHERE `entry` = 46927 AND `HealthModifier` BETWEEN 0.9113 AND 0.9117; -- Cursed Expedition Member, level 160, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.1826 WHERE `entry` = 46971 AND `HealthModifier` BETWEEN 0.9126 AND 0.913; -- Highland Doe, level 171, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.4563 WHERE `entry` = 47067 AND `HealthModifier` BETWEEN 0.9123 AND 0.9127; -- Schnottz Rifleman, level 168, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4563 WHERE `entry` = 47726 AND `HealthModifier` BETWEEN 0.9123 AND 0.9127; -- Tiger, level 168, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.0913 WHERE `entry` = 47740 AND `HealthModifier` BETWEEN 0.9123 AND 0.9127; -- Viper, level 168, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.095 WHERE `entry` = 47823 AND `HealthModifier` BETWEEN 0.949632 AND 0.950032; -- Wailing Dead, level 176, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.095 WHERE `entry` = 47824 AND `HealthModifier` BETWEEN 0.949632 AND 0.950032; -- Tormented Dead, level 176, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.2028 WHERE `entry` = 48106 AND `HealthModifier` BETWEEN 1.01401 AND 1.01441; -- Boot Spider, level 181, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.3113 WHERE `entry` = 48394 AND `HealthModifier` BETWEEN 1.0373 AND 1.0377; -- Obsidian Whelp, level 186, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.2895 WHERE `entry` = 48476 AND `HealthModifier` BETWEEN 1.0421 AND 1.0425; -- Firebeard War Gryphon, level 188, 28 %
UPDATE `creature_template` SET `HealthModifier` = 0.3192 WHERE `entry` = 49159 AND `HealthModifier` BETWEEN 0.9118 AND 0.9122; -- Cavern Serpent, level 164, 35 %
UPDATE `creature_template` SET `HealthModifier` = 0.1824 WHERE `entry` = 49281 AND `HealthModifier` BETWEEN 0.9118 AND 0.9122; -- Neferset Scout, level 164, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.4564 WHERE `entry` = 49567 AND `HealthModifier` BETWEEN 0.9126 AND 0.913; -- Dragonmaw Worker, level 171, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.4564 WHERE `entry` = 49569 AND `HealthModifier` BETWEEN 0.9126 AND 0.913; -- Dragonmaw Porter, level 171, 50 %

-- Pandaria
UPDATE `creature_template` SET `HealthModifier` = 0.5443 WHERE `entry` = 56283 AND `HealthModifier` BETWEEN 1.08841 AND 1.08881; -- Tigerfly, level 194, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.465 WHERE `entry` = 56531 AND `HealthModifier` BETWEEN 1.16236 AND 1.16276; -- Tawnyhide Doe, level 204, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.5443 WHERE `entry` = 56543 AND `HealthModifier` BETWEEN 1.08841 AND 1.08881; -- Brittle Greenstone Gorger, level 194, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.2177 WHERE `entry` = 56712 AND `HealthModifier` BETWEEN 1.08841 AND 1.08881; -- Angry Spirit, level 194, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.1181 WHERE `entry` = 57403 AND `HealthModifier` BETWEEN 1.18092 AND 1.18132; -- Hungry Silkworm, level 206, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.5813 WHERE `entry` = 58409 AND `HealthModifier` BETWEEN 1.16236 AND 1.16276; -- Essence of Despair, level 204, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6089 WHERE `entry` = 58881 AND `HealthModifier` BETWEEN 1.21755 AND 1.21795; -- Viseclaw Scuttler, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6089 WHERE `entry` = 58938 AND `HealthModifier` BETWEEN 1.21755 AND 1.21795; -- Sha-Haunted Tiger Cub, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.1558 WHERE `entry` = 58992 AND `HealthModifier` BETWEEN 1.55819 AND 1.55859; -- Shado-Pan Trainee, level 228, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.1089 WHERE `entry` = 59103 AND `HealthModifier` BETWEEN 1.08841 AND 1.08881; -- Forest Cub, level 194, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.1118 WHERE `entry` = 59110 AND `HealthModifier` BETWEEN 1.11793 AND 1.11833; -- Fox Pup, level 198, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.5342 WHERE `entry` = 59680 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Battle Goat, level 213, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.2795 WHERE `entry` = 59748 AND `HealthModifier` BETWEEN 1.11793 AND 1.11833; -- Thunderfist Young, level 198, 25 %
UPDATE `creature_template` SET `HealthModifier` = 0.5591 WHERE `entry` = 59754 AND `HealthModifier` BETWEEN 1.11793 AND 1.11833; -- Mottled Caterpillar, level 198, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5342 WHERE `entry` = 60010 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Battle Goat, level 213, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.3187 WHERE `entry` = 60131 AND `HealthModifier` BETWEEN 1.27459 AND 1.27499; -- Spirit Worg, level 210, 25 %
UPDATE `creature_template` SET `HealthModifier` = 0.7792 WHERE `entry` = 60373 AND `HealthModifier` BETWEEN 1.55819 AND 1.55859; -- Reanimated Quilen, level 228, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6374 WHERE `entry` = 60511 AND `HealthModifier` BETWEEN 1.27459 AND 1.27499; -- Wild Mountain Kid, level 210, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5342 WHERE `entry` = 60748 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Battle Goat, level 213, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.6944 WHERE `entry` = 60756 AND `HealthModifier` BETWEEN 1.38861 AND 1.38901; -- Osul Mistbreaker, level 216, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.1389 WHERE `entry` = 60758 AND `HealthModifier` BETWEEN 1.38861 AND 1.38901; -- Small Swamp Rodent, level 216, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.2281 WHERE `entry` = 60783 AND `HealthModifier` BETWEEN 1.14014 AND 1.14054; -- Longfang Pack Wolf, level 201, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.4007 WHERE `entry` = 60800 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Tamed Hyena, level 213, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.4007 WHERE `entry` = 60909 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Knucklethump Spectator, level 213, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.5099 WHERE `entry` = 61070 AND `HealthModifier` BETWEEN 1.27459 AND 1.27499; -- Explosive Hatred, level 210, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.3117 WHERE `entry` = 62285 AND `HealthModifier` BETWEEN 1.55819 AND 1.55859; -- Shan'ze Ancestor, level 228, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.6234 WHERE `entry` = 62448 AND `HealthModifier` BETWEEN 1.55819 AND 1.55859; -- Onyx Stormclaw, level 228, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.7551 WHERE `entry` = 63827 AND `HealthModifier` BETWEEN 1.51003 AND 1.51043; -- Young Bluehide Mushan, level 222, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6678 WHERE `entry` = 64639 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Amani Outrider, level 213, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6041 WHERE `entry` = 65330 AND `HealthModifier` BETWEEN 1.51003 AND 1.51043; -- Trained Brineshell Snapper, level 222, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.6089 WHERE `entry` = 65802 AND `HealthModifier` BETWEEN 1.21755 AND 1.21795; -- Krasari Hissing Wasp, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6394 WHERE `entry` = 66096 AND `HealthModifier` BETWEEN 1.16236 AND 1.16276; -- Sungraze Mushan Calf, level 204, 55 %
UPDATE `creature_template` SET `HealthModifier` = 0.6678 WHERE `entry` = 66142 AND `HealthModifier` BETWEEN 1.33533 AND 1.33573; -- Gurubashi Raptor, level 213, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5702 WHERE `entry` = 66208 AND `HealthModifier` BETWEEN 1.14014 AND 1.14054; -- Wild Shaghorn Calf, level 201, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.7193 WHERE `entry` = 66882 AND `HealthModifier` BETWEEN 1.43839 AND 1.43879; -- Sea Strider, level 219, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.6089 WHERE `entry` = 66892 AND `HealthModifier` BETWEEN 1.21755 AND 1.21795; -- Fallstrider, level 207, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5702 WHERE `entry` = 66895 AND `HealthModifier` BETWEEN 1.14014 AND 1.14054; -- River Strider, level 201, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5443 WHERE `entry` = 66898 AND `HealthModifier` BETWEEN 1.08841 AND 1.08881; -- Stream Strider, level 194, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.7793 WHERE `entry` = 67704 AND `HealthModifier` BETWEEN 1.55836 AND 1.55876; -- Barbtail Beaver, level 229, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.3117 WHERE `entry` = 70422 AND `HealthModifier` BETWEEN 1.55836 AND 1.55876; -- Zandalari Fleshrender, level 229, 20 %

-- map 750
UPDATE `creature_template` SET `HealthModifier` = 0.5255 WHERE `entry` = 3611620 AND `HealthModifier` BETWEEN 1.31361 AND 1.31401; -- Spectral Marauder, level 158, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.5661 WHERE `entry` = 3633266 AND `HealthModifier` BETWEEN 1.88668 AND 1.88708; -- Wounded Mor'shan Defender, level 98, 30 %
UPDATE `creature_template` SET `HealthModifier` = 0.1887 WHERE `entry` = 3633440 AND `HealthModifier` BETWEEN 1.88668 AND 1.88708; -- Demoralized Peon, level 98, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.2129 WHERE `entry` = 3640066 AND `HealthModifier` BETWEEN 1.06448 AND 1.06488; -- Wailing Weed, level 113, 20 %
UPDATE `creature_template` SET `HealthModifier` = 0.0949 WHERE `entry` = 3652680 AND `HealthModifier` BETWEEN 0.948969 AND 0.949369; -- Cinderling, level 125, 10 %
UPDATE `creature_template` SET `HealthModifier` = 0.3797 WHERE `entry` = 3653152 AND `HealthModifier` BETWEEN 0.948969 AND 0.949369; -- Charhound, level 125, 40 %
UPDATE `creature_template` SET `HealthModifier` = 1.1598 WHERE `entry` = 3702321 AND `HealthModifier` BETWEEN 2.31949 AND 2.31989; -- Foreststrider Fledgling, level 81, 50 %
UPDATE `creature_template` SET `HealthModifier` = 0.5339 WHERE `entry` = 3747369 AND `HealthModifier` BETWEEN 1.06767 AND 1.06807; -- Jadefire Imp, level 96, 50 %

-- map 751
UPDATE `creature_template` SET `HealthModifier` = 0.4548 WHERE `entry` = 4102721 AND `HealthModifier` BETWEEN 0.909476 AND 0.909876; -- Forsaken Bodyguard, level 147, 50 %

-- map 753
UPDATE `creature_template` SET `HealthModifier` = 0.4057 WHERE `entry` = 4309776 AND `HealthModifier` BETWEEN 1.01401 AND 1.01441; -- Flamekin Spitter, level 181, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.415 WHERE `entry` = 4309777 AND `HealthModifier` BETWEEN 1.0373 AND 1.0377; -- Flamekin Sprite, level 186, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.4057 WHERE `entry` = 4309778 AND `HealthModifier` BETWEEN 1.01401 AND 1.01441; -- Flamekin Torcher, level 181, 40 %
UPDATE `creature_template` SET `HealthModifier` = 0.4057 WHERE `entry` = 4309779 AND `HealthModifier` BETWEEN 1.01401 AND 1.01441; -- Flamekin Rager, level 181, 40 %

-- Cavern Serpent, damage
UPDATE `creature_template` SET `DamageModifier` = 0.4019 WHERE `entry` = 49159 AND `DamageModifier` BETWEEN 0.8036 AND 0.804;
