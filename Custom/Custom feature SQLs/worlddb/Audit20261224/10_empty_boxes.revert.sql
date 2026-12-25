-- Takes 10_empty_boxes.sql back (database: acore_world, 2026-12-24)

DELETE FROM `item_loot_template` WHERE `Entry` IN (60681, 63349, 67414, 69999, 104263);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 99511 AND `SourceId` = 0 AND `ElseGroup` = 0;

UPDATE `smart_scripts` SET `action_type` = 85, `action_param1` = 98151, `action_param2` = 0, `action_param3` = 0, `action_param6` = 0, `comment` = '' WHERE `entryorguid` = 3652467 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 19 AND `event_param1` = 29143;

UPDATE `quest_template` SET `RewardSpell` = 111186 WHERE `ID` = 29984;
UPDATE `quest_template` SET `RewardSpell` = 111255 WHERE `ID` = 29988;
UPDATE `quest_template` SET `RewardSpell` = 109506 WHERE `ID` = 30074;
UPDATE `quest_template` SET `RewardSpell` = 116630 WHERE `ID` = 30671;
