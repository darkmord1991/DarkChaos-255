-- Map 750, Ashenvale: quests that could not be started because their givers or their pieces were missing.
-- Found by the check of 2026-12-30. Level, money and Emberwood Sap like the other quests of the zone.
-- Run once on acore_world, then restart the server. Undo: 15_ashenvale_quest_givers_750_revert.sql
--
-- Horde: Kadrak, Krokk and Stikwad stand in their places; Blood of the Weak, Pierce Their Heart!, Mission Improbable,
--   Making Stumps, Wet Work, As Good as it Gets, Security!, Bad News Bear-er, Demon Duty, Thunder Peak, Vortex,
--   Thinning the... Herd?, Simmer Down Now.
-- Alliance: Explosives Shredding, Corrupting Influence?, Worgen Wisdom, A Trip to the Moonwell, He Who Would Be Forgiven,
--   All's Well, Recover the Fallen, In a Bind, King of the Foulweald, A New Adornment, True Power of the Rod.
-- Chief Murgut and his furbolgs now come with the level of the zone, for both sides.
-- Simpler than in Cataclysm: Krokk waits at the brazier, the oaks and the kegs are clicked, no rides.

-- ---------------------------------------------------------------------------
-- Horde: Splintertree Post, Warsong Lumber Camp, Silverwind Refuge
-- ---------------------------------------------------------------------------
-- 13803 Blood of the Weak
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 41850, `RewardItem1` = 400000, `RewardAmount1` = 3, `RequiredItemId1` = 45678, `RequiredItemCount1` = 1 WHERE `ID` = 13803;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 13803;
-- 13805 Pierce Their Heart!
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 83700, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 13805;
-- 13808 Mission Improbable
DELETE FROM `quest_template` WHERE `ID` = 13808;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
  `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`,
  `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`,
  `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`,
  `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
  `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`,
  `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`,
  `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`,
  `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`,
  `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
  `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`,
  `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
  `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`,
  `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`,
  `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(13808, 2, -1, 85, 331, 0, 0, 0, 0, 0, 0, 13815, 3, 41850, 0, 0, 0, 0, 0, 45710, 8, 0, 400000, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1085, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'Mission Improbable', 'Take the Secret Signal Powder to Krokk. He waits at the Smoldering Brazier across from Satyrnaar.', 'I have a special mission that requires a well equipped, competent $c. As I have no one else to spare, I suppose I''ll have to settle for you...$b$bThe enemy has assaulted Warsong Lumber Camp and cut it off from the rest of our forces. An important blood elf diplomat en route to Orgrimmar is trapped there.$b$bShe must be liberated.$b$bTake the road northeast and pour this powder into the smoldering brazier to summon our operative there. Do whatever he might require of you.$b$bDismissed!', '', 'Speak with Krokk at the Smoldering Brazier across from Satyrnaar.', 0, 0, 0, 0, 0, 0, 0, 0, 45710, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, '', '', '', '', 0);
DELETE FROM `quest_template_addon` WHERE `ID` = 13808;
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`,
  `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`,
  `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`,
  `ProvidedItemCount`, `SpecialFlags`) VALUES
(13808, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0);
-- 13815 Making Stumps
DELETE FROM `quest_template` WHERE `ID` = 13815;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
  `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`,
  `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`,
  `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`,
  `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
  `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`,
  `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`,
  `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`,
  `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`,
  `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
  `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`,
  `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
  `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`,
  `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`,
  `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(13815, 2, -1, 85, 331, 0, 0, 0, 0, 0, 0, 0, 5, 83700, 0, 0, 0, 0, 0, 0, 0, 0, 400000, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1085, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'Making Stumps', 'Krokk wants you to cut down 6 Ashenvale Oaks in the Warsong Lumber Camp.', 'As you''ve been told by now, we are to escort a diplomat from within the besieged lumber camp to safety.$b$bAs it stands, that''s simply impossible. The elves have a thousand arrows trained on the camp''s exits.$b$bFirst we must create a diversion - something that will take their eyes off of the camp for a time.$b$bMy idea is simple. Take this axe and cut down the trees they''ve been nurturing in the region.$b$bWhen you''re through, use the signal powder here to speak with me again.', '', 'Report to Krokk at the Smoldering Brazier.', -3734138, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Ashenvale Oaks chopped down', '', '', '', 0);
DELETE FROM `quest_template_addon` WHERE `ID` = 13815;
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`,
  `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`,
  `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`,
  `ProvidedItemCount`, `SpecialFlags`) VALUES
(13815, 0, 0, 0, 13808, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
-- 13865 Wet Work
DELETE FROM `quest_template` WHERE `ID` = 13865;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
  `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`,
  `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`,
  `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`,
  `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
  `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`,
  `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`,
  `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`,
  `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`,
  `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
  `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`,
  `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
  `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`,
  `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`,
  `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(13865, 2, -1, 85, 331, 0, 0, 0, 0, 0, 0, 0, 5, 83700, 0, 0, 0, 0, 0, 0, 8, 0, 400000, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1085, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'Wet Work', 'Krokk wants you to kill Dorinar, Arminon, Endolar, and 12 Ashenvale Scouts.', 'Listen carefully, $c.$b$bThere are three leaders in this region who are commanding the elves, keeping their focus directed on the lumber camp. Slaying them will certainly cause panic and disarray, hopefully enough for us to successfully complete our mission.$b$bWhile you''re at it, bringing down their scouts can only aid our cause.', '', 'Report to Krokk at the Smoldering Brazier.', 3634208, 3634294, 3634204, 3634177, 1, 1, 1, 12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 'Protector Endolar slain', 'Protector Dorinar slain', 'Protector Arminon slain', 'Ashenvale Scouts defeated', 0);
DELETE FROM `quest_template_addon` WHERE `ID` = 13865;
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`,
  `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`,
  `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`,
  `ProvidedItemCount`, `SpecialFlags`) VALUES
(13865, 0, 0, 0, 13808, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
-- 13870 As Good as it Gets
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 20920, `RewardNextQuest` = 13871 WHERE `ID` = 13870;
-- 13871 Security!
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 83700, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 13871;
UPDATE `creature_template` SET `npcflag` = 2 WHERE `entry` = 3617304;
-- 13848 Bad News Bear-er
UPDATE `quest_template` SET `AllowableRaces` = 1237320626, `RewardMoneyDifficulty` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3, `RequiredItemId1` = 46091, `RequiredItemCount1` = 1 WHERE `ID` = 13848;
-- 13806 Demon Duty
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 83700, `RewardItem1` = 400000, `RewardAmount1` = 3, `RequiredNpcOrGo1` = -3794464 WHERE `ID` = 13806;
-- the Ritual Gems answered only to the Alliance quest
UPDATE `gameobject_template` SET `Data1` = 0 WHERE `entry` = 3794464;
-- 13879 Thunder Peak
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 8370 WHERE `ID` = 13879;
-- 13888 Vortex
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 104620, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3, `RequiredNpcOrGo1` = 3634333 WHERE `ID` = 13888;
-- 13967 Thinning the... Herd?
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 1237320626, `RewardMoney` = 83700, `RewardItem1` = 400000, `RewardAmount1` = 3, `RewardNextQuest` = 0 WHERE `ID` = 13967;
-- 200025 Simmer Down Now
DELETE FROM `quest_template` WHERE `ID` = 200025;
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`,
  `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`,
  `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`,
  `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`,
  `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`,
  `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`,
  `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`,
  `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`,
  `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`,
  `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`,
  `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`,
  `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`,
  `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`,
  `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`,
  `RewardFactionFlags`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`,
  `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`,
  `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`,
  `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`,
  `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`,
  `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `ObjectiveText1`, `ObjectiveText2`,
  `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(200025, 2, -1, 85, 331, 0, 0, 0, 0, 0, 0, 0, 5, 83700, 0, 0, 0, 0, 0, 0, 8, 0, 400000, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1085, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1237320626, 'Simmer Down Now', 'Captain Tarkan at Silverwind Refuge wants you to defeat Tideress and 12 Befouled Water Elementals at Mystral Lake.', 'You should''ve seen it, $c!$b$bThe elves thought Silverwind to be impenetrable. With its heavy defenses and their army of water elementals, they were almost right.$b$bAlmost.$b$bOne of our mages was able to summon a twisted elemental designed to send the others into a chaotic rage.$b$bAhh, the looks on their faces!$b$b<Tarkan laughs.>$b$bUnfortunately, the mage who summoned it fell in battle. Now I need someone to bring down our creation.', '', '', 3603917, 3612759, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '', '', '', '', 0);

-- ---------------------------------------------------------------------------
-- Alliance: Astranaar, Raynewood Retreat, Bolyun, Krolg
-- ---------------------------------------------------------------------------
-- 13698 Explosives Shredding
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 104620, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3, `RequiredNpcOrGo2` = 0, `RequiredNpcOrGoCount2` = 0, `ObjectiveText2` = '', `LogDescription` = 'Sentinel Luciel Starwhisper wants you to destroy 8 Kegs of Explosives.' WHERE `ID` = 13698;
UPDATE `quest_template_addon` SET `PrevQuestID` = 0 WHERE `ID` = 13698;
UPDATE `gameobject_template` SET `Data0` = 93, `Data1` = 13698, `Data3` = 0, `Data5` = 1 WHERE `entry` = 3794482;
-- 13868 Corrupting Influence?
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 83700, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 13868;
-- 13872 Worgen Wisdom
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 8370, `RewardNextQuest` = 0 WHERE `ID` = 13872;
-- 13919 A Trip to the Moonwell
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 41850, `RewardItem1` = 400000, `RewardAmount1` = 3, `AreaDescription` = 'Elune''s Tear cleansed in the Moonwell of Purity' WHERE `ID` = 13919;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 13919;
-- 13921 He Who Would Be Forgiven
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 20920 WHERE `ID` = 13921;
-- 13924 All's Well
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 104620, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 13924;
UPDATE `quest_template_addon` SET `PrevQuestID` = 13922 WHERE `ID` = 13924;
-- 13928 Recover the Fallen
UPDATE `quest_template` SET `AllowableRaces` = 908069965, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 13928;
-- 13982 In a Bind
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 83700, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 13982;
-- 13989 King of the Foulweald
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 104620, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3, `RequiredNpcOrGo1` = 3612918, `LogDescription` = 'Place the Bloodtooth Banner on the Foulweald Totem Mound: walk up to the mound with it. Defeat Chief Murgut when he comes.' WHERE `ID` = 13989;
-- 26481 A New Adornment
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 83700, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 26481;
-- 26482 True Power of the Rod
UPDATE `quest_template` SET `QuestLevel` = -1, `MinLevel` = 85, `AllowableRaces` = 908069965, `RewardMoney` = 125550, `RewardChoiceItemID1` = 0, `RewardChoiceItemQuantity1` = 0, `RewardChoiceItemID2` = 0, `RewardChoiceItemQuantity2` = 0, `RewardChoiceItemID3` = 0, `RewardChoiceItemQuantity3` = 0, `RewardItem1` = 400000, `RewardAmount1` = 3 WHERE `ID` = 26482;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 26482;
-- Horde version of the chief: he and his furbolgs came with level 25
UPDATE `quest_template` SET `StartItem` = 46777, `RequiredItemId1` = 0, `RequiredItemCount1` = 0, `RequiredItemId2` = 0, `RequiredItemCount2` = 0, `RequiredNpcOrGo1` = 3612918, `RequiredNpcOrGoCount1` = 1, `LogDescription` = 'Place the banner on the Foulweald Totem Mound: walk up to the mound with it. Defeat Chief Murgut when he comes, then return to Karang Amakkar.' WHERE `ID` = 206621;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3633847;
-- Ota Wen: his option was hidden (type 0)
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` = 10537 AND `OptionID` = 0;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 3634618;
-- the fallen sisters: lying pose instead of the feign death aura (its dead flag blocks the click); nine of them stood upright
UPDATE `creature_template_addon` SET `bytes1` = 7, `auras` = '82781' WHERE `entry` = 3634426;
UPDATE `creature_template` SET `unit_flags2` = 2048 WHERE `entry` = 3634426;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16462996;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463000;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463001;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463002;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463005;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463006;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463007;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463008;
UPDATE `creature_addon` SET `bytes1` = 7 WHERE `guid` = 16463009;
UPDATE `creature_template` SET `npcflag` = 16777216, `AIName` = 'SmartAI' WHERE `entry` = 3634426;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16462995;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16462996;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16462997;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16462998;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16462999;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463000;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463001;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463002;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463003;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463004;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463005;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463006;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463007;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463008;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463009;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463010;
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` = 16463011;

-- ---------------------------------------------------------------------------
-- Characters
-- ---------------------------------------------------------------------------
DELETE FROM `creature_template` WHERE `entry` IN (
  3612918, 3613919, 3613989, 3633837, 3633889, 3634206, 3634512, 3634602);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`,
  `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`,
  `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`,
  `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`,
  `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`,
  `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`,
  `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`,
  `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(3633837, 0, 0, 0, 0, 0, 'Kadrak', '', '', 0, 98, 98, 2, 125, 3, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.01052, 2000, 2000, 1.0, 1.0, 2, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.88688, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3633889, 0, 0, 0, 0, 0, 'Krokk', '', '', 0, 98, 98, 2, 125, 3, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.01052, 2000, 2000, 1.0, 1.0, 2, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.88688, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3634512, 0, 0, 0, 0, 0, 'Stikwad', 'Earthen Ring', '', 0, 98, 98, 2, 125, 3, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 2.02907, 2000, 2000, 1.0, 1.0, 1, 512, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1.0, 1.88688, 1.0, 1.0, 1.0, 0, 0, 1, 0, 2, '', NULL),
(3634206, 0, 0, 0, 0, 0, 'Kaldorei Assassin', '', '', 0, 92, 92, 2, 124, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.53393, 2000, 2000, 1.0, 1.0, 2, 0, 2048, 0, 0, 7, 0, 3634206, 0, 0, 0, 0, 20000, 36000, 'SmartAI', 0, 1.0, 4.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', NULL),
(3634602, 0, 0, 0, 0, 0, 'Kaliva', 'Mistress of Chains', '', 0, 97, 97, 2, 90, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.53393, 2000, 2000, 1.0, 1.0, 2, 0, 2048, 0, 0, 3, 0, 3634602, 0, 0, 0, 0, 30000, 52000, 'SmartAI', 0, 1.0, 5.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', NULL),
(3612918, 0, 0, 0, 0, 0, 'Chief Murgut', '', NULL, 0, 98, 98, 2, 82, 0, 0.66667, 0.99206, 1.0, 1.0, 18.0, 0, 0, 1.45436, 2000, 2000, 1.0, 1.0, 2, 0, 2048, 0, 0, 7, 0, 3612918, 0, 0, 0, 0, 30000, 52000, 'SmartAI', 1, 1.0, 5.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 0, '', NULL),
(3613989, 0, 0, 0, 0, 0, 'Foulweald Totem Mound Trigger', '', '', 0, 60, 60, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 33554688, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 128, '', NULL),
(3613919, 0, 0, 0, 0, 0, 'Moonwell of Purity Trigger', '', '', 0, 60, 60, 0, 35, 0, 1.0, 1.14286, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 33554688, 2048, 0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0, 1, 0, 128, '', NULL);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (
  3612918, 3613919, 3613989, 3633837, 3633889, 3634206, 3634512, 3634602);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`) VALUES
(3633837, 0, 7889, 1, 1),
(3633889, 0, 29095, 1, 1),
(3634512, 0, 29244, 1, 1),
(3634206, 0, 29125, 1, 1),
(3634602, 0, 19912, 1, 1),
(3612918, 0, 6825, 1, 1),
(3613989, 0, 11686, 1, 1),
(3613919, 0, 11686, 1, 1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (
  3633837, 3633889);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`) VALUES
(3633837, 1, 12959, 0, 0),
(3633889, 1, 12959, 0, 0);
DELETE FROM `creature_text` WHERE `CreatureID` = 3612918;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Probability`, `comment`) VALUES
(3612918, 0, 0, 'Who dares plant that banner on the mound of the Foulweald?', 14, 100, 'Chief Murgut');
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN ((3634426, 56685));
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3634426, 56685, 1, 0);

-- ---------------------------------------------------------------------------
-- Objects
-- ---------------------------------------------------------------------------
DELETE FROM `gameobject_template` WHERE `entry` IN (
  3734138, 3746777);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`,
  `Data7`, `Data8`, `Data9`, `Data10`, `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`,
  `Data18`, `Data19`, `Data20`, `Data21`, `Data22`, `Data23`, `AIName`) VALUES
(3746777, 5, 5111, 'Bloodtooth Banner', 0.8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, ''),
(3734138, 10, 6158, 'Ashenvale Oak', 1.2, 93, 13815, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '');

-- ---------------------------------------------------------------------------
-- What they do
-- ---------------------------------------------------------------------------
DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`) IN (
  (3612918, 0, 0), (3613919, 0, 0), (3613989, 0, 0),
  (3633847, 0, 0), (3634206, 0, 0), (3634426, 0, 0),
  (3634426, 0, 1), (3634602, 0, 0), (3634618, 0, 0),
  (3634618, 0, 1), (361398900, 9, 0), (361398900, 9, 1),
  (361398900, 9, 2), (361398900, 9, 3), (361398900, 9, 4),
  (361398900, 9, 5), (361398900, 9, 6));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`,
  `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`,
  `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
  `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`,
  `target_z`, `target_o`, `comment`) VALUES
(3634206, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 8000, 12000, 0, 0, 11, 60195, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Kaldorei Assassin - In Combat - Cast Sinister Strike'),
(3634602, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 14000, 18000, 0, 0, 11, 17146, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Kaliva - In Combat - Cast Shadow Word: Pain'),
(3613989, 0, 0, 0, 10, 0, 100, 0, 1, 10, 150000, 150000, 1, 0, 80, 361398900, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Foulweald Totem Mound - Player With The Quest - Run Script'),
(361398900, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 50, 3746777, 150, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Totem Mound - Banner'),
(361398900, 9, 1, 0, 0, 0, 100, 0, 3000, 3000, 0, 0, 0, 0, 12, 3603743, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2217, -1540, 88.89, 5.69, 'Totem Mound - Foulweald furbolg'),
(361398900, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3603743, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2246, -1539, 89.23, 3.85, 'Totem Mound - Foulweald furbolg'),
(361398900, 9, 3, 0, 0, 0, 100, 0, 20000, 20000, 0, 0, 0, 0, 12, 3603750, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2219, -1562, 89.19, 0.7, 'Totem Mound - Foulweald furbolg'),
(361398900, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 12, 3603743, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2247, -1561, 87.98, 2.51, 'Totem Mound - Foulweald furbolg'),
(361398900, 9, 5, 0, 0, 0, 100, 0, 15000, 15000, 0, 0, 0, 0, 12, 3603745, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2233, -1534, 89.48, 4.69, 'Totem Mound - Foulweald furbolg'),
(361398900, 9, 6, 0, 0, 0, 100, 0, 20000, 20000, 0, 0, 0, 0, 12, 3612918, 4, 60000, 1, 0, 0, 8, 0, 0, 0, 0, 2234, -1567, 87.54, 1.65, 'Totem Mound - Chief Murgut'),
(3612918, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Chief Murgut - On Summoned - Say Line 0'),
(3613919, 0, 0, 0, 10, 0, 100, 0, 1, 8, 3000, 3000, 1, 0, 15, 13919, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonwell of Purity - Player With Elune''s Tear - Quest Credit'),
(3633847, 0, 0, 0, 8, 0, 100, 0, 63797, 0, 0, 0, 0, 0, 33, 3633847, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Forest Heart - Hit By Tainted Blood - Quest Credit'),
(3634618, 0, 0, 1, 62, 0, 100, 0, 10537, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ota Wen - On Gossip Select - Close Gossip'),
(3634618, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 15, 26482, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Ota Wen - Linked - Quest Credit'),
(3634426, 0, 0, 1, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 46543, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Laughing Sister - On Click - Give Laughing Sister''s Corpse'),
(3634426, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Laughing Sister - Linked - Despawn');
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionValue1`) IN (
  (1, 3603924, 46128, 0, 0, 6, 469),
  (1, 3603924, 46128, 0, 0, 47, 13868),
  (1, 3603925, 46128, 0, 0, 6, 469),
  (1, 3603925, 46128, 0, 0, 47, 13868),
  (1, 3603926, 46128, 0, 0, 6, 469),
  (1, 3603926, 46128, 0, 0, 47, 13868),
  (15, 10494, 0, 0, 1, 9, 13888),
  (15, 10494, 0, 0, 1, 31, 3),
  (15, 10537, 0, 0, 0, 9, 26482),
  (18, 3634426, 56685, 0, 0, 2, 46543),
  (18, 3634426, 56685, 0, 0, 9, 13928),
  (22, 1, 3613919, 0, 0, 9, 13919),
  (22, 1, 3613989, 0, 0, 9, 13989),
  (22, 1, 3613989, 0, 1, 9, 206621));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`,
  `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 1, 3613989, 0, 0, 9, 0, 13989, 0, 0, 0, 'Totem Mound: King of the Foulweald (Alliance)'),
(22, 1, 3613989, 0, 1, 9, 0, 206621, 0, 0, 0, 'Totem Mound: King of the Foulweald (Horde)'),
(22, 1, 3613919, 0, 0, 9, 0, 13919, 0, 0, 0, 'Moonwell of Purity: A Trip to the Moonwell'),
(15, 10537, 0, 0, 0, 9, 0, 26482, 0, 0, 0, 'Ota Wen: True Power of the Rod'),
(15, 10494, 0, 0, 1, 9, 0, 13888, 0, 0, 0, 'The Vortex: ride only with quest 13888'),
(15, 10494, 0, 0, 1, 31, 1, 3, 3634289, 3889110, 1, 'The Vortex: ride not from the one in the crater'),
(18, 3634426, 56685, 0, 0, 9, 0, 13928, 0, 0, 0, 'Laughing Sister: Recover the Fallen'),
(18, 3634426, 56685, 0, 0, 2, 0, 46543, 10, 0, 1, 'Laughing Sister: not more than 10'),
(1, 3603924, 46128, 0, 0, 6, 0, 469, 0, 0, 0, 'Troll Charm: Alliance'),
(1, 3603924, 46128, 0, 0, 47, 0, 13868, 64, 0, 1, 'Troll Charm: not after Corrupting Influence?'),
(1, 3603925, 46128, 0, 0, 6, 0, 469, 0, 0, 0, 'Troll Charm: Alliance'),
(1, 3603925, 46128, 0, 0, 47, 0, 13868, 64, 0, 1, 'Troll Charm: not after Corrupting Influence?'),
(1, 3603926, 46128, 0, 0, 6, 0, 469, 0, 0, 0, 'Troll Charm: Alliance'),
(1, 3603926, 46128, 0, 0, 47, 0, 13868, 64, 0, 1, 'Troll Charm: not after Corrupting Influence?');

-- ---------------------------------------------------------------------------
-- Loot
-- ---------------------------------------------------------------------------
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`) IN (
  (3603743, 46741), (3603745, 46741), (3603750, 46741),
  (3603924, 46128), (3603925, 46128), (3603926, 46128),
  (3612918, 400000), (3634206, 46147), (3634206, 400000),
  (3634602, 46774), (3634602, 400000));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`,
  `Comment`) VALUES
(3634206, 46147, 0, 100, 1, 1, 0, 1, 1, 'Kaldorei Assassin''s Head'),
(3634206, 400000, 0, 6, 0, 1, 0, 1, 1, 'Emberwood Sap'),
(3634602, 46774, 0, 100, 1, 1, 0, 1, 1, 'Heart of Kaliva'),
(3634602, 400000, 0, 6, 0, 1, 0, 1, 1, 'Emberwood Sap'),
(3612918, 400000, 0, 6, 0, 1, 0, 1, 1, 'Emberwood Sap'),
(3603743, 46741, 0, 80, 1, 1, 0, 1, 1, 'Furbolg Ear'),
(3603745, 46741, 0, 80, 1, 1, 0, 1, 1, 'Furbolg Ear'),
(3603750, 46741, 0, 80, 1, 1, 0, 1, 1, 'Furbolg Ear'),
(3603924, 46128, 0, 5, 0, 1, 0, 1, 1, 'Troll Charm, starts Corrupting Influence?'),
(3603925, 46128, 0, 5, 0, 1, 0, 1, 1, 'Troll Charm, starts Corrupting Influence?'),
(3603926, 46128, 0, 5, 0, 1, 0, 1, 1, 'Troll Charm, starts Corrupting Influence?');

-- ---------------------------------------------------------------------------
-- Places
-- ---------------------------------------------------------------------------
DELETE FROM `creature` WHERE `guid` IN (
  16480020, 16480021, 16480022, 16480023, 16480024, 16480025, 16480026) AND `id` IN (3613919, 3613989, 3633837, 3633889, 3634206, 3634512, 3634602);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`,
  `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(16480020, 3633837, 750, 4931, 4931, 1, 1, 1, 2284.8, -2544.7, 98.4, 3.35, 300, 0, 0, 'Kadrak'),
(16480021, 3633889, 750, 4931, 4931, 1, 1, 1, 2614.5, -3058.5, 157.15, 3.3, 300, 0, 0, 'Krokk'),
(16480022, 3634512, 750, 4931, 4931, 1, 1, 0, 2501, -1303.8, 135.1, 0.24, 300, 0, 0, 'Stikwad'),
(16480023, 3634206, 750, 4931, 4931, 1, 1, 0, 2380.2, -3521.2, 92.3, 4.78, 120, 0, 0, 'Kaldorei Assassin'),
(16480024, 3634602, 750, 4931, 4931, 1, 1, 0, 2540.3, 591, 103.8, 6.23, 120, 0, 0, 'Kaliva'),
(16480025, 3613989, 750, 4931, 4931, 1, 1, 0, 2232.7, -1550.5, 93.3, 0, 300, 0, 0, 'Foulweald Totem Mound Trigger'),
(16480026, 3613919, 750, 4931, 4931, 1, 1, 0, 2903.9, -1398.1, 207.4, 0, 300, 0, 0, 'Moonwell of Purity Trigger');
DELETE FROM `gameobject` WHERE `guid` IN (
  16480000, 16480001, 16480002, 16480003, 16480004, 16480005, 16480006, 16480007, 16480008,
  16480009) AND `id` IN (3606291, 3734138);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`,
  `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`,
  `Comment`) VALUES
(16480000, 3606291, 750, 4931, 4931, 1, 1, 2610.6, -3061, 156.4, 0, 0, 0, 0.0, 1.0, 120, 255, 1, 'Smoldering Brazier, Krokk'),
(16480001, 3734138, 750, 4931, 4931, 1, 1, 2641.62, -3289.36, 136.913, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480002, 3734138, 750, 4931, 4931, 1, 1, 2638.16, -3343.14, 126.828, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480003, 3734138, 750, 4931, 4931, 1, 1, 2575.0, -3289.35, 131.315, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480004, 3734138, 750, 4931, 4931, 1, 1, 2539.24, -3257.91, 129.792, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480005, 3734138, 750, 4931, 4931, 1, 1, 2429.16, -3121.58, 125.328, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480006, 3734138, 750, 4931, 4931, 1, 1, 2369.72, -3230.75, 108.945, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480007, 3734138, 750, 4931, 4931, 1, 1, 2311.3, -3127.08, 122.127, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480008, 3734138, 750, 4931, 4931, 1, 1, 2300.62, -3071.33, 122.857, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps'),
(16480009, 3734138, 750, 4931, 4931, 1, 1, 2283.5, -3221.06, 111.588, 1.1, 0, 0, 0.52269, 0.85252, 120, 255, 1, 'Ashenvale Oak, Making Stumps');

-- ---------------------------------------------------------------------------
-- Who gives and who takes
-- ---------------------------------------------------------------------------
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN (
  (3603691, 13872), (3603698, 13982), (3603880, 13928),
  (3603894, 13919), (3603894, 13921), (3603897, 13989),
  (3603897, 26481), (3603897, 26482), (3611820, 13806),
  (3612696, 13967), (3617287, 13698), (3617304, 13871),
  (3633760, 13805), (3633837, 13803), (3633837, 13808),
  (3633837, 13848), (3633889, 13815), (3633889, 13865),
  (3633889, 13870), (3634289, 13888), (3634335, 13924),
  (3634510, 13879), (3634559, 200025));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3633837, 13803),
(3633760, 13805),
(3633837, 13808),
(3633889, 13815),
(3633889, 13865),
(3633889, 13870),
(3617304, 13871),
(3633837, 13848),
(3611820, 13806),
(3634510, 13879),
(3634289, 13888),
(3612696, 13967),
(3634559, 200025),
(3617287, 13698),
(3603691, 13872),
(3603894, 13919),
(3603894, 13921),
(3634335, 13924),
(3603880, 13928),
(3603698, 13982),
(3603897, 13989),
(3603897, 26481),
(3603897, 26482);
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN (
  (3603691, 13868), (3603691, 26482), (3603698, 13982),
  (3603894, 13919), (3603894, 13924), (3603897, 13989),
  (3603897, 26481), (3611820, 13806), (3612696, 13967),
  (3617287, 13698), (3617304, 13870), (3617304, 13871),
  (3633837, 13805), (3633889, 13808), (3633889, 13815),
  (3633889, 13865), (3634512, 13879), (3634512, 13888),
  (3634559, 200025));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3633837, 13805),
(3633889, 13808),
(3633889, 13815),
(3633889, 13865),
(3617304, 13870),
(3617304, 13871),
(3611820, 13806),
(3634512, 13879),
(3634512, 13888),
(3612696, 13967),
(3634559, 200025),
(3617287, 13698),
(3603691, 13868),
(3603894, 13919),
(3603894, 13924),
(3603698, 13982),
(3603897, 13989),
(3603897, 26481),
(3603691, 26482);

-- ---------------------------------------------------------------------------
-- Texts and marks on the map
-- ---------------------------------------------------------------------------
DELETE FROM `quest_offer_reward` WHERE `ID` IN (
  13698, 13805, 13806, 13808, 13815, 13865, 13868, 13870, 13871,
  13879, 13888, 13919, 13924, 13967, 13982, 13989, 26481, 26482,
  200025);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`) VALUES
(13805, 'It is done?$B$BGood work, $n. That will gradually weaken their forces, as well as their spirit.'),
(13808, 'You have your work cut out for you here, friend.$B$BLet''s hope that you''re up to the task....'),
(13815, 'Nice work, $n.$B$BYou''ve demoralized the enemy and harvested resources for the Horde.$B$BLet''s hope the rest of the mission goes as well.'),
(13865, 'Well done, $c.$B$BThey''re in complete disarray. Just look at them!'),
(13870, '<Gorthak sighs disappointedly.>$B$BIf only you''d arrived an hour ago....$B$BThe diplomat suffered mortal wounds at the hands of an elf assassin.$B$BHow the enemy was able to infiltrate the camp undetected remains a mystery.'),
(13871, 'Well done, $c.$B$BOne last request - it would probably be best if none of my laborers knew this assassin ever existed.'),
(13806, 'Good work, $r.$B$BOne less thing we have to worry about!'),
(13879, '<The goblin stares at you and blinks several times before speaking.>$B$BThe spirits whispered that help would soon arrive.$B$BPardon my surprise, but I was hoping the spirits would guide someone a little more... heroic.$B$BThese elementals are trusted allies. Listen to them and do their bidding. If we fail, there will remain nothing in Ashenvale worth fighting for.'),
(13888, 'You''ve done it! The spirits were right after all!$B$BThe power of fire is subdued and the four elements are returned to harmony.$B$BThe rest of Ashenvale is spared this fiery fate. You have the eternal thanks of the Earthen Ring.'),
(13967, 'Good work, $r.$B$BThis should keep them licking their wounds for a time.'),
(200025, 'Yeah, I heard that someone tore up the lake out there like a dust devil through the Barrens. From the sound of it too, we might be able to set up a possible observation area out there to keep an eye on our Alliance friends. Well, that is if we can keep it on the down low...$B$BLooks like you ended up being quite useful after all; the transports between here and Stonetalon should have an easier time of it. Take this - you''ve earned it.'),
(13698, 'I saw those explosions all of the way from over here! Those filthy orcs and their goblin lackeys are going to have a hard time doing anything to despoil the forest now!$B$BWe can''t thank you enough, $N. Will this do?'),
(13868, 'A troll charm? What are the furbolg doing with such a thing?$B$BYou''re right, it does have a feeling of corruption about it... even I can sense that.$B$BThere''s someone here who might be able to help.'),
(13919, '<Dousing the tear within the moonwell, the waters begin to glow and churn with startling activity.>'),
(13924, 'Oh, $N, you have saved my daughter! I know the power of the moonstones will give back my daughter her strength!$B$BI can never repay you fully for the aid you have given me, but... please, take this. Other than Relara, it is my most dear possession.'),
(13982, 'Disgusting, I know, but if we three are to be free of Kaliva''s chains, it is not enough that she is dead.$B$BWe must eat of her fel heart!'),
(13989, 'Good. Murgut sold his own tribe out to the Horde, allying with them when they took your precious Silverwind Refuge in order to ''save'' his people.$B$BHe sold them into slavery, or worse. And now he has gotten what he deserved!$B$BLet us speak now of a different traitor, one whom I believe has something that will make that rod of yours even more powerful.'),
(26481, 'You have done well, my friend.$B$BNow quickly, hand me Ran''s skull. While his essence yet taints it, we shall fashion it upon Dartol''s Rod giving you the power to influence my brethren and deliver them from evil!'),
(26482, 'So, you used the skull of the furbolg king to modify the power of Dartol''s Rod? You then used that power to convince the captured furbolg to rise up and attack the Horde at Silverwind Refuge?$B$BI am more than pleased and impressed with your abilities, $N. The Sentinels cannot thank you enough. It should be a simple matter for us to sweep away the orcs and retake the refuge now!$B$BTeronis would be proud. You have my deepest respect.');
DELETE FROM `quest_request_items` WHERE `ID` IN (
  13698, 13868, 13871, 13924, 13967, 13982, 26481, 26482, 200025);
INSERT INTO `quest_request_items` (`ID`, `CompletionText`) VALUES
(13871, 'I want to know one thing, $r.$B$BIs that assassin dead?'),
(13967, 'Well, $n.$B$BIs it done?'),
(200025, 'You back already? What''s the situation out there - all cleared up now, thanks to you?'),
(13698, 'Time''s running out, $N.'),
(13868, 'What''s troubling you, $c?'),
(13924, '$N, is that you? Have you returned with the cure for Relara?'),
(13982, 'If we are to be free, we must have Kaliva''s heart.'),
(26481, 'Have you slain Ran yet, my friend? We must have his skull if you''re to deliver my people from bondage.'),
(26482, 'You return, $N. What''s that affixed to the top of the rod? A skull?');
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN (
  (13698, 0), (13698, 1), (13806, 0),
  (13806, 1), (13808, 0), (13815, 0),
  (13815, 1), (13865, 0), (13865, 1),
  (13865, 2), (13865, 3), (13865, 4),
  (13868, 0), (13870, 0), (13871, 0),
  (13871, 1), (13919, 0), (13919, 1),
  (13924, 0), (13967, 0), (13967, 1),
  (13982, 0), (13982, 1), (13989, 0),
  (13989, 1), (26481, 0), (26481, 1),
  (26482, 0), (26482, 1), (200025, 0),
  (200025, 1), (200025, 2));
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`) VALUES
(13808, 0, -1, 750, 1261, 0, 0, 1),
(13815, 0, 0, 750, 1261, 0, 0, 7),
(13815, 1, -1, 750, 1261, 0, 0, 1),
(13865, 0, 0, 750, 1261, 0, 0, 1),
(13865, 1, 1, 750, 1261, 0, 0, 1),
(13865, 2, 2, 750, 1261, 0, 0, 1),
(13865, 3, 3, 750, 1261, 0, 0, 7),
(13865, 4, -1, 750, 1261, 0, 0, 1),
(13870, 0, -1, 750, 1261, 0, 0, 1),
(13871, 0, 4, 750, 1261, 0, 0, 1),
(13871, 1, -1, 750, 1261, 0, 0, 1),
(13806, 0, 0, 750, 1261, 0, 0, 7),
(13806, 1, -1, 750, 1261, 0, 0, 1),
(13967, 0, 4, 750, 1261, 0, 0, 7),
(13967, 1, -1, 750, 1261, 0, 0, 1),
(200025, 0, 0, 750, 1261, 0, 0, 7),
(200025, 1, 1, 750, 1261, 0, 0, 1),
(200025, 2, -1, 750, 1261, 0, 0, 1),
(13698, 0, 0, 750, 1261, 0, 0, 7),
(13698, 1, -1, 750, 1261, 0, 0, 1),
(13868, 0, -1, 750, 1261, 0, 0, 1),
(13919, 0, 16, 750, 1261, 0, 0, 1),
(13919, 1, -1, 750, 1261, 0, 0, 1),
(13924, 0, -1, 750, 1261, 0, 0, 1),
(13982, 0, 4, 750, 1261, 0, 0, 1),
(13982, 1, -1, 750, 1261, 0, 0, 1),
(13989, 0, 0, 750, 1261, 0, 0, 1),
(13989, 1, -1, 750, 1261, 0, 0, 1),
(26481, 0, 4, 750, 1261, 0, 0, 1),
(26481, 1, -1, 750, 1261, 0, 0, 1),
(26482, 0, 16, 750, 1261, 0, 0, 1),
(26482, 1, -1, 750, 1261, 0, 0, 1);
DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN (
  (13698, 0, 0), (13698, 0, 1), (13698, 0, 2),
  (13698, 0, 3), (13698, 0, 4), (13698, 0, 5),
  (13698, 1, 0), (13806, 0, 0), (13806, 0, 1),
  (13806, 0, 2), (13806, 0, 3), (13806, 0, 4),
  (13806, 0, 5), (13806, 0, 6), (13806, 0, 7),
  (13806, 0, 8), (13806, 1, 0), (13808, 0, 0),
  (13815, 0, 0), (13815, 0, 1), (13815, 0, 2),
  (13815, 0, 3), (13815, 0, 4), (13815, 1, 0),
  (13865, 0, 0), (13865, 1, 0), (13865, 2, 0),
  (13865, 3, 0), (13865, 3, 1), (13865, 3, 2),
  (13865, 3, 3), (13865, 3, 4), (13865, 3, 5),
  (13865, 3, 6), (13865, 3, 7), (13865, 3, 8),
  (13865, 3, 9), (13865, 4, 0), (13868, 0, 0),
  (13870, 0, 0), (13871, 0, 0), (13871, 1, 0),
  (13919, 0, 0), (13919, 1, 0), (13924, 0, 0),
  (13967, 0, 0), (13967, 0, 1), (13967, 0, 2),
  (13967, 0, 3), (13967, 0, 4), (13967, 0, 5),
  (13967, 0, 6), (13967, 0, 7), (13967, 0, 8),
  (13967, 0, 9), (13967, 1, 0), (13982, 0, 0),
  (13982, 1, 0), (13989, 0, 0), (13989, 1, 0),
  (26481, 0, 0), (26481, 1, 0), (26482, 0, 0),
  (26482, 1, 0), (200025, 0, 0), (200025, 0, 1),
  (200025, 0, 2), (200025, 0, 3), (200025, 0, 4),
  (200025, 0, 5), (200025, 0, 6), (200025, 0, 7),
  (200025, 1, 0), (200025, 2, 0));
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`) VALUES
(13808, 0, 0, 2614, -3058),
(13815, 0, 0, 2284, -3221),
(13815, 0, 1, 2638, -3343),
(13815, 0, 2, 2642, -3289),
(13815, 0, 3, 2429, -3122),
(13815, 0, 4, 2301, -3071),
(13815, 1, 0, 2614, -3058),
(13865, 0, 0, 2519, -3228),
(13865, 1, 0, 2338, -3220),
(13865, 2, 0, 2445, -3245),
(13865, 3, 0, 2245, -3220),
(13865, 3, 1, 2465, -3331),
(13865, 3, 2, 2660, -3424),
(13865, 3, 3, 2697, -3414),
(13865, 3, 4, 2711, -3404),
(13865, 3, 5, 2718, -3380),
(13865, 3, 6, 2689, -3322),
(13865, 3, 7, 2521, -3082),
(13865, 3, 8, 2345, -3074),
(13865, 3, 9, 2287, -3107),
(13865, 4, 0, 2614, -3058),
(13870, 0, 0, 2438, -3544),
(13871, 0, 0, 2380, -3521),
(13871, 1, 0, 2438, -3544),
(13806, 0, 0, 2702, -2964),
(13806, 0, 1, 2740, -3078),
(13806, 0, 2, 2805, -3006),
(13806, 0, 3, 2948, -2831),
(13806, 0, 4, 2953, -2818),
(13806, 0, 5, 2951, -2775),
(13806, 0, 6, 2908, -2778),
(13806, 0, 7, 2748, -2883),
(13806, 0, 8, 2718, -2922),
(13806, 1, 0, 2305, -2554),
(13967, 0, 0, 2148, -1571),
(13967, 0, 1, 2160, -1609),
(13967, 0, 2, 2190, -1645),
(13967, 0, 3, 2270, -1584),
(13967, 0, 4, 2289, -1553),
(13967, 0, 5, 2315, -1426),
(13967, 0, 6, 2316, -1396),
(13967, 0, 7, 2252, -1386),
(13967, 0, 8, 2220, -1387),
(13967, 0, 9, 2199, -1410),
(13967, 1, 0, 2172, -1169),
(200025, 0, 0, 1839, -1256),
(200025, 0, 1, 1933, -1336),
(200025, 0, 2, 2095, -1261),
(200025, 0, 3, 2056, -973),
(200025, 0, 4, 2015, -940),
(200025, 0, 5, 1971, -915),
(200025, 0, 6, 1931, -962),
(200025, 0, 7, 1904, -1002),
(200025, 1, 0, 1992, -1081),
(200025, 2, 0, 2075, -1191),
(13698, 0, 0, 2124, -3434),
(13698, 0, 1, 2599, -3603),
(13698, 0, 2, 2702, -3489),
(13698, 0, 3, 2717, -3448),
(13698, 0, 4, 2336, -3305),
(13698, 0, 5, 2198, -3268),
(13698, 1, 0, 2265, -3138),
(13868, 0, 0, 2767, -412),
(13919, 0, 0, 2904, -1398),
(13919, 1, 0, 2682, -455),
(13924, 0, 0, 2682, -455),
(13982, 0, 0, 2540, 591),
(13982, 1, 0, 2365, 663),
(13989, 0, 0, 2233, -1550),
(13989, 1, 0, 1787, -1232),
(26481, 0, 0, 1613, -1457),
(26481, 1, 0, 1787, -1232),
(26482, 0, 0, 2379, -1182),
(26482, 1, 0, 2767, -412);
