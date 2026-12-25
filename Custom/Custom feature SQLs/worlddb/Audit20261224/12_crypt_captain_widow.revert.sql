-- Way back of 12_crypt_captain_widow.sql (database: acore_world). Active after a restart of the worldserver.
UPDATE `creature` SET `position_x` = 2323.04, `position_y` = -5386.7, `position_z` = 76.6036, `orientation` = 4.76998 WHERE `guid` = 13222453 AND `id` = 3645707;
UPDATE `creature` SET `position_x` = 2328.12, `position_y` = -5396.02, `position_z` = 75.4645, `orientation` = 4.2476 WHERE `guid` = 13222423 AND `id` = 3645698;
UPDATE `smart_scripts` SET `action_param2` = 3, `action_param3` = 0 WHERE `entryorguid` = 49345 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 12 AND `action_param1` = 49253;
UPDATE `creature_template` SET `faction` = 1034 WHERE `entry` = 55368;
