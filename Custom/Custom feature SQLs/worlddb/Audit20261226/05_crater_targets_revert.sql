-- Way back for 05_crater_targets.sql

-- 1. Bounties
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (14327, 18344) AND `guid` IN (9001098, 9001266);
UPDATE `creature` SET `spawntimesecs` = 3600 WHERE `id` IN (2604, 2779, 18680, 18686) AND `guid` IN (9000947, 9000932, 9001284, 9001252);
UPDATE `creature` SET `spawntimesecs` = 7200 WHERE `id` IN (33776) AND `guid` IN (9001354);

-- 2. Groups of targets
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (46, 6185, 6187, 16303) AND `guid` IN (9000584, 9000585, 9000586, 9000587, 9000589, 9000948, 9000949, 9000950, 9000951, 9000952, 9000953, 9000954, 9000955, 9000956, 9000957, 9000958, 9000615, 9000616, 9000617, 9000618, 9000619, 9000620, 9000621, 9000622, 9000623, 9000624, 9000625);

-- 3. Thistlefur Shamans
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (3924) AND `guid` IN (9000694);
DELETE FROM `creature` WHERE `id` = 3924 AND `guid` IN (9010101, 9010102, 9010103);
