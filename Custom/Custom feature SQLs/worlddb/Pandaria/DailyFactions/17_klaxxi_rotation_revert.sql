-- Pandaria, daily hubs of 230: the Klaxxi (Dread Wastes): takes back 17_klaxxi_rotation.sql

DELETE FROM `game_event` WHERE `eventEntry` IN (200,201,202,203);

DELETE FROM `pool_template` WHERE `entry` IN (84301);

DELETE FROM `pool_quest` WHERE `entry` IN (31216,31808);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` IN (31024,31109,31111,31216,31231,31232,31233,31234,31235,31237,31238,31267,31268,31269,31270,31271,31272,31487,31494,31496,31502,31503,31504,31505,31506,31507,31508,31509,31510,31808);
