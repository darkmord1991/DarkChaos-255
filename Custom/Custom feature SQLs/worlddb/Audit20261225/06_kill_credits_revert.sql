-- Undo of 06_kill_credits.sql (acore_world)

UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3603799;
UPDATE `creature_template` SET `KillCredit1` = 3924, `KillCredit2` = 0 WHERE `entry` = 3603924;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3603926;
UPDATE `creature_template` SET `KillCredit1` = 6073, `KillCredit2` = 0 WHERE `entry` = 3606073;
UPDATE `creature_template` SET `KillCredit1` = 6115, `KillCredit2` = 0 WHERE `entry` = 3606115;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3606193;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3607886;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3608527;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3608544;
UPDATE `creature_template` SET `KillCredit1` = 8564, `KillCredit2` = 0 WHERE `entry` = 3608564;
UPDATE `creature_template` SET `KillCredit1` = 8565, `KillCredit2` = 0 WHERE `entry` = 3608565;
UPDATE `creature_template` SET `KillCredit1` = 8601, `KillCredit2` = 0 WHERE `entry` = 3608601;
UPDATE `creature_template` SET `KillCredit1` = 8602, `KillCredit2` = 0 WHERE `entry` = 3608602;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3611683;
UPDATE `creature_template` SET `KillCredit1` = 11684, `KillCredit2` = 0 WHERE `entry` = 3611684;
UPDATE `creature_template` SET `KillCredit1` = 7885, `KillCredit2` = 0 WHERE `entry` = 3636873;
UPDATE `creature_template` SET `KillCredit1` = 40947, `KillCredit2` = 0 WHERE `entry` = 3640564;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3648725;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707109;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707110;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707112;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707113;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707114;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707115;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707118;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707126;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707157;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707158;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707433;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707453;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3707454;
UPDATE `creature_template` SET `KillCredit1` = 0, `KillCredit2` = 0 WHERE `entry` = 3709862;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
