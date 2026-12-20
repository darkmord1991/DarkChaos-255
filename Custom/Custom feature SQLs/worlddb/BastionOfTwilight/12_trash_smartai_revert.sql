-- Reverts 12_trash_smartai.sql: the trash goes back to melee only.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (45026,45261,45264,45265,45266,45267,49817,49821,49825,49826);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (45026,45261,45264,45265,45266,45267,49817,49821,49825,49826) AND `AIName` = 'SmartAI';
