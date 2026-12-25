-- Three quests nobody could finish (database: acore_world, 2026-12-24)
--
--  1. 27464 Argent Call: The Trial of the Crypt (Light's Hope Chapel, map 751; 27 players and bots hold it, none finished it): Lord
--     Raymond George and the Argent Warden stood inside the rock, ten yards above the floor of the crypt and outside its walls. Both
--     move into the burial chamber at the foot of the crypt's stairs. 27465 The Noxious Glade waits behind this quest.
--  2. 28486 Salhet's Gambit (Uldum, map 752; 41 hold it, none finished it): the Ranger Captain vanished in the moment Salhet called
--     him, because his time was set to zero (fault of Audit20261223/15_quest_talk.sql). Now he stays for the whole march, at most ten
--     minutes outside of fights.
--  3. 29726 SI:7 Report: Hostile Natives (Jade Forest, map 870; 41 hold it, nobody got the last part): the Widow Greenpaw of the
--     report was an enemy of the Alliance on sight and could not be talked to. She is neutral now and turns hostile after the talk, as
--     her script intends. 29723 The Jade Witch and the Horde's 29730 use the same widow and work as before.
--
-- Active after a restart of the worldserver. Can be run twice. Way back: 12_crypt_captain_widow.revert.sql

-- 1. the crypt behind the chapel
UPDATE `creature` SET `position_x` = 2314, `position_y` = -5424, `position_z` = 65.5, `orientation` = 0 WHERE `guid` = 13222453 AND `id` = 3645707;
UPDATE `creature` SET `position_x` = 2326, `position_y` = -5408, `position_z` = 64.5, `orientation` = 4.71 WHERE `guid` = 13222423 AND `id` = 3645698;

-- 2. the Ranger Captain
UPDATE `smart_scripts` SET `action_param2` = 1, `action_param3` = 600000 WHERE `entryorguid` = 49345 AND `source_type` = 0 AND `id` = 0 AND `action_type` = 12 AND `action_param1` = 49253;

-- 3. Widow Greenpaw
UPDATE `creature_template` SET `faction` = 7 WHERE `entry` = 55368;
