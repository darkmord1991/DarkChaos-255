-- Takes 02_quest_targets_return_faster.sql (2026-12-29) back.

UPDATE `creature` SET `spawntimesecs` = 300 WHERE `guid` IN (15861611, 15860125, 16751401, 16330402, 16466014, 15860725, 15830050, 16464123, 16330403);
UPDATE `creature` SET `spawntimesecs` = 180 WHERE `guid` = 3889100;
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `map` = 750 AND `spawntimesecs` = 90 AND `id` IN (3612856, 3636611, 3636890, 3732859, 3733056, 3734248);
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `map` = 750 AND `spawntimesecs` = 90 AND `id` = 3781916;
