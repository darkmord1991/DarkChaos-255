-- Takes 24_pet_zone_chains.sql out again. Database: acore_world, works from the next start of the server.
-- What characters have done stays: finished quests and the tamed beasts themselves.

DELETE FROM `dc_pet_quests` WHERE `quest` BETWEEN 305020 AND 305072;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 880240 AND 880245 OR `entry` BETWEEN 880260 AND 880279;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 880240 AND 880245 OR `CreatureID` BETWEEN 880260 AND 880279;
DELETE FROM `npc_vendor` WHERE `entry` BETWEEN 880240 AND 880245;
DELETE FROM `creature` WHERE `guid` BETWEEN 9050018 AND 9050023 AND `id` BETWEEN 880240 AND 880245;
DELETE FROM `gameobject_template` WHERE `entry` BETWEEN 880001 AND 880006;
DELETE FROM `gameobject_template_addon` WHERE `entry` BETWEEN 880001 AND 880006;
DELETE FROM `gameobject` WHERE `guid` BETWEEN 9050001 AND 9050006 AND `id` BETWEEN 880001 AND 880006;
DELETE FROM `dc_teleporter` WHERE `id` BETWEEN 2260 AND 2261;
DELETE FROM `quest_template` WHERE `ID` BETWEEN 305020 AND 305072;
DELETE FROM `quest_template_addon` WHERE `ID` BETWEEN 305020 AND 305072;
DELETE FROM `quest_request_items` WHERE `ID` BETWEEN 305020 AND 305072;
DELETE FROM `quest_offer_reward` WHERE `ID` BETWEEN 305020 AND 305072;
DELETE FROM `creature_queststarter` WHERE `quest` BETWEEN 305020 AND 305072;
DELETE FROM `creature_questender` WHERE `quest` BETWEEN 305020 AND 305072;
DELETE FROM `quest_poi` WHERE `QuestID` BETWEEN 305020 AND 305072;
DELETE FROM `quest_poi_points` WHERE `QuestID` BETWEEN 305020 AND 305072;

-- The templates of the six beasts, their signatures and sizes stay, because a pet whose creature is missing cannot be
-- loaded. Once nobody has one any more:
-- DELETE FROM `creature_template` WHERE `entry` BETWEEN 880250 AND 880255;
-- DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 880250 AND 880255;
-- DELETE FROM `dc_pet_signatures` WHERE `creature` BETWEEN 880250 AND 880255;
