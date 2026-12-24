-- Undo of 54_more_yaks.sql

DELETE FROM `creature` WHERE `guid` BETWEEN 3884301 AND 3884322 AND `id` IN (60669, 60739);
UPDATE `creature` SET `spawntimesecs` = 180
    WHERE `id` IN (60669, 60739) AND `guid` BETWEEN 4421761 AND 4421950 AND `map` = 870 AND `spawntimesecs` = 120;
