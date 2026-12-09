-- Path of Chaos: the prestige talent feats move into the book (DC-Progression phase 2).
--
-- A task can now add prestige talent points to the account (reward_talent_points), counted when it
-- completes, not when it is claimed. The 33 achievements of dc_prestige_talent_challenges become Path
-- tasks with the same points (42 in all): the two the book already had, Hardcore Legend (321) and
-- Iron Legend (323), keep their Shop Points and add their talent points; the other 31 form the new
-- Feats category (10) as tasks 1001-1031. Those pay no Shop Points, so they have nothing to collect
-- and the server marks them collected as they complete.
--
-- dc_prestige_talent_challenges is left as it is: the server reads it only while the book carries no
-- talent points, which keeps a server started before this file the same as before.
-- Safe to apply more than once. Apply it together with the matching worldserver build: an older build
-- would list the 31 Feats tasks as tasks that pay nothing, beside the old Feats page.

SET @stmt := IF(EXISTS(SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_path_tasks' AND `COLUMN_NAME` = 'reward_talent_points'), 'DO 0', 'ALTER TABLE `dc_path_tasks` ADD COLUMN `reward_talent_points` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT ''Prestige talent points added to the account when the task completes'' AFTER `reward_collection_entry`');
PREPARE stmt FROM @stmt;
EXECUTE stmt;
DEALLOCATE PREPARE stmt;

DELETE FROM `dc_path_categories` WHERE `id` = 10;
INSERT INTO `dc_path_categories` (`id`, `sort_order`, `name`, `description`, `icon`, `enabled`) VALUES
(10, 35, 'Feats', 'Achievements that add prestige talent points to your account.', 'Achievement_Quests_Completed_08', 1);

DELETE FROM `dc_path_tasks` WHERE `id` BETWEEN 1001 AND 1031;
INSERT INTO `dc_path_tasks` (`id`, `category_id`, `sort_order`, `name`, `description`, `icon`, `objective_type`, `objective_filter`, `objective_target`, `prev_task_id`, `reward_points`, `reward_item_id`, `reward_item_count`, `reward_collection_type`, `reward_collection_entry`, `reward_talent_points`, `enabled`) VALUES
(1001, 10, 1001, 'Level 150', 'Reach level 150.', 'Achievement_Level_80', 17, 10701, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1002, 10, 1002, 'Level 200', 'Reach level 200.', 'Achievement_Level_80', 17, 10702, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1003, 10, 1003, 'Level 255', 'Reach the maximum level of 255.', 'Achievement_Level_80', 17, 10703, 1, 0, 0, 0, 0, 0, 0, 2, 1),
(1004, 10, 1004, 'Mythic Initiate', 'Complete your first Mythic+2 dungeon.', 'INV_Misc_Key_13', 17, 60001, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1005, 10, 1005, 'Flawless Victory', 'Complete a Mythic+5 dungeon with 0 deaths.', 'INV_Misc_Key_14', 17, 60005, 1, 0, 0, 0, 0, 0, 0, 2, 1),
(1006, 10, 1006, 'Deathless Ascent', 'Complete a Mythic+10 dungeon with 0 deaths.', 'INV_Misc_Key_03', 17, 60006, 1, 0, 0, 0, 0, 0, 0, 3, 1),
(1007, 10, 1007, 'Onyxia''s Lair (10 player)', 'Defeat Onyxia in 10-player mode.', 'Achievement_Boss_Onyxia', 17, 4396, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1008, 10, 1008, 'Onyxia''s Lair (25 player)', 'Defeat Onyxia in 25-player mode.', 'Achievement_Boss_Onyxia', 17, 4397, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1009, 10, 1009, 'The Fall of Naxxramas (10 player)', 'Defeat every boss in Naxxramas in 10-player mode.', 'Achievement_Dungeon_Naxxramas_Normal', 17, 576, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1010, 10, 1010, 'The Fall of Naxxramas (25 player)', 'Defeat every boss in Naxxramas in 25-player mode.', 'Achievement_Dungeon_Naxxramas_10man', 17, 577, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1011, 10, 1011, 'Besting the Black Dragonflight (10 player)', 'Defeat Sartharion the Onyx Guardian in 10-player mode.', 'Achievement_Dungeon_CoABlackDragonflight', 17, 1876, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1012, 10, 1012, 'Besting the Black Dragonflight (25 player)', 'Defeat Sartharion the Onyx Guardian in 25-player mode.', 'Achievement_Dungeon_CoABlackDragonflight_10man', 17, 625, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1013, 10, 1013, 'The Spellweaver''s Downfall (10 player)', 'Defeat Malygos in 10-player mode.', 'Achievement_Dungeon_NexusRaid', 17, 622, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1014, 10, 1014, 'The Spellweaver''s Downfall (25 player)', 'Defeat Malygos in 25-player mode.', 'Achievement_Dungeon_NexusRaid_10man', 17, 623, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1015, 10, 1015, 'The Secrets of Ulduar (10 player)', 'Defeat every boss in Ulduar in 10-player mode.', 'Achievement_Dungeon_UlduarRaid_Misc_01', 17, 2894, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1016, 10, 1016, 'The Secrets of Ulduar (25 player)', 'Defeat every boss in Ulduar in 25-player mode.', 'Achievement_Dungeon_UlduarRaid_Misc_01', 17, 2895, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1017, 10, 1017, 'Call of the Crusade (10 player)', 'Defeat every boss in the Trial of the Crusader in 10-player mode.', 'Achievement_Reputation_ArgentChampion', 17, 3917, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1018, 10, 1018, 'Call of the Crusade (25 player)', 'Defeat every boss in the Trial of the Crusader in 25-player mode.', 'Achievement_Reputation_ArgentChampion', 17, 3916, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1019, 10, 1019, 'The Frozen Throne (10 player)', 'Defeat the Lich King in Icecrown Citadel in 10-player mode.', 'achievement_dungeon_frozenthrone', 17, 4530, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1020, 10, 1020, 'The Frozen Throne (25 player)', 'Defeat the Lich King in Icecrown Citadel in 25-player mode.', 'achievement_dungeon_frozenthrone', 17, 4597, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1021, 10, 1021, 'The Twilight Destroyer (10 player)', 'Defeat Halion in The Ruby Sanctum in 10-player mode.', 'Spell_Shadow_Twilight', 17, 4817, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1022, 10, 1022, 'The Twilight Destroyer (25 player)', 'Defeat Halion in The Ruby Sanctum in 25-player mode.', 'Spell_Shadow_Twilight', 17, 4815, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1023, 10, 1023, 'Custom Dungeon Master', 'Complete all custom dungeons.', 'INV_Misc_Head_Dragon_01', 17, 10101, 1, 0, 0, 0, 0, 0, 0, 2, 1),
(1024, 10, 1024, 'Custom Quest Master', 'Complete all custom quests.', 'Achievement_Quests_Completed_06', 17, 10802, 1, 0, 0, 0, 0, 0, 0, 2, 1),
(1025, 10, 1025, 'Azshara Crater Quests', 'Complete all quests in Azshara Crater.', 'Achievement_Zone_Azshara_01', 17, 10002, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1026, 10, 1026, 'Hyjal Quests', 'Complete all quests in Hyjal.', 'Achievement_Zone_Winterspring', 17, 10004, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1027, 10, 1027, 'Hinterlands Hero', 'Win 100 Hinterlands BG matches.', 'Achievement_Arena_2v2_7', 17, 10202, 1, 0, 0, 0, 0, 0, 0, 2, 1),
(1028, 10, 1028, 'Flag Master', 'Capture 100 flags in Hinterlands BG.', 'INV_BannerPVP_01', 17, 10204, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1029, 10, 1029, 'Mount Master', 'Obtain 100 mounts.', 'Ability_Mount_RidingHorse', 17, 10401, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1030, 10, 1030, 'Pet Master', 'Obtain 100 companion pets.', 'INV_Box_PetCarrier_01', 17, 10403, 1, 0, 0, 0, 0, 0, 0, 1, 1),
(1031, 10, 1031, 'The Titled', 'Earn 50 titles.', 'INV_Scroll_05', 17, 10405, 1, 0, 0, 0, 0, 0, 0, 1, 1);

UPDATE `dc_path_tasks` SET `reward_talent_points` = 2 WHERE `id` = 321;
UPDATE `dc_path_tasks` SET `reward_talent_points` = 2 WHERE `id` = 323;
