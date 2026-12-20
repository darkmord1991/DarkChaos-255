-- DarkChaos: the four Delivery quests on map 753 can be finished again (2026-12-20)
--
-- 28318/28451 A Delivery for Neeralak and 28319/28452 A Delivery for Xi'lun ended at Dragon-Lord Neeralak and
-- High Warlock Xi'lun, who are hostile here (faction 40): the Blackrock Disguise (spell 89261) was never ported,
-- so nobody could hand them in (19 and 18 characters hold the Horde ones complete, none rewarded).
-- Owner decision: walking up to the recipient (40 yards, line of sight) with the crate or orb counts as the
-- delivery; the quest is then handed in to the giver, Eitrigg (Horde) or Colonel Troteman (Alliance).
-- Characters that already hold one of them complete can hand it in to the giver at once.
-- Needs a worldserver restart. Re-runnable. Revert: 03_delivery_quests.revert.sql (run it alone).

-- The walk-up is an event objective now, so the crate or orb alone no longer completes the quest.
UPDATE `quest_template_addon` SET `SpecialFlags` = 2
    WHERE `ID` IN (28318, 28319, 28451, 28452) AND `SpecialFlags` = 0;

-- Hand-in moves to the quest giver.
DELETE FROM `creature_questender` WHERE `quest` IN (28318, 28319, 28451, 28452);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(48307, 28318),
(48307, 28319),
(48569, 28451),
(48569, 28452);

-- Quest log, request and reward texts in the giver's voice (the originals were Neeralak's and Xi'lun's lines).
UPDATE `quest_template` SET
    `LogDescription` = 'Sneak into the Skull Warren with the Crate of Sleeping Flamekin and get close to '
        'Dragon-Lord Neeralak, then return to Colonel Troteman at Morgan''s Vigil.',
    `AreaDescription` = 'Deliver the crate to Dragon-Lord Neeralak',
    `QuestCompletionLog` = 'Return to Colonel Troteman at Morgan''s Vigil in Burning Steppes.'
    WHERE `ID` = 28318;
UPDATE `quest_request_items` SET `CompletionText` = 'Did Neeralak take the crate?'
    WHERE `ID` = 28318;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'Neeralak took them for warlock imps? Ha! When that slumber sand wears off, the '
        'Skull Warren is going to fill up with very angry flamekin, and the dragon-lord will '
        'be the one explaining it to Xi''lun.$B$BGood work, soldier.'
    WHERE `ID` = 28318;
UPDATE `quest_template` SET
    `LogDescription` = 'Get the Clear Glass Orb to High Warlock Xi''lun atop Dreadmaul Rock in Burning '
        'Steppes, then return to Colonel Troteman at Morgan''s Vigil.',
    `AreaDescription` = 'Deliver the orb to High Warlock Xi''lun',
    `QuestCompletionLog` = 'Return to Colonel Troteman at Morgan''s Vigil in Burning Steppes.'
    WHERE `ID` = 28319;
UPDATE `quest_request_items` SET `CompletionText` = 'Well? Does Xi''lun have the orb?'
    WHERE `ID` = 28319;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'He has it, and he didn''t notice? Then his big summoning starts with a powerless '
        'ball of glass in front of the whole clan. I''d pay good gold to see his face when '
        'nothing answers.$B$BFine work.'
    WHERE `ID` = 28319;
UPDATE `quest_template` SET
    `LogDescription` = 'Sneak into the Skull Warren with the Crate of Sleeping Flamekin and get close to '
        'Dragon-Lord Neeralak, then return to Eitrigg at Flame Crest.',
    `AreaDescription` = 'Deliver the crate to Dragon-Lord Neeralak',
    `QuestCompletionLog` = 'Return to Eitrigg at Flame Crest in Burning Steppes.'
    WHERE `ID` = 28451;
UPDATE `quest_request_items` SET `CompletionText` = 'Did Neeralak take the crate?'
    WHERE `ID` = 28451;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'He took them for warlock imps? Good. When the slumber sand wears off, the Skull '
        'Warren will be full of angry flamekin, and Neeralak will have to answer to Xi''lun '
        'for it.$B$BYou did well.'
    WHERE `ID` = 28451;
UPDATE `quest_template` SET
    `LogDescription` = 'Get the Clear Glass Orb to High Warlock Xi''lun atop Dreadmaul Rock in Burning '
        'Steppes, then return to Eitrigg at Flame Crest.',
    `AreaDescription` = 'Deliver the orb to High Warlock Xi''lun',
    `QuestCompletionLog` = 'Return to Eitrigg at Flame Crest in Burning Steppes.'
    WHERE `ID` = 28452;
UPDATE `quest_request_items` SET `CompletionText` = 'Does Xi''lun have the orb?'
    WHERE `ID` = 28452;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'And he suspected nothing? Then let him chant over a ball of glass while his clan '
        'watches. A warlock who fails in front of his own people does not stay their leader '
        'for long.$B$BWell done.'
    WHERE `ID` = 28452;

-- Map markers: the hand-in point (POI 0) moves to the giver; POI 1 (event objective, index 16) marks the
--    recipient where the turn-in point used to be.
UPDATE `quest_poi_points` SET `X` = -8396, `Y` = -2786
    WHERE `QuestID` = 28318 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -7979 AND `Y` = -2676;
UPDATE `quest_poi_points` SET `X` = -8396, `Y` = -2786
    WHERE `QuestID` = 28319 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -7886 AND `Y` = -2660;
UPDATE `quest_poi_points` SET `X` = -7500, `Y` = -2189
    WHERE `QuestID` = 28451 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -7979 AND `Y` = -2676;
UPDATE `quest_poi_points` SET `X` = -7500, `Y` = -2189
    WHERE `QuestID` = 28452 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -7886 AND `Y` = -2660;
DELETE FROM `quest_poi` WHERE `QuestID` IN (28318, 28319, 28451, 28452) AND `id` = 1;
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`,
    `Flags`, `VerifiedBuild`) VALUES
(28318, 1, 16, 753, 1301, 0, 0, 1, 0),
(28319, 1, 16, 753, 1301, 0, 0, 1, 0),
(28451, 1, 16, 753, 1301, 0, 0, 1, 0),
(28452, 1, 16, 753, 1301, 0, 0, 1, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (28318, 28319, 28451, 28452) AND `Idx1` = 1;
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(28318, 1, 0, -7979, -2676, 0),
(28319, 1, 0, -7886, -2660, 0),
(28451, 1, 0, -7979, -2676, 0),
(28452, 1, 0, -7886, -2660, 0);

-- The walk-up credit: any player on the quest who comes within 40 yards in sight of the recipient.
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (48312, 48314) AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48314 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48312 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(48314, 0, 0, 0, 10, 0, 100, 0, 2, 40, 1000, 1000, 1, 0,
    15, 28318, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Dragon-Lord Neeralak - Player in Sight (40 yd) - Quest 28318 Event Credit'),
(48314, 0, 1, 0, 10, 0, 100, 0, 2, 40, 1000, 1000, 1, 0,
    15, 28451, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Dragon-Lord Neeralak - Player in Sight (40 yd) - Quest 28451 Event Credit'),
(48312, 0, 0, 0, 10, 0, 100, 0, 2, 40, 1000, 1000, 1, 0,
    15, 28319, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'High Warlock Xi''lun - Player in Sight (40 yd) - Quest 28319 Event Credit'),
(48312, 0, 1, 0, 10, 0, 100, 0, 2, 40, 1000, 1000, 1, 0,
    15, 28452, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'High Warlock Xi''lun - Player in Sight (40 yd) - Quest 28452 Event Credit');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1
    AND `SourceEntry` = 48314 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2
    AND `SourceEntry` = 48314 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1
    AND `SourceEntry` = 48312 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2
    AND `SourceEntry` = 48312 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 1, 48314, 0, 0, 9, 0, 28318, 0, 0, 0,
    0, 0, '', 'Dragon-Lord Neeralak - only for players on quest 28318'),
(22, 2, 48314, 0, 0, 9, 0, 28451, 0, 0, 0,
    0, 0, '', 'Dragon-Lord Neeralak - only for players on quest 28451'),
(22, 1, 48312, 0, 0, 9, 0, 28319, 0, 0, 0,
    0, 0, '', 'High Warlock Xi''lun - only for players on quest 28319'),
(22, 2, 48312, 0, 0, 9, 0, 28452, 0, 0, 0,
    0, 0, '', 'High Warlock Xi''lun - only for players on quest 28452');
