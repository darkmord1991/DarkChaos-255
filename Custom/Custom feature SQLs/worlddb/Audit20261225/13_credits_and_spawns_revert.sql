-- Takes 13_credits_and_spawns.sql back.

UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3603711; -- Wrathtail Myrmidon
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3603713; -- Wrathtail Wave Rider
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3603717; -- Wrathtail Sorceress
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3603944; -- Wrathtail Priestess
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3606195; -- Spitelash Siren
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3607432; -- Frostsaber Stalker
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707432; -- Frostsaber Stalker
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3607433; -- Frostsaber Huntress
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3607434; -- Frostsaber Pride Watcher
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3607458; -- Ice Thistle Yeti
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3607460; -- Ice Thistle Patriarch
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3633283; -- Ashenvale Wrecker
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3633334; -- Horde Invader
UPDATE `creature_template` SET `KillCredit1` = 3924, `KillCredit2` = 0 WHERE `entry` = 3703924; -- Thistlefur Shaman
UPDATE `creature_template` SET `KillCredit1` = 3925, `KillCredit2` = 0 WHERE `entry` = 3703925; -- Thistlefur Avenger
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3703926; -- Thistlefur Pathfinder
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 46568; -- Crazed Spiderbot Pilot

DELETE FROM `creature` WHERE `guid` BETWEEN 3889600 AND 3889658 AND `id` IN (3704802, 3707106, 3707110, 3707126, 3707136) AND `map` = 750;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
