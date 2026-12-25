-- Longer boss fights in the five-mans of the Broken Isles and of the Cataclysm: more health, about 40 seconds for five bots
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Eye of Azshara
UPDATE `creature_template` SET `HealthModifier` = 63.3635 WHERE `entry` = 91784 AND `HealthModifier` BETWEEN 16.7185993 - 0.01 AND 16.7185993 + 0.01; -- Warlord Parjesh, normal
UPDATE `creature_template` SET `HealthModifier` = 69.8 WHERE `entry` = 91789 AND `HealthModifier` BETWEEN 20.8981991 - 0.01 AND 20.8981991 + 0.01; -- Lady Hatecoil, normal
UPDATE `creature_template` SET `HealthModifier` = 68.4864 WHERE `entry` = 91797 AND `HealthModifier` BETWEEN 22.0923996 - 0.01 AND 22.0923996 + 0.01; -- King Deepbeard, normal
UPDATE `creature_template` SET `HealthModifier` = 49.1108 WHERE `entry` = 91808 AND `HealthModifier` BETWEEN 20.8981991 - 0.01 AND 20.8981991 + 0.01; -- Serpentrix, normal
UPDATE `creature_template` SET `HealthModifier` = 136.4954 WHERE `entry` = 96028 AND `HealthModifier` BETWEEN 107.4767 - 0.01 AND 107.4767 + 0.01; -- Wrath of Azshara, normal

-- Neltharion's Lair
UPDATE `creature_template` SET `HealthModifier` = 78.0122 WHERE `entry` = 91003 AND `HealthModifier` BETWEEN 25.7465992 - 0.01 AND 25.7465992 + 0.01; -- Rokmora, normal
UPDATE `creature_template` SET `HealthModifier` = 74.1502 WHERE `entry` = 91004 AND `HealthModifier` BETWEEN 25.7465992 - 0.01 AND 25.7465992 + 0.01; -- Ularogg Cragshaper, normal
UPDATE `creature_template` SET `HealthModifier` = 80.3294 WHERE `entry` = 91005 AND `HealthModifier` BETWEEN 25.7465992 - 0.01 AND 25.7465992 + 0.01; -- Naraxas, normal
UPDATE `creature_template` SET `HealthModifier` = 77.0267 WHERE `entry` = 91007 AND `HealthModifier` BETWEEN 27.2178993 - 0.01 AND 27.2178993 + 0.01; -- Dargrul, normal

-- Darkheart Thicket
UPDATE `creature_template` SET `HealthModifier` = 82.1509 WHERE `entry` = 96512 AND `HealthModifier` BETWEEN 28.3278999 - 0.01 AND 28.3278999 + 0.01; -- Archdruid Glaidalis, normal
UPDATE `creature_template` SET `HealthModifier` = 77.4116 WHERE `entry` = 99192 AND `HealthModifier` BETWEEN 25.2978992 - 0.01 AND 25.2978992 + 0.01; -- Shade of Xavius, normal
UPDATE `creature_template` SET `HealthModifier` = 79.6882 WHERE `entry` = 99200 AND `HealthModifier` BETWEEN 22.7031994 - 0.01 AND 22.7031994 + 0.01; -- Dresaron, normal
UPDATE `creature_template` SET `HealthModifier` = 69.9259 WHERE `entry` = 103344 AND `HealthModifier` BETWEEN 22.7031994 - 0.01 AND 22.7031994 + 0.01; -- Oakheart, normal

-- Halls of Valor
UPDATE `creature_template` SET `HealthModifier` = 101.2539 WHERE `entry` = 94960 AND `HealthModifier` BETWEEN 31.4452991 - 0.01 AND 31.4452991 + 0.01; -- Hymdall, normal
UPDATE `creature_template` SET `HealthModifier` = 92.2219 WHERE `entry` = 95675 AND `HealthModifier` BETWEEN 26.4246006 - 0.01 AND 26.4246006 + 0.01; -- God-King Skovald, normal
UPDATE `creature_template` SET `HealthModifier` = 482.0486 WHERE `entry` = 95676 AND `HealthModifier` BETWEEN 140.130402 - 0.01 AND 140.130402 + 0.01; -- Odyn, normal
UPDATE `creature_template` SET `HealthModifier` = 63.6192 WHERE `entry` = 95833 AND `HealthModifier` BETWEEN 28.0261002 - 0.01 AND 28.0261002 + 0.01; -- Hyrja, normal
UPDATE `creature_template` SET `HealthModifier` = 144.134 WHERE `entry` = 99868 AND `HealthModifier` BETWEEN 36.0335007 - 0.01 AND 36.0335007 + 0.01; -- Fenryr, normal

-- Maw of Souls
UPDATE `creature_template` SET `HealthModifier` = 92.8063 WHERE `entry` = 96754 AND `HealthModifier` BETWEEN 30.4283009 - 0.01 AND 30.4283009 + 0.01; -- Harbaron, normal
UPDATE `creature_template` SET `HealthModifier` = 110.9834 WHERE `entry` = 96756 AND `HealthModifier` BETWEEN 28.0261002 - 0.01 AND 28.0261002 + 0.01; -- Ymiron, the Fallen King, normal

-- Vault of the Wardens
UPDATE `creature_template` SET `HealthModifier` = 67.4623 WHERE `entry` = 95885 AND `HealthModifier` BETWEEN 17.5683002 - 0.01 AND 17.5683002 + 0.01; -- Tirathon Saltheril, normal
UPDATE `creature_template` SET `HealthModifier` = 67.5012 WHERE `entry` = 95886 AND `HealthModifier` BETWEEN 20.8981991 - 0.01 AND 20.8981991 + 0.01; -- Ash'Golm, normal
UPDATE `creature_template` SET `HealthModifier` = 68.2118 WHERE `entry` = 95887 AND `HealthModifier` BETWEEN 17.7635002 - 0.01 AND 17.7635002 + 0.01; -- Glazer, normal
UPDATE `creature_template` SET `HealthModifier` = 69.9978 WHERE `entry` = 95888 AND `HealthModifier` BETWEEN 27.5582008 - 0.01 AND 27.5582008 + 0.01; -- Cordana Felsong, normal

-- Black Rook Hold
UPDATE `creature_template` SET `HealthModifier` = 74.9206 WHERE `entry` = 98542 AND `HealthModifier` BETWEEN 22.7031994 - 0.01 AND 22.7031994 + 0.01; -- Amalgam of Souls, normal
UPDATE `creature_template` SET `HealthModifier` = 80.4344 WHERE `entry` = 98696 AND `HealthModifier` BETWEEN 20.1086006 - 0.01 AND 20.1086006 + 0.01; -- Illysanna Ravencrest, normal
UPDATE `creature_template` SET `HealthModifier` = 81.7316 WHERE `entry` = 98949 AND `HealthModifier` BETWEEN 20.4328995 - 0.01 AND 20.4328995 + 0.01; -- Smashspite the Hateful, normal

-- The Arcway
UPDATE `creature_template` SET `HealthModifier` = 98.7794 WHERE `entry` = 98203 AND `HealthModifier` BETWEEN 29.3113995 - 0.01 AND 29.3113995 + 0.01; -- Ivanyr, normal
UPDATE `creature_template` SET `HealthModifier` = 82.3975 WHERE `entry` = 98205 AND `HealthModifier` BETWEEN 32.5681992 - 0.01 AND 32.5681992 + 0.01; -- Corstilax, normal
UPDATE `creature_template` SET `HealthModifier` = 83.2444 WHERE `entry` = 98206 AND `HealthModifier` BETWEEN 29.3113995 - 0.01 AND 29.3113995 + 0.01; -- General Xakal, normal
UPDATE `creature_template` SET `HealthModifier` = 105.1953 WHERE `entry` = 98207 AND `HealthModifier` BETWEEN 32.5681992 - 0.01 AND 32.5681992 + 0.01; -- Nal'tira, normal

-- Violet Hold
UPDATE `creature_template` SET `HealthModifier` = 70.1076 WHERE `entry` = 101950 AND `HealthModifier` BETWEEN 18.1625996 - 0.01 AND 18.1625996 + 0.01; -- Mindflayer Kaahrj, normal
UPDATE `creature_template` SET `HealthModifier` = 70.1529 WHERE `entry` = 101951 AND `HealthModifier` BETWEEN 22.7031994 - 0.01 AND 22.7031994 + 0.01; -- Shivermaw, normal
UPDATE `creature_template` SET `HealthModifier` = 69.3264 WHERE `entry` = 101976 AND `HealthModifier` BETWEEN 19.9787998 - 0.01 AND 19.9787998 + 0.01; -- Millificent Manastorm, normal
UPDATE `creature_template` SET `HealthModifier` = 70.1593 WHERE `entry` = 101995 AND `HealthModifier` BETWEEN 20.7572002 - 0.01 AND 20.7572002 + 0.01; -- Festerface, normal
UPDATE `creature_template` SET `HealthModifier` = 74.5183 WHERE `entry` = 102246 AND `HealthModifier` BETWEEN 20.7572002 - 0.01 AND 20.7572002 + 0.01; -- Anub'esset, normal
UPDATE `creature_template` SET `HealthModifier` = 109.629 WHERE `entry` = 102387 AND `HealthModifier` BETWEEN 36.4216003 - 0.01 AND 36.4216003 + 0.01; -- Sael'orn, normal
UPDATE `creature_template` SET `HealthModifier` = 70.0555 WHERE `entry` = 102431 AND `HealthModifier` BETWEEN 29.1898003 - 0.01 AND 29.1898003 + 0.01; -- Blood-Princess Thal'ena, normal
UPDATE `creature_template` SET `HealthModifier` = 70.1529 WHERE `entry` = 102446 AND `HealthModifier` BETWEEN 22.7031994 - 0.01 AND 22.7031994 + 0.01; -- Fel Lord Betrug, normal

-- Court of Stars
UPDATE `creature_template` SET `HealthModifier` = 73.2131 WHERE `entry` = 104215 AND `HealthModifier` BETWEEN 26.0545006 - 0.01 AND 26.0545006 + 0.01; -- Patrol Captain Gerdo, normal
UPDATE `creature_template` SET `HealthModifier` = 90.2466 WHERE `entry` = 104217 AND `HealthModifier` BETWEEN 27.6830006 - 0.01 AND 27.6830006 + 0.01; -- Talixae Flamewreath, normal
UPDATE `creature_template` SET `HealthModifier` = 90.0594 WHERE `entry` = 104218 AND `HealthModifier` BETWEEN 34.2430992 - 0.01 AND 34.2430992 + 0.01; -- Advisor Melandrus, normal

-- Return to Karazhan
UPDATE `creature_template` SET `HealthModifier` = 102.5431 WHERE `entry` = 113971 AND `HealthModifier` BETWEEN 35.3596992 - 0.01 AND 35.3596992 + 0.01; -- Maiden of Virtue, normal
UPDATE `creature_template` SET `HealthModifier` = 92.1215 WHERE `entry` = 114247 AND `HealthModifier` BETWEEN 41.8734016 - 0.01 AND 41.8734016 + 0.01; -- The Curator, normal
UPDATE `creature_template` SET `HealthModifier` = 88.1854 WHERE `entry` = 114252 AND `HealthModifier` BETWEEN 36.2902985 - 0.01 AND 36.2902985 + 0.01; -- Mana Devourer, normal
UPDATE `creature_template` SET `HealthModifier` = 45.0836 WHERE `entry` = 114260 AND `HealthModifier` BETWEEN 15.8188 - 0.01 AND 15.8188 + 0.01; -- Mrrgria, normal
UPDATE `creature_template` SET `HealthModifier` = 45.0836 WHERE `entry` = 114261 AND `HealthModifier` BETWEEN 15.8188 - 0.01 AND 15.8188 + 0.01; -- Toe Knee, normal
UPDATE `creature_template` SET `HealthModifier` = 43.5483 WHERE `entry` = 114262 AND `HealthModifier` BETWEEN 27.9155998 - 0.01 AND 27.9155998 + 0.01; -- Attumen the Huntsman, normal
UPDATE `creature_template` SET `HealthModifier` = 17.4193 WHERE `entry` = 114264 AND `HealthModifier` BETWEEN 11.1661997 - 0.01 AND 11.1661997 + 0.01; -- Midnight, normal
UPDATE `creature_template` SET `HealthModifier` = 66.8298 WHERE `entry` = 114284 AND `HealthModifier` BETWEEN 35.3596992 - 0.01 AND 35.3596992 + 0.01; -- Elfyra, normal
UPDATE `creature_template` SET `HealthModifier` = 66.8298 WHERE `entry` = 114251 AND `HealthModifier` BETWEEN 35.3596992 - 0.01 AND 35.3596992 + 0.01; -- Galindre, normal
UPDATE `creature_template` SET `HealthModifier` = 56.5383 WHERE `entry` = 114312 AND `HealthModifier` BETWEEN 26.0545006 - 0.01 AND 26.0545006 + 0.01; -- Moroes, normal
UPDATE `creature_template` SET `HealthModifier` = 30.7444 WHERE `entry` = 114328 AND `HealthModifier` BETWEEN 13.0272999 - 0.01 AND 13.0272999 + 0.01; -- Coggleston, normal
UPDATE `creature_template` SET `HealthModifier` = 21.9603 WHERE `entry` = 114329 AND `HealthModifier` BETWEEN 9.30519962 - 0.01 AND 9.30519962 + 0.01; -- Luminore, normal
UPDATE `creature_template` SET `HealthModifier` = 17.5683 WHERE `entry` = 114330 AND `HealthModifier` BETWEEN 7.44420004 - 0.01 AND 7.44420004 + 0.01; -- Babblet, normal
UPDATE `creature_template` SET `HealthModifier` = 19.7643 WHERE `entry` = 114522 AND `HealthModifier` BETWEEN 8.37469959 - 0.01 AND 8.37469959 + 0.01; -- Mrs. Cauldrons, normal
UPDATE `creature_template` SET `HealthModifier` = 106.1909 WHERE `entry` = 114350 AND `HealthModifier` BETWEEN 33.4986992 - 0.01 AND 33.4986992 + 0.01; -- Shade of Medivh, normal
UPDATE `creature_template` SET `HealthModifier` = 65.7412 WHERE `entry` = 114790 AND `HealthModifier` BETWEEN 41.8734016 - 0.01 AND 41.8734016 + 0.01; -- Viz'aduum the Watcher, normal
UPDATE `creature_template` SET `HealthModifier` = 90.0278 WHERE `entry` = 114895 AND `HealthModifier` BETWEEN 41.8734016 - 0.01 AND 41.8734016 + 0.01; -- Nightbane, normal

-- Cathedral of Eternal Night
UPDATE `creature_template` SET `HealthModifier` = 99.6587 WHERE `entry` = 116944 AND `HealthModifier` BETWEEN 41.8734016 - 0.01 AND 41.8734016 + 0.01; -- Mephistroth, normal
UPDATE `creature_template` SET `HealthModifier` = 86.6313 WHERE `entry` = 117193 AND `HealthModifier` BETWEEN 35.3596992 - 0.01 AND 35.3596992 + 0.01; -- Agronox, normal
UPDATE `creature_template` SET `HealthModifier` = 106.3584 WHERE `entry` = 117194 AND `HealthModifier` BETWEEN 41.8734016 - 0.01 AND 41.8734016 + 0.01; -- Thrashbite the Scornful, normal
UPDATE `creature_template` SET `HealthModifier` = 90.2604 WHERE `entry` = 118804 AND `HealthModifier` BETWEEN 46.526001 - 0.01 AND 46.526001 + 0.01; -- Domatrax, normal

-- Seat of the Triumvirate
UPDATE `creature_template` SET `HealthModifier` = 75.0715 WHERE `entry` = 122056 AND `HealthModifier` BETWEEN 40.7997017 - 0.01 AND 40.7997017 + 0.01; -- Viceroy Nezhar, normal
UPDATE `creature_template` SET `HealthModifier` = 104.2648 WHERE `entry` = 122313 AND `HealthModifier` BETWEEN 41.8734016 - 0.01 AND 41.8734016 + 0.01; -- Zuraal the Ascended, normal
UPDATE `creature_template` SET `HealthModifier` = 90.1816 WHERE `entry` = 122316 AND `HealthModifier` BETWEEN 30.7786999 - 0.01 AND 30.7786999 + 0.01; -- Saprish, normal
UPDATE `creature_template` SET `HealthModifier` = 91.4514 WHERE `entry` = 124729 AND `HealthModifier` BETWEEN 48.387001 - 0.01 AND 48.387001 + 0.01; -- L'ura, normal

-- Halls of Origination
UPDATE `creature_template` SET `HealthModifier` = 30.9266 WHERE `entry` = 39378 AND `HealthModifier` BETWEEN 9.45766068 - 0.01 AND 9.45766068 + 0.01; -- Rajh, normal
UPDATE `creature_template` SET `HealthModifier` = 34.9637 WHERE `entry` = 48815 AND `HealthModifier` BETWEEN 22.7036839 - 0.01 AND 22.7036839 + 0.01; -- Rajh, heroic
UPDATE `creature_template` SET `HealthModifier` = 26.7841 WHERE `entry` = 39428 AND `HealthModifier` BETWEEN 7.56612825 - 0.01 AND 7.56612825 + 0.01; -- Earthrager Ptah, normal
UPDATE `creature_template` SET `HealthModifier` = 30.177 WHERE `entry` = 48714 AND `HealthModifier` BETWEEN 20.8117104 - 0.01 AND 20.8117104 + 0.01; -- Earthrager Ptah, heroic
UPDATE `creature_template` SET `HealthModifier` = 18.3857 WHERE `entry` = 39587 AND `HealthModifier` BETWEEN 7.56612825 - 0.01 AND 7.56612825 + 0.01; -- Isiset, normal
UPDATE `creature_template` SET `HealthModifier` = 22.4766 WHERE `entry` = 48710 AND `HealthModifier` BETWEEN 17.0277634 - 0.01 AND 17.0277634 + 0.01; -- Isiset, heroic
UPDATE `creature_template` SET `HealthModifier` = 28.0703 WHERE `entry` = 39731 AND `HealthModifier` BETWEEN 7.56612825 - 0.01 AND 7.56612825 + 0.01; -- Ammunae, normal
UPDATE `creature_template` SET `HealthModifier` = 31.7852 WHERE `entry` = 48715 AND `HealthModifier` BETWEEN 13.2438154 - 0.01 AND 13.2438154 + 0.01; -- Ammunae, heroic
UPDATE `creature_template` SET `HealthModifier` = 27.3137 WHERE `entry` = 39732 AND `HealthModifier` BETWEEN 7.56612825 - 0.01 AND 7.56612825 + 0.01; -- Setesh, normal
UPDATE `creature_template` SET `HealthModifier` = 30.8203 WHERE `entry` = 48776 AND `HealthModifier` BETWEEN 17.0277634 - 0.01 AND 17.0277634 + 0.01; -- Setesh, heroic
UPDATE `creature_template` SET `HealthModifier` = 16.1726 WHERE `entry` = 39788 AND `HealthModifier` BETWEEN 9.45766068 - 0.01 AND 9.45766068 + 0.01; -- Anraphet, normal

-- Blackrock Caverns
UPDATE `creature_template` SET `HealthModifier` = 16.846 WHERE `entry` = 39665 AND `HealthModifier` BETWEEN 6.96113777 - 0.01 AND 6.96113777 + 0.01; -- Rom'ogg Bonecrusher, normal
UPDATE `creature_template` SET `HealthModifier` = 11.9035 WHERE `entry` = 39679 AND `HealthModifier` BETWEEN 6.96113777 - 0.01 AND 6.96113777 + 0.01; -- Corla, Herald of Twilight, normal
UPDATE `creature_template` SET `HealthModifier` = 17.4028 WHERE `entry` = 39698 AND `HealthModifier` BETWEEN 6.96113777 - 0.01 AND 6.96113777 + 0.01; -- Karsh Steelbender, normal
UPDATE `creature_template` SET `HealthModifier` = 17.6117 WHERE `entry` = 39700 AND `HealthModifier` BETWEEN 6.96113777 - 0.01 AND 6.96113777 + 0.01; -- Beauty, normal
UPDATE `creature_template` SET `HealthModifier` = 12.008 WHERE `entry` = 39705 AND `HealthModifier` BETWEEN 6.5260663 - 0.01 AND 6.5260663 + 0.01; -- Ascendant Lord Obsidius, normal

-- The Vortex Pinnacle
UPDATE `creature_template` SET `HealthModifier` = 24.9179 WHERE `entry` = 43873 AND `HealthModifier` BETWEEN 10.9770498 - 0.01 AND 10.9770498 + 0.01; -- Altairus, normal
UPDATE `creature_template` SET `HealthModifier` = 24.9285 WHERE `entry` = 43875 AND `HealthModifier` BETWEEN 14.1639347 - 0.01 AND 14.1639347 + 0.01; -- Asaad, normal
UPDATE `creature_template` SET `HealthModifier` = 26.972 WHERE `entry` = 43876 AND `HealthModifier` BETWEEN 20.4333153 - 0.01 AND 20.4333153 + 0.01; -- Asaad, heroic
UPDATE `creature_template` SET `HealthModifier` = 24.886 WHERE `entry` = 43878 AND `HealthModifier` BETWEEN 9.91475487 - 0.01 AND 9.91475487 + 0.01; -- Grand Vizier Ertan, normal
UPDATE `creature_template` SET `HealthModifier` = 26.9606 WHERE `entry` = 43879 AND `HealthModifier` BETWEEN 21.5685005 - 0.01 AND 21.5685005 + 0.01; -- Grand Vizier Ertan, heroic

-- Grim Batol
UPDATE `creature_template` SET `HealthModifier` = 17.275 WHERE `entry` = 39625 AND `HealthModifier` BETWEEN 7.41416073 - 0.01 AND 7.41416073 + 0.01; -- General Umbriss, normal
UPDATE `creature_template` SET `HealthModifier` = 17.2379 WHERE `entry` = 40177 AND `HealthModifier` BETWEEN 9.26770115 - 0.01 AND 9.26770115 + 0.01; -- Forgemaster Throngus, normal
UPDATE `creature_template` SET `HealthModifier` = 4.923 WHERE `entry` = 40319 AND `HealthModifier` BETWEEN 2.96566439 - 0.01 AND 2.96566439 + 0.01; -- Drahga Shadowburner, normal
UPDATE `creature_template` SET `HealthModifier` = 12.3075 WHERE `entry` = 40320 AND `HealthModifier` BETWEEN 7.41416073 - 0.01 AND 7.41416073 + 0.01; -- Valiona, normal
UPDATE `creature_template` SET `HealthModifier` = 17.2565 WHERE `entry` = 40484 AND `HealthModifier` BETWEEN 12.974782 - 0.01 AND 12.974782 + 0.01; -- Erudax, normal

-- The Stonecore
UPDATE `creature_template` SET `HealthModifier` = 19.6081 WHERE `entry` = 42188 AND `HealthModifier` BETWEEN 14.0057716 - 0.01 AND 14.0057716 + 0.01; -- Ozruk, normal
UPDATE `creature_template` SET `HealthModifier` = 20.9427 WHERE `entry` = 49654 AND `HealthModifier` BETWEEN 18.0540428 - 0.01 AND 18.0540428 + 0.01; -- Ozruk, heroic
UPDATE `creature_template` SET `HealthModifier` = 19.6265 WHERE `entry` = 42333 AND `HealthModifier` BETWEEN 9.214324 - 0.01 AND 9.214324 + 0.01; -- High Priestess Azil, normal
UPDATE `creature_template` SET `HealthModifier` = 21.0235 WHERE `entry` = 49624 AND `HealthModifier` BETWEEN 11.8776598 - 0.01 AND 11.8776598 + 0.01; -- High Priestess Azil, heroic
UPDATE `creature_template` SET `HealthModifier` = 19.6081 WHERE `entry` = 43214 AND `HealthModifier` BETWEEN 14.0057716 - 0.01 AND 14.0057716 + 0.01; -- Slabhide, normal
UPDATE `creature_template` SET `HealthModifier` = 21.0424 WHERE `entry` = 49538 AND `HealthModifier` BETWEEN 18.7878532 - 0.01 AND 18.7878532 + 0.01; -- Slabhide, heroic
UPDATE `creature_template` SET `HealthModifier` = 19.6265 WHERE `entry` = 43438 AND `HealthModifier` BETWEEN 9.214324 - 0.01 AND 9.214324 + 0.01; -- Corborus, normal
UPDATE `creature_template` SET `HealthModifier` = 21.0424 WHERE `entry` = 49642 AND `HealthModifier` BETWEEN 13.1514978 - 0.01 AND 13.1514978 + 0.01; -- Corborus, heroic

-- Lost City of the Tol'vir
UPDATE `creature_template` SET `HealthModifier` = 11.026 WHERE `entry` = 43612 AND `HealthModifier` BETWEEN 7.40002346 - 0.01 AND 7.40002346 + 0.01; -- High Prophet Barim, normal
UPDATE `creature_template` SET `HealthModifier` = 25.9001 WHERE `entry` = 43614 AND `HealthModifier` BETWEEN 7.40002346 - 0.01 AND 7.40002346 + 0.01; -- Lockmaw, normal
UPDATE `creature_template` SET `HealthModifier` = 28.7769 WHERE `entry` = 49043 AND `HealthModifier` BETWEEN 17.0277634 - 0.01 AND 17.0277634 + 0.01; -- Lockmaw, heroic
UPDATE `creature_template` SET `HealthModifier` = 20.3501 WHERE `entry` = 44577 AND `HealthModifier` BETWEEN 9.25002956 - 0.01 AND 9.25002956 + 0.01; -- General Husam, normal
UPDATE `creature_template` SET `HealthModifier` = 24.7659 WHERE `entry` = 48932 AND `HealthModifier` BETWEEN 20.8117104 - 0.01 AND 20.8117104 + 0.01; -- General Husam, heroic

-- Mythic+: seconds the timer gets for the longer fights in a key of level 2; the server multiplies them with the health of the key level
SET @s = IF(EXISTS(SELECT * FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` = 'boss_extra_seconds'), 'DO 0', 'ALTER TABLE `dc_dungeon_mythic_profile` ADD COLUMN `boss_extra_seconds` SMALLINT UNSIGNED NOT NULL DEFAULT 0 AFTER `wipe_budget`');
PREPARE stmt FROM @s;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 170 WHERE `map_id` = 1456; -- Eye of Azshara
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 150 WHERE `map_id` = 1458; -- Neltharion's Lair
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 160 WHERE `map_id` = 1466; -- Darkheart Thicket
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 190 WHERE `map_id` = 1477; -- Halls of Valor
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 100 WHERE `map_id` = 1492; -- Maw of Souls
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 160 WHERE `map_id` = 1493; -- Vault of the Wardens
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 130 WHERE `map_id` = 1501; -- Black Rook Hold
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 140 WHERE `map_id` = 1516; -- The Arcway
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 120 WHERE `map_id` = 1544; -- Violet Hold
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 90 WHERE `map_id` = 1571; -- Court of Stars
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 230 WHERE `map_id` = 1651; -- Return to Karazhan
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 230 WHERE `map_id` = 1677; -- Cathedral of Eternal Night
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 110 WHERE `map_id` = 1753; -- Seat of the Triumvirate
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 80 WHERE `map_id` = 644; -- Halls of Origination
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 20 WHERE `map_id` = 657; -- The Vortex Pinnacle
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 30 WHERE `map_id` = 725; -- The Stonecore
UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 30 WHERE `map_id` = 755; -- Lost City of the Tol'vir
