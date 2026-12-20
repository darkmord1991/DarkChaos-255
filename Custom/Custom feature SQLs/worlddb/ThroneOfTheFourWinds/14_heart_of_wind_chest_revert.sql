-- Throne of the Four Winds (map 754): undo 14_heart_of_wind_chest.sql
--
-- Drops the Heart of Wind chest rows and gives Al'Akir's corpse its loot back, as 06_ and 11_ left it (the reference
-- rows of 34412 / 34413 and the Drake of the South Wind). Build the worldserver without the chest summon too, or the
-- chest comes up without a template.

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (35876,36330,35880,36328);
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (207891,207892,207893,207894);
DELETE FROM `gameobject_template` WHERE `entry` IN (207891,207892,207893,207894);

UPDATE `creature_template` SET `lootid` = `entry` WHERE `entry` IN (46753,50203,50217,50231);
DELETE FROM `creature_loot_template` WHERE `Entry` IN (46753,50203,50217,50231);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`,
    `MinCount`, `MaxCount`, `Comment`) VALUES
(46753, 1, 34412, 100, 0, 1, 0, 2, 2, 'Random Loot (Al''Akir Normal 10 Man)'),
(46753, 300637, 0, 0.5, 0, 1, 1, 1, 1, 'Al''Akir (10) - Reins of the Drake of the South Wind'),
(50203, 1, 34412, 100, 0, 1, 0, 9, 9, 'Random Loot (Al''Akir Normal 25 Man)'),
(50203, 300637, 0, 0.5, 0, 1, 1, 1, 1, 'Al''Akir (25) - Reins of the Drake of the South Wind'),
(50217, 1, 34413, 100, 0, 1, 0, 2, 2, 'Random Loot (Al''Akir Heroic 10 Man)'),
(50217, 300637, 0, 0.7, 0, 1, 1, 1, 1, 'Al''Akir (10 heroic) - Reins of the Drake of the South Wind'),
(50231, 1, 34413, 100, 0, 1, 0, 9, 9, 'Random Loot (Al''Akir Heroic 25 Man)'),
(50231, 300637, 0, 0.7, 0, 1, 1, 1, 1, 'Al''Akir (25 heroic) - Reins of the Drake of the South Wind');
