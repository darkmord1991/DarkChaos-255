-- Takes 23_more_pet_dishes.sql out again. Database: acore_world, server stopped.
-- Dishes in bags disappear at the next login of their owner.

USE `acore_world`;

DELETE FROM `npc_vendor` WHERE `entry` = 880002 AND `item` BETWEEN 910011 AND 910020;
DELETE FROM `item_template` WHERE `entry` BETWEEN 910011 AND 910020;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970231 AND 970240;
