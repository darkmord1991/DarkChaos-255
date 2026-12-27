-- Way back for 12_missing_ambushes.sql

-- Creatures: the three kidnappers of Lard Lost His Lunch, and the robbers of the Undercroft with their leader
DELETE FROM `creature_template` WHERE `entry` IN (4111886, 4111887, 4114748);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (4111886, 4111887, 4114748);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (4111886, 4111887, 4114748);
DELETE FROM `creature_text` WHERE `CreatureID` = 4114748;
DELETE FROM `creature_loot_template` WHERE `Entry` IN (4111886, 4114748);
DELETE FROM `smart_scripts` WHERE `entryorguid` IN (4111886, 4114748) AND `source_type` = 0;

-- Lard's Picnic Basket: a click calls the three kidnappers, as on the old map
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4779910 AND `source_type` = 1;
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` = 4779910;

-- Of Forgotten Memories: the Loose Dirt Mound and Tirion Fordring's Grave were missing in the Eastern Plaguelands
DELETE FROM `gameobject_template` WHERE `entry` = 4777240;
DELETE FROM `gameobject_template_addon` WHERE `entry` = 4777240;
DELETE FROM `event_scripts` WHERE `id` = 4605759;
DELETE FROM `gameobject` WHERE `guid` IN (9037600, 9037601) AND `id` IN (177239, 4777240);

-- Map markers of old quests that lay beyond the edge of the map: they now point to the map where the place is
UPDATE `quest_poi` SET `MapID` = 750, `WorldMapAreaId` = 1216 WHERE `QuestID` = 104441 AND `ObjectiveIndex` = 4 AND `MapID` = 1;
UPDATE `quest_poi` SET `MapID` = 750, `WorldMapAreaId` = 1216 WHERE `QuestID` = 105527 AND `ObjectiveIndex` = 4 AND `MapID` = 1;
UPDATE `quest_poi` SET `MapID` = 750, `WorldMapAreaId` = 1216 WHERE `QuestID` = 107602 AND `ObjectiveIndex` = 6 AND `MapID` = 0;
UPDATE `quest_poi` SET `MapID` = 750, `WorldMapAreaId` = 1216 WHERE `QuestID` = 107636 AND `ObjectiveIndex` = 4 AND `MapID` = 752;
UPDATE `quest_poi` SET `MapID` = 750, `WorldMapAreaId` = 1216 WHERE `QuestID` = 107636 AND `ObjectiveIndex` = 5 AND `MapID` = 753;
UPDATE `quest_poi` SET `MapID` = 750, `WorldMapAreaId` = 1216 WHERE `QuestID` = 107636 AND `ObjectiveIndex` = 6 AND `MapID` = 1;

-- Warsong Supplies: the axe shipment lies in Booty Bay and had no marker at all
DELETE FROM `quest_poi` WHERE `QuestID` = 206571 AND `id` = 6;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 206571 AND `Idx1` = 6;

-- The Videre Elixir: Gregan Brewspewer and the rest of its story are not on our maps, so Donova Snowden no longer offers it
DELETE FROM `creature_queststarter` WHERE `id` = 3709298 AND `quest` = 103909;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3709298, 103909);
