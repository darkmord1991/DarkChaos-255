-- DarkChaos: flying licence for the Broken Isles (map 1220), beside the one for Pandaria (map 870). Re-runnable.
--
--   300615 Broken Isles Pathfinder - map 1220 (Broken Isles, 230-255), level 242, 6000g, quest 81335
--
-- Same design as Wisdom of the Four Winds (flight_license_870.sql, 300614): flying on the map needs it, and it adds 50%
-- to ground-mount, flying-mount and flight-form speed there (auras 130 / 209 / 210; the AuraScript keeps them to the
-- map). Every riding trainer teaches it, the breadcrumb quest sends players to the Flying Instructor at DC's own hub
-- (map 745), and one character learning it gives it to the whole account (dc_account_flight_license stores spell ids).
-- Level 242: the middle of the 230-255 band. Price: 5000g at 210, 6000g here.
-- Client rows: Custom/CSV DBC/Spell.csv (300615) and SkillLineAbility.csv (51832, skill 762 Riding).
-- Code: src/server/scripts/DC/Progression/dc_flight_license.cpp, LICENSES row for map 1220. Without that row flying on
-- map 1220 is open to everyone and the quest is not handed out.
-- Icon 515284 inv_hippogryph2azsuna (the hippogryphs of Azsuna; in patch-5 of both clients).

-- 1) Server spell row (spell_dbc overlay, same values as the Spell.csv row): passive, three self auras of 50%.
DELETE FROM `spell_dbc` WHERE `ID` = 300615;
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `CastingTimeIndex`, `ProcChance`, `DurationIndex`, `RangeIndex`,
    `EquippedItemClass`, `Effect_1`, `Effect_2`, `Effect_3`, `EffectDieSides_1`, `EffectDieSides_2`,
    `EffectDieSides_3`, `EffectBasePoints_1`, `EffectBasePoints_2`, `EffectBasePoints_3`, `ImplicitTargetA_1`,
    `ImplicitTargetA_2`, `ImplicitTargetA_3`, `EffectAura_1`, `EffectAura_2`, `EffectAura_3`, `SpellIconID`,
    `Name_Lang_enUS`, `Name_Lang_Mask`, `NameSubtext_Lang_enUS`, `NameSubtext_Lang_Mask`, `Description_Lang_enUS`,
    `Description_Lang_Mask`, `AuraDescription_Lang_Mask`, `EffectChainAmplitude_1`, `EffectChainAmplitude_2`,
    `EffectChainAmplitude_3`, `SchoolMask`) VALUES
(300615, 16777296, 1, 101, 21, 1, -1, 6, 6, 6, 1, 1, 1, 49, 49, 49, 1, 1, 1, 130, 209, 210, 515284,
    'Broken Isles Pathfinder', 16712190, 'Passive', 16712190,
    'Allows you to fly on the Broken Isles and increases your mounted and flight form speed there by 50%.',
    16712190, 16712188, 1, 1, 1, 1);

-- 2) The AuraScript that limits the speed auras to the licence's map.
DELETE FROM `spell_script_names` WHERE `spell_id` = 300615;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(300615, 'spell_dc_flight_license');

-- 3) Every riding trainer teaches it: any trainer that teaches a riding rank or Cold Weather Flying, as for
--    300610-300614. Expert Riding (225) required.
DELETE FROM `trainer_spell` WHERE `SpellId` = 300615;
INSERT INTO `trainer_spell` (`TrainerId`, `SpellId`, `MoneyCost`, `ReqSkillLine`, `ReqSkillRank`, `ReqAbility1`,
    `ReqAbility2`, `ReqAbility3`, `ReqLevel`, `VerifiedBuild`)
SELECT DISTINCT `TrainerId`, 300615, 60000000, 762, 225, 0, 0, 0, 242, 0 FROM `trainer_spell`
    WHERE `SpellId` IN (33388, 33389, 33391, 33392, 34090, 34091, 34092, 34093, 54197);

-- 4) Breadcrumb quest, put into the quest log by the script at level 242 (no quest starter).
--    No objectives: complete on accept, turned in at the Flying Instructor 95026 at DC's hub (map 745). That
--    hub is called Jade Forest, and so is a zone of Pandaria: the texts say "the Jade Forest outside Pandaria".
--    REPLACE keeps the file re-runnable without a DELETE on quest_template (codestyle rule).
REPLACE INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `RewardXPDifficulty`,
    `RewardMoney`, `Flags`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
    `QuestCompletionLog`) VALUES
(81335, 2, -1, 242, 5019, 2, 0, 0, 0, 'Wings over the Broken Isles',
    'Return to the Jade Forest outside Pandaria and speak with the Flying Instructor beside the mount vendors.',
    'You have walked the Broken Isles long enough to know their cliffs and their storms, $N. The Legion watches the sky there, and a rider who does not know the paths between its ships does not come back.$B$BThe Flying Instructor has gathered the reports of every scout who did come back, and teaches the safe ways through. You will find the instructor in the Jade Forest outside Pandaria, beside the mount vendors. Every other riding trainer teaches them as well. A Broken Isles Pathfinder may take to the air anywhere on the Isles, and every mount you ride there carries you half again as fast.',
    'Speak with the Flying Instructor beside the mount vendors, in the Jade Forest outside Pandaria.');

DELETE FROM `quest_offer_reward` WHERE `ID` = 81335;
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(81335, 'Azsuna, Val''sharah, the foot of Highmountain: you have seen them all from the ground, $c. Now look at my maps, and at the red marks above all. Those are the ships.$B$BWhat you learn here holds only over the Broken Isles. Once one of your characters has learned it, all characters of your account receive it when they first set foot there.');

DELETE FROM `creature_questender` WHERE `quest` = 81335;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(95026, 81335);

-- Turn-in marker on the Jade Forest world map (WorldMapArea 1101), as for 81330-81334.
DELETE FROM `quest_poi` WHERE `QuestID` = 81335;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(81335, 0, -1, 745, 1101, 0, 0, 1, 0);

DELETE FROM `quest_poi_points` WHERE `QuestID` = 81335;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(81335, 0, 0, 865, -2702, 0);
