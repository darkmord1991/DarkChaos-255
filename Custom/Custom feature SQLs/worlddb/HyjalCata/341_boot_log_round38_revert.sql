-- Revert of 341_boot_log_round38.sql: the rows and values as they were on 2026-12-07 before it.

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (28522, 28523);
INSERT INTO `gameobject_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(28522,52329,0,25,0,1,0,1,4,NULL),
(28522,52984,0,100,0,1,0,2,4,NULL),
(28522,63122,0,10,0,1,0,1,1,NULL),
(28523,52329,0,25,0,1,0,1,4,NULL),
(28523,52985,0,100,0,1,0,2,4,NULL),
(28523,63122,0,10,0,1,0,1,1,NULL);

DELETE FROM `smart_scripts` WHERE (`entryorguid` IN (3732969, 3733115) AND `source_type` = 0 AND `action_type` = 80 AND `id` IN (30, 31, 32, 33, 34, 35, 10, 11))
    OR (`entryorguid` = 44151 AND `source_type` = 0 AND `id` = 8)
    OR (`entryorguid` = 4273100 AND `source_type` = 9 AND `id` = 7)
    OR (`entryorguid` = 7796 AND `source_type` = 0 AND `id` = 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(7796,0,3,0,6,0,100,512,0,0,0,0,0,0,63,1,1,0,0,0,0,19,7604,100,0,0,0,0,0,0,'Nekrum Gutchewer - On Death - Set Counter'),
(44151,0,8,0,6,0,100,1,0,0,0,0,0,0,33,44151,0,0,0,0,0,18,40,0,0,0,0,0,0,0,' '),
(3732969,0,30,0,38,0,100,0,1,10,60000,60000,0,0,80,373296910,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Data 1 10 - Run To Volcor (13518)'),
(3732969,0,31,0,34,0,100,0,8,10,0,0,0,0,80,373296911,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Point 10 Reached - Greet Volcor (13518)'),
(3732969,0,32,0,38,0,100,0,1,11,60000,60000,0,0,80,373296920,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Data 1 11 - Run To Gershala (13518)'),
(3732969,0,33,0,34,0,100,0,8,11,0,0,0,0,80,373296921,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Point 11 Reached - Greet Gershala (13518)'),
(3732969,0,34,0,38,0,100,0,1,12,60000,60000,0,0,80,373296930,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Data 1 12 - Run To Cerellean (13518)'),
(3732969,0,35,0,34,0,100,0,8,12,0,0,0,0,80,373296931,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Point 12 Reached - Greet Cerellean (13518)'),
(3733115,0,10,0,38,0,100,0,1,13,60000,60000,0,0,80,373311500,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Data 1 13 - Fly To Shaldyn (13518)'),
(3733115,0,11,0,34,0,100,0,8,13,0,0,0,0,80,373311501,2,0,0,0,0,1,0,0,0,0,0,0,0,0,'Lor''danel Sentinel - On Point 13 Reached - Greet Shaldyn (13518)'),
(4273100,9,7,0,0,0,100,0,0,0,0,0,0,0,78,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,' ');

DELETE FROM `creature_text` WHERE `CreatureID` = 18209;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(18209,0,0,'It''s an ambush! Defend yourself!',12,0,100,0,0,0,15044,0,'Kurenai Captive SAY_KUR_START'),
(18209,2,0,'More of them coming! Watch out!',12,0,100,0,0,0,15000,0,'Kurenai Captive SAY_KUR_MORE'),
(18209,4,0,'Ride the lightning, filth!',12,1,100,0,0,0,15006,0,'Kurenai Captive SAY_KUR_LIGHTNING'),
(18209,5,0,'FROST SHOCK!',14,0,100,0,0,0,15009,0,'Kurenai Captive SAY_KUR_SHOCK'),
(18209,6,0,'Up ahead is the road to Telaar. We will split up when we reach the fork as they will surely send more Murkblood after us. Hopefully one of us makes it back to Telaar alive.',14,7,100,0,0,0,15048,0,'Kurenai Captive SAY_KUR_COMPLETE');

DELETE FROM `creature_text` WHERE (`CreatureID` = 18211 AND `GroupID` = 1) OR (`CreatureID` = 18202 AND `GroupID` = 3);

UPDATE `creature_template` SET `MovementType` = 2 WHERE `entry` IN (2175, 4841, 8299, 14232);

UPDATE `command` SET `security` = 1 WHERE `name` = 'checkachievements';

DELETE FROM `creature_model_info` WHERE `DisplayID` = 29252;
