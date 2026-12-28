-- Takes 14_retail_pets_1.sql back. A pet that a player got in between keeps its row in the character database and
-- cannot be called any more until the templates are back.

DELETE FROM `dc_beastmaster_pets` WHERE `creature_id` BETWEEN 3470000 AND 3470999;
DELETE FROM `creature_template_model` WHERE `CreatureID` BETWEEN 3470000 AND 3470999;
DELETE FROM `creature_template` WHERE `entry` BETWEEN 3470000 AND 3470999;
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (508036, 508037, 508038, 508157, 508158, 508160, 508162, 508163);
