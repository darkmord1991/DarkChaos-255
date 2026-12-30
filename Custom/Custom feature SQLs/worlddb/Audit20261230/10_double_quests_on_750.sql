-- Map 750: 14 quests were offered twice, in the old and in the Cataclysm version. The Cataclysm version stays (owner, 2026-12-30).
-- Run once on acore_world, then restart the server. Undo: 10_double_quests_on_750_revert.sql
-- Whoever has an old version in the log can still finish it: only the offers go, the turn-ins stay.

-- ---------------------------------------------------------------------------
-- 1. The offers of the old versions
-- ---------------------------------------------------------------------------
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3617106, 209533),  -- A Helping Hand, stays: 26453
  (3710305, 103783),  -- Are We There, Yeti?, stays: 28629
  (3710922, 105165),  -- Dousing the Flames of Protection, stays: 28126 (Wildheart Point)
  (3603894, 201033),  -- Elune's Tear, stays: 26475
  (3711554, 108466),  -- Feathers for Grazle, stays: 28396
  (3715395, 108467),  -- Feathers for Nafien, stays: 28395
  (3703847, 201020),  -- Orendil's Cure, stays: 26474
  (3603901, 201032),  -- Satyr Slaying!, stays: 26469
  (3715395, 108465),  -- Speak to Salfa, stays: 28521
  (3603920, 201031),  -- The Branch of Cenarius, stays: 26468
  (3603848, 209519),  -- The Lost Chalice, stays: 26455
  (3603901, 201021),  -- Vile Satyr! Dryads in Danger!, stays: 26467
  (3709298, 105128),  -- Words of the High Chief, stays: 28472
  (3710303, 105056)   -- Shy-Rotam, stays: 28742 (Jez Goodgrub)
);

-- ---------------------------------------------------------------------------
-- 2. Quests that waited for an old version now wait for the one that stays
-- ---------------------------------------------------------------------------
-- Are We There, Yeti? (the horns)
UPDATE `quest_template_addon` SET `PrevQuestID` = 28629 WHERE `ID` = 100977 AND `PrevQuestID` = 103783;
-- A Final Blow
UPDATE `quest_template_addon` SET `PrevQuestID` = 28126 WHERE `ID` = 105242 AND `PrevQuestID` = 105165;
-- The Ruins of Stardust
UPDATE `quest_template_addon` SET `PrevQuestID` = 26475 WHERE `ID` = 201034 AND `PrevQuestID` = 201033;
-- Past Endeavors: Shy-Rotam belongs to Jez Goodgrub now, so Storm Shadowhoof goes on after Brumeran
UPDATE `quest_template_addon` SET `PrevQuestID` = 105055 WHERE `ID` = 105057 AND `PrevQuestID` = 105056;

-- ---------------------------------------------------------------------------
-- 3. What only the old version had
-- ---------------------------------------------------------------------------
-- Emberwood Sap as a reward
UPDATE `quest_template` SET `RewardItem1` = 400000, `RewardAmount1` = 6 WHERE `ID` = 28629 AND `RewardItem1` = 0;
UPDATE `quest_template` SET `RewardItem1` = 400000, `RewardAmount1` = 4 WHERE `ID` = 28521 AND `RewardItem1` = 0;
-- Feathers for Nafien can be repeated, like Feathers for Grazle
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` | 1 WHERE `ID` = 28395;
-- the scenes of Pelturas Whitemoon and Relara after Orendil's Cure and Elune's Tear
UPDATE `smart_scripts` SET `event_param1` = 26474
WHERE `entryorguid` = 3603894 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 20 AND `event_param1` = 201020;
UPDATE `smart_scripts` SET `event_param1` = 26475
WHERE `entryorguid` = 3603894 AND `source_type` = 0 AND `id` = 2 AND `event_type` = 20 AND `event_param1` = 201033;
