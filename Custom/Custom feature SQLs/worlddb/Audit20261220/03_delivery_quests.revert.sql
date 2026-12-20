-- DarkChaos: REVERT of 03_delivery_quests.sql (puts back the values read on 2026-12-20 before the change).
-- Run alone, then restart the worldserver.

UPDATE `quest_template_addon` SET `SpecialFlags` = 0
    WHERE `ID` IN (28318, 28319, 28451, 28452) AND `SpecialFlags` = 2;

DELETE FROM `creature_questender` WHERE `quest` IN (28318, 28319, 28451, 28452);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(48312, 28319),
(48312, 28452),
(48314, 28318),
(48314, 28451);

UPDATE `quest_template` SET
    `LogDescription` = 'Using your Blackrock Disguise, sneak into the Skull Warren and convince Dragon-Lord '
        'Neeralak to take your Crate of Sleeping Flamekin.  Speak with Colonel Troteman if '
        'you need a new Blackrock Disguise.',
    `AreaDescription` = '',
    `QuestCompletionLog` = 'Speak with Dragon-Lord Neeralak at the Skull Warren in Burning Steppes.'
    WHERE `ID` = 28318;
UPDATE `quest_request_items` SET `CompletionText` = 'What?'
    WHERE `ID` = 28318;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'What are these?  Oh, are these imps?$b$bI''m pretty sure that imps don''t just fall '
        'asleep in boxes!$b$bI''ll take your word for it, though.  I don''t understand any of '
        'this warlock crap.  Leave them in the corner.'
    WHERE `ID` = 28318;
UPDATE `quest_template` SET
    `LogDescription` = 'While using the Blackrock Disguise, deliver the Clear Glass Orb to High Warlock '
        'Xi''lun atop Dreadmaul Rock in Burning Steppes.',
    `AreaDescription` = '',
    `QuestCompletionLog` = 'Report to High Warlock Xi''lun at Dreadmaul Rock in Burning Steppes.'
    WHERE `ID` = 28319;
UPDATE `quest_request_items` SET `CompletionText` = 'I don''t have time for games, fool.  Get out of my sight.'
    WHERE `ID` = 28319;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'Pff!  You''re late!  Do you know how long I''ve been waiting for Ner''gosh to deliver '
        'this orb?$b$b<Xi''lun looks down at the orb, then up at you.>$b$bThere''s something '
        'strange about this orb... it''s too...$b$b<Xi''lun trails off.>$b$bNever mind, it '
        'must be my nerves talking.  Thank you for the delivery.  For blood and honor!'
    WHERE `ID` = 28319;
UPDATE `quest_template` SET
    `LogDescription` = 'Using your Blackrock Disguise, sneak into the Skull Warren and convince Dragon-Lord '
        'Neeralak to take your Crate of Sleeping Flamekin.  Speak with Eitrigg if you need a '
        'new Blackrock Disguise.',
    `AreaDescription` = '',
    `QuestCompletionLog` = 'Speak with Dragon-Lord Neeralak at the Skull Warren in Burning Steppes.'
    WHERE `ID` = 28451;
UPDATE `quest_request_items` SET `CompletionText` = 'What?'
    WHERE `ID` = 28451;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'What are these?  Oh, are these imps?$b$bI''m pretty sure that imps don''t just fall '
        'asleep in boxes!$b$bI''ll take your word for it, though.  I don''t understand any of '
        'this warlock crap.  Leave them in the corner.'
    WHERE `ID` = 28451;
UPDATE `quest_template` SET
    `LogDescription` = 'While using the Blackrock Disguise, deliver the Clear Glass Orb to High Warlock '
        'Xi''lun atop Dreadmaul Rock in Burning Steppes.  Speak with Eitrigg if you need a '
        'new Blackrock Disguise.',
    `AreaDescription` = '',
    `QuestCompletionLog` = 'Report to High Warlock Xi''lun at Dreadmaul Rock in Burning Steppes.'
    WHERE `ID` = 28452;
UPDATE `quest_request_items` SET `CompletionText` = 'I don''t have time for games, fool.  Get out of my sight.'
    WHERE `ID` = 28452;
UPDATE `quest_offer_reward` SET
    `RewardText` = 'Pff!  You''re late!  Do you know how long I''ve been waiting for Ner''gosh to deliver '
        'this orb?$b$b<Xi''lun looks down at the orb, then up at you.>$b$bThere''s something '
        'strange about this orb... it''s too...$b$b<Xi''lun trails off.>$b$bNever mind, it '
        'must be my nerves talking.  Thank you for the delivery.  For blood and honor!'
    WHERE `ID` = 28452;

UPDATE `quest_poi_points` SET `X` = -7979, `Y` = -2676
    WHERE `QuestID` = 28318 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -8396 AND `Y` = -2786;
UPDATE `quest_poi_points` SET `X` = -7886, `Y` = -2660
    WHERE `QuestID` = 28319 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -8396 AND `Y` = -2786;
UPDATE `quest_poi_points` SET `X` = -7979, `Y` = -2676
    WHERE `QuestID` = 28451 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -7500 AND `Y` = -2189;
UPDATE `quest_poi_points` SET `X` = -7886, `Y` = -2660
    WHERE `QuestID` = 28452 AND `Idx1` = 0 AND `Idx2` = 0 AND `X` = -7500 AND `Y` = -2189;
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (28318, 28319, 28451, 28452) AND `Idx1` = 1;
DELETE FROM `quest_poi` WHERE `QuestID` IN (28318, 28319, 28451, 28452) AND `id` = 1;

UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (48312, 48314) AND `AIName` = 'SmartAI';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48314 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48312 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1
    AND `SourceEntry` = 48314 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2
    AND `SourceEntry` = 48314 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1
    AND `SourceEntry` = 48312 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2
    AND `SourceEntry` = 48312 AND `SourceId` = 0;
