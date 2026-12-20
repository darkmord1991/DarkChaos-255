-- Audit20261219 10 revert: puts the Blackrock Slayer back on Neltharion's spot under the stock overhang (map 753).
UPDATE `creature` SET `position_x` = -7666.49, `position_y` = -1435.28, `position_z` = 140.845
WHERE `guid` = 14056770 AND `id` = 4307027 AND `map` = 753;
