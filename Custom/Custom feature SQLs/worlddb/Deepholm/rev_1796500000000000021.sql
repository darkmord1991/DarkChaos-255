-- DarkChaos: Deepholm (map 646) and The Stonecore in the 120-130 band - quest levels
--
-- Scope: the 126 quests of zone 4922 Deepholm, the two of 5088 The Stonecore (28824 Wayward Child, 28866 Into the
-- Stonecore) and the two "That's No Pyramid!" breadcrumbs 28292 / 28293, which sort under the capitals but are
-- handed out in Deepholm. Checked 2026-12-06: every creature and gameobject that starts or ends one of these quests
-- spawns on map 646 (one ender, Earthwarden Yrsa, inside The Stonecore), so no quest here is shared with a zone
-- outside the band.
--
--   QuestLevel = -1: XP and the log colour follow the player's level, the convention of map 750's 234_ and of
--                    BlackfathomAshenvale. QuestXP.dbc covers every level up to 255.
--   MinLevel   = 118 + 2 * (clamp(stock MinLevel, 81, 84) - 81)    81 -> 118, 82 -> 120, 83 -> 122, 84 -> 124
--                The zone opens two levels below its lowest mobs (120), as it did at 81 against level-82 mobs.
-- Money is left alone: RewardMoneyDifficulty is 0 on all of them, so the fixed RewardMoney pays out (6-10 g
-- on average, map 750's Hyjal pays 9.2 g in the same band). Reward items are re-levelled by rev ...023.
--
-- Snapshot on the first run only; the values are computed from it, so a re-run changes nothing.
-- Revert: band120_revert_1796500000000000029.sql. Apply to acore_world, then restart the worldserver.

CREATE TABLE IF NOT EXISTS `dc_band120_quest` (
    `quest` INT UNSIGNED NOT NULL,
    `QuestLevel0` SMALLINT NOT NULL,
    `MinLevel0` SMALLINT NOT NULL,
    `captured_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (`quest`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- snapshot, first run only (the DELETE removes nothing; it satisfies the INSERT-after-DELETE style rule)
DELETE FROM `dc_band120_quest` WHERE `quest` = 0;
INSERT IGNORE INTO `dc_band120_quest` (`quest`, `QuestLevel0`, `MinLevel0`)
SELECT `q`.`ID`, `q`.`QuestLevel`, `q`.`MinLevel`
FROM `quest_template` AS `q`
WHERE `q`.`QuestSortID` IN (4922, 5088)
   OR `q`.`ID` IN (28292, 28293);

UPDATE `quest_template` AS `q`
JOIN `dc_band120_quest` AS `s` ON `s`.`quest` = `q`.`ID`
SET `q`.`QuestLevel` = -1,
    `q`.`MinLevel` = 118 + 2 * (LEAST(GREATEST(`s`.`MinLevel0`, 81), 84) - 81)
WHERE `s`.`MinLevel0` >= 80;

-- Verify after apply (expect 130 quests: 118 x 109, 120 x 4, 122 x 14, 124 x 3, all QuestLevel -1):
--   SELECT q.MinLevel, q.QuestLevel, COUNT(*) FROM quest_template q JOIN dc_band120_quest s ON s.quest = q.ID
--   GROUP BY q.MinLevel, q.QuestLevel ORDER BY 1;
