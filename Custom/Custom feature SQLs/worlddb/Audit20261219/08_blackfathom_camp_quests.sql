-- Audit20261219 08: west Ashenvale on map 750 - Orendil's Retreat, Blackfathom Camp and Thistlefur Hold
-- Generated 2026-12-19 from cata_world (texts from TC_Cata_world where cata_world has none). Revert:
-- 08_blackfathom_camp_quests.revert.sql. Needs a worldserver restart (new creature templates, spawns and quests).
--
-- 212_/218_ imported Ashenvale but skipped these hubs: Sentinel Shyela and Evenar Stillwhisper at Orendil's
-- Retreat, Shindrell Swiftfire at Blackfathom Camp (Talen and the flight master Solais are there already),
-- Vear Darksnout outside Thistlefur Hold, and Ruuzel on the Zoram Strand. Seven quests come with them:
-- 13594 Don't Forget the Horde -> 13617 West to the Strand -> 26465 The Ancient Statuettes -> 26466 Ruuzel,
-- 13602 Naga of the Strand, 26473 Bathran's Hair (-> the existing 13623 Delivery for Orendil, which had no
-- giver until now) and 13876 Too Far Gone. Same rules as HyjalCata/218_: raw Cata quest ids, creatures
-- +3,700,000, POIs on map 750 / world map area 1261; levels and rewards like the Ashenvale quests around
-- them (QuestLevel -1, Emberwood Sap x3, Ashenvale gear at 86).

-- 1. The quests. Cata kept 13594 behind the Stormwind/Darnassus board quest 28492 and 26465 behind the
--    breadcrumb 13617; neither gate exists here, so 13594 is open and 13617 is a breadcrumb for 26465. Cata
--    rewards replaced: Robes of Antiquity (26466) and the 2 Cata items of 13876 by the Ashenvale chest / leg
--    sets (one per armour type). Item 5424 Ancient Statuette held 1; 26465 asks for 10.
DELETE FROM `quest_template` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`,
    `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`,
    `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`,
    `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`,
    `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`,
    `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`,
    `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`,
    `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`,
    `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`,
    `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`,
    `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`,
    `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`,
    `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`,
    `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`,
    `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`,
    `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`,
    `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`,
    `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`,
    `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`,
    `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`,
    `RequiredItemCount5`, `RequiredItemCount6`, `Unknown0`, `ObjectiveText1`, `ObjectiveText2`,
    `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(13594, 2, -1, 85, 331, 0, 0, 0, 0, 0,
    0, 13617, 5, 83700, 5, 0, 0, 0, 0.0, 0,
    8, 0, 400000, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0, 0.0, 0, 0, 0, 0, 69, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 2098253, 'Don''t Forget the Horde', 'Kill any 10 Horde at Bathran''s Haunt.',
    'Evenar and the other apprentices may not be much use in a battle, but you look like you ca'
    'n more than hold your own. The Horde scum across the road to the east at Bathran''s Haunt n'
    'eed to be taught a lesson.$B$BTheir new warlord, Garrosh Hellscream, has them up to no goo'
    'd. Feel like teaching them a thing or two?$B$BI''d come with you, but my assignment is to s'
    'tay here and protect Orendil''s apprentices, and that''s exactly what I''m going to do.',
    '', 'Return to Sentinel Shyela at Orendil''s Retreat in Ashenvale.', 3703734, 0, 0, 0, 10, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 'Horde at Bathran''s Haunt slain', '', '', '', 15595),
(13617, 2, -1, 85, 331, 0, 0, 0, 0, 0,
    0, 26465, 1, 8370, 0, 0, 0, 0, 0.0, 0,
    262152, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    750, 3885.91, 648.977, 1, 0, 0, 0, 69, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 2098253, 'West to the Strand', 'Speak with Talen at the Blackfathom Camp in Ashenvale.',
    '$N, I have a friend who could make good use of particular talents. His name is Talen and h'
    'e''s an archaeologist of sorts. Recently he''s been fascinated with the upheaval of the old '
    'city of Zoram and its treasures.$B$BIf you''re willing to lend him a hand, you can find him'
    ' at the Blackfathom Camp down the path to the west.',
    '', '', 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, '', '', '', '', 15595),
(13602, 2, -1, 85, 331, 0, 0, 0, 0, 0,
    0, 0, 5, 83700, 5, 0, 0, 0, 0.0, 0,
    8, 0, 400000, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0, 0.0, 0, 0, 0, 0, 69, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 2098253, 'Naga of the Strand', 'Slay any 15 Wrathtail naga at the Zoram Strand.',
    'There is evil lurking on the coast to the west.$B$BThe Zoram Strand is the resting place o'
    'f the doomed city of Zoram, destroyed during the Sundering and submerged beneath the seas.'
    ' It has been lost to the night elves for ages. Lost, and nearly forgotten.$B$BNow, the nag'
    'a have returned, and for what reason we do not know. But reason matters little; we must sl'
    'ay these fiends and throw them back to the depths!',
    '', 'Return to Shindrell Swiftfire at the Blackfathom Camp in Ashenvale.', 3703711, 0, 0, 0, 15, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 'Wrathtail naga slain', '', '', '', 15595),
(26473, 2, -1, 85, 331, 0, 0, 0, 0, 0,
    0, 13623, 5, 83700, 5, 0, 0, 0, 0.0, 0,
    8, 0, 400000, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0, 0.0, 0, 0, 0, 0, 69, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 2098253, 'Bathran''s Hair', 'Collect 8 Bathran''s Hair.',
    'There is a plant that grows in the old ruins of Bathran''s Haunt across the road to the eas'
    't. The plant is called Bathran''s Hair and is known to cure ailments of the spirit.$B$BNow '
    'the Horde are there harvesting the plant for their own evil schemes.$B$BThere is a sick ch'
    'ild in Astranaar, and we believe that her illness is more than just physical. I promised m'
    'y master that I would help seek a cure, but I am no fighter.$B$BWill you go to Bathran''s H'
    'aunt and gather the plants?',
    '', 'Return to Evenar Stillwhisper at Orendil''s Retreat in Ashenvale.', 0, 0, 0, 0, 0, 0, 0, 0,
    5437, 0, 0, 0, 0, 0, 8, 0, 0, 0,
    0, 0, 0, '', '', '', '', 15595),
(26465, 2, -1, 85, 331, 0, 0, 0, 0, 0,
    0, 0, 5, 83700, 5, 0, 0, 0, 0.0, 0,
    8, 0, 400000, 3, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0.0, 0.0, 0, 0, 0, 0, 69, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 8388607, 'The Ancient Statuettes', 'Collect 10 Ancient Statuettes.',
    'I would charge you with a task, $c.$B$BI was on my boat, skimming over the submerged ruins'
    ' of Zoram, when naga attacked me, surging from the water and tearing at me with their claw'
    's! I fled and the rest, as they say, is history.$B$BI am an archaeologist of sorts, and I '
    'am attempting to recover artifacts of the lost city.$B$BWill you head out onto the Zoram S'
    'trand to the southwest and recover any ancient statuettes you come across? They are the re'
    'ason I have braved the dangers of the Zoram Strand.',
    '', 'Return to Talen at the Blackfathom Camp in Ashenvale.', 0, 0, 0, 0, 0, 0, 0, 0,
    5424, 0, 0, 0, 0, 0, 10, 0, 0, 0,
    0, 0, 0, '', '', '', '', 15595),
(26466, 2, -1, 86, 331, 0, 0, 0, 0, 0,
    0, 0, 6, 104620, 6, 0, 0, 0, 0.0, 0,
    8, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 420026, 1,
    420106, 1, 420186, 1, 420266, 1, 0, 0, 0, 0,
    0, 0.0, 0.0, 0, 0, 0, 0, 69, 6, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 8388607, 'Ruuzel', 'Obtain the Ring of Zoram.',
    'I fear the ancient statuette''s secrets will remain forever hidden unless you find the key '
    'to their ancient locks.$B$BThat key is a ring, the Ring of Zoram. It belonged to the ruler'
    's of this city before the waves of the Sundering drowned it.$B$BFor years the ring was los'
    't, but the naga have recently found it.$B$BTheir leader, Ruuzel, dwells on her isle on the'
    ' northern edge of the Zoram Strand. Please, $N, retrieve the ring for me!',
    '', 'Return to Talen at the Blackfathom Camp in Ashenvale.', 0, 0, 0, 0, 0, 0, 0, 0,
    5445, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, '', '', '', '', 15595),
(13876, 2, -1, 85, 331, 0, 0, 0, 0, 0,
    0, 0, 6, 104620, 6, 0, 0, 0, 0.0, 0,
    8, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 420046, 1,
    420126, 1, 420206, 1, 420286, 1, 0, 0, 0, 0,
    0, 0.0, 0.0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 8388607, 'Too Far Gone', 'Obtain Bloodclaw''s Collection.',
    'Yes, I speak your tongue, $r.$B$BWe furbolg have been through this kind of corruption befo'
    're. Not long ago our leader stole the Idol of Remulos. The demon-tainted thing ensorcelled'
    ' the entire tribe and our redemption was barely delivered by a druid known as Broll Bearma'
    'ntle.$B$BBut this time, we did not steal. The trolls of Zoram''gar gave us the charms as a '
    'sign of friendship. A deadly friendship it would seem.$B$BOur chief, Dal Bloodclaw, is too'
    ' far gone. Enter the hold and return with his charms.',
    '', 'Return to Vear Darksnout at the entrance to Thistlefur Hold in Ashenvale.', 0, 0, 0, 0, 0, 0, 0, 0,
    5544, 0, 0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 0, '', '', '', '', 15595);
DELETE FROM `quest_template_addon` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`,
    `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`,
    `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`,
    `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(13594, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(13617, 0, 0, 0, 13594, 0, 0, 26465, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(13602, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(26473, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(26465, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(26466, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
(13876, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
    `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(13594, 1, 0, 0, 0, 0, 0, 0, 0,
    '<The sentinel eyes you appreciatively for a moment.>$B$BA job well done, $c. If you''re any'
    ' indication of the quality of the $r adventurers we''re going to be seeing more of, we shou'
    'ld have this war against the orcs and their Horde taken care of faster than expected.',
    15595),
(13617, 6, 0, 0, 0, 0, 0, 0, 0,
    'Hello, $c.$B$BWhat''s that? You say that Shyela sent you?$B$B<The night elf briskly rubs hi'
    's nimble hands together.>$B$BVery well, let''s get started.',
    15595),
(13602, 1, 66, 0, 0, 0, 0, 0, 0,
    'Very well done, $N. Your actions in the Zoram Strand against the naga are commendable.$B$B'
    'I know your feat was not easily accomplished, for the strength and guile of the naga is we'
    'll known to the night elves. We know this, for we share a history with them.$B$BThe naga a'
    're cursed Highborne night elves. Ten thousand years ago, Queen Azshara made a pact of desp'
    'eration with the Old Gods to save her surviving people from a watery grave.$B$BThe naga ar'
    'e the result of that pact.',
    15595),
(26473, 2, 1, 0, 0, 0, 2000, 0, 0,
    'Ah, you have the hair! This is a good first step. There are other ingredients that we will'
    ' need, but the hair of the fallen Ancient could well be the most important.$B$BI only hope'
    ' that whatever the Forsaken are devising from the plant will not be turned into a weapon. '
    'We simply do not have the numbers to remove them right now, especially with Maestra''s Post'
    ' under attack!',
    15595),
(26465, 5, 2, 0, 0, 0, 0, 0, 0,
    'That''s quite a few that you have found! Thank you, $N!$B$BThe old city of Zoram holds many'
    ' secrets, and these statuettes may be the key to many of them.',
    15595),
(26466, 4, 2, 0, 0, 0, 0, 0, 0,
    'You found the ring! Thank you, $N.$B$BPlease take this as payment, and know that your deed'
    's today will remain forever in my memory.',
    15595),
(13876, 0, 0, 0, 0, 0, 0, 0, 0,
    'What was done had to be done. As our leader, Dal''s sickness from the troll charms was dest'
    'roying us.$B$BIt was better for the health and dignity of the tribe that it was you, outsi'
    'der. This way there will be no civil war amongst us and we will easily find new leadership'
    '... hopefully one that does not have a tendency to so easily trust outsiders. Perhaps I am'
    ' guilty of this as well?$B$BHere, allow me to repay the debt we owe you before we part way'
    's forever.',
    0);
DELETE FROM `quest_request_items` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(13594, 0, 5,
    'Look, $N, I wasn''t born yesterday. Far from it.$B$B<The sentinel smiles softly as she rein'
    's in her nightsaber.>$B$BPerhaps you''re simply here to buy some fruit before heading back '
    'to finish off the Horde?',
    58558),
(13602, 0, 1,
    'We cannot allow the naga to invade our coasts, $n. It is vital that you complete your miss'
    'ion. ',
    58558),
(26473, 0, 0, 'Have you gathered the Bathran''s Hair, $N?  The child''s health grows weaker by the hour....',
    15595),
(26465, 0, 0, 'Have you found many statuettes, $N?', 15595),
(26466, 0, 0,
    'It is said that the Ring of Zoram is the key to any lock within the city. Do you have it, '
    '$N?',
    15595),
(13876, 0, 0, 'Well? The future of the Thistlefur rests upon your shoulders, $r.', 15595);
DELETE FROM `quest_details` WHERE `ID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_details` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`,
    `EmoteDelay3`, `EmoteDelay4`, `VerifiedBuild`) VALUES
(13594, 25, 6, 0, 0, 0, 0, 0, 0, 15595),
(13617, 1, 1, 0, 0, 0, 0, 0, 0, 15595),
(13602, 1, 1, 5, 0, 0, 0, 0, 0, 15595),
(26473, 1, 1, 6, 0, 0, 0, 0, 0, 15595),
(26465, 1, 1, 6, 0, 0, 0, 0, 0, 15595),
(26466, 1, 1, 1, 0, 0, 0, 0, 0, 15595),
(13876, 1, 1, 53, 0, 0, 0, 0, 0, 57564);
UPDATE `item_template` SET `maxcount` = 10, `stackable` = 10 WHERE `entry` = 5424 AND `maxcount` = 1;
DELETE FROM `quest_poi` WHERE `QuestID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`,
    `Flags`, `VerifiedBuild`) VALUES
(13594, 0, 0, 750, 1261, 0, 0, 1, 0),
(13594, 1, -1, 750, 1261, 0, 0, 1, 0),
(13602, 0, 0, 750, 1261, 0, 0, 1, 0),
(13602, 1, -1, 750, 1261, 0, 0, 1, 0),
(13617, 0, -1, 750, 1261, 0, 0, 1, 0),
(13876, 0, 4, 750, 1261, 0, 0, 3, 0),
(13876, 1, -1, 750, 1261, 0, 0, 1, 0),
(26465, 0, 4, 750, 1261, 0, 0, 1, 0),
(26465, 1, -1, 750, 1261, 0, 0, 1, 0),
(26466, 0, 4, 750, 1261, 0, 0, 1, 0),
(26466, 1, -1, 750, 1261, 0, 0, 1, 0),
(26473, 0, 4, 750, 1261, 0, 0, 1, 0),
(26473, 1, -1, 750, 1261, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(13594, 0, 0, 3833, -200, 60192),
(13594, 0, 1, 3848, -192, 60192),
(13594, 0, 2, 3862, -181, 60192),
(13594, 0, 3, 3909, -106, 60192),
(13594, 0, 4, 3798, -17, 60192),
(13594, 0, 5, 3772, 0, 60192),
(13594, 0, 6, 3681, 10, 60192),
(13594, 0, 7, 3658, -58, 60192),
(13594, 0, 8, 3682, -120, 60192),
(13594, 0, 9, 3714, -147, 60192),
(13594, 0, 10, 3801, -197, 60192),
(13594, 1, 0, 3838, 151, 60192),
(13602, 0, 0, 3949, 781, 60192),
(13602, 0, 1, 4124, 857, 60192),
(13602, 0, 2, 4223, 989, 60192),
(13602, 0, 3, 4271, 1123, 60192),
(13602, 0, 4, 4248, 1351, 60192),
(13602, 0, 5, 4099, 1403, 60192),
(13602, 0, 6, 3568, 1389, 60192),
(13602, 0, 7, 3518, 1302, 60192),
(13602, 0, 8, 3493, 1162, 60192),
(13602, 0, 9, 3474, 944, 60192),
(13602, 0, 10, 3611, 804, 60192),
(13602, 0, 11, 3842, 788, 60192),
(13602, 1, 0, 3888, 648, 60192),
(13617, 0, 0, 3884, 649, 60192),
(13876, 0, 0, 3486, -621, 60192),
(13876, 1, 0, 3518, -490, 60192),
(26465, 0, 0, 3953, 735, 60192),
(26465, 0, 1, 4069, 773, 60192),
(26465, 0, 2, 4169, 1058, 60192),
(26465, 0, 3, 3929, 1196, 60192),
(26465, 0, 4, 3714, 1248, 60192),
(26465, 0, 5, 3571, 1274, 60192),
(26465, 0, 6, 3481, 1233, 60192),
(26465, 0, 7, 3452, 1034, 60192),
(26465, 0, 8, 3475, 906, 60192),
(26465, 0, 9, 3587, 815, 60192),
(26465, 1, 0, 3884, 649, 60192),
(26466, 0, 0, 4162, 1317, 60192),
(26466, 1, 0, 3884, 649, 60192),
(26473, 0, 0, 3836, -185, 60192),
(26473, 0, 1, 3854, -182, 60192),
(26473, 0, 2, 3884, -169, 60192),
(26473, 0, 3, 3888, -125, 60192),
(26473, 0, 4, 3862, -100, 60192),
(26473, 0, 5, 3768, -12, 60192),
(26473, 0, 6, 3734, -11, 60192),
(26473, 0, 7, 3684, -17, 60192),
(26473, 0, 8, 3687, -85, 60192),
(26473, 0, 9, 3712, -146, 60192),
(26473, 0, 10, 3788, -174, 60192),
(26473, 1, 0, 3827, 157, 60192);

-- 2. The quest NPCs, copied from Talen 3703846 (level 98, civilian) with their Cata name, faction, flags and
--    class. Their Cata looks (28477, 28492, 28494-28497) are not in our CreatureDisplayInfo, so Shyela wears
--    the Astranaar Sentinel look 4841, Evenar Faldreas Goeth'Shael's 4172 and the apprentices 2054/2063;
--    Shindrell (4126) and Vear (1996) keep theirs. Gossip texts are the Cata ones (npc_text exists).
DELETE FROM `creature_template` WHERE `entry` IN (3733187, 3733204, 3733208, 3703845, 3734251, 3703943);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`,
    `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`,
    `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`,
    `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`,
    `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`,
    `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`,
    `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`,
    `VerifiedBuild`) VALUES
(3733187, 0, 0, 0, 0, 0, 'Sentinel Shyela', '', NULL, 3710309,
    98, 98, 0, 1076, 3, 1.0, 1.14286, 1.0, 1.0, 18.0,
    0, 0, 1.0, 2000, 2000, 1.0, 1.0, 1, 4608, 2048,
    0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0,
    1, 0, 2, '', 0),
(3733204, 0, 0, 0, 0, 0, 'Evenar Stillwhisper', '', NULL, 3710310,
    98, 98, 0, 1076, 3, 1.0, 1.14286, 1.0, 1.0, 18.0,
    0, 0, 1.0, 2000, 2000, 1.0, 1.0, 8, 4608, 2048,
    0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0,
    1, 0, 2, '', 0),
(3733208, 0, 0, 0, 0, 0, 'Orendil''s Apprentice', '', NULL, 0,
    98, 98, 0, 1076, 0, 1.0, 1.14286, 1.0, 1.0, 18.0,
    0, 0, 1.0, 2000, 2000, 1.0, 1.0, 8, 4608, 2048,
    0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0,
    1, 0, 2, '', 0),
(3703845, 0, 0, 0, 0, 0, 'Shindrell Swiftfire', '', NULL, 3710313,
    98, 98, 0, 1076, 3, 1.0, 1.14286, 1.0, 1.0, 18.0,
    0, 0, 1.0, 2000, 2000, 1.0, 1.0, 2, 4608, 2048,
    0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0,
    1, 0, 2, '', 0),
(3734251, 0, 0, 0, 0, 0, 'Vear Darksnout', '', NULL, 0,
    98, 98, 0, 35, 2, 1.0, 1.14286, 1.0, 1.0, 18.0,
    0, 0, 1.0, 2000, 2000, 1.0, 1.0, 2, 4608, 2048,
    0, 0, 7, 0, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0, 0, 0,
    1, 0, 2, '', 0),
(3703943, 0, 0, 0, 0, 0, 'Ruuzel', NULL, NULL, 0,
    91, 91, 2, 74, 0, 1.0, 1.14286, 1.0, 1.0, 18.0,
    0, 0, 2.72142, 2600, 2000, 1.0, 1.0, 1, 32768, 2048,
    0, 0, 7, 0, 3703943, 3703717, 0, 0, 0, 9000,
    16200, 'SmartAI', 1, 1.0, 2.30706, 1.0, 1.0, 1.0, 0, 0,
    1, 0, 0, '', 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3733187, 3733204, 3733208, 3703845, 3734251, 3703943);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(3733187, 0, 4841, 1.0, 1.0, 0),
(3733204, 0, 4172, 1.0, 1.0, 0),
(3733208, 0, 2054, 1.0, 1.0, 0),
(3733208, 1, 2063, 1.0, 1.0, 0),
(3703845, 0, 4126, 1.0, 1.0, 0),
(3734251, 0, 1996, 1.0, 1.0, 0),
(3703943, 0, 5029, 1.0, 1.0, 0);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (3733187, 3733204, 3733208, 3703845, 3734251, 3703943);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(3733187, 1, 14881, 0, 0, 0),
(3733204, 1, 1907, 0, 0, 0),
(3733208, 1, 12742, 0, 0, 0),
(3703845, 1, 5287, 0, 5262, 0),
(3734251, 1, 13339, 0, 0, 0);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (3710309, 3710310, 3710313);
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(3710309, 14311),
(3710310, 14312),
(3710313, 14316);
DELETE FROM `creature_loot_template` WHERE `Entry` = 3703943;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`,
    `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3703943, 0, 752201, 1.2, 0, 1, 0, 1, 1, NULL),
(3703943, 414, 0, 0.02, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Dalaran Sharp'),
(3703943, 765, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 818, 0, 0.14, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 856, 0, 0.0148, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 858, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 929, 0, 1.5113, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 954, 0, 0.5, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 1179, 0, 0.02, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Ice Cold Milk'),
(3703943, 1205, 0, 2.2818, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Melon Juice'),
(3703943, 1206, 0, 0.12, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 1210, 0, 0.38, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 1478, 0, 0.34, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 1712, 0, 0.34, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2287, 0, 0.02, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Haunch of Meat'),
(3703943, 2406, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2407, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2408, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2409, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2453, 0, 0.04, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2455, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2553, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2555, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2601, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2657, 0, 0.0049, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2835, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2881, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2882, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 2883, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 3012, 0, 0.54, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 3385, 0, 0.6421, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 3393, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 3610, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 3820, 0, 0.04, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4292, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4293, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4294, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4345, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4346, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4347, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4348, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4349, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4408, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4409, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4410, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 4537, 0, 0.02, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Tel''Abim Banana'),
(3703943, 4538, 0, 0.02, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Snapvine Watermelon'),
(3703943, 4605, 0, 0.02, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Red-speckled Mushroom'),
(3703943, 5498, 0, 0.06, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Small Lustrous Pearl'),
(3703943, 5503, 0, 1.28, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 5504, 0, 0.04, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 5523, 0, 37.9217, 0, 1, 0, 1, 1, 'Wrathtail Sorceress - Small Barnacled Clam'),
(3703943, 5573, 0, 0.0148, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 5574, 0, 0.0247, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 5578, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 5972, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6271, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6308, 0, 4.8106, 0, 1, 0, 1, 3, 'Wrathtail Sorceress - Raw Bristle Whisker Catfish'),
(3703943, 6342, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6344, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6347, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6348, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6375, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6390, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6391, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 6716, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 7288, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 10316, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 11038, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 11039, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 11081, 0, 0.02, 0, 1, 0, 1, 1, 'DC750 loot backfill from cata 3717'),
(3703943, 53010, 0, 30.0, 0, 1, 0, 1, 3, 'Embersilk Cloth'),
(3703943, 400000, 0, 8.0, 0, 1, 0, 1, 1, 'DC750 Emberwood Sap token'),
(3703943, 750088, 750088, 2.0, 0, 1, 0, 1, 1, 'DC750 ladder drop'),
(3703943, 751084, 751084, 6.0, 0, 1, 0, 1, 1, 'DC750 rescaled (ref 751084)'),
(3703943, 751129, 751129, 0.0, 0, 1, 5, 1, 1, 'DC750 rescaled (ref 751129)'),
(3703943, 751130, 751130, 0.0, 0, 1, 5, 1, 1, 'DC750 rescaled (ref 751130)'),
(3703943, 752224, 752224, 0.1, 0, 1, 0, 1, 1, 'DC world epic, band 88'),
(3703943, 752252, 752252, 0.3, 0, 1, 0, 1, 1, 'Zone recipes: Ashenvale'),
(3703943, 5445, 0, 100.0, 1, 1, 0, 1, 1, 'Ring of Zoram (quest 26466)');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3703943 AND `source_type` = 0;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3703943, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 0, 0,
    11, 7165, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Ruuzel - On Aggro - Cast ''Battle Stance'''),
(3703943, 0, 1, 0, 9, 0, 100, 0, 0, 0, 10300, 20900, 0, 5,
    11, 25712, 0, 0, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 0, 0, 0, 'Ruuzel - Within 0-5 Range - Cast ''Heroic Strike'''),
(3703943, 0, 2, 0, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0,
    25, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 'Ruuzel - Between 0-15% Health - Flee For Assist');
DELETE FROM `creature` WHERE `guid` IN (9012001, 9012002, 9012003, 9012004, 9012005, 9012006, 9012007, 9012008);
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`,
    `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`,
    `currentwaypoint`, `curhealth`, `curmana`, `MovementType`, `npcflag`, `unit_flags`, `dynamicflags`,
    `ScriptName`, `VerifiedBuild`, `CreateObject`, `Comment`) VALUES
(9012001, 3733187, 750, 0, 0, 1, 1, 0, 3836.79,
    150.012, 7.36536, 0.355358, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Sentinel Shyela (cata 270570)'),
(9012002, 3733204, 750, 0, 0, 1, 1, 0, 3827.28,
    157.143, 9.29515, 4.7822, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Evenar Stillwhisper (cata 270508)'),
(9012003, 3733208, 750, 0, 0, 1, 1, 0, 3836.25,
    176.738, 9.47407, 0.0, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Orendil''s Apprentice (cata 270505)'),
(9012004, 3733208, 750, 0, 0, 1, 1, 0, 3822.3,
    167.342, 18.8631, 3.15905, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Orendil''s Apprentice (cata 270506)'),
(9012005, 3733208, 750, 0, 0, 1, 1, 0, 3812.76,
    181.383, 14.7451, 1.62555, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Orendil''s Apprentice (cata 270507)'),
(9012006, 3703845, 750, 0, 0, 1, 1, 1, 3888.06,
    648.469, 10.5395, 2.05949, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Shindrell Swiftfire (cata 268033)'),
(9012007, 3734251, 750, 0, 0, 1, 1, 0, 3518.07,
    -490.378, 187.478, 3.49066, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Vear Darksnout (cata 269827)'),
(9012008, 3703943, 750, 0, 0, 1, 1, 0, 4162.05,
    1317.33, 20.7399, 4.64258, 300, 0.0, 0, 1, 0, 0,
    0, 0, 0, '', 0, 0, 'Audit20261219 08: Ruuzel (cata 267808)');

-- 3. Who gives and takes them. Talen stops offering the stock 1007 The Ancient Statuette / 1009 Ruuzel
--    (level 20-25, grey here; Cata replaced them by 26465/26466) but still takes them in: 4 characters hold
--    1007 today. Kills count like in Cata: Forsaken Herbalists for the Bathran's Haunt Horde (13594), Wave
--    Riders for the Wrathtail naga (13602; the Sorceresses already count).
DELETE FROM `creature_queststarter` WHERE `quest` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876) OR (`id` = 3733204 AND `quest` = 13623);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3733187, 13594),
(3733187, 13617),
(3733204, 13623),
(3733204, 26473),
(3703845, 13602),
(3703846, 26465),
(3703846, 26466),
(3734251, 13876);
DELETE FROM `creature_questender` WHERE `quest` IN (13594, 13617, 13602, 26473, 26465, 26466, 13876) OR (`id` = 3733204 AND `quest` = 13623);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(3733187, 13594),
(3733204, 26473),
(3703845, 13602),
(3703846, 13617),
(3703846, 26465),
(3703846, 26466),
(3734251, 13876);
DELETE FROM `creature_queststarter` WHERE `id` = 3703846 AND `quest` IN (1007, 1009);
UPDATE `creature_template` SET `KillCredit1` = 3703734 WHERE `entry` = 3703733 AND `KillCredit1` = 0;
UPDATE `creature_template` SET `KillCredit1` = 3703711 WHERE `entry` = 3703713 AND `KillCredit1` = 0;
