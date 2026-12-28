-- Takes 17_retail_pets_2.sql back. A pet that a player got in between keeps its row in the character database and
-- cannot be called any more until the templates are back.

DELETE FROM `dc_beastmaster_pets` WHERE `creature_id` BETWEEN 3471000 AND 3471999;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 3471000 AND 3471999;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 3471000 AND 3471999;
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (500442, 500443, 500472, 500473);
