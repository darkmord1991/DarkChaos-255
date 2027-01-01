-- Timbermaw Hold (map 819): the spells of 14 kinds of trash came out about 90 times too strong, because the core multiplies
-- the amounts of these rows once more by the level. The amounts are now what the rows meant. Shadow Bolt, Fireball, Earth
-- Shock and Firebolt are exchanged for the same spells without a mana cost: three of the kinds have no mana and never cast them.

-- Withermaw Shadowkeeper
UPDATE `smart_scripts` SET `action_param1` = 39309, `action_param3` = 8457 WHERE `entryorguid` = 4010013 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;

-- Foulheart Warlock
UPDATE `smart_scripts` SET `action_param1` = 39309, `action_param3` = 8828 WHERE `entryorguid` = 4010014 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;

-- Foulheart Imp
UPDATE `smart_scripts` SET `action_param1` = 54235, `action_param3` = 5646 WHERE `entryorguid` = 4010015 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;

-- Withermaw Defiler
UPDATE `smart_scripts` SET `action_param1` = 39309, `action_param3` = 6575 WHERE `entryorguid` = 4010102 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;
UPDATE `smart_scripts` SET `action_param3` = 11 WHERE `entryorguid` = 4010102 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;

-- Withermaw Shaman
UPDATE `smart_scripts` SET `action_param3` = 74 WHERE `entryorguid` = 4010103 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;
UPDATE `smart_scripts` SET `action_param1` = 57783, `action_param3` = 5602 WHERE `entryorguid` = 4010103 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;
UPDATE `smart_scripts` SET `action_param3` = 465 WHERE `entryorguid` = 4010103 AND `source_type` = 0 AND `id` = 2 AND `link` = 0;

-- Withermaw Pathfinder
UPDATE `smart_scripts` SET `action_param3` = 13 WHERE `entryorguid` = 4010104 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;

-- Withermaw Totemic
UPDATE `smart_scripts` SET `action_param1` = 57783, `action_param3` = 6280 WHERE `entryorguid` = 4010105 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;

-- Vile Skitterer
UPDATE `smart_scripts` SET `action_param3` = 1 WHERE `entryorguid` = 4010106 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;

-- Withermaw Den Watcher
UPDATE `smart_scripts` SET `action_param4` = 3 WHERE `entryorguid` = 4010108 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;

-- Corruption of Loktanag
UPDATE `smart_scripts` SET `action_param3` = 25, `action_param4` = 4 WHERE `entryorguid` = 4010111 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;
UPDATE `smart_scripts` SET `action_param3` = 5 WHERE `entryorguid` = 4010111 AND `source_type` = 0 AND `id` = 1 AND `link` = 0;

-- Foulheart Deceiver
UPDATE `smart_scripts` SET `action_param1` = 39309, `action_param3` = 1713 WHERE `entryorguid` = 4010113 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;

-- Foulheart Satyr
UPDATE `smart_scripts` SET `action_param3` = 4 WHERE `entryorguid` = 4010114 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;

-- Foulheart Hellcaller
UPDATE `smart_scripts` SET `action_param1` = 59994, `action_param3` = 2428 WHERE `entryorguid` = 4010116 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;

-- Withermaw Illuminator
UPDATE `smart_scripts` SET `action_param3` = 500 WHERE `entryorguid` = 4010118 AND `source_type` = 0 AND `id` = 0 AND `link` = 0;
