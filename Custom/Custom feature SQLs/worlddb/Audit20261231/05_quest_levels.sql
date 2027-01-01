-- DarkChaos: quests that opened far below the enemies they send you to (maps 751 and 753), and one lost creature.
--
-- 1. Ten quests at the Bulwark (Tirisfal side of the Western Plaguelands) opened at level 128, but their enemies are
--    level 148 and all other quests of that zone open at 146. They now open at 146 too, with the money of that level.
-- 2. "Paving the Way" and "Pressing Forward" (Alliance, before Grim Batol) opened at 168 against enemies of level 186.
--    The same two quests of the Horde open at 183, so these do now as well.
-- 3. The eleven items those quests give rise with them: item level 430 to 484 and 550 to 595, with the amounts of
--    the matching items from the neighbouring quests. No player owned one of them on 2026-12-31, only 16 bots did.
-- 4. Naxxramas level 160 (map 2921): one Stoneskin Gargoyle had lost its decimal point (-350999 instead of -3509.99)
--    and never appeared.
--
-- Run once on acore_world. Works from the next start. Undo: 05_quest_levels_revert.sql

-- 1 and 2: the quests
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 135450 WHERE `ID` = 26931; -- Foxes and Hounds
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 135450 WHERE `ID` = 26933; -- Foes Before Hoes
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 135450 WHERE `ID` = 26934; -- Latent Disease
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 67720 WHERE `ID` = 26936; -- Lower the Boom
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 135450 WHERE `ID` = 26978; -- Who Needs Cauldrons?
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 13540 WHERE `ID` = 27083; -- The Battle Resumes!
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 33860 WHERE `ID` = 226920; -- The Battle for Andorhal
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 101590 WHERE `ID` = 226930; -- After the Crusade
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 13540 WHERE `ID` = 226952; -- The Menders' Stead
UPDATE `quest_template` SET `MinLevel` = 146, `RewardMoney` = 67720 WHERE `ID` = 226979; -- Strange New Faces
UPDATE `quest_template` SET `MinLevel` = 183, `RewardMoney` = 94000 WHERE `ID` = 28107; -- Paving the Way
UPDATE `quest_template` SET `MinLevel` = 183, `RewardMoney` = 94000 WHERE `ID` = 28109; -- Pressing Forward

-- 3: their rewards
-- Vandis' Band
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 5, `stat_value2` = 194, `stat_type3` = 45, `stat_value3` = 159, `stat_type4` = 32, `stat_value4` = 172, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62160;
-- Bullmastiff Vest
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `armor` = 2749, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 38, `stat_value1` = 339, `stat_type2` = 7, `stat_value2` = 296, `stat_type3` = 3, `stat_value3` = 244, `stat_type4` = 31, `stat_value4` = 250, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62161;
-- Territorial Helm
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `armor` = 4094, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 45, `stat_value1` = 339, `stat_type2` = 7, `stat_value2` = 296, `stat_type3` = 5, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 250, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62162;
-- Fox Hunter's Rifle
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `dmg_min1` = 4754, `dmg_max1` = 6432, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 7, `stat_value1` = 194, `stat_type2` = 4, `stat_value2` = 221, `stat_type3` = 32, `stat_value3` = 159, `stat_type4` = 31, `stat_value4` = 117, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62163;
-- Glimmering Ring
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 3, `stat_value2` = 194, `stat_type3` = 38, `stat_value3` = 159, `stat_type4` = 32, `stat_value4` = 95, `stat_type5` = 44, `stat_value5` = 77
    WHERE `entry` = 62168;
-- Dithering Belt
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `armor` = 1238, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 5, `stat_value1` = 207, `stat_type2` = 45, `stat_value2` = 221, `stat_type3` = 32, `stat_value3` = 93, `stat_type4` = 36, `stat_value4` = 76, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62169;
-- Plague Cauldron Lid
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `armor` = 15599, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 5, `stat_value2` = 193, `stat_type3` = 45, `stat_value3` = 159, `stat_type4` = 36, `stat_value4` = 64, `stat_type5` = 32, `stat_value5` = 53
    WHERE `entry` = 62170;
-- Cloak of the Salted Earth
UPDATE `item_template` SET `ItemLevel` = 484, `RequiredLevel` = 148, `armor` = 1100, `BuyPrice` = 226643, `SellPrice` = 56661,
    `stat_type1` = 7, `stat_value1` = 221, `stat_type2` = 4, `stat_value2` = 193, `stat_type3` = 38, `stat_value3` = 159, `stat_type4` = 36, `stat_value4` = 126, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 62171;
-- Commander's Stompers
UPDATE `item_template` SET `ItemLevel` = 595, `RequiredLevel` = 183, `armor` = 5069,
    `stat_type1` = 4, `stat_value1` = 283, `stat_type2` = 7, `stat_value2` = 425, `stat_type3` = 13, `stat_value3` = 208, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 63766;
-- Gatesmashing Gauntlets
UPDATE `item_template` SET `ItemLevel` = 595, `RequiredLevel` = 183, `armor` = 3420,
    `stat_type1` = 3, `stat_value1` = 280, `stat_type2` = 7, `stat_value2` = 420, `stat_type3` = 31, `stat_value3` = 186, `stat_type4` = 36, `stat_value4` = 186, `stat_type5` = 0, `stat_value5` = 0
    WHERE `entry` = 63767;
-- Cloak of Grand Leadership
UPDATE `item_template` SET `ItemLevel` = 595, `RequiredLevel` = 183, `armor` = 1605,
    `stat_type1` = 5, `stat_value1` = 282, `stat_type2` = 7, `stat_value2` = 423, `stat_type3` = 32, `stat_value3` = 165, `stat_type4` = 36, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 246
    WHERE `entry` = 63768;

-- The clients have to ask for the changed items again.
UPDATE `version` SET `cache_id` = `cache_id` + 1;

-- 4: the lost gargoyle
UPDATE `creature` SET `position_y` = -3509.99 WHERE `guid` = 361103 AND `id` = 351059;
