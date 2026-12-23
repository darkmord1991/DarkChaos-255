-- The Anglers (faction 1302): the daily hub of Anglers Wharf in the Krasarang Wilds at level 230: 14 dailies, three a day as in the 5.4.8
-- dump (pool 537), and the three rare fish for Nat Pagle, which start their quest themselves.
-- Needs anglers.cpp (script names). Pools, pool_quest and conditions are read at the start of the server.
-- Generated: K:/tmp/pandaria_step2/dailies_a/tools/make_hub.py from the zone importer (tools1/dla_data.py) and hubs/hub_anglers.py.

-- creature_template: 2 rows
DELETE FROM `creature_template` WHERE `entry` IN (59689, 59828);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(59689,0,0,0,0,0,'Narjon the Gulper',NULL,NULL,0,229,231,2,14,0,1,1.14286,1,1,20,1,0,1.4035,2000,2000,1,1,1,64,2048,0,0,1,2147483648,59689,0,0,0,0,0,0,'SmartAI',0,1,2.9337,1,1,1,0,0,1,0,0,'',18414),
(59828,0,0,0,0,0,'Kill Credit: Who Knew Fish Liked Eggs?',NULL,NULL,0,1,1,2,35,0,1,1.14286,1,1,20,0,0,1,2000,2000,1,1,1,33555200,0,0,0,10,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,0,'',18414);

-- creature_template_model: 2 rows
DELETE FROM `creature_template_model` WHERE (`CreatureID`, `Idx`) IN ((59689, 0), (59828, 0));
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(59689,0,41608,1,1,18414),
(59828,0,22903,1,1,18414);

-- creature_template_addon: 1 rows
DELETE FROM `creature_template_addon` WHERE `entry` IN (59689);
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(59689,0,0,0,1,0,0,NULL);

-- creature_questitem: 1 rows
DELETE FROM `creature_questitem` WHERE (`CreatureEntry`, `Idx`) IN ((59689, 0));
INSERT INTO `creature_questitem` (`CreatureEntry`, `Idx`, `ItemId`, `VerifiedBuild`) VALUES
(59689,0,80262,18414);

-- pool_template: 1 rows
DELETE FROM `pool_template` WHERE `entry` IN (81209);
INSERT INTO `pool_template` (`entry`, `max_limit`, `description`) VALUES
(81209,3,'The Anglers dailies: three a day (5.4.8 pool 537)');

-- quest_template: 17 rows
DELETE FROM `quest_template` WHERE `ID` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763, 31443, 31444, 31446);
INSERT INTO `quest_template` (`ID`, `QuestType`, `QuestLevel`, `MinLevel`, `QuestSortID`, `QuestInfoID`, `SuggestedGroupNum`, `RequiredFactionId1`, `RequiredFactionId2`, `RequiredFactionValue1`, `RequiredFactionValue2`, `RewardNextQuest`, `RewardXPDifficulty`, `RewardMoney`, `RewardMoneyDifficulty`, `RewardDisplaySpell`, `RewardSpell`, `RewardHonor`, `RewardKillHonor`, `StartItem`, `Flags`, `RequiredPlayerKills`, `RewardItem1`, `RewardAmount1`, `RewardItem2`, `RewardAmount2`, `RewardItem3`, `RewardAmount3`, `RewardItem4`, `RewardAmount4`, `ItemDrop1`, `ItemDropQuantity1`, `ItemDrop2`, `ItemDropQuantity2`, `ItemDrop3`, `ItemDropQuantity3`, `ItemDrop4`, `ItemDropQuantity4`, `RewardChoiceItemID1`, `RewardChoiceItemQuantity1`, `RewardChoiceItemID2`, `RewardChoiceItemQuantity2`, `RewardChoiceItemID3`, `RewardChoiceItemQuantity3`, `RewardChoiceItemID4`, `RewardChoiceItemQuantity4`, `RewardChoiceItemID5`, `RewardChoiceItemQuantity5`, `RewardChoiceItemID6`, `RewardChoiceItemQuantity6`, `POIContinent`, `POIx`, `POIy`, `POIPriority`, `RewardTitle`, `RewardTalents`, `RewardArenaPoints`, `RewardFactionID1`, `RewardFactionValue1`, `RewardFactionOverride1`, `RewardFactionID2`, `RewardFactionValue2`, `RewardFactionOverride2`, `RewardFactionID3`, `RewardFactionValue3`, `RewardFactionOverride3`, `RewardFactionID4`, `RewardFactionValue4`, `RewardFactionOverride4`, `RewardFactionID5`, `RewardFactionValue5`, `RewardFactionOverride5`, `TimeAllowed`, `AllowableRaces`, `LogTitle`, `LogDescription`, `QuestDescription`, `AreaDescription`, `QuestCompletionLog`, `RequiredNpcOrGo1`, `RequiredNpcOrGo2`, `RequiredNpcOrGo3`, `RequiredNpcOrGo4`, `RequiredNpcOrGoCount1`, `RequiredNpcOrGoCount2`, `RequiredNpcOrGoCount3`, `RequiredNpcOrGoCount4`, `RequiredItemId1`, `RequiredItemId2`, `RequiredItemId3`, `RequiredItemId4`, `RequiredItemId5`, `RequiredItemId6`, `RequiredItemCount1`, `RequiredItemCount2`, `RequiredItemCount3`, `RequiredItemCount4`, `RequiredItemCount5`, `RequiredItemCount6`, `Unknown0`, `ObjectiveText1`, `ObjectiveText2`, `ObjectiveText3`, `ObjectiveText4`, `VerifiedBuild`) VALUES
(30584,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,81175,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Shocking!','Fish up 7 Dojani Eels from the Dojani River in Krasarang Wilds.','Have you ever had a fresh dojani eel $n?  No?$b$bWell you have not lived then!  Head north up to the dojani river and fish up a few for us.   Be careful, those eels can zap you if you''re not careful!','','Deliver the Eels to Fisherman Haito at Anglers Wharf.',0,0,0,0,0,0,0,0,80260,0,0,0,0,0,7,0,0,0,0,0,0,'','','','',18414),
(30585,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'What Lurks Below','Find an Ancient Fishing Pool at Krasari Falls to the northwest and fish in it to lure the beast out of hiding.','Legend tells of a great beast in the forest to the north.  My son is missing and I fear he may have wandered too near its lair....$b$bHead northwest to Krasari Falls and look for a mysterious whirlpool - this is the key to revealing what is hidden there.  Kill the wretched beast and recover any clues to my son''s whereabouts.','','Deliver the ring to Elder Fisherman Rassan at Anglers Wharf.',59689,0,0,0,1,0,0,0,80262,0,0,0,0,0,1,0,0,0,0,0,0,'','','','',18414),
(30586,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Jagged Abalone','Harvest 9 Jagged Abalone Meat from the Jagged Abalone in Narsong Trench to the northeast.','Pandaren have been harvesting jagged abalone in this area for generations.  Now it''s time for you to learn the ritual.$b$bThe abalone can be found just northeast of here in narsong trench.  Be careful, we have noticed increased shark activity in that area recently.','','Deliver the meat to Fisherman Haito at Anglers Wharf.',0,0,0,0,0,0,0,0,80277,0,0,0,0,0,9,0,0,0,0,0,0,'','','','',18414),
(30588,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Fishing for a Bruising','Kill 8 Riverblade Beach Raiders at Anglers Expedition, just west of Anglers Wharf.','The riverblade saurok clan is attacking one of our local fishing expeditions!  They need help right away!$b$bThin those saurok out and help that expedition return safely!','','Deliver the good news to Angler Shen at Anglers Wharf.',59714,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','','','',18414),
(30598,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,80303,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Who Knew Fish Liked Eggs?','Collect a Pristine Egg from the Narsong Spires and use it to catch a Silver Goby.','Great cranes have been nesting in this area for generations.  The Narsong Spires provide a sheltered area to rear their young.$b$bTheir pristine eggs are revered as bait for catching the silver goby.  Retrieve a crane egg and see if you can catch a goby!','','Deliver the Silver Goby to Elder Fisherman Rassan at Anglers Wharf.',59828,0,0,0,1,0,0,0,80310,0,0,0,0,0,1,0,0,0,0,0,0,'Pristine Crane Egg Gathered','','','',18414),
(30613,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,80403,4096,0,0,0,0,0,0,0,0,0,80403,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Armored Carp','Use the Fishing Spear to catch 5 Armored Carp in the waters south of Anglers Wharf.','Armored Carp are a delicacy around these parts.$b$bUnfortunately we can''t fish them up since they snap our hooks with their powerful jaws.  Take this fishing spear and see if you can catch a few for us.','','Deliver the Armored Carp to Trawler Yotimo at Anglers Wharf.',0,0,0,0,0,0,0,0,80437,0,0,0,0,0,5,0,0,0,0,0,0,'','','','',18414),
(30658,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,80403,4096,0,0,0,0,0,0,0,0,0,80403,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Huff & Puff','Use the Fishing Spear to kill 5 Prickly Puffer fish in Sarjun Depths and return with their spines.','Have you heard of the prickly puffer fish $n?  Of course you haven''t, you''re new around these parts!$b$bThey can be found in the sarjun depths, due west of here.  Take this fishing spear and see if you can bring me back of few of their poison tipped spines.','','Deliver the Prickly Puffer Spines to Trawler Yotimo at Anglers Wharf.',0,0,0,0,0,0,0,0,80529,0,0,0,0,0,5,0,0,0,0,0,0,'','','','',18414),
(30678,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,80599,4352,0,0,0,0,0,0,0,0,0,80599,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Like Bombing Fish In A Barrel','Use the Goblin Fishing Bombs to kill 3 Sting Rays and bring back their stingers to Fiznix.  The Rays can be found in the shallows west of Anglers Wharf.','Turns out these rays are not as easy to catch as I thought!  You seem like a pretty smart guy, think you can help me out?$b$bI made the bombs but have been having trouble using the raft with my hurt leg.  The rays are common in the shallows just west of here.  Take the bombs and use my raft to bring me back their stingers!$b$bOh yeah, watch out for the hammerheads!','','Deliver the stingers to Fiznix at Anglers Wharf.',0,0,0,0,0,0,0,0,80600,0,0,0,0,0,3,0,0,0,0,0,0,'','','','',18414),
(30698,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4352,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Scavenger Hunt','Use the Goblin Fishing Raft to fish up 15 Rusty Shipwreck Parts out of the floating debris near the shipwrecks.','YOU!  You''re just who I have been looking for!$b$bI need more parts for my goblin fishing bombs but I hurt my leg and can''t collect them myself.$b$bYou see those shipwrecks nearby?  I bet they have just what I need if you can get to it and fish it out.  Take my fishing raft and see what you can find!  My buddy has been trying to help me out too so you might find some extra rafts near the wreckage, feel free to use em'' too.','','Deliver the parts to Fiznix at Anglers Wharf.',0,0,0,0,0,0,0,0,80830,0,0,0,0,0,15,0,0,0,0,0,0,'','','','',18414),
(30700,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Snapclaw','Kill Snapclaw in a cave at the bottom of Narsong Trench and return with his claw as proof.','A giant, poisonous crab is wrecking havoc on our local abalone stores.  I need you to go down into narsong trench and take it out!','','Deliver the claw to Angler Shen at Narsong Trench.',0,0,0,0,0,0,0,0,80831,0,0,0,0,0,1,0,0,0,0,0,0,'','','','',18414),
(30701,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Viseclaw Soup','Kill Viseclaw Fishers on the beach and return with 16 eyes to make some yummy soup.','Nothing tastes quite like viseclaw soup.  It''s a krasarang specialty!$b$bI was just about to start up on a new batch when I realized I am missing a key ingredient, the eyes!$b$bI need you to kill the viseclaw fishers on the beach and return with their eyes for the soup!','','Deliver the eyes to Fo Fook at Narsong Trench.',0,0,0,0,0,0,0,0,80832,0,0,0,0,0,16,0,0,0,0,0,0,'','','','',18414),
(30753,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Jumping the Shark','Kill a frenzied reef shark with your bare hands.','There is only one way to kill sharks where I come from, with your bare hands!$b$bI dumped a good amount of chum in the water just off the dock here, this place should be crawling with the local reef sharks in no time.  Hop on the first one you see and take it out!','','Return to John "Big Hook" Marsock at Anglers Wharf.',60408,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'','','','',18414),
(30754,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Bright Bait','Collect 7 Suncrawlers in the forest north of Anglers Wharf.','Certain fish are only attracted to bright lights.  The forest north of here is home to a local pandaren firefly called a suncrawler.$b$bYou should be able to find them on the base of the tree trunks all around that area.  Bring me back a handful of them and I can use them for bait!','','Deliver the Suncrawlers to John "Big Hook" Marsock at Anglers Wharf.',0,0,0,0,0,0,0,0,81116,0,0,0,0,0,7,0,0,0,0,0,0,'','','','',18414),
(30763,2,-1,230,-101,0,0,0,0,0,0,0,5,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Piranha!','Fish up 5 Wolf Piranha from the Krasarang River in Krasarang Wilds.','Certain fish are very difficult to catch.  The wolf piranha falls squarely into this category.$b$bLucky for me that you showed up!  Put those fishing skills to the test and bring me back a few from the krasarang river due northwest of here.','','Deliver the Piranha to Fo Fook at Narsong Trench.',0,0,0,0,0,0,0,0,81122,0,0,0,0,0,5,0,0,0,0,0,0,'','','','',18414),
(31443,2,-1,230,0,0,0,0,0,0,0,0,0,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Flying Tiger Gourami','Bring the Flying Tiger Gourami to Nat Pagle at Anglers Wharf.','You''ve caught a unique fish... with wings.  Perhaps it deserves the expert opinion of Nat Pagle in Anglers Wharf.\r\n','','Bring the Flying Tiger Gourami to Nat Pagle at Anglers Wharf.',0,0,0,0,0,0,0,0,86542,0,0,0,0,0,1,0,0,0,0,0,0,'','','','',18414),
(31444,2,-1,230,0,0,0,0,0,0,0,0,0,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Spinefish Alpha','Bring the Spinefish Alpha to Nat Pagle at Anglers Wharf.','You have fished up something special.  It looks pretty aggressive.$b$bMaybe Nat Pagle at the Anglers Wharf might know more about it?\r\n','','Bring the Spinefish Alpha to Nat Pagle at Anglers Wharf.',0,0,0,0,0,0,0,0,86544,0,0,0,0,0,1,0,0,0,0,0,0,'','','','',18414),
(31446,2,-1,230,0,0,0,0,0,0,0,0,0,114000,0,0,0,0,0,0,4096,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1302,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,'Mimic Octopus','Bring the Mimic Octopus to Nat Pagle at Anglers Wharf.','You aren''t sure how, but you''ve caught an extraordinary cephalopod.  Nat Pagle at Anglers Wharf would be very interested to see it.\r\n','','Bring the Mimic Octopus to Nat Pagle at Anglers Wharf.',0,0,0,0,0,0,0,0,86545,0,0,0,0,0,1,0,0,0,0,0,0,'','','','',18414);

-- quest_template_addon: 17 rows
DELETE FROM `quest_template_addon` WHERE `ID` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763, 31443, 31444, 31446);
INSERT INTO `quest_template_addon` (`ID`, `MaxLevel`, `AllowableClasses`, `SourceSpellID`, `PrevQuestID`, `NextQuestID`, `ExclusiveGroup`, `BreadcrumbForQuestId`, `RewardMailTemplateID`, `RewardMailDelay`, `RequiredSkillID`, `RequiredSkillPoints`, `RequiredMinRepFaction`, `RequiredMaxRepFaction`, `RequiredMinRepValue`, `RequiredMaxRepValue`, `ProvidedItemCount`, `SpecialFlags`) VALUES
(30584,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30585,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30586,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30588,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30598,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30613,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,1,1),
(30658,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,1,1),
(30678,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,1,1),
(30698,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30700,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30701,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30753,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30754,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(30763,0,0,0,0,0,0,0,0,0,356,0,0,0,0,0,0,1),
(31443,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1),
(31444,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1),
(31446,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1);

-- quest_offer_reward: 17 rows
DELETE FROM `quest_offer_reward` WHERE `ID` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763, 31443, 31444, 31446);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`, `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(30584,0,0,0,0,0,0,0,0,'These look like some tasty eels $n!  I''m sure you will love them! ',18414),
(30585,0,0,0,0,0,0,0,0,'My son''s ring?  What does this mean?$B$B<Rassan appears thoughtful.>$B$BThe situation is grim, but not without hope.  My son is careless with his belongings, so perhaps he simply threw it into the pool?  Thank you for your help $n, I will not soon forget this great favor you have done for me. ',18414),
(30586,0,0,0,0,0,0,0,0,'Oh!  Looks like you found plenty of abalone out there.  Great job $n! ',18414),
(30588,0,0,0,0,0,0,0,0,'The expedition is safe.  Thank you $n.',18414),
(30598,0,0,0,0,0,0,0,0,'The elusive silver goby!  You truly are becoming an angler $n! ',18414),
(30613,0,0,0,0,0,0,0,0,'Careful with that carp, $n.  They have been known to bite fingers off! ',18414),
(30658,0,0,0,0,0,0,0,0,'Ahh, I see you recovered some spines $n.  These will certainly work well on my spear tips! ',18414),
(30678,0,0,0,0,0,0,0,0,'Looks like you''re pretty handy with those bombs! ',18414),
(30698,0,0,0,0,0,0,0,0,'Looks like you found plenty of parts, another set of fishing bombs coming right up!  Thanks $n! ',18414),
(30700,0,0,0,0,0,0,0,0,'That is quite the claw, Snapclaw must be bigger than I thought!  No matter, job well done $n! ',18414),
(30701,0,0,0,0,0,0,0,0,'Thanks $c, this might be my best batch of soup yet! ',18414),
(30753,0,0,0,0,0,0,0,0,'That was a huge shark you took out $n!  Color me impressed!',18414),
(30754,0,0,0,0,0,0,0,0,'These should do nicely $n.  Thanks for the help! ',18414),
(30763,0,0,0,0,0,0,0,0,'I see you still have all your fingers, nice work. ',18414),
(31443,0,0,0,0,0,0,0,0,'Is that a flying tiger gourami?$b$bThis little fish is a rare mutation of the tiger gourami that can fly, and are consequently caught in any freshwater here in Pandaria.$b$bLocal legend states that good luck comes to the person who eats it, and local tradition states that only royalty can eat them.  To be caught breaking this "tradition" is a death sentence.$b$bWith that in mind, I''ll make sure it gets to the right person.',18414),
(31444,0,0,0,0,0,0,0,0,'That''s not what I think it is, is it?  Oh wow, a spinefish alpha, one of Pandaria''s deadliest predators.$b$bSpinefish are malformed abominations created by the sha presence, and these big ones are simply terrifying.  An alpha will often eat other spinefish, even though there isn''t a single part of them that''s edible.$b$bLuckily for both of us, they are very interesting to alchemists.\r\n\r\n',18414),
(31446,0,0,0,0,0,0,0,0,'Is that a mimic octopus?  A buddy of mine caught one of these off the coast of Zandalar a few years back.  He barely made it back alive, actually.  Pesky trolls, but great fishing!$b$bAnyhow, they aren''t as rare as you might think because they use camouflage to hide amongst rocks and plants; only a very skilled fisherman has any hope of catching this elusive, and delicious, morsel.\r\n\r\n',18414);

-- quest_request_items: 15 rows
DELETE FROM `quest_request_items` WHERE `ID` IN (30584, 30585, 30586, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30754, 30763, 31443, 31444, 31446);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`) VALUES
(30584,0,0,'Were you able to catch the eels?',18414),
(30585,0,0,'What news of my son?',18414),
(30586,0,0,'Did you see any sharks down there?',18414),
(30598,0,0,'Did you catch a silver goby?',18414),
(30613,0,0,'Any luck with that fishing spear?',18414),
(30658,0,0,'Careful with that spear, $n.',18414),
(30678,0,0,'Find any sting rays in the shallows?',18414),
(30698,0,0,'Did you find the shipwrecks?',18414),
(30700,0,0,'Did you take out that nasty crawler?',18414),
(30701,0,0,'How many of their beady little eyes did you get?',18414),
(30754,0,0,'Any luck with those suncrawlers?',18414),
(30763,0,0,'Any luck?',18414),
(31443,0,0,'Flying fish?',18414),
(31444,0,0,'Strange fish?',18414),
(31446,0,0,'Camouflage octopus?',18414);

-- creature_questender: 17 rows
DELETE FROM `creature_questender` WHERE (`id`, `quest`) IN ((59584, 30584), (59584, 30586), (59586, 30588), (59586, 30700), (60135, 30613), (60135, 30658), (60136, 30678), (60136, 30698), (60673, 30585), (60673, 30598), (60674, 30753), (60674, 30754), (60675, 30701), (60675, 30763), (63721, 31443), (63721, 31444), (63721, 31446));
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(59584,30584),
(60673,30585),
(59584,30586),
(59586,30588),
(60673,30598),
(60135,30613),
(60135,30658),
(60136,30678),
(60136,30698),
(59586,30700),
(60675,30701),
(60674,30753),
(60674,30754),
(60675,30763),
(63721,31443),
(63721,31444),
(63721,31446);

-- creature_queststarter: 14 rows
DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((59584, 30584), (59584, 30586), (59586, 30588), (59586, 30700), (60135, 30613), (60135, 30658), (60136, 30678), (60136, 30698), (60673, 30585), (60673, 30598), (60674, 30753), (60674, 30754), (60675, 30701), (60675, 30763));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(59584,30584),
(60673,30585),
(59584,30586),
(59586,30588),
(60673,30598),
(60135,30613),
(60135,30658),
(60136,30678),
(60136,30698),
(59586,30700),
(60675,30701),
(60674,30753),
(60674,30754),
(60675,30763);

-- quest_poi: 39 rows
DELETE FROM `quest_poi` WHERE (`QuestID`, `id`) IN ((30584, 0), (30584, 1), (30585, 0), (30585, 1), (30586, 0), (30586, 1), (30588, 0), (30588, 1), (30598, 0), (30598, 1), (30598, 2), (30598, 3), (30613, 0), (30613, 1), (30658, 0), (30658, 1), (30678, 0), (30678, 1), (30698, 0), (30698, 1), (30698, 2), (30700, 0), (30700, 1), (30701, 0), (30701, 1), (30701, 2), (30701, 3), (30701, 4), (30701, 5), (30701, 6), (30753, 0), (30753, 1), (30754, 0), (30754, 1), (30763, 0), (30763, 1), (31443, 0), (31444, 0), (31446, 0));
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`, `VerifiedBuild`) VALUES
(30584,0,4,870,1210,0,0,7,18414),
(30584,1,-1,870,1210,0,0,3,18414),
(30585,0,-1,870,1210,0,0,3,18414),
(30585,1,0,870,1210,0,0,7,18414),
(30586,0,4,870,1210,0,0,7,18414),
(30586,1,-1,870,1210,0,0,3,18414),
(30588,0,0,870,1210,0,0,7,18414),
(30588,1,-1,870,1210,0,0,3,18414),
(30598,0,-1,870,1210,0,0,3,18414),
(30598,1,0,870,1210,0,0,7,18414),
(30598,2,0,870,1210,0,0,7,18414),
(30598,3,0,870,1210,0,0,7,18414),
(30613,0,-1,870,1210,0,0,3,18414),
(30613,1,4,870,1210,0,0,7,18414),
(30658,0,-1,870,1210,0,0,7,18414),
(30658,1,4,870,1210,0,0,3,18414),
(30678,0,-1,870,1210,0,0,7,18414),
(30678,1,4,870,1210,0,0,1,18414),
(30698,0,-1,870,1210,0,0,1,18414),
(30698,1,4,870,1210,0,0,7,18414),
(30698,2,4,870,1210,0,0,7,18414),
(30700,0,-1,870,1210,0,0,1,18414),
(30700,1,4,870,1210,0,0,7,18414),
(30701,0,-1,870,1210,0,0,7,18414),
(30701,1,4,870,1210,0,0,7,18414),
(30701,2,4,870,1210,0,0,1,18414),
(30701,3,4,870,1210,0,0,0,18414),
(30701,4,4,870,1210,0,0,0,18414),
(30701,5,4,870,1210,0,0,0,18414),
(30701,6,4,870,1210,0,0,0,18414),
(30753,0,-1,870,1210,0,0,0,18414),
(30753,1,0,870,1210,0,0,0,18414),
(30754,0,-1,870,1210,0,0,7,18414),
(30754,1,4,870,1210,0,0,0,18414),
(30763,0,4,870,1210,0,0,0,18414),
(30763,1,-1,870,1210,0,0,0,18414),
(31443,0,-1,870,1210,0,0,0,18414),
(31444,0,-1,870,1210,0,0,0,18414),
(31446,0,-1,870,1210,0,0,0,18414);

-- quest_poi_points: 248 rows
DELETE FROM `quest_poi_points` WHERE (`QuestID`, `Idx1`, `Idx2`) IN ((30584, 0, 0), (30584, 0, 1), (30584, 0, 2), (30584, 0, 3), (30584, 0, 4), (30584, 0, 5), (30584, 0, 6), (30584, 0, 7), (30584, 0, 8), (30584, 0, 9), (30584, 0, 10), (30584, 0, 11), (30584, 1, 0), (30585, 0, 0), (30585, 1, 0), (30586, 0, 0), (30586, 0, 1), (30586, 0, 2), (30586, 0, 3), (30586, 0, 4), (30586, 0, 5), (30586, 0, 6), (30586, 0, 7), (30586, 0, 8), (30586, 0, 9), (30586, 0, 10), (30586, 0, 11), (30586, 1, 0), (30588, 0, 0), (30588, 0, 1), (30588, 0, 2), (30588, 0, 3), (30588, 0, 4), (30588, 0, 5), (30588, 0, 6), (30588, 0, 7), (30588, 0, 8), (30588, 0, 9), (30588, 0, 10), (30588, 0, 11), (30588, 1, 0), (30598, 0, 0), (30598, 1, 0), (30598, 1, 1), (30598, 1, 2), (30598, 1, 3), (30598, 1, 4), (30598, 1, 5), (30598, 1, 6), (30598, 1, 7), (30598, 1, 8), (30598, 1, 9), (30598, 1, 10), (30598, 1, 11), (30598, 2, 0), (30598, 2, 1), (30598, 2, 2), (30598, 2, 3), (30598, 2, 4), (30598, 2, 5), (30598, 2, 6), (30598, 2, 7), (30598, 2, 8), (30598, 2, 9), (30598, 2, 10), (30598, 2, 11), (30598, 3, 0), (30598, 3, 1), (30598, 3, 2), (30598, 3, 3), (30598, 3, 4), (30598, 3, 5), (30598, 3, 6), (30598, 3, 7), (30598, 3, 8), (30598, 3, 9), (30598, 3, 10), (30598, 3, 11), (30613, 0, 0), (30613, 1, 0), (30613, 1, 1), (30613, 1, 2), (30613, 1, 3), (30613, 1, 4), (30613, 1, 5), (30613, 1, 6), (30613, 1, 7), (30613, 1, 8), (30613, 1, 9), (30613, 1, 10), (30613, 1, 11), (30658, 0, 0), (30658, 1, 0), (30658, 1, 1), (30658, 1, 2), (30658, 1, 3), (30658, 1, 4), (30658, 1, 5), (30658, 1, 6), (30658, 1, 7), (30658, 1, 8), (30658, 1, 9), (30658, 1, 10), (30658, 1, 11), (30678, 0, 0), (30678, 1, 0), (30678, 1, 1), (30678, 1, 2), (30678, 1, 3), (30678, 1, 4), (30678, 1, 5), (30678, 1, 6), (30678, 1, 7), (30678, 1, 8), (30678, 1, 9), (30678, 1, 10), (30678, 1, 11), (30698, 0, 0), (30698, 1, 0), (30698, 1, 1), (30698, 1, 2), (30698, 1, 3), (30698, 1, 4), (30698, 1, 5), (30698, 1, 6), (30698, 1, 7), (30698, 1, 8), (30698, 1, 9), (30698, 1, 10), (30698, 1, 11), (30698, 2, 0), (30698, 2, 1), (30698, 2, 2), (30698, 2, 3), (30698, 2, 4), (30698, 2, 5), (30698, 2, 6), (30698, 2, 7), (30698, 2, 8), (30698, 2, 9), (30698, 2, 10), (30698, 2, 11), (30700, 0, 0), (30700, 1, 0), (30701, 0, 0), (30701, 1, 0), (30701, 1, 1), (30701, 1, 2), (30701, 1, 3), (30701, 1, 4), (30701, 1, 5), (30701, 1, 6), (30701, 1, 7), (30701, 1, 8), (30701, 1, 9), (30701, 1, 10), (30701, 1, 11), (30701, 2, 0), (30701, 2, 1), (30701, 2, 2), (30701, 2, 3), (30701, 2, 4), (30701, 2, 5), (30701, 2, 6), (30701, 2, 7), (30701, 2, 8), (30701, 2, 9), (30701, 2, 10), (30701, 2, 11), (30701, 3, 0), (30701, 3, 1), (30701, 3, 2), (30701, 3, 3), (30701, 3, 4), (30701, 3, 5), (30701, 3, 6), (30701, 3, 7), (30701, 3, 8), (30701, 3, 9), (30701, 3, 10), (30701, 3, 11), (30701, 4, 0), (30701, 4, 1), (30701, 4, 2), (30701, 4, 3), (30701, 4, 4), (30701, 4, 5), (30701, 4, 6), (30701, 4, 7), (30701, 4, 8), (30701, 4, 9), (30701, 4, 10), (30701, 4, 11), (30701, 5, 0), (30701, 5, 1), (30701, 5, 2), (30701, 5, 3), (30701, 5, 4), (30701, 5, 5), (30701, 5, 6), (30701, 5, 7), (30701, 5, 8), (30701, 5, 9), (30701, 5, 10), (30701, 5, 11), (30701, 6, 0), (30701, 6, 1), (30701, 6, 2), (30701, 6, 3), (30701, 6, 4), (30701, 6, 5), (30701, 6, 6), (30701, 6, 7), (30701, 6, 8), (30701, 6, 9), (30701, 6, 10), (30701, 6, 11), (30753, 0, 0), (30753, 1, 0), (30754, 0, 0), (30754, 1, 0), (30754, 1, 1), (30754, 1, 2), (30754, 1, 3), (30754, 1, 4), (30754, 1, 5), (30754, 1, 6), (30754, 1, 7), (30754, 1, 8), (30754, 1, 9), (30754, 1, 10), (30754, 1, 11), (30763, 0, 0), (30763, 0, 1), (30763, 0, 2), (30763, 0, 3), (30763, 0, 4), (30763, 0, 5), (30763, 0, 6), (30763, 0, 7), (30763, 0, 8), (30763, 0, 9), (30763, 0, 10), (30763, 0, 11), (30763, 1, 0), (31443, 0, 0), (31444, 0, 0), (31446, 0, 0));
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(30584,0,0,-971,-153,18414),
(30584,0,1,-840,-166,18414),
(30584,0,2,-737,-144,18414),
(30584,0,3,-685,-71,18414),
(30584,0,4,-691,50,18414),
(30584,0,5,-711,96,18414),
(30584,0,6,-803,159,18414),
(30584,0,7,-902,162,18414),
(30584,0,8,-1262,60,18414),
(30584,0,9,-1292,-55,18414),
(30584,0,10,-1262,-160,18414),
(30584,0,11,-1120,-190,18414),
(30584,1,0,-1465,-254,18414),
(30585,0,0,-1465,-254,18414),
(30585,1,0,-1117,1397,18414),
(30586,0,0,-1377,-447,18414),
(30586,0,1,-1334,-440,18414),
(30586,0,2,-1212,-384,18414),
(30586,0,3,-1186,-345,18414),
(30586,0,4,-1186,-312,18414),
(30586,0,5,-1209,-272,18414),
(30586,0,6,-1308,-183,18414),
(30586,0,7,-1351,-167,18414),
(30586,0,8,-1394,-190,18414),
(30586,0,9,-1460,-348,18414),
(30586,0,10,-1460,-384,18414),
(30586,0,11,-1414,-434,18414),
(30586,1,0,-1465,-254,18414),
(30588,0,0,-1334,-58,18414),
(30588,0,1,-1285,-38,18414),
(30588,0,2,-1272,7,18414),
(30588,0,3,-1272,40,18414),
(30588,0,4,-1288,83,18414),
(30588,0,5,-1338,123,18414),
(30588,0,6,-1421,113,18414),
(30588,0,7,-1450,57,18414),
(30588,0,8,-1447,20,18414),
(30588,0,9,-1450,-5,18414),
(30588,0,10,-1414,-31,18414),
(30588,0,11,-1377,-48,18414),
(30588,1,0,-1465,-254,18414),
(30598,0,0,-1465,-254,18414),
(30598,1,0,-1621,-183,18414),
(30598,1,1,-1585,-183,18414),
(30598,1,2,-1546,-160,18414),
(30598,1,3,-1542,-127,18414),
(30598,1,4,-1542,-107,18414),
(30598,1,5,-1556,24,18414),
(30598,1,6,-1589,37,18414),
(30598,1,7,-1628,40,18414),
(30598,1,8,-1638,20,18414),
(30598,1,9,-1674,-97,18414),
(30598,1,10,-1671,-147,18414),
(30598,1,11,-1658,-170,18414),
(30598,2,0,-1519,-530,18414),
(30598,2,1,-1480,-530,18414),
(30598,2,2,-1440,-513,18414),
(30598,2,3,-1427,-460,18414),
(30598,2,4,-1433,-424,18414),
(30598,2,5,-1460,-417,18414),
(30598,2,6,-1470,-411,18414),
(30598,2,7,-1496,-394,18414),
(30598,2,8,-1543,-384,18414),
(30598,2,9,-1585,-418,18414),
(30598,2,10,-1585,-487,18414),
(30598,2,11,-1546,-520,18414),
(30598,3,0,-1499,-299,18414),
(30598,3,1,-1466,-299,18414),
(30598,3,2,-1437,-272,18414),
(30598,3,3,-1437,-252,18414),
(30598,3,4,-1437,-226,18414),
(30598,3,5,-1450,-200,18414),
(30598,3,6,-1480,-200,18414),
(30598,3,7,-1499,-200,18414),
(30598,3,8,-1536,-206,18414),
(30598,3,9,-1556,-216,18414),
(30598,3,10,-1562,-256,18414),
(30598,3,11,-1532,-289,18414),
(30613,0,0,-1465,-254,18414),
(30613,1,0,-1684,-460,18414),
(30613,1,1,-1618,-444,18414),
(30613,1,2,-1542,-345,18414),
(30613,1,3,-1536,-328,18414),
(30613,1,4,-1532,-233,18414),
(30613,1,5,-1549,-186,18414),
(30613,1,6,-1592,-160,18414),
(30613,1,7,-1658,-160,18414),
(30613,1,8,-1720,-170,18414),
(30613,1,9,-1777,-243,18414),
(30613,1,10,-1777,-332,18414),
(30613,1,11,-1760,-408,18414),
(30658,0,0,-1465,-254,18414),
(30658,1,0,-2097,330,18414),
(30658,1,1,-1915,410,18414),
(30658,1,2,-1856,449,18414),
(30658,1,3,-1839,548,18414),
(30658,1,4,-1895,680,18414),
(30658,1,5,-2001,723,18414),
(30658,1,6,-2083,723,18414),
(30658,1,7,-2186,700,18414),
(30658,1,8,-2242,614,18414),
(30658,1,9,-2242,479,18414),
(30658,1,10,-2229,387,18414),
(30658,1,11,-2172,330,18414),
(30678,0,0,-1465,-254,18414),
(30678,1,0,-1685,-102,18414),
(30678,1,1,-1424,12,18414),
(30678,1,2,-1395,45,18414),
(30678,1,3,-1402,119,18414),
(30678,1,4,-1424,170,18414),
(30678,1,5,-1450,196,18414),
(30678,1,6,-1511,241,18414),
(30678,1,7,-1569,254,18414),
(30678,1,8,-1782,238,18414),
(30678,1,9,-1840,199,18414),
(30678,1,10,-1837,154,18414),
(30678,1,11,-1750,-83,18414),
(30698,0,0,-1504,-215,18414),
(30698,1,0,-1720,-223,18414),
(30698,1,1,-1687,-223,18414),
(30698,1,2,-1651,-215,18414),
(30698,1,3,-1622,-186,18414),
(30698,1,4,-1610,-121,18414),
(30698,1,5,-1626,-76,18414),
(30698,1,6,-1655,-51,18414),
(30698,1,7,-1708,-51,18414),
(30698,1,8,-1737,-71,18414),
(30698,1,9,-1757,-104,18414),
(30698,1,10,-1761,-149,18414),
(30698,1,11,-1745,-198,18414),
(30698,2,0,-1761,137,18414),
(30698,2,1,-1728,145,18414),
(30698,2,2,-1692,178,18414),
(30698,2,3,-1687,231,18414),
(30698,2,4,-1704,255,18414),
(30698,2,5,-1728,272,18414),
(30698,2,6,-1773,288,18414),
(30698,2,7,-1794,288,18414),
(30698,2,8,-1835,284,18414),
(30698,2,9,-1843,235,18414),
(30698,2,10,-1835,178,18414),
(30698,2,11,-1814,145,18414),
(30700,0,0,-1465,-254,18414),
(30700,1,0,-1299,-380,18414),
(30701,0,0,-1396,-202,18414),
(30701,1,0,-1270,-57,18414),
(30701,1,1,-1189,-9,18414),
(30701,1,2,-1421,457,18414),
(30701,1,3,-1489,576,18414),
(30701,1,4,-1563,641,18414),
(30701,1,5,-1734,757,18414),
(30701,1,6,-1843,802,18414),
(30701,1,7,-1927,750,18414),
(30701,1,8,-1724,241,18414),
(30701,1,9,-1721,238,18414),
(30701,1,10,-1395,-16,18414),
(30701,1,11,-1341,-51,18414),
(30701,2,0,-1118,-586,18414),
(30701,2,1,-1067,-579,18414),
(30701,2,2,-1018,-541,18414),
(30701,2,3,-999,-515,18414),
(30701,2,4,-983,-450,18414),
(30701,2,5,-1002,-383,18414),
(30701,2,6,-1118,-251,18414),
(30701,2,7,-1154,-247,18414),
(30701,2,8,-1199,-257,18414),
(30701,2,9,-1234,-296,18414),
(30701,2,10,-1231,-331,18414),
(30701,2,11,-1173,-550,18414),
(30701,3,0,-1830,1875,18414),
(30701,3,1,-1772,1906,18414),
(30701,3,2,-1509,2170,18414),
(30701,3,3,-1392,2308,18414),
(30701,3,4,-1361,2353,18414),
(30701,3,5,-1352,2425,18414),
(30701,3,6,-1366,2478,18414),
(30701,3,7,-1406,2523,18414),
(30701,3,8,-1500,2550,18414),
(30701,3,9,-1920,2040,18414),
(30701,3,10,-1933,1973,18414),
(30701,3,11,-1897,1902,18414),
(30701,4,0,-1955,789,18414),
(30701,4,1,-1902,861,18414),
(30701,4,2,-1929,1388,18414),
(30701,4,3,-1973,1442,18414),
(30701,4,4,-2049,1397,18414),
(30701,4,5,-2103,1312,18414),
(30701,4,6,-2130,1263,18414),
(30701,4,7,-2152,1178,18414),
(30701,4,8,-2148,1048,18414),
(30701,4,9,-2121,968,18414),
(30701,4,10,-2054,878,18414),
(30701,4,11,-2005,829,18414),
(30701,5,0,-946,-1096,18414),
(30701,5,1,-901,-1038,18414),
(30701,5,2,-870,-948,18414),
(30701,5,3,-874,-863,18414),
(30701,5,4,-919,-792,18414),
(30701,5,5,-954,-760,18414),
(30701,5,6,-1008,-716,18414),
(30701,5,7,-1080,-685,18414),
(30701,5,8,-1173,-667,18414),
(30701,5,9,-1236,-702,18414),
(30701,5,10,-1236,-765,18414),
(30701,5,11,-1044,-1122,18414),
(30701,6,0,-1875,1531,18414),
(30701,6,1,-1853,1598,18414),
(30701,6,2,-1853,1665,18414),
(30701,6,3,-1951,1982,18414),
(30701,6,4,-1996,2036,18414),
(30701,6,5,-2054,2063,18414),
(30701,6,6,-2112,2036,18414),
(30701,6,7,-2130,1929,18414),
(30701,6,8,-2112,1835,18414),
(30701,6,9,-2103,1803,18414),
(30701,6,10,-2014,1567,18414),
(30701,6,11,-1973,1513,18414),
(30753,0,0,-1470,-255,18414),
(30753,1,0,-1487,-277,18414),
(30754,0,0,-1470,-255,18414),
(30754,1,0,-1205,-186,18414),
(30754,1,1,-1160,-177,18414),
(30754,1,2,-1141,-128,18414),
(30754,1,3,-1215,164,18414),
(30754,1,4,-1250,219,18414),
(30754,1,5,-1321,270,18414),
(30754,1,6,-1350,277,18414),
(30754,1,7,-1418,277,18414),
(30754,1,8,-1431,222,18414),
(30754,1,9,-1424,186,18414),
(30754,1,10,-1260,-148,18414),
(30754,1,11,-1231,-180,18414),
(30763,0,0,-1626,858,18414),
(30763,0,1,-1388,858,18414),
(30763,0,2,-1298,915,18414),
(30763,0,3,-1220,1095,18414),
(30763,0,4,-1298,1239,18414),
(30763,0,5,-1330,1370,18414),
(30763,0,6,-1366,1578,18414),
(30763,0,7,-1441,1659,18414),
(30763,0,8,-1577,1661,18414),
(30763,0,9,-1835,1607,18414),
(30763,0,10,-1896,1451,18414),
(30763,0,11,-1826,1148,18414),
(30763,1,0,-1395,-202,18414),
(31443,0,0,-1471,-260,18414),
(31444,0,0,-1471,-260,18414),
(31446,0,0,-1471,-260,18414);

-- pool_quest: 14 rows
DELETE FROM `pool_quest` WHERE `entry` IN (30584, 30585, 30586, 30588, 30598, 30613, 30658, 30678, 30698, 30700, 30701, 30753, 30754, 30763);
INSERT INTO `pool_quest` (`entry`, `pool_entry`, `description`) VALUES
(30584,81209,'Shocking!'),
(30585,81209,'What Lurks Below'),
(30586,81209,'Jagged Abalone'),
(30588,81209,'Fishing for a Bruising'),
(30598,81209,'Who Knew Fish Liked Eggs?'),
(30613,81209,'Armored Carp'),
(30658,81209,'Huff & Puff'),
(30678,81209,'Like Bombing Fish In A Barrel'),
(30698,81209,'Scavenger Hunt'),
(30700,81209,'Snapclaw'),
(30701,81209,'Viseclaw Soup'),
(30753,81209,'Jumping the Shark'),
(30754,81209,'Bright Bait'),
(30763,81209,'Piranha!');

-- creature_loot_template: 3 rows
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((59689, 80262, 0, 0), (59689, 870230, 870230, 0), (59689, 870730, 870730, 0));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(59689,80262,0,100,1,1,0,1,1,NULL),
(59689,870230,870230,6,0,1,0,1,1,'Krasarang Wilds 230 gear ladder'),
(59689,870730,870730,0.5,0,1,0,1,1,'Krasarang Wilds 230 world epic');

-- creature_text: 1 rows
DELETE FROM `creature_text` WHERE (`CreatureID`, `GroupID`, `ID`) IN ((59689, 0, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(59689,0,0,'Who dares disturb my eternal slumber?!',14,0,100,0,0,0,0,0,'');

-- smart_scripts: 2 rows
DELETE FROM `smart_scripts` WHERE (`entryorguid`, `source_type`, `id`, `link`) IN ((59689, 0, 0, 0), (211160, 1, 0, 0));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(59689,0,0,0,0,0,100,0,3000,5000,8000,11000,0,0,11,124854,0,0,0,0,0,2,0,0,0,0,0,0,0,0,'Narjon the Gulper - In Combat - Cast ''Water Bolt'' (DC)'),
(211160,1,0,0,70,0,100,0,2,0,0,0,0,0,33,59828,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Pristine Crane Egg - On Loot State Activated - Quest Credit ''Who Knew Fish Liked Eggs?'' (DC)');

-- conditions: 5 rows
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`) IN ((13, 1, 115369, 0, 0, 31, 0, 3, 59936, 0), (13, 1, 115369, 0, 1, 31, 0, 3, 60037, 0), (13, 1, 116113, 0, 0, 31, 0, 3, 60278, 0), (17, 0, 115027, 0, 0, 9, 0, 30598, 0, 0), (18, 60408, 46598, 0, 0, 9, 0, 30753, 0, 0));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17,0,115027,0,0,9,0,30598,0,0,0,0,0,'','Pristine Crane Egg - only while quest 30598 is taken (DC)'),
(13,1,115369,0,0,31,0,3,59936,0,0,0,0,'','Spear Fish - hits 59936 only (DC)'),
(13,1,115369,0,1,31,0,3,60037,0,0,0,0,'','Spear Fish - hits 60037 only (DC)'),
(13,1,116113,0,0,31,0,3,60278,0,0,0,0,'','Goblin Fishing Bomb Impact - hits Sting Rays only: its damage is far over the band (DC)'),
(18,60408,46598,0,0,9,0,30753,0,0,0,0,0,'','Frenzied Reef Shark - to ride only while quest 30753 is taken (DC)');

-- npc_spellclick_spells: 1 rows
DELETE FROM `npc_spellclick_spells` WHERE (`npc_entry`, `spell_id`) IN ((60408, 46598));
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(60408,46598,1,0);

-- gossip_menu_option: 1 rows
DELETE FROM `gossip_menu_option` WHERE (`MenuID`, `OptionID`) IN ((60674, 0));
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`, `ActionMenuID`, `ActionPoiID`, `BoxCoded`, `BoxMoney`, `BoxText`, `BoxBroadcastTextID`, `VerifiedBuild`) VALUES
(60674,0,0,'The shark is gone. Can you throw in some more chum?',0,1,1,0,0,0,0,'',0,0);

-- spell_script_names: 4 rows
DELETE FROM `spell_script_names` WHERE (`spell_id`, `ScriptName`) IN ((115369, 'spell_anglers_spear_fish'), (116533, 'spell_anglers_shark_ride'), (116543, 'spell_anglers_shark_ride'), (116671, 'spell_anglers_shark_ride'));
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(116533,'spell_anglers_shark_ride'),
(116543,'spell_anglers_shark_ride'),
(116671,'spell_anglers_shark_ride'),
(115369,'spell_anglers_spear_fish');

-- gameobject_template: 1 rows
DELETE FROM `gameobject_template` WHERE `entry` IN (211169);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(211169,25,6435,'Crane Yolk Pool','','','',1,8,41495,3,4,1628,'','',0);

-- gameobject_loot_template: 1 rows
DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((41495, 80310));
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(41495,80310,0,100,1,1,0,1,1,'Crane Yolk Pool - Silver Goby of 30598 (DC)');

-- gameobject_loot_template: 1 rows replaced by the ones above
DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((41485, 80310));

-- npc_vendor: 1 rows replaced by the ones above
DELETE FROM `npc_vendor` WHERE (`entry`, `item`, `ExtendedCost`) IN ((63721, 93225, 0));

-- creature_template: 2 live rows changed
UPDATE `creature_template` SET `minlevel` = 229, `maxlevel` = 231, `DamageModifier` = 1.4035, `HealthModifier` = 2.9337, `ScriptName` = 'npc_anglers_frenzied_reef_shark', `npcflag` = 16777216 WHERE `entry` = 60408;
UPDATE `creature_template` SET `ScriptName` = 'npc_anglers_marsock' WHERE `entry` = 60674;

-- gameobject_template: 2 live rows changed
UPDATE `gameobject_template` SET `ScriptName` = 'go_anglers_mysterious_whirlpool' WHERE `entry` = 211112;
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 211160;

-- fishing_loot_template: 9 live rows changed
UPDATE `fishing_loot_template` SET `Chance` = 40, `Comment` = 'Dojani Eel of 30584 (DC: 4 percent in the dump)' WHERE `Entry` = 6134 AND `Item` = 80260;
UPDATE `fishing_loot_template` SET `Chance` = 40, `Comment` = 'Wolf Piranha of 30763 (DC: 2 percent in the dump)' WHERE `Entry` = 6134 AND `Item` = 81122;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 5805 AND `Item` = 86542;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 5805 AND `Item` = 86545;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 6134 AND `Item` = 86542;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 6134 AND `Item` = 86545;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 5841 AND `Item` = 86542;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 5841 AND `Item` = 86544;
UPDATE `fishing_loot_template` SET `QuestRequired` = 0 WHERE `Entry` = 5841 AND `Item` = 86545;

-- item_template: 3 live rows changed
UPDATE `item_template` SET `startquest` = 31443 WHERE `entry` = 86542;
UPDATE `item_template` SET `startquest` = 31444 WHERE `entry` = 86544;
UPDATE `item_template` SET `startquest` = 31446 WHERE `entry` = 86545;

-- gameobject: 30 live rows changed
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416336 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416348 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416446 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416447 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416449 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416450 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416452 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416460 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416463 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416464 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416465 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416466 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416478 AND `id` = 211474;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416998 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4416999 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417000 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417001 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417003 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417004 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417005 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417006 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417007 AND `id` = 211118;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417008 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417009 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417011 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417012 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417014 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417015 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417016 AND `id` = 211160;
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `guid` = 4417017 AND `id` = 211160;
