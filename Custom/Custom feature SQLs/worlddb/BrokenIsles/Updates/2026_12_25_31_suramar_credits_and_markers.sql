-- Broken Isles, update 31: two quests only one player could do, and hand-in markers in the wrong place.
-- 1. Subject 16 (41704): First Arcanist Thalyssra gave the credit once after each start of the server, to whoever came by.
--    Now to everybody who has the quest. 17 later quests of Suramar hang on it.
UPDATE `smart_scripts` SET `event_flags` = 0, `event_param3` = 2000, `event_param4` = 2000, `target_type` = 7, `target_param1` = 0, `comment` = 'First Arcanist Thalyssra - Within 10 Range Out of Combat LoS - Quest Credit 104618 (Subject 16) (DC)' WHERE `entryorguid` = 97140 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 10;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 97140 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 97140, 0, 0, 9, 0, 41704, 0, 0, 0, 0, 0, '', 'First Arcanist Thalyssra - Quest credit only for players on Subject 16 (DC)');
-- 2. Homeward Bounding (41453): the Lost Owlkitten walked home once and stayed at the end of the bridge. Now it starts only
--    for a player with the quest, and is back at its start 13 seconds after it came home.
UPDATE `smart_scripts` SET `link` = 2 WHERE `entryorguid` = 104478 AND `source_type` = 0 AND `id` = 1 AND `event_type` = 40;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104478 AND `source_type` = 0 AND `id` = 2;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(104478, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 8000, 5, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Owlkitten - Linked - Despawn, Back in 5 Seconds (DC)');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 104478 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 104478, 0, 0, 9, 0, 41453, 0, 0, 0, 0, 0, '', 'Lost Owlkitten - Starts only for players on Homeward Bounding (DC)');
-- 3. Quest markers on the map: the hand-in marker stood 41 to 4,341 yards away from the one who takes the quest.
UPDATE `quest_poi_points` SET `X` = -378, `Y` = 7143 WHERE `QuestID` = 36920 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -413 AND `Y` = 7112; -- From Within: Kor'vas Bloodthorn
UPDATE `quest_poi_points` SET `X` = 184, `Y` = 6342 WHERE `QuestID` = 37468 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 47 AND `Y` = 6290; -- Into the Academy: Thyrillion
UPDATE `quest_poi_points` SET `X` = -212, `Y` = 7365 WHERE `QuestID` = 37656 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -294 AND `Y` = 7334; -- Fel Machinations: Kor'vas Bloodthorn
UPDATE `quest_poi_points` SET `X` = 612, `Y` = 6673 WHERE `QuestID` = 38014 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 628 AND `Y` = 6560; -- Feasting on the Dragon: Archmage Khadgar
UPDATE `quest_poi_points` SET `X` = 3215, `Y` = 3087 WHERE `QuestID` = 38035 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -841 AND `Y` = 4634; -- A Royal Summons: Genn Greymane
UPDATE `quest_poi_points` SET `X` = 1652, `Y` = 6867 WHERE `QuestID` = 38143 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1729 AND `Y` = 6832; -- Awakening the Archdruid: Koda Steelclaw
UPDATE `quest_poi_points` SET `X` = 1813, `Y` = 6870 WHERE `QuestID` = 38147 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1965 AND `Y` = 6911; -- Entangled Dreams: Koda Steelclaw
UPDATE `quest_poi_points` SET `X` = 2611, `Y` = 6745 WHERE `QuestID` = 38148 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2656 AND `Y` = 6683; -- Return to the Grove: Malfurion Stormrage
UPDATE `quest_poi_points` SET `X` = -424, `Y` = 5794 WHERE `QuestID` = 38232 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -451 AND `Y` = 5716; -- Minion! Kill Them!: Daglop
UPDATE `quest_poi_points` SET `X` = -424, `Y` = 5794 WHERE `QuestID` = 38232 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = -451 AND `Y` = 5716; -- Minion! Kill Them!: Daglop
UPDATE `quest_poi_points` SET `X` = 2611, `Y` = 6745 WHERE `QuestID` = 38322 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2610 AND `Y` = 6694; -- Return to the Grove: Malfurion Stormrage
UPDATE `quest_poi_points` SET `X` = 2611, `Y` = 6745 WHERE `QuestID` = 38323 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2610 AND `Y` = 6694; -- Return to the Grove: Malfurion Stormrage
UPDATE `quest_poi_points` SET `X` = 2348, `Y` = 2388 WHERE `QuestID` = 38342 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2427 AND `Y` = 2363; -- Another Way: Commander Lorna Crowley
UPDATE `quest_poi_points` SET `X` = 4348, `Y` = 2832 WHERE `QuestID` = 38362 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3979 AND `Y` = 2897; -- A Grim Trophy: Nathanos Blightcaller
UPDATE `quest_poi_points` SET `X` = -424, `Y` = 5794 WHERE `QuestID` = 38460 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -451 AND `Y` = 5716; -- Let's Make A Deal: Daglop
UPDATE `quest_poi_points` SET `X` = 2739, `Y` = 6293 WHERE `QuestID` = 38595 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2637 AND `Y` = 6715; -- Malfurion's Fury: Ysera
UPDATE `quest_poi_points` SET `X` = 2495, `Y` = 2303 WHERE `QuestID` = 38612 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2551 AND `Y` = 2327; -- A Grapple a Day: Dread-Rider Cullen
UPDATE `quest_poi_points` SET `X` = 2495, `Y` = 2303 WHERE `QuestID` = 38616 AND `Idx1` = 3 AND `Idx2` = 0 AND `X` = 2551 AND `Y` = 2327; -- Built to Scale: Dread-Rider Cullen
UPDATE `quest_poi_points` SET `X` = 3018, `Y` = 7355 WHERE `QuestID` = 38691 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2788 AND `Y` = 7254; -- Jarod's Mission: Commander Jarod Shadowsong
UPDATE `quest_poi_points` SET `X` = 3018, `Y` = 7355 WHERE `QuestID` = 38714 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3072 AND `Y` = 7377; -- Maiev's Trail: Commander Jarod Shadowsong
UPDATE `quest_poi_points` SET `X` = 3018, `Y` = 7355 WHERE `QuestID` = 38715 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3053 AND `Y` = 7406; -- The Rook's Guard: Commander Jarod Shadowsong
UPDATE `quest_poi_points` SET `X` = 3338, `Y` = 7370 WHERE `QuestID` = 38717 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3252 AND `Y` = 7280; -- Black Rook Prison: Commander Jarod Shadowsong
UPDATE `quest_poi_points` SET `X` = 3866, `Y` = 4516 WHERE `QuestID` = 38916 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3848 AND `Y` = 4476; -- Secrets of Highmountain: Spiritwalker Ebonhorn
UPDATE `quest_poi_points` SET `X` = 2033, `Y` = 6644 WHERE `QuestID` = 39032 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1936 AND `Y` = 6656; -- A Summons from Saylanna: Saylanna Riverbreeze
UPDATE `quest_poi_points` SET `X` = 5870, `Y` = 4578 WHERE `QuestID` = 39426 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 5830 AND `Y` = 4607; -- Blood Debt: Navarrogg
UPDATE `quest_poi_points` SET `X` = 4057, `Y` = 4373 WHERE `QuestID` = 39572 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 4231 AND `Y` = 4861; -- Moozy's Adventure: Sella Waterwise
UPDATE `quest_poi_points` SET `X` = 3405, `Y` = 4186 WHERE `QuestID` = 39578 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3420 AND `Y` = 4294; -- Titanic Showdown: Spiritwalker Ebonhorn
UPDATE `quest_poi_points` SET `X` = 4818, `Y` = 4786 WHERE `QuestID` = 39764 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 4723 AND `Y` = 4776; -- Shiny, But Deadly: Apprentice Rosalyn
UPDATE `quest_poi_points` SET `X` = 4994, `Y` = 3778 WHERE `QuestID` = 39769 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 4880 AND `Y` = 3796; -- The Gates of Wax: Bluewax Gatekeeper
UPDATE `quest_poi_points` SET `X` = 3659, `Y` = 3918 WHERE `QuestID` = 39777 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3946 AND `Y` = 3917; -- Buy Us Time: Jale Rivermane
UPDATE `quest_poi_points` SET `X` = 3944, `Y` = 3923 WHERE `QuestID` = 39780 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3662 AND `Y` = 3928; -- The Underking: Mayla Highmountain
UPDATE `quest_poi_points` SET `X` = 6447, `Y` = 4668 WHERE `QuestID` = 40047 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 6210 AND `Y` = 4184; -- I'll Huff, I'll Puff...: King Mrgl-Mrgl
UPDATE `quest_poi_points` SET `X` = 6447, `Y` = 4668 WHERE `QuestID` = 40102 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 6210 AND `Y` = 4184; -- Murlocs: The Next Generation: King Mrgl-Mrgl
UPDATE `quest_poi_points` SET `X` = 4500, `Y` = 4859 WHERE `QuestID` = 40170 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 4819 AND `Y` = 6388; -- Amateur Hour: Hemet Nesingwary
UPDATE `quest_poi_points` SET `X` = 3652, `Y` = 4341 WHERE `QuestID` = 40219 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3471 AND `Y` = 4251; -- In Defiance of Deathwing: Spiritwalker Ebonhorn
UPDATE `quest_poi_points` SET `X` = 3652, `Y` = 4341 WHERE `QuestID` = 40219 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3471 AND `Y` = 4251; -- In Defiance of Deathwing: Spiritwalker Ebonhorn
UPDATE `quest_poi_points` SET `X` = 1822, `Y` = 3930 WHERE `QuestID` = 40227 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1913 AND `Y` = 4117; -- Bad Intentions: Thaedris Feathersong
UPDATE `quest_poi_points` SET `X` = 5870, `Y` = 4578 WHERE `QuestID` = 40229 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 5775 AND `Y` = 4677; -- Step into the Dark: Navarrogg
UPDATE `quest_poi_points` SET `X` = 6447, `Y` = 4668 WHERE `QuestID` = 40230 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 6210 AND `Y` = 4184; -- Oh, the Clawdacity!: King Mrgl-Mrgl
UPDATE `quest_poi_points` SET `X` = 1258, `Y` = 2646 WHERE `QuestID` = 40334 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 973 AND `Y` = 2607; -- Fisherman's Tonic: Brandolf
UPDATE `quest_poi_points` SET `X` = 1167, `Y` = 4563 WHERE `QuestID` = 40424 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1257 AND `Y` = 4722; -- A Desperate Journey: Astoril
UPDATE `quest_poi_points` SET `X` = 1167, `Y` = 4563 WHERE `QuestID` = 40424 AND `Idx1` = 2 AND `Idx2` = 0 AND `X` = 1189 AND `Y` = 4655; -- A Desperate Journey: Astoril
UPDATE `quest_poi_points` SET `X` = 3926, `Y` = 3924 WHERE `QuestID` = 40594 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3721 AND `Y` = 3931; -- Justice Rains from Above: Lasan Skyhorn
UPDATE `quest_poi_points` SET `X` = 1675, `Y` = 4564 WHERE `QuestID` = 40796 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1675 AND `Y` = 4973; -- Lingering on the Edge: Absolon
UPDATE `quest_poi_points` SET `X` = -378, `Y` = 7143 WHERE `QuestID` = 40815 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -413 AND `Y` = 7112; -- From Within: Kor'vas Bloodthorn
UPDATE `quest_poi_points` SET `X` = 1530, `Y` = 5812 WHERE `QuestID` = 41143 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1642 AND `Y` = 5664; -- Mglrgrs Of Our Grmlgrlr: Mr. Mrglglrm
UPDATE `quest_poi_points` SET `X` = 2301, `Y` = 5233 WHERE `QuestID` = 41197 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2317 AND `Y` = 5482; -- You've Got to Be Kitten Me Right Meow: Mardranel Forestheart
UPDATE `quest_poi_points` SET `X` = 2320, `Y` = 5473 WHERE `QuestID` = 41453 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2260 AND `Y` = 5298; -- Homeward Bounding: the end of the bridge
UPDATE `quest_poi_points` SET `X` = 2301, `Y` = 5233 WHERE `QuestID` = 41462 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2324 AND `Y` = 5470; -- Trouble Has Huge Feet: Mardranel Forestheart
UPDATE `quest_poi_points` SET `X` = 1315, `Y` = 4413 WHERE `QuestID` = 41607 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1479 AND `Y` = 4410; -- Taking a Promenade: Naltethis
UPDATE `quest_poi_points` SET `X` = 813, `Y` = 4346 WHERE `QuestID` = 41916 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1482 AND `Y` = 4407; -- A Better Future: Apprentice Ardrias
UPDATE `quest_poi_points` SET `X` = 3944, `Y` = 3923 WHERE `QuestID` = 42088 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 3884 AND `Y` = 3990; -- Evacuate Snowmane: Mayla Highmountain
UPDATE `quest_poi_points` SET `X` = -424, `Y` = 5794 WHERE `QuestID` = 42238 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -451 AND `Y` = 5716; -- Missing Demon: Daglop
UPDATE `quest_poi_points` SET `X` = 1530, `Y` = 5815 WHERE `QuestID` = 42728 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1455 AND `Y` = 5800; -- A Mlrglrmg For Grlmrgl: Mrgrlilgrl
UPDATE `quest_poi_points` SET `X` = 1524, `Y` = 3544 WHERE `QuestID` = 42835 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1334 AND `Y` = 3488; -- The Old Fashioned Way: Margaux
UPDATE `quest_poi_points` SET `X` = 1142, `Y` = 4257 WHERE `QuestID` = 43317 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 969 AND `Y` = 4485; -- In the Bag: Ly'leth Lunastre
UPDATE `quest_poi_points` SET `X` = 1204, `Y` = 4248 WHERE `QuestID` = 43813 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1142 AND `Y` = 4256; -- Sanctum of Order Teleporter Online!: Unpowered Telemancy Beacon
UPDATE `quest_poi_points` SET `X` = -378, `Y` = 7143 WHERE `QuestID` = 44140 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -413 AND `Y` = 7112; -- From Within: Kor'vas Bloodthorn
UPDATE `quest_poi_points` SET `X` = 1235, `Y` = 4214 WHERE `QuestID` = 44832 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1279 AND `Y` = 4205; -- Scouting the Breach: Arcanist Valtrois
UPDATE `quest_poi_points` SET `X` = 1722, `Y` = 4604 WHERE `QuestID` = 44870 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1776 AND `Y` = 4627; -- Mouths to Feed: Arcanist Valtrois
UPDATE `quest_poi_points` SET `X` = 1675, `Y` = 4564 WHERE `QuestID` = 45056 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1551 AND `Y` = 4464; -- Noressa: Absolon
UPDATE `quest_poi_points` SET `X` = 1675, `Y` = 4564 WHERE `QuestID` = 45056 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1675 AND `Y` = 4973; -- Noressa: Absolon
UPDATE `quest_poi_points` SET `X` = 1777, `Y` = 4624 WHERE `QuestID` = 45067 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 1719 AND `Y` = 4597; -- Telemantic Expanse: Chief Telemancer Oculeth
-- The map page of the markers that moved to another zone.
UPDATE `quest_poi` SET `WorldMapAreaId` = 1228 WHERE `QuestID` = 38035 AND `id` = 0 AND `WorldMapAreaId` = 1226; -- A Royal Summons
-- Goal markers: three quests in the Moon Guard Stronghold pointed at Black Rook Hold, others showed another goal's place.
DELETE FROM `quest_poi_points` WHERE `QuestID` = 44827 AND `Idx1` = 1; -- Citizens' Army
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(44827, 1, 0, 2580, 4688, 26972),
(44827, 1, 1, 2714, 4600, 26972),
(44827, 1, 2, 2817, 4635, 26972),
(44827, 1, 3, 2823, 4640, 26972),
(44827, 1, 4, 2866, 4709, 26972),
(44827, 1, 5, 2800, 4975, 26972),
(44827, 1, 6, 2744, 5072, 26972),
(44827, 1, 7, 2718, 5085, 26972),
(44827, 1, 8, 2594, 4902, 26972);
UPDATE `quest_poi` SET `WorldMapAreaId` = 1232 WHERE `QuestID` = 44827 AND `id` = 1 AND `WorldMapAreaId` = 1229; -- Citizens' Army
UPDATE `quest_poi_points` SET `X` = 2676, `Y` = 4765 WHERE `QuestID` = 44829 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = 2984 AND `Y` = 7401; -- We Need Weapons: a weapon cache
UPDATE `quest_poi` SET `WorldMapAreaId` = 1232 WHERE `QuestID` = 44829 AND `id` = 0 AND `WorldMapAreaId` = 1229; -- We Need Weapons
UPDATE `quest_poi_points` SET `X` = 2743, `Y` = 5158 WHERE `QuestID` = 44829 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 3145 AND `Y` = 7315; -- We Need Weapons: a weapon cache
UPDATE `quest_poi` SET `WorldMapAreaId` = 1232 WHERE `QuestID` = 44829 AND `id` = 1 AND `WorldMapAreaId` = 1229; -- We Need Weapons
UPDATE `quest_poi_points` SET `X` = 2798, `Y` = 4973 WHERE `QuestID` = 44829 AND `Idx1` = 2 AND `Idx2` = 0 AND `X` = 3155 AND `Y` = 7149; -- We Need Weapons: a weapon cache
UPDATE `quest_poi` SET `WorldMapAreaId` = 1232 WHERE `QuestID` = 44829 AND `id` = 2 AND `WorldMapAreaId` = 1229; -- We Need Weapons
DELETE FROM `quest_poi_points` WHERE `QuestID` = 44830 AND `Idx1` = 1; -- Learning From the Dead
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(44830, 1, 0, 2617, 4732, 26972),
(44830, 1, 1, 2673, 4654, 26972),
(44830, 1, 2, 2783, 4675, 26972),
(44830, 1, 3, 2763, 4803, 26972),
(44830, 1, 4, 2648, 4794, 26972);
UPDATE `quest_poi` SET `WorldMapAreaId` = 1232 WHERE `QuestID` = 44830 AND `id` = 1 AND `WorldMapAreaId` = 1229; -- Learning From the Dead
UPDATE `quest_poi_points` SET `X` = 3048, `Y` = 7404 WHERE `QuestID` = 38715 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 2900 AND `Y` = 7347; -- The Rook's Guard: Starlys Strongbow
UPDATE `quest_poi_points` SET `X` = 2900, `Y` = 7347 WHERE `QuestID` = 38715 AND `Idx1` = 2 AND `Idx2` = 0 AND `X` = 3102 AND `Y` = 7244; -- The Rook's Guard: Kester Farseeker
UPDATE `quest_poi_points` SET `X` = 3053, `Y` = 7285 WHERE `QuestID` = 38715 AND `Idx1` = 3 AND `Idx2` = 0 AND `X` = 3016 AND `Y` = 7362; -- The Rook's Guard: Trelan Shieldbreaker
UPDATE `quest_poi_points` SET `X` = 2169, `Y` = 3471 WHERE `QuestID` = 40748 AND `Idx1` = 4 AND `Idx2` = 0 AND `X` = 2272 AND `Y` = 3588; -- Network Security: Warpcaster Thwen
UPDATE `quest_poi_points` SET `X` = 1626, `Y` = 4777 WHERE `QuestID` = 44790 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 1680 AND `Y` = 4819; -- Trial by Demonfire: Rozzeleth
UPDATE `quest_poi_points` SET `X` = 526, `Y` = 4253 WHERE `QuestID` = 41989 AND `Idx1` = 1 AND `Idx2` = 0 AND `X` = 532 AND `Y` = 4321; -- Blood of My Blood: Anarys Lunastre
UPDATE `quest_poi` SET `ObjectiveIndex` = 2 WHERE `QuestID` = 44719 AND `id` = 1 AND `ObjectiveIndex` = 1; -- Breaching the Sanctum: secure the breach
UPDATE `quest_poi` SET `ObjectiveIndex` = 1 WHERE `QuestID` = 44719 AND `id` = 2 AND `ObjectiveIndex` = 2; -- Breaching the Sanctum: enter the portal
