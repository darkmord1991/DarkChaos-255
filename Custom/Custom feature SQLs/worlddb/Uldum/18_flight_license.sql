-- DarkChaos: flying licence for Uldum (map 752), the third map licence after 750 and 751. Uldum step 6.
-- Re-runnable. Owner's decision 2026-12-12: licence at level 165, the middle of Uldum's 160-170 band.
--
--   300612 Sandstorm Weather Flying - map 752 (Uldum, 160-170), level 165, 3000g, quest 81332
--
-- Same design as Scorched / Plague Weather Flying (worlddb/Plaguelands/rev_1795384367146705800.sql and the
-- renames in worlddb/rev_1795453920411966400.sql): flying on the map needs the spell, which adds 50% to
-- ground-mount, flying-mount and flight-form speed there (auras 130 / 209 / 210; the AuraScript keeps them to the
-- map). Every riding trainer teaches it, the breadcrumb quest sends players to the Flying Instructor in the
-- Jade Forest, and one character learning it gives it to the whole account (dc_account_flight_license, no
-- change needed there: it stores spell ids).
-- Client rows: Custom/CSV DBC/Spell.csv (300612) and SkillLineAbility.csv (51829, skill 762 Riding).
-- Code: src/server/scripts/DC/Progression/dc_flight_license.cpp, LICENSES row for map 752. Until the worldserver
-- is rebuilt with that row, flying on map 752 stays open to everyone (no licence row = no gate) and the quest
-- is not handed out; this SQL changes nothing that a player could notice before then except the trainer entry.
-- Icon 3440 Ability_Mount_Drake_Bronze (stock 3.3.5 icon).

-- 1) Server spell row (spell_dbc overlay, same values as the Spell.csv row): passive, three self auras of 50%.
DELETE FROM `spell_dbc` WHERE `ID` = 300612;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `ProcChance`, `DurationIndex`, `RangeIndex`,
    `EquippedItemClass`, `Effect_1`, `Effect_2`, `Effect_3`, `EffectDieSides_1`, `EffectDieSides_2`,
    `EffectDieSides_3`, `EffectBasePoints_1`, `EffectBasePoints_2`, `EffectBasePoints_3`, `ImplicitTargetA_1`,
    `ImplicitTargetA_2`, `ImplicitTargetA_3`, `EffectAura_1`, `EffectAura_2`, `EffectAura_3`, `SpellIconID`,
    `Name_Lang_enUS`, `Name_Lang_Mask`, `NameSubtext_Lang_enUS`, `NameSubtext_Lang_Mask`, `Description_Lang_enUS`,
    `Description_Lang_Mask`, `AuraDescription_Lang_Mask`, `EffectChainAmplitude_1`, `EffectChainAmplitude_2`,
    `EffectChainAmplitude_3`, `SchoolMask`) VALUES
(300612, 16777296, 1, 101, 21, 1, -1, 6, 6, 6, 1, 1, 1, 49, 49, 49, 1, 1, 1, 130, 209, 210, 3440,
    'Sandstorm Weather Flying', 16712190, 'Passive', 16712190,
    'Allows you to fly in Uldum and increases your mounted and flight form speed there by 50%.',
    16712190, 16712188, 1, 1, 1, 1);

-- 2) The AuraScript that limits the speed auras to the licence's map.
DELETE FROM `spell_script_names` WHERE `spell_id` = 300612;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(300612, 'spell_dc_flight_license');

-- 3) Every riding trainer teaches it: any trainer that teaches a riding rank or Cold Weather Flying, as for
--    300610/300611. Expert Riding (225) required. 3000g (750: 1000g at 120, 751: 2000g at 150).
DELETE FROM `trainer_spell` WHERE `SpellId` = 300612;
INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`,
    `ReqAbility2`, `ReqAbility3`, `ReqLevel`, `VerifiedBuild`)
SELECT DISTINCT `TrainerId`, 300612, 30000000, 762, 225, 0, 0, 0, 165, 0 FROM `trainer_spell`
    WHERE `SpellId` IN (33388, 33389, 33391, 33392, 34090, 34091, 34092, 34093, 54197);

-- 4) Breadcrumb quest, put into the quest log by the script at level 165 (no quest starter).
--    No objectives: complete on accept, turned in at the Flying Instructor 95026 in the Jade Forest (map 745).
--    REPLACE keeps the file re-runnable without a DELETE on quest_template (codestyle rule).
REPLACE INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardXPDifficulty`,
    `RewardMoney`, `Flags`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
    `QuestCompletionLog`) VALUES
(81332, 2, -1, 165, 5019, 2, 0, 0, 0, 'Wings over Uldum',
    'Speak with the Flying Instructor beside the mount vendors in the Jade Forest.',
    'The desert has weighed you and found you worthy, $N. The skies over Uldum, from the Vir''naal to the Ruins of Ammon, are open only to riders who have mastered Sandstorm Weather Flying.$B$BThe Flying Instructor beside the mount vendors in the Jade Forest teaches it, and so does every other riding trainer. With it you may take to the air over the desert, and every mount you ride there carries you half again as fast.',
    'Speak with the Flying Instructor in the Jade Forest.');

DELETE FROM `quest_offer_reward` WHERE `ID` = 81332;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(81332, 'The winds over Uldum have thrown better fliers than you into the sand, $c. Train with me and you will ride them instead.$B$BMind you, it holds only over those lands. Once one of your characters has learned it, all characters of your account receive it when they first set foot there.');

DELETE FROM `creature_questender` WHERE `quest` = 81332;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(95026, 81332);

-- Turn-in marker on the Jade Forest world map (WorldMapArea 1101), as for 81330/81331.
DELETE FROM `quest_poi` WHERE `QuestID` = 81332;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(81332, 0, -1, 745, 1101, 0, 0, 1, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 81332;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(81332, 0, 0, 865, -2702, 0);

-- Report
SELECT 'licence spell rows 300610-300612 in spell_dbc (want 3)' AS `check`, COUNT(*) AS `result`
    FROM `spell_dbc` WHERE `ID` IN (300610, 300611, 300612)
UNION ALL SELECT 'trainers teaching 300612 = trainers teaching 300611 (want 0 difference)',
    (SELECT COUNT(*) FROM `trainer_spell` WHERE `SpellId` = 300611)
    - (SELECT COUNT(*) FROM `trainer_spell` WHERE `SpellId` = 300612)
UNION ALL SELECT 'quest 81332 with its turn-in (want 1)', COUNT(*)
    FROM `quest_template` `q` JOIN `creature_questender` `e` ON `e`.`quest` = `q`.`ID`
    WHERE `q`.`ID` = 81332 AND `e`.`id` = 95026
UNION ALL SELECT 'Flying Instructor 95026 spawned on map 745 (want 1)', COUNT(*)
    FROM `creature` WHERE `id` = 95026 AND `map` = 745;
