-- Undo of 15_visible_quest_creatures.sql

-- Deepholm (map 646): Therazane's Throne
UPDATE `creature_template_addon` SET `auras` = '95366 83323' WHERE `entry` = 42465 AND `auras` = '95366'; -- Therazane
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 43804 AND `auras` = ''; -- Gorsik the Tumultuous
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 43805 AND `auras` = ''; -- Felsen the Enduring
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 43806 AND `auras` = ''; -- Terrath the Steady
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 44947 AND `auras` = ''; -- Pyrite Rockling
UPDATE `creature_template_addon` SET `auras` = '84020' WHERE `entry` = 44973 AND `auras` = ''; -- Ruberick
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 45033 AND `auras` = ''; -- Ma'haat the Indomitable
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 48520 AND `auras` = ''; -- Crystalwing Stone Drake

-- Deepholm: Temple of Earth and Pebble
UPDATE `creature_template_addon` SET `auras` = '83323' WHERE `entry` = 43397 AND `auras` = ''; -- Seer Kormo
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 43836 AND `auras` = ''; -- Windspeaker Lorvarius
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459 83305' WHERE `entry` = 44631 AND `auras` = '78148 78150 42459'; -- Tharm Wildfire
UPDATE `creature_template_addon` SET `auras` = '83305 79949' WHERE `entry` = 44633 AND `auras` = '79949'; -- Stormcaller Jalara
UPDATE `creature_template_addon` SET `auras` = '83305 79949' WHERE `entry` = 44634 AND `auras` = '79949'; -- Tawn Winterbluff
UPDATE `creature_template_addon` SET `auras` = '83305 79949' WHERE `entry` = 44642 AND `auras` = '79949'; -- Stormcaller Mylra
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459 83305' WHERE `entry` = 44644 AND `auras` = '78148 78150 42459'; -- Hargoth Dimblaze
UPDATE `creature_template_addon` SET `auras` = '83305 31765' WHERE `entry` = 44646 AND `auras` = '31765'; -- Earthcaller Yevaa
UPDATE `creature_template_addon` SET `auras` = '83305' WHERE `entry` = 44647 AND `auras` = ''; -- Mariahn the Soulcleanser
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459 83305' WHERE `entry` = 45034 AND `auras` = '78148 78150 42459'; -- Yuldris Smolderfury
UPDATE `creature_template_addon` SET `auras` = '49417 49415' WHERE `entry` = 49956 AND `auras` = '49417'; -- Pebble

-- Hyjal and Azshara (map 750)
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 3636868 AND `auras` = ''; -- Enslaved Son of Arkkoroc
UPDATE `creature_template_addon` SET `auras` = '80797' WHERE `entry` = 3638917 AND `auras` = ''; -- Alysra
UPDATE `creature_template_addon` SET `auras` = '60921 76743' WHERE `entry` = 3641308 AND `auras` = '76743'; -- Aviana
UPDATE `creature_template_addon` SET `auras` = '80797' WHERE `entry` = 3641504 AND `auras` = ''; -- Tortolla
UPDATE `creature_template_addon` SET `auras` = '80797' WHERE `entry` = 3641507 AND `auras` = ''; -- Niden

-- Plaguelands and Tirisfal (map 751)
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 3644451 AND `auras` = ''; -- Lady Sylvanas Windrunner
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 3645165 AND `auras` = ''; -- Thurman Grant
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 3645208 AND `auras` = ''; -- Provincial Settler
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 3645417 AND `auras` = ''; -- Fiona
UPDATE `creature_template_addon` SET `auras` = '83305 79976 79977 79972' WHERE `entry` = 3645429 AND `auras` = '79976 79977 79972'; -- Tarenar Sunstrike
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 4149425 AND `auras` = ''; -- Darnell

-- Uldum (map 752): seen only between two quests of the original order
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 45180 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49414 29266' WHERE `entry` = 45186 AND `auras` = '29266'; -- Sand Pygmy Corpse
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 45296 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 45799 AND `auras` = ''; -- Prince Nadun
UPDATE `creature_template_addon` SET `auras` = '49416 49414' WHERE `entry` = 46041 AND `auras` = '49416'; -- Colossus of the Sun
UPDATE `creature_template_addon` SET `auras` = '49416 49414' WHERE `entry` = 46042 AND `auras` = '49416'; -- Colossus of the Moon
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 46872 AND `auras` = ''; -- Prince Nadun
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 46873 AND `auras` = ''; -- Adarrah
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 46875 AND `auras` = ''; -- Budd
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 46978 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 47159 AND `auras` = ''; -- Commander Schnottz
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 47959 AND `auras` = ''; -- Prince Nadun
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 48082 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 48186 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 48431 AND `auras` = ''; -- Sullah
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 48528 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 48558 AND `auras` = ''; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49415' WHERE `entry` = 48621 AND `auras` = ''; -- Sullah
UPDATE `creature_template_addon` SET `auras` = '49414 49416' WHERE `entry` = 48698 AND `auras` = '49416'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49415 49417' WHERE `entry` = 49151 AND `auras` = '49417'; -- Harrison Jones
UPDATE `creature_template_addon` SET `auras` = '49416 49414' WHERE `entry` = 49204 AND `auras` = '49416'; -- Brann Bronzebeard
UPDATE `creature_template_addon` SET `auras` = '60921 60922' WHERE `entry` = 49523 AND `auras` = '60922'; -- Weathered Nomad

-- Twilight Highlands (map 753) and the Jade Forest (map 870)
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 48368 AND `auras` = ''; -- Grundy MacGraff
UPDATE `creature_template_addon` SET `auras` = '49414' WHERE `entry` = 56062 AND `auras` = ''; -- Tzu the Ironbelly

DELETE FROM `spell_area` WHERE `spell` = 49417 AND `area` = 16934 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
DELETE FROM `spell_area` WHERE `spell` = 73162 AND `area` = 16611 AND `quest_start` = 24993 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
DELETE FROM `spell_area` WHERE `spell` = 49416 AND `area` = 5328 AND `quest_start` = 27007 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
DELETE FROM `spell_area` WHERE `spell` = 49416 AND `area` = 5879 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` = 2;
DELETE FROM `creature_questender` WHERE `id` = 55614 AND `quest` = 29747;
DELETE FROM `creature_questender` WHERE `id` = 55614 AND `quest` = 29748;
