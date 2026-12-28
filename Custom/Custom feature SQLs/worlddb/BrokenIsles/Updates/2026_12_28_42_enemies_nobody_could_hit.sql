-- Broken Isles: enemies nobody could hit, and Runas the Shamed who never let go (world database). Takes effect at the next server start.

-- These enemies attack like all others, but carried a flag (65536) that makes them untouchable. They can be fought now.
-- 8450900 Doomlord Kazrok (world quest 43609), 91579 Doomlord Kazrok, 111766 Burning Fiend and 111768 Felfire Fiend (Azsuna, Faronaar),
-- 8650220 Burning Fiend (Legion Assault, 46146), 8652161 Felclaw Fiend (Legion Assault, 44759)
UPDATE `creature_template` SET `unit_flags` = `unit_flags` & ~65536 WHERE `entry` IN (91579, 111766, 111768, 8450900, 8650220, 8652161);
-- One Burning Fiend had the same fault in his own place on the map.
UPDATE `creature` SET `unit_flags` = 0 WHERE `id` = 111766 AND `guid` = 5741220;

-- Quest 37957 Runas the Shamed: after the credit he healed himself and attacked the same player again, up to 31 times in a row.
-- Now he leaves at that moment and is back after a minute.
UPDATE `smart_scripts` SET `action_type` = 41, `action_param1` = 0, `action_param2` = 60 WHERE `entryorguid` = 9037200 AND `source_type` = 9 AND `id` = 5;
