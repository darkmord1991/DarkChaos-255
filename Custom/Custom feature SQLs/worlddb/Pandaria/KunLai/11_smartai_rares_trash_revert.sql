-- Kun-Lai Summit: takes 10_smartai_rares_trash.sql back; Kun-Lai's 02-09 give these creatures no AI

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (50332, 50341, 50733, 50769, 59540, 59693, 59797, 60569, 60573, 60912, 61813, 61842, 65629);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (50332, 50341, 50733, 50769, 59540, 59693, 59797, 60569, 60573, 60912, 61813, 61842, 65629);
