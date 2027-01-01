-- Map 750: six more quests were offered twice by the same giver, in the old and in the Cataclysm version. The Cataclysm version stays,
-- as decided for the first 14 (owner, 2026-12-30, file Audit20261230/10_double_quests_on_750.sql).
-- Run once on acore_world, then restart the server. Undo: 03_old_quest_versions_750_revert.sql
-- Whoever has an old version in the log can still finish it: only the offers go, the turn-ins stay.

-- ---------------------------------------------------------------------------
-- 1. The offers of the old versions
-- ---------------------------------------------------------------------------
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3617303, 209516),  -- Destroy the Legion (Vindicator Vedaar), stays: 26444
  (3617355, 209534),  -- Destroy the Legion (Valusha), stays: 26448
  (3617291, 209517),  -- A Shameful Waste, stays: 26454 (after A Helping Hand, 26453)
  (3617287, 209518),  -- Agents of Destruction, stays: 26457
  (3711556, 108464),  -- Winterfall Activity, stays: 28522
  (3715395, 108461)   -- Deadwood of the North, stays: 28338
);

-- ---------------------------------------------------------------------------
-- 2. The repeatable quest that waited for an old version now waits for the one that stays
-- ---------------------------------------------------------------------------
-- Beads for Salfa
UPDATE `quest_template_addon` SET `PrevQuestID` = 28522 WHERE `ID` = 108469 AND `PrevQuestID` = 108464;

-- ---------------------------------------------------------------------------
-- 3. What only the old version had
-- ---------------------------------------------------------------------------
-- Emberwood Sap as a reward of Winterfall Activity
UPDATE `quest_template` SET `RewardItem1` = 400000, `RewardAmount1` = 4 WHERE `ID` = 28522 AND `RewardItem1` = 0;
