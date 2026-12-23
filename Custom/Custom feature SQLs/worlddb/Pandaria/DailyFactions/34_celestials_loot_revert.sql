-- Pandaria, daily hubs of 230: the August Celestials (four temples): takes back 34_celestials_loot.sql

DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((57389,870230,870230,0), (57389,870730,870730,0), (60546,870230,870230,0), (60546,870730,870730,0), (64757,870230,870230,0), (64757,870730,870730,0));
DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((57389,870200,870200,0), (57389,870700,870700,0), (60546,870205,870205,0), (60546,870705,870705,0), (64757,870215,870215,0), (64757,870715,870715,0));
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(57389,870200,870200,6,0,1,0,1,1,'The Jade Forest 200 gear ladder'),
(57389,870700,870700,0.5,0,1,0,1,1,'The Jade Forest 200 world epic'),
(60546,870205,870205,6,0,1,0,1,1,'Krasarang Wilds 205 gear ladder'),
(60546,870705,870705,0.5,0,1,0,1,1,'Krasarang Wilds 205 world epic'),
(64757,870215,870215,6,0,1,0,1,1,'Kun-Lai Summit 215 gear ladder'),
(64757,870715,870715,0.5,0,1,0,1,1,'Kun-Lai Summit 215 world epic');
