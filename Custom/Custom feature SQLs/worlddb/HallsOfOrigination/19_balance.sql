-- Halls of Origination (map 644): stronger melee for all creatures, boss fights of 45 to 60 seconds, Mythic stays as it is
--
-- Same rule as in Zul'Aman and the Throne of the Tides (measured in the bot runs of 2026-12-31): the creatures hit with a third of the damage of those in our
-- Stratholme and Scholomance, nobody was in danger. The spells were set for our players from the start and stay.
-- Bosses 6.5 / 8 (Rajh 5.5 / 7, his blessing doubles his blows), elites 4.5 / 5, small ones 2.5 / 2.8, called ones 1.5 / 1.8, the trogg and beetle swarms 1 / 1.2 (normal / heroic).
-- Rajh and Setesh fell too fast and get more health, in heroic also Ptah, Isiset and Ammunae.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- 1. Mythic so far used the heroic rows. It gets its own copies with the values of today, so that it stays as it is.
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template` WHERE `entry` IN (49282, 49283, 39370, 49285, 48815, 49262, 48714, 48891, 48710, 39720, 39721, 39722, 48715, 48776, 48902, 39795, 48894, 48895, 48892, 48896, 48900, 49291, 49292, 49293, 48899, 48897, 49295, 49296, 49297, 40585, 48716, 48717, 49299, 49300, 49301, 49302, 48889, 48888, 41212, 49303, 49304, 49305, 49307, 49308, 49309, 49310);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
UPDATE `dc_mythic_copy` SET `name` = REPLACE(`name`, '(1)', '(2)'), `AIName` = '', `ScriptName` = '', `difficulty_entry_2` = 0;
DELETE FROM `creature_template` WHERE `entry` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
INSERT INTO `creature_template` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_addon` WHERE `entry` IN (49282, 49283, 39370, 49285, 48815, 49262, 48714, 48891, 48710, 39720, 39721, 39722, 48715, 48776, 48902, 39795, 48894, 48895, 48892, 48896, 48900, 49291, 49292, 49293, 48899, 48897, 49295, 49296, 49297, 40585, 48716, 48717, 49299, 49300, 49301, 49302, 48889, 48888, 41212, 49303, 49304, 49305, 49307, 49308, 49309, 49310);
UPDATE `dc_mythic_copy` SET `entry` = `entry` + 7700000;
DELETE FROM `creature_template_addon` WHERE `entry` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
INSERT INTO `creature_template_addon` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_movement` WHERE `CreatureId` IN (49282, 49283, 39370, 49285, 48815, 49262, 48714, 48891, 48710, 39720, 39721, 39722, 48715, 48776, 48902, 39795, 48894, 48895, 48892, 48896, 48900, 49291, 49292, 49293, 48899, 48897, 49295, 49296, 49297, 40585, 48716, 48717, 49299, 49300, 49301, 49302, 48889, 48888, 41212, 49303, 49304, 49305, 49307, 49308, 49309, 49310);
UPDATE `dc_mythic_copy` SET `CreatureId` = `CreatureId` + 7700000;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
INSERT INTO `creature_template_movement` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;
CREATE TEMPORARY TABLE `dc_mythic_copy` SELECT * FROM `creature_template_model` WHERE `CreatureID` IN (49282, 49283, 39370, 49285, 48815, 49262, 48714, 48891, 48710, 39720, 39721, 39722, 48715, 48776, 48902, 39795, 48894, 48895, 48892, 48896, 48900, 49291, 49292, 49293, 48899, 48897, 49295, 49296, 49297, 40585, 48716, 48717, 49299, 49300, 49301, 49302, 48889, 48888, 41212, 49303, 49304, 49305, 49307, 49308, 49309, 49310);
UPDATE `dc_mythic_copy` SET `CreatureID` = `CreatureID` + 7700000;
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
INSERT INTO `creature_template_model` SELECT * FROM `dc_mythic_copy`;
DROP TEMPORARY TABLE IF EXISTS `dc_mythic_copy`;

UPDATE `creature_template` SET `HealthModifier` = 2.17287326, `DamageModifier` = 1.61628389 WHERE `entry` = 7749282; -- Sun-Touched Servant, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749282 WHERE `entry` = 39366;
UPDATE `creature_template` SET `HealthModifier` = 1.44841158, `DamageModifier` = 0.339697719 WHERE `entry` = 7749283; -- Sun-Touched Sprite, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749283 WHERE `entry` = 39369;
UPDATE `creature_template` SET `HealthModifier` = 0.108604617, `DamageModifier` = 0.282482356 WHERE `entry` = 7739370; -- Sun-Touched Spriteling, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739370 WHERE `entry` = 39370;
UPDATE `creature_template` SET `HealthModifier` = 2.44448233, `DamageModifier` = 1.61628389 WHERE `entry` = 7749285; -- Sun-Touched Speaker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749285 WHERE `entry` = 39373;
UPDATE `creature_template` SET `HealthModifier` = 34.9636993, `DamageModifier` = 2.37296009 WHERE `entry` = 7748815; -- Rajh, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748815 WHERE `entry` = 39378;
UPDATE `creature_template` SET `HealthModifier` = 15.1357899, `DamageModifier` = 2.32475495 WHERE `entry` = 7749262; -- Temple Guardian Anhuur, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749262 WHERE `entry` = 39425;
UPDATE `creature_template` SET `HealthModifier` = 30.177, `DamageModifier` = 2.37296009 WHERE `entry` = 7748714; -- Earthrager Ptah, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748714 WHERE `entry` = 39428;
UPDATE `creature_template` SET `HealthModifier` = 0.362102896, `DamageModifier` = 0.339697719 WHERE `entry` = 7748891; -- Pit Viper, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748891 WHERE `entry` = 39444;
UPDATE `creature_template` SET `HealthModifier` = 22.4766006, `DamageModifier` = 2.32475495 WHERE `entry` = 7748710; -- Isiset, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748710 WHERE `entry` = 39587;
UPDATE `creature_template` SET `HealthModifier` = 1.50891995, `DamageModifier` = 0.277733177 WHERE `entry` = 7739720; -- Astral Rain, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739720 WHERE `entry` = 39720;
UPDATE `creature_template` SET `HealthModifier` = 1.50891995, `DamageModifier` = 0.277733177 WHERE `entry` = 7739721; -- Celestial Call, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739721 WHERE `entry` = 39721;
UPDATE `creature_template` SET `HealthModifier` = 1.50891995, `DamageModifier` = 0.277733177 WHERE `entry` = 7739722; -- Veil of Sky, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739722 WHERE `entry` = 39722;
UPDATE `creature_template` SET `HealthModifier` = 31.7852001, `DamageModifier` = 2.37296009 WHERE `entry` = 7748715; -- Ammunae, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748715 WHERE `entry` = 39731;
UPDATE `creature_template` SET `HealthModifier` = 30.8202991, `DamageModifier` = 2.32475495 WHERE `entry` = 7748776; -- Setesh, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748776 WHERE `entry` = 39732;
UPDATE `creature_template` SET `HealthModifier` = 22.7036839, `DamageModifier` = 2.37296009 WHERE `entry` = 7748902; -- Anraphet, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748902 WHERE `entry` = 39788;
UPDATE `creature_template` SET `HealthModifier` = 0.188614994, `DamageModifier` = 0.277733177 WHERE `entry` = 7739795; -- Celestial Familiar, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7739795 WHERE `entry` = 39795;
UPDATE `creature_template` SET `HealthModifier` = 6.12928534, `DamageModifier` = 1.61628389 WHERE `entry` = 7748894; -- Flame Warden, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748894 WHERE `entry` = 39800;
UPDATE `creature_template` SET `HealthModifier` = 6.12928534, `DamageModifier` = 1.61628389 WHERE `entry` = 7748895; -- Earth Warden, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748895 WHERE `entry` = 39801;
UPDATE `creature_template` SET `HealthModifier` = 6.12928534, `DamageModifier` = 1.61628389 WHERE `entry` = 7748892; -- Water Warden, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748892 WHERE `entry` = 39802;
UPDATE `creature_template` SET `HealthModifier` = 6.12928534, `DamageModifier` = 1.61628389 WHERE `entry` = 7748896; -- Air Warden, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748896 WHERE `entry` = 39803;
UPDATE `creature_template` SET `HealthModifier` = 0.0362102911, `DamageModifier` = 0.339697719 WHERE `entry` = 7748900; -- Stone Trogg Pillager, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748900 WHERE `entry` = 39804;
UPDATE `creature_template` SET `HealthModifier` = 1.95558584, `DamageModifier` = 1.61628389 WHERE `entry` = 7749291; -- Flux Animator, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749291 WHERE `entry` = 40033;
UPDATE `creature_template` SET `HealthModifier` = 1.50946259, `DamageModifier` = 1.58356237 WHERE `entry` = 7749292; -- Star Shard, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749292 WHERE `entry` = 40106;
UPDATE `creature_template` SET `HealthModifier` = 5.67526436, `DamageModifier` = 1.61628389 WHERE `entry` = 7749293; -- Spatial Anomaly, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749293 WHERE `entry` = 40170;
UPDATE `creature_template` SET `HealthModifier` = 0.543218315, `DamageModifier` = 1.61628389 WHERE `entry` = 7748899; -- Stone Trogg Brute, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748899 WHERE `entry` = 40251;
UPDATE `creature_template` SET `HealthModifier` = 0.181051448, `DamageModifier` = 0.339697719 WHERE `entry` = 7748897; -- Stone Trogg Rock Flinger, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748897 WHERE `entry` = 40252;
UPDATE `creature_template` SET `HealthModifier` = 2.03777432, `DamageModifier` = 1.58356237 WHERE `entry` = 7749295; -- Dustbone Tormentor, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749295 WHERE `entry` = 40311;
UPDATE `creature_template` SET `HealthModifier` = 1.95535564, `DamageModifier` = 0.339697719 WHERE `entry` = 7749296; -- Dustbone Horror, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749296 WHERE `entry` = 40450;
UPDATE `creature_template` SET `HealthModifier` = 0.181051448, `DamageModifier` = 0.339697719 WHERE `entry` = 7749297; -- Jeweled Scarab, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749297 WHERE `entry` = 40458;
UPDATE `creature_template` SET `HealthModifier` = 0.181007683, `DamageModifier` = 0.282482356 WHERE `entry` = 7740585; -- Spore, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7740585 WHERE `entry` = 40585;
UPDATE `creature_template` SET `HealthModifier` = 1.81051445, `DamageModifier` = 0.339697719 WHERE `entry` = 7748716; -- Bloodpetal Blossom, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748716 WHERE `entry` = 40620;
UPDATE `creature_template` SET `HealthModifier` = 0.362102896, `DamageModifier` = 0.339697719 WHERE `entry` = 7748717; -- Bloodpetal Sprout, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748717 WHERE `entry` = 40630;
UPDATE `creature_template` SET `HealthModifier` = 1.95558584, `DamageModifier` = 1.61628389 WHERE `entry` = 7749299; -- Living Vine, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749299 WHERE `entry` = 40668;
UPDATE `creature_template` SET `HealthModifier` = 5.66048479, `DamageModifier` = 1.58356237 WHERE `entry` = 7749300; -- Lifewarden Nymph, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749300 WHERE `entry` = 40715;
UPDATE `creature_template` SET `HealthModifier` = 1.95558584, `DamageModifier` = 1.61628389 WHERE `entry` = 7749301; -- Dustbone Horror, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749301 WHERE `entry` = 40787;
UPDATE `creature_template` SET `HealthModifier` = 1.95558584, `DamageModifier` = 1.61628389 WHERE `entry` = 7749302; -- Dustbone Horror, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749302 WHERE `entry` = 40808;
UPDATE `creature_template` SET `HealthModifier` = 0.724205792, `DamageModifier` = 0.339697719 WHERE `entry` = 7748889; -- Void Seeker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748889 WHERE `entry` = 41148;
UPDATE `creature_template` SET `HealthModifier` = 2.17261744, `DamageModifier` = 0.339697719 WHERE `entry` = 7748888; -- Void Sentinel, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7748888 WHERE `entry` = 41208;
UPDATE `creature_template` SET `HealthModifier` = 0.0724030733, `DamageModifier` = 0.282482356 WHERE `entry` = 7741212; -- Void Wurm, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7741212 WHERE `entry` = 41212;
UPDATE `creature_template` SET `HealthModifier` = 5.43218279, `DamageModifier` = 1.61628389 WHERE `entry` = 7749303; -- Void Lord, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749303 WHERE `entry` = 41364;
UPDATE `creature_template` SET `HealthModifier` = 1.95558584, `DamageModifier` = 1.61628389 WHERE `entry` = 7749304; -- Void Seeker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749304 WHERE `entry` = 41371;
UPDATE `creature_template` SET `HealthModifier` = 0.181051448, `DamageModifier` = 0.339697719 WHERE `entry` = 7749305; -- Void Wurm, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749305 WHERE `entry` = 41374;
UPDATE `creature_template` SET `HealthModifier` = 2.53501868, `DamageModifier` = 1.61628389 WHERE `entry` = 7749307; -- Temple Swiftstalker, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749307 WHERE `entry` = 48139;
UPDATE `creature_template` SET `HealthModifier` = 2.64155936, `DamageModifier` = 1.58356237 WHERE `entry` = 7749308; -- Temple Runecaster, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749308 WHERE `entry` = 48140;
UPDATE `creature_template` SET `HealthModifier` = 2.53501868, `DamageModifier` = 1.61628389 WHERE `entry` = 7749309; -- Temple Shadowlancer, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749309 WHERE `entry` = 48141;
UPDATE `creature_template` SET `HealthModifier` = 5.66048479, `DamageModifier` = 1.58356237 WHERE `entry` = 7749310; -- Temple Fireshaper, Mythic
UPDATE `creature_template` SET `difficulty_entry_2` = 7749310 WHERE `entry` = 48143;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39366 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Sun-Touched Servant, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49282 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Sun-Touched Servant, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 39369 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Sun-Touched Sprite, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 49283 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Sun-Touched Sprite, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 39370 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Sun-Touched Spriteling, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39373 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Sun-Touched Speaker, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49285 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Sun-Touched Speaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 5.5 WHERE `entry` = 39378 AND `DamageModifier` BETWEEN 1.9734 - 0.005 AND 1.9734 + 0.005; -- Rajh, normal
UPDATE `creature_template` SET `DamageModifier` = 7 WHERE `entry` = 48815 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- Rajh, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39425 AND `DamageModifier` BETWEEN 1.9336 - 0.005 AND 1.9336 + 0.005; -- Temple Guardian Anhuur, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 49262 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Temple Guardian Anhuur, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39428 AND `DamageModifier` BETWEEN 1.9734 - 0.005 AND 1.9734 + 0.005; -- Earthrager Ptah, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 48714 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- Earthrager Ptah, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 39444 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Pit Viper, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 48891 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Pit Viper, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39587 AND `DamageModifier` BETWEEN 1.9336 - 0.005 AND 1.9336 + 0.005; -- Isiset, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 48710 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Isiset, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 39720 AND `DamageModifier` BETWEEN 0.2777 - 0.005 AND 0.2777 + 0.005; -- Astral Rain, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 39721 AND `DamageModifier` BETWEEN 0.2777 - 0.005 AND 0.2777 + 0.005; -- Celestial Call, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 39722 AND `DamageModifier` BETWEEN 0.2777 - 0.005 AND 0.2777 + 0.005; -- Veil of Sky, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39731 AND `DamageModifier` BETWEEN 1.9734 - 0.005 AND 1.9734 + 0.005; -- Ammunae, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 48715 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- Ammunae, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39732 AND `DamageModifier` BETWEEN 1.9336 - 0.005 AND 1.9336 + 0.005; -- Setesh, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 48776 AND `DamageModifier` BETWEEN 2.3248 - 0.005 AND 2.3248 + 0.005; -- Setesh, heroic
UPDATE `creature_template` SET `DamageModifier` = 6.5 WHERE `entry` = 39788 AND `DamageModifier` BETWEEN 1.9734 - 0.005 AND 1.9734 + 0.005; -- Anraphet, normal
UPDATE `creature_template` SET `DamageModifier` = 8 WHERE `entry` = 48902 AND `DamageModifier` BETWEEN 2.373 - 0.005 AND 2.373 + 0.005; -- Anraphet, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 39795 AND `DamageModifier` BETWEEN 0.2777 - 0.005 AND 0.2777 + 0.005; -- Celestial Familiar, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39800 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Flame Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48894 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Flame Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39801 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Earth Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48895 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Earth Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39802 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Water Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48892 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Water Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 39803 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Air Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 48896 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Air Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 39804 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Stone Trogg Pillager, normal
UPDATE `creature_template` SET `DamageModifier` = 1.2 WHERE `entry` = 48900 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Stone Trogg Pillager, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40033 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Flux Animator, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49291 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Flux Animator, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40106 AND `DamageModifier` BETWEEN 1.3171 - 0.005 AND 1.3171 + 0.005; -- Star Shard, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49292 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Star Shard, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40170 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Spatial Anomaly, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49293 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Spatial Anomaly, heroic
UPDATE `creature_template` SET `DamageModifier` = 4 WHERE `entry` = 40251 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Stone Trogg Brute, normal
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48899 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Stone Trogg Brute, heroic
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 40252 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Stone Trogg Rock Flinger, normal
UPDATE `creature_template` SET `DamageModifier` = 1.2 WHERE `entry` = 48897 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Stone Trogg Rock Flinger, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40311 AND `DamageModifier` BETWEEN 1.3171 - 0.005 AND 1.3171 + 0.005; -- Dustbone Tormentor, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49295 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Dustbone Tormentor, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40450 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Dustbone Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 49296 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Dustbone Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 1 WHERE `entry` = 40458 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Jeweled Scarab, normal
UPDATE `creature_template` SET `DamageModifier` = 1.2 WHERE `entry` = 49297 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Jeweled Scarab, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 40585 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Spore, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 40620 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Bloodpetal Blossom, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 48716 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Bloodpetal Blossom, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 40630 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Bloodpetal Sprout, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 48717 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Bloodpetal Sprout, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40668 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Living Vine, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49299 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Living Vine, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40715 AND `DamageModifier` BETWEEN 1.3171 - 0.005 AND 1.3171 + 0.005; -- Lifewarden Nymph, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49300 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Lifewarden Nymph, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40787 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Dustbone Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49301 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Dustbone Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 40808 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Dustbone Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49302 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Dustbone Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 41148 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Void Seeker, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 48889 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Void Seeker, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.5 WHERE `entry` = 41208 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Void Sentinel, normal
UPDATE `creature_template` SET `DamageModifier` = 2.8 WHERE `entry` = 48888 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Void Sentinel, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 41212 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Void Wurm, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 41364 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Void Lord, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49303 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Void Lord, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 41371 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Void Seeker, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49304 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Void Seeker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.5 WHERE `entry` = 41374 AND `DamageModifier` BETWEEN 0.2825 - 0.005 AND 0.2825 + 0.005; -- Void Wurm, normal
UPDATE `creature_template` SET `DamageModifier` = 1.8 WHERE `entry` = 49305 AND `DamageModifier` BETWEEN 0.3397 - 0.005 AND 0.3397 + 0.005; -- Void Wurm, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48139 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Temple Swiftstalker, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49307 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Temple Swiftstalker, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48140 AND `DamageModifier` BETWEEN 1.3171 - 0.005 AND 1.3171 + 0.005; -- Temple Runecaster, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49308 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Temple Runecaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48141 AND `DamageModifier` BETWEEN 1.3441 - 0.005 AND 1.3441 + 0.005; -- Temple Shadowlancer, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49309 AND `DamageModifier` BETWEEN 1.6163 - 0.005 AND 1.6163 + 0.005; -- Temple Shadowlancer, heroic
UPDATE `creature_template` SET `DamageModifier` = 4.5 WHERE `entry` = 48143 AND `DamageModifier` BETWEEN 1.3171 - 0.005 AND 1.3171 + 0.005; -- Temple Fireshaper, normal
UPDATE `creature_template` SET `DamageModifier` = 5 WHERE `entry` = 49310 AND `DamageModifier` BETWEEN 1.5836 - 0.005 AND 1.5836 + 0.005; -- Temple Fireshaper, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 45 WHERE `entry` = 39378 AND `HealthModifier` BETWEEN 30.9266 - 0.005 AND 30.9266 + 0.005; -- Rajh, normal
UPDATE `creature_template` SET `HealthModifier` = 52 WHERE `entry` = 48815 AND `HealthModifier` BETWEEN 34.9637 - 0.005 AND 34.9637 + 0.005; -- Rajh, heroic
UPDATE `creature_template` SET `HealthModifier` = 38 WHERE `entry` = 48714 AND `HealthModifier` BETWEEN 30.177 - 0.005 AND 30.177 + 0.005; -- Earthrager Ptah, heroic
UPDATE `creature_template` SET `HealthModifier` = 28 WHERE `entry` = 48710 AND `HealthModifier` BETWEEN 22.4766 - 0.005 AND 22.4766 + 0.005; -- Isiset, heroic
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 48715 AND `HealthModifier` BETWEEN 31.7852 - 0.005 AND 31.7852 + 0.005; -- Ammunae, heroic
UPDATE `creature_template` SET `HealthModifier` = 35 WHERE `entry` = 39732 AND `HealthModifier` BETWEEN 27.3137 - 0.005 AND 27.3137 + 0.005; -- Setesh, normal
UPDATE `creature_template` SET `HealthModifier` = 40 WHERE `entry` = 48776 AND `HealthModifier` BETWEEN 30.8203 - 0.005 AND 30.8203 + 0.005; -- Setesh, heroic
