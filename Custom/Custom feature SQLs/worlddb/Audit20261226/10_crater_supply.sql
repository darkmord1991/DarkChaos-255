-- Azshara Crater: enemies come back sooner (2026-12-26)
--
-- Counted after the start of 14:57: for these quests the players and bots of the crater need more kills in an hour than their few enemies can
-- give. Only the time until they come back changes, and only in Azshara Crater (map 37).
--
-- Run any time, works from the next server start. Can be run twice. Way back: 10_crater_supply_revert.sql

-- Bounties 300708, 300711, 300712: the target came back after an hour, now after two minutes
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (18683, 18693, 18694) AND `guid` IN (9001228, 9001230, 9001253);

-- Small groups of 300103, 300104, 300105, 300202, 300304, 300308: back after one minute
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (36, 1998, 2022, 2027, 2089, 3925) AND `guid` IN (9000559, 9000560, 9000561, 9000562, 9000563, 9000564, 9000565, 9000606, 9000607, 9000608, 9000609, 9000610, 9000655, 9000656, 9000657, 9000660, 9000661, 9000670, 9000671, 9000672, 9002310, 9002311, 9002312, 9002313, 9002314, 9002315, 9002316, 9002317, 9002318, 9002319, 9002320, 9002321, 9002322, 9002323, 9002324, 9002325, 9002326, 9002327, 9002328, 9002329, 9002330);

-- Murloc Foragers of 300108: back after half a minute
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (46) AND `guid` IN (9000584, 9000585, 9000586, 9000587, 9000589);
