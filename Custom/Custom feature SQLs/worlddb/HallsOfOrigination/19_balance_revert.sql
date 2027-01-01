-- Takes back 19_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7749282, 7749283, 7739370, 7749285, 7748815, 7749262, 7748714, 7748891, 7748710, 7739720, 7739721, 7739722, 7748715, 7748776, 7748902, 7739795, 7748894, 7748895, 7748892, 7748896, 7748900, 7749291, 7749292, 7749293, 7748899, 7748897, 7749295, 7749296, 7749297, 7740585, 7748716, 7748717, 7749299, 7749300, 7749301, 7749302, 7748889, 7748888, 7741212, 7749303, 7749304, 7749305, 7749307, 7749308, 7749309, 7749310);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39366 AND `difficulty_entry_2` = 7749282;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39369 AND `difficulty_entry_2` = 7749283;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39370 AND `difficulty_entry_2` = 7739370;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39373 AND `difficulty_entry_2` = 7749285;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39378 AND `difficulty_entry_2` = 7748815;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39425 AND `difficulty_entry_2` = 7749262;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39428 AND `difficulty_entry_2` = 7748714;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39444 AND `difficulty_entry_2` = 7748891;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39587 AND `difficulty_entry_2` = 7748710;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39720 AND `difficulty_entry_2` = 7739720;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39721 AND `difficulty_entry_2` = 7739721;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39722 AND `difficulty_entry_2` = 7739722;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39731 AND `difficulty_entry_2` = 7748715;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39732 AND `difficulty_entry_2` = 7748776;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39788 AND `difficulty_entry_2` = 7748902;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39795 AND `difficulty_entry_2` = 7739795;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39800 AND `difficulty_entry_2` = 7748894;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39801 AND `difficulty_entry_2` = 7748895;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39802 AND `difficulty_entry_2` = 7748892;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39803 AND `difficulty_entry_2` = 7748896;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39804 AND `difficulty_entry_2` = 7748900;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40033 AND `difficulty_entry_2` = 7749291;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40106 AND `difficulty_entry_2` = 7749292;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40170 AND `difficulty_entry_2` = 7749293;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40251 AND `difficulty_entry_2` = 7748899;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40252 AND `difficulty_entry_2` = 7748897;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40311 AND `difficulty_entry_2` = 7749295;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40450 AND `difficulty_entry_2` = 7749296;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40458 AND `difficulty_entry_2` = 7749297;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40585 AND `difficulty_entry_2` = 7740585;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40620 AND `difficulty_entry_2` = 7748716;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40630 AND `difficulty_entry_2` = 7748717;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40668 AND `difficulty_entry_2` = 7749299;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40715 AND `difficulty_entry_2` = 7749300;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40787 AND `difficulty_entry_2` = 7749301;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40808 AND `difficulty_entry_2` = 7749302;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41148 AND `difficulty_entry_2` = 7748889;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41208 AND `difficulty_entry_2` = 7748888;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41212 AND `difficulty_entry_2` = 7741212;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41364 AND `difficulty_entry_2` = 7749303;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41371 AND `difficulty_entry_2` = 7749304;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41374 AND `difficulty_entry_2` = 7749305;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 48139 AND `difficulty_entry_2` = 7749307;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 48140 AND `difficulty_entry_2` = 7749308;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 48141 AND `difficulty_entry_2` = 7749309;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 48143 AND `difficulty_entry_2` = 7749310;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 39366 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Sun-Touched Servant, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49282 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Sun-Touched Servant, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 39369 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Sun-Touched Sprite, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 49283 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Sun-Touched Sprite, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 39370 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Sun-Touched Spriteling, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 39373 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Sun-Touched Speaker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49285 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Sun-Touched Speaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.97341859 WHERE `entry` = 39378 AND `DamageModifier` BETWEEN 5.5 - 0.005 AND 5.5 + 0.005; -- Rajh, normal
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 48815 AND `DamageModifier` BETWEEN 7 - 0.005 AND 7 + 0.005; -- Rajh, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.93360567 WHERE `entry` = 39425 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Temple Guardian Anhuur, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 49262 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Temple Guardian Anhuur, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.97341859 WHERE `entry` = 39428 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Earthrager Ptah, normal
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 48714 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Earthrager Ptah, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 39444 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Pit Viper, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48891 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Pit Viper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.93360567 WHERE `entry` = 39587 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Isiset, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 48710 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Isiset, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.277733177 WHERE `entry` = 39720 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Astral Rain, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 0.277733177 WHERE `entry` = 39721 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Celestial Call, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 0.277733177 WHERE `entry` = 39722 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Veil of Sky, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 1.97341859 WHERE `entry` = 39731 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Ammunae, normal
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 48715 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Ammunae, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.93360567 WHERE `entry` = 39732 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Setesh, normal
UPDATE `creature_template` SET `DamageModifier` = 2.32475495 WHERE `entry` = 48776 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Setesh, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.97341859 WHERE `entry` = 39788 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Anraphet, normal
UPDATE `creature_template` SET `DamageModifier` = 2.37296009 WHERE `entry` = 48902 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Anraphet, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.277733177 WHERE `entry` = 39795 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Celestial Familiar, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 39800 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Flame Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 48894 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Flame Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 39801 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Earth Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 48895 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Earth Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 39802 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Water Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 48892 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Water Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 39803 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Air Warden, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 48896 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Air Warden, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 39804 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Stone Trogg Pillager, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48900 AND `DamageModifier` BETWEEN 1.2 - 0.005 AND 1.2 + 0.005; -- Stone Trogg Pillager, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 40033 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Flux Animator, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49291 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Flux Animator, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3170799 WHERE `entry` = 40106 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Star Shard, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49292 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Star Shard, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 40170 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Spatial Anomaly, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49293 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Spatial Anomaly, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 40251 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Stone Trogg Brute, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 48899 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Stone Trogg Brute, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 40252 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Stone Trogg Rock Flinger, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48897 AND `DamageModifier` BETWEEN 1.2 - 0.005 AND 1.2 + 0.005; -- Stone Trogg Rock Flinger, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3170799 WHERE `entry` = 40311 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Dustbone Tormentor, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49295 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Dustbone Tormentor, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 40450 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Dustbone Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 49296 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Dustbone Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 40458 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Jeweled Scarab, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 49297 AND `DamageModifier` BETWEEN 1.2 - 0.005 AND 1.2 + 0.005; -- Jeweled Scarab, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 40585 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Spore, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 40620 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Bloodpetal Blossom, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48716 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Bloodpetal Blossom, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 40630 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Bloodpetal Sprout, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48717 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Bloodpetal Sprout, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 40668 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Living Vine, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49299 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Living Vine, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3170799 WHERE `entry` = 40715 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Lifewarden Nymph, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49300 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Lifewarden Nymph, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 40787 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Dustbone Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49301 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Dustbone Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 40808 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Dustbone Horror, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49302 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Dustbone Horror, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 41148 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Void Seeker, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48889 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Void Seeker, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 41208 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Void Sentinel, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 48888 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Void Sentinel, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 41212 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Void Wurm, every mode below Mythic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 41364 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Void Lord, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49303 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Void Lord, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 41371 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Void Seeker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49304 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Void Seeker, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.282482356 WHERE `entry` = 41374 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Void Wurm, normal
UPDATE `creature_template` SET `DamageModifier` = 0.339697719 WHERE `entry` = 49305 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Void Wurm, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 48139 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Temple Swiftstalker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49307 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Temple Swiftstalker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3170799 WHERE `entry` = 48140 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Temple Runecaster, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49308 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Temple Runecaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.34410012 WHERE `entry` = 48141 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Temple Shadowlancer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.61628389 WHERE `entry` = 49309 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Temple Shadowlancer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.3170799 WHERE `entry` = 48143 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Temple Fireshaper, normal
UPDATE `creature_template` SET `DamageModifier` = 1.58356237 WHERE `entry` = 49310 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Temple Fireshaper, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 30.9265995 WHERE `entry` = 39378 AND `HealthModifier` BETWEEN 45 - 0.005 AND 45 + 0.005; -- Rajh, normal
UPDATE `creature_template` SET `HealthModifier` = 34.9636993 WHERE `entry` = 48815 AND `HealthModifier` BETWEEN 52 - 0.005 AND 52 + 0.005; -- Rajh, heroic
UPDATE `creature_template` SET `HealthModifier` = 30.177 WHERE `entry` = 48714 AND `HealthModifier` BETWEEN 38 - 0.005 AND 38 + 0.005; -- Earthrager Ptah, heroic
UPDATE `creature_template` SET `HealthModifier` = 22.4766006 WHERE `entry` = 48710 AND `HealthModifier` BETWEEN 28 - 0.005 AND 28 + 0.005; -- Isiset, heroic
UPDATE `creature_template` SET `HealthModifier` = 31.7852001 WHERE `entry` = 48715 AND `HealthModifier` BETWEEN 40 - 0.005 AND 40 + 0.005; -- Ammunae, heroic
UPDATE `creature_template` SET `HealthModifier` = 27.3136997 WHERE `entry` = 39732 AND `HealthModifier` BETWEEN 35 - 0.005 AND 35 + 0.005; -- Setesh, normal
UPDATE `creature_template` SET `HealthModifier` = 30.8202991 WHERE `entry` = 48776 AND `HealthModifier` BETWEEN 40 - 0.005 AND 40 + 0.005; -- Setesh, heroic
