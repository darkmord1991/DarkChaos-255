-- Undo of the longer boss fights: the health before them
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Eye of Azshara
UPDATE `creature_template` SET `HealthModifier` = 16.7185993 WHERE `entry` = 91784 AND `HealthModifier` BETWEEN 63.3635 - 0.01 AND 63.3635 + 0.01; -- Warlord Parjesh, normal
UPDATE `creature_template` SET `HealthModifier` = 20.8981991 WHERE `entry` = 91789 AND `HealthModifier` BETWEEN 69.8 - 0.01 AND 69.8 + 0.01; -- Lady Hatecoil, normal
UPDATE `creature_template` SET `HealthModifier` = 22.0923996 WHERE `entry` = 91797 AND `HealthModifier` BETWEEN 68.4864 - 0.01 AND 68.4864 + 0.01; -- King Deepbeard, normal
UPDATE `creature_template` SET `HealthModifier` = 20.8981991 WHERE `entry` = 91808 AND `HealthModifier` BETWEEN 49.1108 - 0.01 AND 49.1108 + 0.01; -- Serpentrix, normal
UPDATE `creature_template` SET `HealthModifier` = 107.4767 WHERE `entry` = 96028 AND `HealthModifier` BETWEEN 136.4954 - 0.01 AND 136.4954 + 0.01; -- Wrath of Azshara, normal

-- Neltharion's Lair
UPDATE `creature_template` SET `HealthModifier` = 25.7465992 WHERE `entry` = 91003 AND `HealthModifier` BETWEEN 78.0122 - 0.01 AND 78.0122 + 0.01; -- Rokmora, normal
UPDATE `creature_template` SET `HealthModifier` = 25.7465992 WHERE `entry` = 91004 AND `HealthModifier` BETWEEN 74.1502 - 0.01 AND 74.1502 + 0.01; -- Ularogg Cragshaper, normal
UPDATE `creature_template` SET `HealthModifier` = 25.7465992 WHERE `entry` = 91005 AND `HealthModifier` BETWEEN 80.3294 - 0.01 AND 80.3294 + 0.01; -- Naraxas, normal
UPDATE `creature_template` SET `HealthModifier` = 27.2178993 WHERE `entry` = 91007 AND `HealthModifier` BETWEEN 77.0267 - 0.01 AND 77.0267 + 0.01; -- Dargrul, normal

-- Darkheart Thicket
UPDATE `creature_template` SET `HealthModifier` = 28.3278999 WHERE `entry` = 96512 AND `HealthModifier` BETWEEN 82.1509 - 0.01 AND 82.1509 + 0.01; -- Archdruid Glaidalis, normal
UPDATE `creature_template` SET `HealthModifier` = 25.2978992 WHERE `entry` = 99192 AND `HealthModifier` BETWEEN 77.4116 - 0.01 AND 77.4116 + 0.01; -- Shade of Xavius, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7031994 WHERE `entry` = 99200 AND `HealthModifier` BETWEEN 79.6882 - 0.01 AND 79.6882 + 0.01; -- Dresaron, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7031994 WHERE `entry` = 103344 AND `HealthModifier` BETWEEN 69.9259 - 0.01 AND 69.9259 + 0.01; -- Oakheart, normal

-- Halls of Valor
UPDATE `creature_template` SET `HealthModifier` = 31.4452991 WHERE `entry` = 94960 AND `HealthModifier` BETWEEN 101.2539 - 0.01 AND 101.2539 + 0.01; -- Hymdall, normal
UPDATE `creature_template` SET `HealthModifier` = 26.4246006 WHERE `entry` = 95675 AND `HealthModifier` BETWEEN 92.2219 - 0.01 AND 92.2219 + 0.01; -- God-King Skovald, normal
UPDATE `creature_template` SET `HealthModifier` = 140.130402 WHERE `entry` = 95676 AND `HealthModifier` BETWEEN 482.0486 - 0.01 AND 482.0486 + 0.01; -- Odyn, normal
UPDATE `creature_template` SET `HealthModifier` = 28.0261002 WHERE `entry` = 95833 AND `HealthModifier` BETWEEN 63.6192 - 0.01 AND 63.6192 + 0.01; -- Hyrja, normal
UPDATE `creature_template` SET `HealthModifier` = 36.0335007 WHERE `entry` = 99868 AND `HealthModifier` BETWEEN 144.134 - 0.01 AND 144.134 + 0.01; -- Fenryr, normal

-- Maw of Souls
UPDATE `creature_template` SET `HealthModifier` = 30.4283009 WHERE `entry` = 96754 AND `HealthModifier` BETWEEN 92.8063 - 0.01 AND 92.8063 + 0.01; -- Harbaron, normal
UPDATE `creature_template` SET `HealthModifier` = 28.0261002 WHERE `entry` = 96756 AND `HealthModifier` BETWEEN 110.9834 - 0.01 AND 110.9834 + 0.01; -- Ymiron, the Fallen King, normal

-- Vault of the Wardens
UPDATE `creature_template` SET `HealthModifier` = 17.5683002 WHERE `entry` = 95885 AND `HealthModifier` BETWEEN 67.4623 - 0.01 AND 67.4623 + 0.01; -- Tirathon Saltheril, normal
UPDATE `creature_template` SET `HealthModifier` = 20.8981991 WHERE `entry` = 95886 AND `HealthModifier` BETWEEN 67.5012 - 0.01 AND 67.5012 + 0.01; -- Ash'Golm, normal
UPDATE `creature_template` SET `HealthModifier` = 17.7635002 WHERE `entry` = 95887 AND `HealthModifier` BETWEEN 68.2118 - 0.01 AND 68.2118 + 0.01; -- Glazer, normal
UPDATE `creature_template` SET `HealthModifier` = 27.5582008 WHERE `entry` = 95888 AND `HealthModifier` BETWEEN 69.9978 - 0.01 AND 69.9978 + 0.01; -- Cordana Felsong, normal

-- Black Rook Hold
UPDATE `creature_template` SET `HealthModifier` = 22.7031994 WHERE `entry` = 98542 AND `HealthModifier` BETWEEN 74.9206 - 0.01 AND 74.9206 + 0.01; -- Amalgam of Souls, normal
UPDATE `creature_template` SET `HealthModifier` = 20.1086006 WHERE `entry` = 98696 AND `HealthModifier` BETWEEN 80.4344 - 0.01 AND 80.4344 + 0.01; -- Illysanna Ravencrest, normal
UPDATE `creature_template` SET `HealthModifier` = 20.4328995 WHERE `entry` = 98949 AND `HealthModifier` BETWEEN 81.7316 - 0.01 AND 81.7316 + 0.01; -- Smashspite the Hateful, normal

-- The Arcway
UPDATE `creature_template` SET `HealthModifier` = 29.3113995 WHERE `entry` = 98203 AND `HealthModifier` BETWEEN 98.7794 - 0.01 AND 98.7794 + 0.01; -- Ivanyr, normal
UPDATE `creature_template` SET `HealthModifier` = 32.5681992 WHERE `entry` = 98205 AND `HealthModifier` BETWEEN 82.3975 - 0.01 AND 82.3975 + 0.01; -- Corstilax, normal
UPDATE `creature_template` SET `HealthModifier` = 29.3113995 WHERE `entry` = 98206 AND `HealthModifier` BETWEEN 83.2444 - 0.01 AND 83.2444 + 0.01; -- General Xakal, normal
UPDATE `creature_template` SET `HealthModifier` = 32.5681992 WHERE `entry` = 98207 AND `HealthModifier` BETWEEN 105.1953 - 0.01 AND 105.1953 + 0.01; -- Nal'tira, normal

-- Violet Hold
UPDATE `creature_template` SET `HealthModifier` = 18.1625996 WHERE `entry` = 101950 AND `HealthModifier` BETWEEN 70.1076 - 0.01 AND 70.1076 + 0.01; -- Mindflayer Kaahrj, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7031994 WHERE `entry` = 101951 AND `HealthModifier` BETWEEN 70.1529 - 0.01 AND 70.1529 + 0.01; -- Shivermaw, normal
UPDATE `creature_template` SET `HealthModifier` = 19.9787998 WHERE `entry` = 101976 AND `HealthModifier` BETWEEN 69.3264 - 0.01 AND 69.3264 + 0.01; -- Millificent Manastorm, normal
UPDATE `creature_template` SET `HealthModifier` = 20.7572002 WHERE `entry` = 101995 AND `HealthModifier` BETWEEN 70.1593 - 0.01 AND 70.1593 + 0.01; -- Festerface, normal
UPDATE `creature_template` SET `HealthModifier` = 20.7572002 WHERE `entry` = 102246 AND `HealthModifier` BETWEEN 74.5183 - 0.01 AND 74.5183 + 0.01; -- Anub'esset, normal
UPDATE `creature_template` SET `HealthModifier` = 36.4216003 WHERE `entry` = 102387 AND `HealthModifier` BETWEEN 109.629 - 0.01 AND 109.629 + 0.01; -- Sael'orn, normal
UPDATE `creature_template` SET `HealthModifier` = 29.1898003 WHERE `entry` = 102431 AND `HealthModifier` BETWEEN 70.0555 - 0.01 AND 70.0555 + 0.01; -- Blood-Princess Thal'ena, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7031994 WHERE `entry` = 102446 AND `HealthModifier` BETWEEN 70.1529 - 0.01 AND 70.1529 + 0.01; -- Fel Lord Betrug, normal

-- Court of Stars
UPDATE `creature_template` SET `HealthModifier` = 26.0545006 WHERE `entry` = 104215 AND `HealthModifier` BETWEEN 73.2131 - 0.01 AND 73.2131 + 0.01; -- Patrol Captain Gerdo, normal
UPDATE `creature_template` SET `HealthModifier` = 27.6830006 WHERE `entry` = 104217 AND `HealthModifier` BETWEEN 90.2466 - 0.01 AND 90.2466 + 0.01; -- Talixae Flamewreath, normal
UPDATE `creature_template` SET `HealthModifier` = 34.2430992 WHERE `entry` = 104218 AND `HealthModifier` BETWEEN 90.0594 - 0.01 AND 90.0594 + 0.01; -- Advisor Melandrus, normal

-- Return to Karazhan
UPDATE `creature_template` SET `HealthModifier` = 35.3596992 WHERE `entry` = 113971 AND `HealthModifier` BETWEEN 102.5431 - 0.01 AND 102.5431 + 0.01; -- Maiden of Virtue, normal
UPDATE `creature_template` SET `HealthModifier` = 41.8734016 WHERE `entry` = 114247 AND `HealthModifier` BETWEEN 92.1215 - 0.01 AND 92.1215 + 0.01; -- The Curator, normal
UPDATE `creature_template` SET `HealthModifier` = 36.2902985 WHERE `entry` = 114252 AND `HealthModifier` BETWEEN 88.1854 - 0.01 AND 88.1854 + 0.01; -- Mana Devourer, normal
UPDATE `creature_template` SET `HealthModifier` = 15.8188 WHERE `entry` = 114260 AND `HealthModifier` BETWEEN 45.0836 - 0.01 AND 45.0836 + 0.01; -- Mrrgria, normal
UPDATE `creature_template` SET `HealthModifier` = 15.8188 WHERE `entry` = 114261 AND `HealthModifier` BETWEEN 45.0836 - 0.01 AND 45.0836 + 0.01; -- Toe Knee, normal
UPDATE `creature_template` SET `HealthModifier` = 27.9155998 WHERE `entry` = 114262 AND `HealthModifier` BETWEEN 43.5483 - 0.01 AND 43.5483 + 0.01; -- Attumen the Huntsman, normal
UPDATE `creature_template` SET `HealthModifier` = 11.1661997 WHERE `entry` = 114264 AND `HealthModifier` BETWEEN 17.4193 - 0.01 AND 17.4193 + 0.01; -- Midnight, normal
UPDATE `creature_template` SET `HealthModifier` = 35.3596992 WHERE `entry` = 114284 AND `HealthModifier` BETWEEN 66.8298 - 0.01 AND 66.8298 + 0.01; -- Elfyra, normal
UPDATE `creature_template` SET `HealthModifier` = 35.3596992 WHERE `entry` = 114251 AND `HealthModifier` BETWEEN 66.8298 - 0.01 AND 66.8298 + 0.01; -- Galindre, normal
UPDATE `creature_template` SET `HealthModifier` = 26.0545006 WHERE `entry` = 114312 AND `HealthModifier` BETWEEN 56.5383 - 0.01 AND 56.5383 + 0.01; -- Moroes, normal
UPDATE `creature_template` SET `HealthModifier` = 13.0272999 WHERE `entry` = 114328 AND `HealthModifier` BETWEEN 30.7444 - 0.01 AND 30.7444 + 0.01; -- Coggleston, normal
UPDATE `creature_template` SET `HealthModifier` = 9.30519962 WHERE `entry` = 114329 AND `HealthModifier` BETWEEN 21.9603 - 0.01 AND 21.9603 + 0.01; -- Luminore, normal
UPDATE `creature_template` SET `HealthModifier` = 7.44420004 WHERE `entry` = 114330 AND `HealthModifier` BETWEEN 17.5683 - 0.01 AND 17.5683 + 0.01; -- Babblet, normal
UPDATE `creature_template` SET `HealthModifier` = 8.37469959 WHERE `entry` = 114522 AND `HealthModifier` BETWEEN 19.7643 - 0.01 AND 19.7643 + 0.01; -- Mrs. Cauldrons, normal
UPDATE `creature_template` SET `HealthModifier` = 33.4986992 WHERE `entry` = 114350 AND `HealthModifier` BETWEEN 106.1909 - 0.01 AND 106.1909 + 0.01; -- Shade of Medivh, normal
UPDATE `creature_template` SET `HealthModifier` = 41.8734016 WHERE `entry` = 114790 AND `HealthModifier` BETWEEN 65.7412 - 0.01 AND 65.7412 + 0.01; -- Viz'aduum the Watcher, normal
UPDATE `creature_template` SET `HealthModifier` = 41.8734016 WHERE `entry` = 114895 AND `HealthModifier` BETWEEN 90.0278 - 0.01 AND 90.0278 + 0.01; -- Nightbane, normal

-- Cathedral of Eternal Night
UPDATE `creature_template` SET `HealthModifier` = 41.8734016 WHERE `entry` = 116944 AND `HealthModifier` BETWEEN 99.6587 - 0.01 AND 99.6587 + 0.01; -- Mephistroth, normal
UPDATE `creature_template` SET `HealthModifier` = 35.3596992 WHERE `entry` = 117193 AND `HealthModifier` BETWEEN 86.6313 - 0.01 AND 86.6313 + 0.01; -- Agronox, normal
UPDATE `creature_template` SET `HealthModifier` = 41.8734016 WHERE `entry` = 117194 AND `HealthModifier` BETWEEN 106.3584 - 0.01 AND 106.3584 + 0.01; -- Thrashbite the Scornful, normal
UPDATE `creature_template` SET `HealthModifier` = 46.526001 WHERE `entry` = 118804 AND `HealthModifier` BETWEEN 90.2604 - 0.01 AND 90.2604 + 0.01; -- Domatrax, normal

-- Seat of the Triumvirate
UPDATE `creature_template` SET `HealthModifier` = 40.7997017 WHERE `entry` = 122056 AND `HealthModifier` BETWEEN 75.0715 - 0.01 AND 75.0715 + 0.01; -- Viceroy Nezhar, normal
UPDATE `creature_template` SET `HealthModifier` = 41.8734016 WHERE `entry` = 122313 AND `HealthModifier` BETWEEN 104.2648 - 0.01 AND 104.2648 + 0.01; -- Zuraal the Ascended, normal
UPDATE `creature_template` SET `HealthModifier` = 30.7786999 WHERE `entry` = 122316 AND `HealthModifier` BETWEEN 90.1816 - 0.01 AND 90.1816 + 0.01; -- Saprish, normal
UPDATE `creature_template` SET `HealthModifier` = 48.387001 WHERE `entry` = 124729 AND `HealthModifier` BETWEEN 91.4514 - 0.01 AND 91.4514 + 0.01; -- L'ura, normal

-- Halls of Origination
UPDATE `creature_template` SET `HealthModifier` = 9.45766068 WHERE `entry` = 39378 AND `HealthModifier` BETWEEN 30.9266 - 0.01 AND 30.9266 + 0.01; -- Rajh, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7036839 WHERE `entry` = 48815 AND `HealthModifier` BETWEEN 34.9637 - 0.01 AND 34.9637 + 0.01; -- Rajh, heroic
UPDATE `creature_template` SET `HealthModifier` = 7.56612825 WHERE `entry` = 39428 AND `HealthModifier` BETWEEN 26.7841 - 0.01 AND 26.7841 + 0.01; -- Earthrager Ptah, normal
UPDATE `creature_template` SET `HealthModifier` = 20.8117104 WHERE `entry` = 48714 AND `HealthModifier` BETWEEN 30.177 - 0.01 AND 30.177 + 0.01; -- Earthrager Ptah, heroic
UPDATE `creature_template` SET `HealthModifier` = 7.56612825 WHERE `entry` = 39587 AND `HealthModifier` BETWEEN 18.3857 - 0.01 AND 18.3857 + 0.01; -- Isiset, normal
UPDATE `creature_template` SET `HealthModifier` = 17.0277634 WHERE `entry` = 48710 AND `HealthModifier` BETWEEN 22.4766 - 0.01 AND 22.4766 + 0.01; -- Isiset, heroic
UPDATE `creature_template` SET `HealthModifier` = 7.56612825 WHERE `entry` = 39731 AND `HealthModifier` BETWEEN 28.0703 - 0.01 AND 28.0703 + 0.01; -- Ammunae, normal
UPDATE `creature_template` SET `HealthModifier` = 13.2438154 WHERE `entry` = 48715 AND `HealthModifier` BETWEEN 31.7852 - 0.01 AND 31.7852 + 0.01; -- Ammunae, heroic
UPDATE `creature_template` SET `HealthModifier` = 7.56612825 WHERE `entry` = 39732 AND `HealthModifier` BETWEEN 27.3137 - 0.01 AND 27.3137 + 0.01; -- Setesh, normal
UPDATE `creature_template` SET `HealthModifier` = 17.0277634 WHERE `entry` = 48776 AND `HealthModifier` BETWEEN 30.8203 - 0.01 AND 30.8203 + 0.01; -- Setesh, heroic
UPDATE `creature_template` SET `HealthModifier` = 9.45766068 WHERE `entry` = 39788 AND `HealthModifier` BETWEEN 16.1726 - 0.01 AND 16.1726 + 0.01; -- Anraphet, normal

-- Blackrock Caverns
UPDATE `creature_template` SET `HealthModifier` = 6.96113777 WHERE `entry` = 39665 AND `HealthModifier` BETWEEN 16.846 - 0.01 AND 16.846 + 0.01; -- Rom'ogg Bonecrusher, normal
UPDATE `creature_template` SET `HealthModifier` = 6.96113777 WHERE `entry` = 39679 AND `HealthModifier` BETWEEN 11.9035 - 0.01 AND 11.9035 + 0.01; -- Corla, Herald of Twilight, normal
UPDATE `creature_template` SET `HealthModifier` = 6.96113777 WHERE `entry` = 39698 AND `HealthModifier` BETWEEN 17.4028 - 0.01 AND 17.4028 + 0.01; -- Karsh Steelbender, normal
UPDATE `creature_template` SET `HealthModifier` = 6.96113777 WHERE `entry` = 39700 AND `HealthModifier` BETWEEN 17.6117 - 0.01 AND 17.6117 + 0.01; -- Beauty, normal
UPDATE `creature_template` SET `HealthModifier` = 6.5260663 WHERE `entry` = 39705 AND `HealthModifier` BETWEEN 12.008 - 0.01 AND 12.008 + 0.01; -- Ascendant Lord Obsidius, normal

-- The Vortex Pinnacle
UPDATE `creature_template` SET `HealthModifier` = 10.9770498 WHERE `entry` = 43873 AND `HealthModifier` BETWEEN 24.9179 - 0.01 AND 24.9179 + 0.01; -- Altairus, normal
UPDATE `creature_template` SET `HealthModifier` = 14.1639347 WHERE `entry` = 43875 AND `HealthModifier` BETWEEN 24.9285 - 0.01 AND 24.9285 + 0.01; -- Asaad, normal
UPDATE `creature_template` SET `HealthModifier` = 20.4333153 WHERE `entry` = 43876 AND `HealthModifier` BETWEEN 26.972 - 0.01 AND 26.972 + 0.01; -- Asaad, heroic
UPDATE `creature_template` SET `HealthModifier` = 9.91475487 WHERE `entry` = 43878 AND `HealthModifier` BETWEEN 24.886 - 0.01 AND 24.886 + 0.01; -- Grand Vizier Ertan, normal
UPDATE `creature_template` SET `HealthModifier` = 21.5685005 WHERE `entry` = 43879 AND `HealthModifier` BETWEEN 26.9606 - 0.01 AND 26.9606 + 0.01; -- Grand Vizier Ertan, heroic

-- Grim Batol
UPDATE `creature_template` SET `HealthModifier` = 7.41416073 WHERE `entry` = 39625 AND `HealthModifier` BETWEEN 17.275 - 0.01 AND 17.275 + 0.01; -- General Umbriss, normal
UPDATE `creature_template` SET `HealthModifier` = 9.26770115 WHERE `entry` = 40177 AND `HealthModifier` BETWEEN 17.2379 - 0.01 AND 17.2379 + 0.01; -- Forgemaster Throngus, normal
UPDATE `creature_template` SET `HealthModifier` = 2.96566439 WHERE `entry` = 40319 AND `HealthModifier` BETWEEN 4.923 - 0.01 AND 4.923 + 0.01; -- Drahga Shadowburner, normal
UPDATE `creature_template` SET `HealthModifier` = 7.41416073 WHERE `entry` = 40320 AND `HealthModifier` BETWEEN 12.3075 - 0.01 AND 12.3075 + 0.01; -- Valiona, normal
UPDATE `creature_template` SET `HealthModifier` = 12.974782 WHERE `entry` = 40484 AND `HealthModifier` BETWEEN 17.2565 - 0.01 AND 17.2565 + 0.01; -- Erudax, normal

-- The Stonecore
UPDATE `creature_template` SET `HealthModifier` = 14.0057716 WHERE `entry` = 42188 AND `HealthModifier` BETWEEN 19.6081 - 0.01 AND 19.6081 + 0.01; -- Ozruk, normal
UPDATE `creature_template` SET `HealthModifier` = 18.0540428 WHERE `entry` = 49654 AND `HealthModifier` BETWEEN 20.9427 - 0.01 AND 20.9427 + 0.01; -- Ozruk, heroic
UPDATE `creature_template` SET `HealthModifier` = 9.214324 WHERE `entry` = 42333 AND `HealthModifier` BETWEEN 19.6265 - 0.01 AND 19.6265 + 0.01; -- High Priestess Azil, normal
UPDATE `creature_template` SET `HealthModifier` = 11.8776598 WHERE `entry` = 49624 AND `HealthModifier` BETWEEN 21.0235 - 0.01 AND 21.0235 + 0.01; -- High Priestess Azil, heroic
UPDATE `creature_template` SET `HealthModifier` = 14.0057716 WHERE `entry` = 43214 AND `HealthModifier` BETWEEN 19.6081 - 0.01 AND 19.6081 + 0.01; -- Slabhide, normal
UPDATE `creature_template` SET `HealthModifier` = 18.7878532 WHERE `entry` = 49538 AND `HealthModifier` BETWEEN 21.0424 - 0.01 AND 21.0424 + 0.01; -- Slabhide, heroic
UPDATE `creature_template` SET `HealthModifier` = 9.214324 WHERE `entry` = 43438 AND `HealthModifier` BETWEEN 19.6265 - 0.01 AND 19.6265 + 0.01; -- Corborus, normal
UPDATE `creature_template` SET `HealthModifier` = 13.1514978 WHERE `entry` = 49642 AND `HealthModifier` BETWEEN 21.0424 - 0.01 AND 21.0424 + 0.01; -- Corborus, heroic

-- Lost City of the Tol'vir
UPDATE `creature_template` SET `HealthModifier` = 7.40002346 WHERE `entry` = 43612 AND `HealthModifier` BETWEEN 11.026 - 0.01 AND 11.026 + 0.01; -- High Prophet Barim, normal
UPDATE `creature_template` SET `HealthModifier` = 7.40002346 WHERE `entry` = 43614 AND `HealthModifier` BETWEEN 25.9001 - 0.01 AND 25.9001 + 0.01; -- Lockmaw, normal
UPDATE `creature_template` SET `HealthModifier` = 17.0277634 WHERE `entry` = 49043 AND `HealthModifier` BETWEEN 28.7769 - 0.01 AND 28.7769 + 0.01; -- Lockmaw, heroic
UPDATE `creature_template` SET `HealthModifier` = 9.25002956 WHERE `entry` = 44577 AND `HealthModifier` BETWEEN 20.3501 - 0.01 AND 20.3501 + 0.01; -- General Husam, normal
UPDATE `creature_template` SET `HealthModifier` = 20.8117104 WHERE `entry` = 48932 AND `HealthModifier` BETWEEN 24.7659 - 0.01 AND 24.7659 + 0.01; -- General Husam, heroic

-- Mythic+: the timers without the extra seconds (the column stays, it does nothing at 0)
SET @s = IF(EXISTS(SELECT * FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_dungeon_mythic_profile' AND `COLUMN_NAME` = 'boss_extra_seconds'), 'UPDATE `dc_dungeon_mythic_profile` SET `boss_extra_seconds` = 0 WHERE `map_id` IN (1456, 1458, 1466, 1477, 1492, 1493, 1501, 1516, 1544, 1571, 1651, 1677, 1753, 644, 657, 725, 755)', 'DO 0');
PREPARE stmt FROM @s;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;
