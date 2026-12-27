-- Naxxramas (map 2921) becomes a level 160 raid: levels, health and weapon damage.
-- For acore_world. Safe to run twice. Way back: 10_level_160_creatures_undo.sql
-- NOT YET: runs together with the new spells (Spell.dbc, ids 947001 to 947140) and the build that knows them.
--
-- Bosses 163, trash 160 to 162. Health: 30 times the level 60 value for bosses (Patchwerk 120 million for 40 players; smaller raids get less,
-- DC.RaidFlex.Maps), 15 times for trash, which does not shrink with the raid. Weapon damage: a boss hits for about 22,000 a second before armor.
-- Column exp is 2 as in the other raids above 80: the raid has its own spells now, none takes its strength from that column.
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 1304.6118, `DamageModifier` = 8.7607 WHERE `entry` = 351000; -- Thaddius
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 97.8459, `DamageModifier` = 7.9435 WHERE `entry` = 351001; -- Stalagg
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 97.8459, `DamageModifier` = 8.0951 WHERE `entry` = 351002; -- Feugen
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 423.9988, `DamageModifier` = 6.2687 WHERE `entry` = 351003; -- Grobbulus
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 326.1529, `DamageModifier` = 8.0951 WHERE `entry` = 351004; -- Gluth
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 358.7682, `DamageModifier` = 7.4107 WHERE `entry` = 351005; -- Heigan the Unclean
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 293.5376, `DamageModifier` = 7.4107 WHERE `entry` = 351006; -- Maexxna
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 260.9224, `DamageModifier` = 7.4107 WHERE `entry` = 351007; -- Grand Widow Faerlina
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 326.1529, `DamageModifier` = 7.4107 WHERE `entry` = 351008; -- Noth the Plaguebringer
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 326.1529, `DamageModifier` = 6.582 WHERE `entry` = 351009; -- Anub'Rekhan
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 4.7031, `DamageModifier` = 4.1189 WHERE `entry` = 351010; -- Dread Creeper
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5.6437, `DamageModifier` = 3.8587 WHERE `entry` = 351011; -- Carrion Spinner
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 9.4062, `DamageModifier` = 5.1108 WHERE `entry` = 351012; -- Venom Stalker
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 1.5677, `DamageModifier` = 3.5925 WHERE `entry` = 351013; -- Infectious Skitterer
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 14.1093, `DamageModifier` = 7.1426 WHERE `entry` = 351014; -- Crypt Reaver
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 10.9739, `DamageModifier` = 5.1108 WHERE `entry` = 351015; -- Tomb Horror
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 3.2874, `DamageModifier` = 2.0817 WHERE `entry` = 351016; -- Naxxramas Cultist
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 3.2874, `DamageModifier` = 2.0817 WHERE `entry` = 351017; -- Naxxramas Acolyte
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 619.6906, `DamageModifier` = 11.2755 WHERE `entry` = 351018; -- Sapphiron
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 626.2606, `DamageModifier` = 7.7024 WHERE `entry` = 351019; -- Kel'Thuzad
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 1043.6894, `DamageModifier` = 6.2316 WHERE `entry` = 351020; -- Loatheb
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 8.7791, `DamageModifier` = 4.8693 WHERE `entry` = 351021; -- Patchwork Golem
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 10.6604, `DamageModifier` = 4.6238 WHERE `entry` = 351022; -- Bile Retcher
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5.0167, `DamageModifier` = 2.4491 WHERE `entry` = 351023; -- Mad Scientist
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 4.478, `DamageModifier` = 4.2027 WHERE `entry` = 351024; -- Living Monstrosity
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 4.3009, `DamageModifier` = 2.4276 WHERE `entry` = 351025; -- Surgical Assistant
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 1.2288, `DamageModifier` = 3.3534 WHERE `entry` = 351026; -- Embalming Slime
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 14.6769, `DamageModifier` = 4.919 WHERE `entry` = 351027; -- Stitched Spewer
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 782.7671, `DamageModifier` = 6.7045 WHERE `entry` = 351028; -- Patchwerk
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 7.9964, `DamageModifier` = 4.6482 WHERE `entry` = 351029; -- Sludge Belcher
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5.6437, `DamageModifier` = 3.8587 WHERE `entry` = 351030; -- Plague Beast
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 1.0752, `DamageModifier` = 1.4471 WHERE `entry` = 351031; -- Frenzied Bat
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 1.0752, `DamageModifier` = 1.1662 WHERE `entry` = 351032; -- Plagued Bat
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.3072, `DamageModifier` = 2.0971 WHERE `entry` = 351033; -- Diseased Maggot
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.3072, `DamageModifier` = 2.1923 WHERE `entry` = 351034; -- Rotting Maggot
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 78.2826, `DamageModifier` = 4.1612 WHERE `entry` = 351035; -- Gothik the Harvester
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 391.3835, `DamageModifier` = 13.6143 WHERE `entry` = 351036; -- Instructor Razuvious
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 104.3689, `DamageModifier` = 6.2687 WHERE `entry` = 351037; -- Highlord Mograine
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 97.8459, `DamageModifier` = 5.6713 WHERE `entry` = 351038; -- Sir Zeliek
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 117.4151, `DamageModifier` = 4.4064 WHERE `entry` = 351039; -- Thane Korth'azz
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 97.8459, `DamageModifier` = 5.6713 WHERE `entry` = 351040; -- Lady Blaumeux
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 4.3896, `DamageModifier` = 3.9374 WHERE `entry` = 351041; -- Skeletal Steed
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.4608, `DamageModifier` = 1.7668 WHERE `entry` = 351043; -- Unrelenting Trainee
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 2.038, `DamageModifier` = 4.1189 WHERE `entry` = 351044; -- Unrelenting Deathknight
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 2.5592, `DamageModifier` = 3.4166 WHERE `entry` = 351045; -- Unrelenting Rider
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 0.5016, `DamageModifier` = 1.2795 WHERE `entry` = 351046; -- Spectral Trainee
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 9.4062, `DamageModifier` = 4.3371 WHERE `entry` = 351048; -- Deathknight Captain
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 7.525, `DamageModifier` = 4.448 WHERE `entry` = 351049; -- Deathknight
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 1.5993, `DamageModifier` = 4.1407 WHERE `entry` = 351050; -- Spectral Deathknight
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 2.9354, `DamageModifier` = 5.3434 WHERE `entry` = 351051; -- Spectral Horse
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 0.9785, `DamageModifier` = 3.636 WHERE `entry` = 351052; -- Spectral Rider
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 2.5083, `DamageModifier` = 3.8587 WHERE `entry` = 351053; -- Risen Deathknight
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 2.5083, `DamageModifier` = 3.8587 WHERE `entry` = 351054; -- Dark Touched Warrior
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 11.2866, `DamageModifier` = 4.5482 WHERE `entry` = 351055; -- Deathknight Cavalier
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5.6437, `DamageModifier` = 3.8587 WHERE `entry` = 351056; -- Shade of Naxxramas
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 4.931, `DamageModifier` = 2.0817 WHERE `entry` = 351057; -- Necro Knight
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 3.7625, `DamageModifier` = 4.4116 WHERE `entry` = 351058; -- Bony Construct
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 26.3353, `DamageModifier` = 3.619 WHERE `entry` = 351059; -- Stoneskin Gargoyle
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 5.0167, `DamageModifier` = 2.4491 WHERE `entry` = 351060; -- Skeletal Smith
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 11.2875, `DamageModifier` = 5.3356 WHERE `entry` = 351061; -- Unholy Axe
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 8.7791, `DamageModifier` = 4.009 WHERE `entry` = 351062; -- Unholy Staff
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 9.4062, `DamageModifier` = 6.5636 WHERE `entry` = 351063; -- Unholy Swords
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 14.1093, `DamageModifier` = 8.1892 WHERE `entry` = 351064; -- Plague Slime
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 9.4062, `DamageModifier` = 5.4661 WHERE `entry` = 351065; -- Infectious Ghoul
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.4026, `DamageModifier` = 0.2573 WHERE `entry` = 351066; -- Spore
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 4.9153, `DamageModifier` = 5.1047 WHERE `entry` = 351067; -- Fallout Slime
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 2.5083, `DamageModifier` = 1.8069 WHERE `entry` = 351068; -- Mutated Grub
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 12.2884, `DamageModifier` = 1.2621 WHERE `entry` = 351069; -- Zombie Chow
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 6.3981, `DamageModifier` = 3.9771 WHERE `entry` = 351070; -- Necropolis Acolyte
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 15.3605, `DamageModifier` = 4.2909 WHERE `entry` = 351071; -- Sewage Slime
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.3072, `DamageModifier` = 0.3775 WHERE `entry` = 351073; -- Soldier of the Frozen Wastes
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 9.0593, `DamageModifier` = 6.8835 WHERE `entry` = 351074; -- Unstoppable Abomination
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 7.0461, `DamageModifier` = 0.562 WHERE `entry` = 351075; -- Soul Weaver
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 60.395, `DamageModifier` = 3.6698 WHERE `entry` = 351076; -- Guardian of Icecrown
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 25.0813, `DamageModifier` = 3.7315 WHERE `entry` = 351077; -- Plagued Gargoyle
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 9.4062, `DamageModifier` = 5.4661 WHERE `entry` = 351078; -- Plagued Ghoul
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 1.0066, `DamageModifier` = 0.2573 WHERE `entry` = 351079; -- Web Wrap
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 12.3276, `DamageModifier` = 5.4082 WHERE `entry` = 351080; -- Naxxramas Follower
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 10.9579, `DamageModifier` = 4.1388 WHERE `entry` = 351081; -- Naxxramas Worshipper
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 20.3802, `DamageModifier` = 4.7961 WHERE `entry` = 351082; -- Crypt Guard
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.6039, `DamageModifier` = 1.2621 WHERE `entry` = 351083; -- Corpse Scarab
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 9.2163, `DamageModifier` = 4.3462 WHERE `entry` = 351084; -- Deathknight Understudy
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 2.1916, `DamageModifier` = 2.0065 WHERE `entry` = 351085; -- Plagued Guardian
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 3.4489, `DamageModifier` = 3.0389 WHERE `entry` = 351086; -- Plagued Champion
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 3.1354, `DamageModifier` = 3.1226 WHERE `entry` = 351087; -- Plagued Warrior
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 0.4026, `DamageModifier` = 1.4471 WHERE `entry` = 351088; -- Maexxna Spiderling
UPDATE `creature_template` SET `minlevel` = 163, `maxlevel` = 163, `exp` = 2, `HealthModifier` = 0.4403, `DamageModifier` = 0.0406 WHERE `entry` = 351089; -- Grobbulus Cloud
UPDATE `creature_template` SET `minlevel` = 161, `maxlevel` = 161, `exp` = 2, `HealthModifier` = 0.9973, `DamageModifier` = 1.4863 WHERE `entry` = 351090; -- Eye Stalk
UPDATE `creature_template` SET `minlevel` = 162, `maxlevel` = 162, `exp` = 2, `HealthModifier` = 0.3952, `DamageModifier` = 0.5538 WHERE `entry` = 351091; -- Lightning Totem
UPDATE `creature_template` SET `minlevel` = 160, `maxlevel` = 160, `exp` = 2, `HealthModifier` = 2.6842, `DamageModifier` = 5.7651 WHERE `entry` = 351092; -- Ghost of Naxxramas

UPDATE `dungeon_access_template` SET `min_level` = 160 WHERE `map_id` = 2921 AND `difficulty` = 2;
