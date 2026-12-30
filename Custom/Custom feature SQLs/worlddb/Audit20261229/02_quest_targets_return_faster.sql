-- Quest targets on map 750 return faster (2026-12-29)
--
-- Ten named enemies came back only after about six minutes (elite: ten), so at most 10 per hour for up to 25 quests taken per hour. Example: 13844 was
-- taken 276 times and handed in 40 times (12-28 22:54 to 12-29 10:08). They return after 30 seconds now.
-- Six groups and the Tainted Wood (26454, 209517) return after 90 instead of 300 seconds.
-- Can be run again. Works from the next server start. Undo: 02_quest_targets_return_faster_revert.sql.

UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15861611 AND `id` = 3734033; -- Teegan Holloway, quest 13844
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15860125 AND `id` = 3732862; -- Jorkil the Soulripper, quest 13515
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16751401 AND `id` = 3734398; -- Nightmare Guardian, quest 13587
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16330402 AND `id` = 3709877; -- Prince Xavalis, quest 28129
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16466014 AND `id` = 3636594; -- Lorekeeper Amberwind, quest 14428
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15860725 AND `id` = 3732970; -- Ritko, quest 13511
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 15830050 AND `id` = 3747842; -- Arch Druid Navarax, quest 28264
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16464123 AND `id` = 3612759; -- Tideress, quest 26470
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 16330403 AND `id` = 3709516; -- Lord Banehollow, quest 28155
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `guid` = 3889100 AND `id` = 3636407; -- Bingham Gadgetspring, quest 14383

UPDATE `creature` SET `spawntimesecs` = 90 WHERE `map` = 750 AND `spawntimesecs` = 300 AND `id` IN (3612856, 3636611, 3636890, 3732859, 3733056, 3734248);
UPDATE `gameobject` SET `spawntimesecs` = 90 WHERE `map` = 750 AND `spawntimesecs` = 300 AND `id` = 3781916;
