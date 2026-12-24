-- Pandaria: trainers, the reputation of the Vale's rare creatures, a vendor without wares, creatures seen from afar
--
-- 1. Nobody in Pandaria taught anything: the import had taken the trainer flag from every trainer. 40 of them teach again:
--    the professions with the lists of our own trainers (95001 to 95014, all ranks) and riding with the flying licences (95026).
-- 2. 12 rare creatures of the Vale of Eternal Blossoms give 400 reputation with the Golden Lotus, as in the source.
-- 3. Brewmaster Blanche sells her two drinks.
-- 4. 14 very big creatures are seen from 400 yards instead of 250 (Sha of Fear and Tsulong: instead of 200).
-- Read at the server start. Can be run twice. Undo: 43_trainers_and_small_gaps_revert.sql

-- 1. trainers (16 = trainer, 64 = profession trainer)
UPDATE `creature_template` SET `npcflag` = `npcflag` | 80 WHERE `entry` IN (
65186, 56777, 65114, 65129, 64058, 64085, 65127, 55143, 64924, 65877, 66980, 67025, 66355, 56065,
62327, 64691, 65098, 65121, 66354, 65092, 66360, 66979, 67024, 66981, 67026, 63825, 57405, 64231,
56707, 66353, 59077, 64482, 65862, 65983, 66222, 66357, 63721, 66358, 60166, 60167);

DELETE FROM `creature_default_trainer` WHERE `CreatureId` IN (65186, 56777, 65114, 65129, 64058, 64085, 65127, 55143, 64924, 65877, 66980, 67025, 66355, 56065, 62327, 64691, 65098, 65121, 66354, 65092, 66360, 66979, 67024, 66981, 67026, 63825, 57405, 64231, 56707, 66353, 59077, 64482, 65862, 65983, 66222, 66357, 63721, 66358, 60166, 60167);
INSERT INTO `creature_default_trainer` (`CreatureId`, `TrainerId`) VALUES
(65186, 95001), -- Alchemy: Poisoncrafter Kil'zit
(56777, 95001), -- Alchemy: Ni Gentlepaw
(65114, 95002), -- Blacksmithing: Len the Hammer
(65129, 95002), -- Blacksmithing: Zen Master Lao
(64058, 95002), -- Blacksmithing: Jorunga Stonehoof
(64085, 95002), -- Blacksmithing: Cullen Hammerbrow
(65127, 95003), -- Enchanting: Lai the Spellpaw
(55143, 95004), -- Engineering: Sally Fizzlefury
(64924, 95004), -- Engineering: Guyo Crystalgear
(65877, 95005), -- Herbalism: Han Flowerbloom
(66980, 95005), -- Herbalism: Grower Miao
(67025, 95005), -- Herbalism: Orchard Keeper Li Mei
(66355, 95005), -- Herbalism: Master Marshall
(56065, 95006), -- Inscription: Inkmaster Wei
(62327, 95006), -- Inscription: Scribe Rinji
(64691, 95006), -- Inscription: Lorewalker Huynh
(65098, 95007), -- Jewelcrafting: Mai the Jade Shaper
(65121, 95008), -- Leatherworking: Clean Pelt
(66354, 95008), -- Leatherworking: Master Cannon
(65092, 95009), -- Mining: Smeltmaster Ashpaw
(66360, 95009), -- Mining: Master Brandom
(66979, 95009), -- Mining: Stonebreaker Ruian
(67024, 95009), -- Mining: Rockseeker Guo
(66981, 95010), -- Skinning: Trapper Ri
(67026, 95010), -- Skinning: Hao of the Stag's Horns
(63825, 95010), -- Skinning: Mr. Pleeb
(57405, 95011), -- Tailoring: Silkmaster Tsai
(64231, 95012), -- Cooking: Sungshin Ironpaw
(56707, 95012), -- Cooking: Chin
(66353, 95012), -- Cooking: Master Chang
(59077, 95013), -- First Aid: Apothecary Cheng
(64482, 95013), -- First Aid: Healer Nan
(65862, 95013), -- First Aid: Ala'thinel
(65983, 95013), -- First Aid: Soraka
(66222, 95013), -- First Aid: Elder Muur
(66357, 95013), -- First Aid: Master Bier
(63721, 95014), -- Fishing: Nat Pagle
(66358, 95014), -- Fishing: Master Lo
(60166, 95026), -- Riding and flying licences: Cloudrunner Leng
(60167, 95026); -- Riding and flying licences: Skydancer Shun

-- 2. Golden Lotus (1269), up to exalted
DELETE FROM `creature_onkill_reputation` WHERE `creature_id` IN (58474, 58768, 58769, 58771, 58778, 58817, 58949, 62881, 63101, 63691, 63695, 63977);
INSERT INTO `creature_onkill_reputation` (`creature_id`, `RewOnKillRepFaction1`, `RewOnKillRepFaction2`, `MaxStanding1`, `IsTeamAward1`, `RewOnKillRepValue1`, `MaxStanding2`, `IsTeamAward2`, `RewOnKillRepValue2`, `TeamDependent`) VALUES
(58474, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Bloodtip
(58768, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Cracklefang
(58769, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Vicejaw
(58771, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Quid
(58778, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Aetha
(58817, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Spirit of Lao-Fe
(58949, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Bai-Jin the Butcher
(62881, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Gaohun the Soul-Severer
(63101, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- General Temuja
(63691, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Huo-Shuang
(63695, 1269, 0, 7, 0, 400, 0, 0, 0, 0), -- Baolai the Immolator
(63977, 1269, 0, 7, 0, 400, 0, 0, 0, 0); -- Vyraxxis

-- 3. Brewmaster Blanche: Four Wind Soju and Pandaren Plum Wine
UPDATE `creature_template` SET `npcflag` = `npcflag` | 128 WHERE `entry` = 59569;
DELETE FROM `npc_vendor` WHERE `entry` = 59569 AND `item` IN (81407, 81415);
INSERT INTO `npc_vendor` (`entry`, `slot`, `item`, `maxcount`, `incrtime`, `ExtendedCost`, `VerifiedBuild`) VALUES
(59569, 0, 81407, 0, 0, 0, 18414),
(59569, 0, 81415, 0, 0, 0, 18414);

-- 4. seen from afar (4 = 400 yards): Galleon, Alani, Evermaw, Eroded Cliffdweller, Huolon, Hei Feng, Shan Bu
-- Shrouded Carcharodon, Zandalari Colossus, Mighty Devilsaur, Shan'ze Thundercaller, Sha of Anger, Sha of Fear, Tsulong
UPDATE `creature_template_addon` SET `visibilityDistanceType` = 4 WHERE `entry` IN (
62346, 64403, 73279, 72809, 73167, 62309, 62441, 66753, 69405, 69406, 71511, 2360491, 60999, 62442);
-- single spawns with a line of their own, which comes before the general one
UPDATE `creature_addon` SET `visibilityDistanceType` = 4 WHERE `guid` IN (4435479, 4435542, 4437157, 4437186, 4437190, 4437281);
