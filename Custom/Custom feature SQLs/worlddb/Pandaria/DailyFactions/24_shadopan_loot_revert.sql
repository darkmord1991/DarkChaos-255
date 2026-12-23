-- Pandaria, daily hubs of 230: Shado-Pan (Townlong Steppes): takes back 24_shadopan_loot.sql

DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((63920,870230,870230,0), (63920,870730,870730,0));
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((63920,870220,870220,0), (63920,870720,870720,0));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(63920,870220,870220,6,0,1,0,1,1,'Townlong Steppes 220 gear ladder'),
(63920,870720,870720,0.5,0,1,0,1,1,'Townlong Steppes 220 world epic');
