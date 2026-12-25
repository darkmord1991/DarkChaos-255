-- Quest creatures no player can see: they carry a quest invisibility, and nothing on our copies of the maps
-- (or nothing at the right step of the quest order used here) gives the detection that belongs to it.
-- 1. The invisibility leaves the addon row of the quest actors; every other aura of the row stays.
-- 2. Four places get the detection by area and quest instead, where the creature should not stand there always.
-- Active from the next start (these tables are read once at the start). Undo: 15_visible_quest_creatures_revert.sql

-- Deepholm (map 646): Therazane's Throne
UPDATE `creature_template_addon` SET `auras` = '95366' WHERE `entry` = 42465 AND `auras` = '95366 83323'; -- Therazane
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 43804 AND `auras` = '83305'; -- Gorsik the Tumultuous
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 43805 AND `auras` = '83305'; -- Felsen the Enduring
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 43806 AND `auras` = '83305'; -- Terrath the Steady
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 44947 AND `auras` = '83305'; -- Pyrite Rockling
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 44973 AND `auras` = '84020'; -- Ruberick
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 45033 AND `auras` = '83305'; -- Ma'haat the Indomitable
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48520 AND `auras` = '83305'; -- Crystalwing Stone Drake

-- Deepholm: Temple of Earth and Pebble
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 43397 AND `auras` = '83323'; -- Seer Kormo
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 43836 AND `auras` = '83305'; -- Windspeaker Lorvarius
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459' WHERE `entry` = 44631 AND `auras` = '78148 78150 42459 83305'; -- Tharm Wildfire
UPDATE `creature_template_addon` SET `auras` = '79949' WHERE `entry` = 44633 AND `auras` = '83305 79949'; -- Stormcaller Jalara
UPDATE `creature_template_addon` SET `auras` = '79949' WHERE `entry` = 44634 AND `auras` = '83305 79949'; -- Tawn Winterbluff
UPDATE `creature_template_addon` SET `auras` = '79949' WHERE `entry` = 44642 AND `auras` = '83305 79949'; -- Stormcaller Mylra
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459' WHERE `entry` = 44644 AND `auras` = '78148 78150 42459 83305'; -- Hargoth Dimblaze
UPDATE `creature_template_addon` SET `auras` = '31765' WHERE `entry` = 44646 AND `auras` = '83305 31765'; -- Earthcaller Yevaa
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 44647 AND `auras` = '83305'; -- Mariahn the Soulcleanser
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459' WHERE `entry` = 45034 AND `auras` = '78148 78150 42459 83305'; -- Yuldris Smolderfury
UPDATE `creature_template_addon` SET `auras` = '49417' WHERE `entry` = 49956 AND `auras` = '49417 49415'; -- Pebble

-- Hyjal and Azshara (map 750)
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3636868 AND `auras` = '49414'; -- Enslaved Son of Arkkoroc
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3638917 AND `auras` = '80797'; -- Alysra
UPDATE `creature_template_addon` SET `auras` = '76743' WHERE `entry` = 3641308 AND `auras` = '60921 76743'; -- Aviana
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3641504 AND `auras` = '80797'; -- Tortolla
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3641507 AND `auras` = '80797'; -- Niden

-- Plaguelands and Tirisfal (map 751)
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3644451 AND `auras` = '49414'; -- Lady Sylvanas Windrunner
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3645165 AND `auras` = '49414'; -- Thurman Grant
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3645208 AND `auras` = '49414'; -- Provincial Settler
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 3645417 AND `auras` = '49414'; -- Fiona
UPDATE `creature_template_addon` SET `auras` = '79976 79977 79972' WHERE `entry` = 3645429 AND `auras` = '83305 79976 79977 79972'; -- Tarenar Sunstrike
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 4149425 AND `auras` = '49415'; -- Darnell

-- Uldum (map 752): seen only between two quests of the original order
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 45180 AND `auras` = '49414'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '29266' WHERE `entry` = 45186 AND `auras` = '49414 29266'; -- Sand Pygmy Corpse
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 45296 AND `auras` = '49415'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 45799 AND `auras` = '49414'; -- Prince Nadun
UPDATE `creature_template_addon` SET `auras` = '49416' WHERE `entry` = 46041 AND `auras` = '49416 49414'; -- Colossus of the Sun
UPDATE `creature_template_addon` SET `auras` = '49416' WHERE `entry` = 46042 AND `auras` = '49416 49414'; -- Colossus of the Moon
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 46872 AND `auras` = '49415'; -- Prince Nadun
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 46873 AND `auras` = '49414'; -- Adarrah
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 46875 AND `auras` = '49415'; -- Budd
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 46978 AND `auras` = '49414'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 47159 AND `auras` = '60921'; -- Commander Schnottz
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 47959 AND `auras` = '60921'; -- Prince Nadun
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48082 AND `auras` = '49414'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48186 AND `auras` = '49415'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48431 AND `auras` = '49415'; -- Sullah
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48528 AND `auras` = '49415'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48558 AND `auras` = '49414'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48621 AND `auras` = '49415'; -- Sullah
UPDATE `creature_template_addon` SET `auras` = '49416' WHERE `entry` = 48698 AND `auras` = '49414 49416'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49417' WHERE `entry` = 49151 AND `auras` = '49415 49417'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49416' WHERE `entry` = 49204 AND `auras` = '49416 49414'; -- Brann Bronzebeard
UPDATE `creature_template_addon` SET `auras` = '60922' WHERE `entry` = 49523 AND `auras` = '60921 60922'; -- Weathered Nomad

-- Twilight Highlands (map 753) and the Jade Forest (map 870)
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 48368 AND `auras` = '60921'; -- Grundy MacGraff
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 56062 AND `auras` = '49414'; -- Tzu the Ironbelly

-- Detection by area and quest
-- The Loch: Ando Blastenheimer 44870 (rule of the original; the winds quest 27116 hides Ando again)
DELETE FROM `spell_area` WHERE `spell` = 49417 AND `area` = 16934 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(49417, 16934, 0, 0, 0, 0, 2, 1, 64, 11);
-- Brill: Worgen Infiltrators 4138967 while Annihilate the Worgen 24993 is in the log
DELETE FROM `spell_area` WHERE `spell` = 73162 AND `area` = 16611 AND `quest_start` = 24993 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(73162, 16611, 24993, 0, 0, 0, 2, 1, 10, 11);
-- Upper Silvermarsh: Millhouse 44875 and the Ogre Bodyguards 44879 from Silvermarsh Rendezvous 27007 on
DELETE FROM `spell_area` WHERE `spell` = 49416 AND `area` = 5328 AND `quest_start` = 27007 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(49416, 5328, 27007, 0, 0, 0, 2, 1, 74, 64);
-- Terrace of Ten Thunders: Pei-Zhi 55480 until An Urgent Plea 29749 is rewarded (55614 stands there afterwards)
DELETE FROM `spell_area` WHERE `spell` = 49416 AND `area` = 5879 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
INSERT INTO `spell_area` (`spell`, `area`, `quest_start`, `quest_end`, `aura_spell`, `racemask`, `gender`, `autocast`, `quest_start_status`, `quest_end_status`) VALUES
(49416, 5879, 0, 29749, 0, 0, 2, 1, 64, 11);
-- The Pei-Zhi who stays also takes back the two quests before An Urgent Plea, in case one is handed in late
DELETE FROM `creature_questender` WHERE `id` = 55614 AND `quest` = 29747;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (55614, 29747);
DELETE FROM `creature_questender` WHERE `id` = 55614 AND `quest` = 29748;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES (55614, 29748);
