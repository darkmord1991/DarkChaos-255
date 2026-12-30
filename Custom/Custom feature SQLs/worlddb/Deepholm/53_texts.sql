-- Deepholm (map 646): missing quest texts and creature lines
--
-- Reads the reference databases cata_world and nelt_world on the same MySQL server.
-- Can be run again. Works from the next server start. Undo: 53_texts_revert.sql.

-- 23 quests had no text for the unfinished quest (all 23 rows are missing on our side).
DELETE FROM `quest_request_items` WHERE `ID` IN (26258, 26411, 26499, 26501, 26537, 26632, 26752, 26770, 26792, 26836, 26857, 26861, 26971, 27007, 27010, 27046, 27049, 27050, 27136, 27932, 27935, 28390, 28391);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, `VerifiedBuild`)
SELECT `ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`, 0 FROM `cata_world`.`quest_request_items` WHERE `ID` IN (26258, 26411, 26499, 26501, 26537, 26632, 26752, 26770, 26792, 26836, 26857, 26861, 26971, 27007, 27010, 27046, 27049, 27050, 27136, 27932, 27935, 28390, 28391);

-- Three quests had no text at the turn-in.
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27936, 28391, 28488);
INSERT INTO `quest_offer_reward` (`ID`, `RewardText`, `VerifiedBuild`)
SELECT `Id`, `OfferRewardText`, 0 FROM `nelt_world`.`quest_template` WHERE `Id` IN (27936, 28391, 28488);

-- 79 more lines that creatures pick from at random. BroadcastTextId stays 0: the numbers of the source mean other texts here.
DELETE FROM `creature_text` WHERE `CreatureID` IN (42788, 42900, 42916, 43138, 43170, 43229, 43456, 43836, 43984, 44352, 44353, 44631, 44633, 44647, 44835, 45034) AND `comment` = 'Deepholm more lines';
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT n.`entry`, n.`groupid`, n.`id`, n.`text`, n.`type`, n.`language`, n.`probability`, n.`emote`, n.`duration`, 0, 0, 0, 'Deepholm more lines'
FROM `nelt_world`.`creature_text` n LEFT JOIN `creature_text` o ON o.`CreatureID` = n.`entry` AND o.`GroupID` = n.`groupid` AND o.`ID` = n.`id`
WHERE n.`entry` IN (42788, 42900, 42916, 43138, 43170, 43229, 43456, 43836, 43984, 44352, 44353, 44631, 44633, 44647, 44835, 45034) AND o.`CreatureID` IS NULL;
