-- Takes 11_pet_dishes.sql out again. Database: acore_world, server stopped.
-- Dishes in bags disappear at the next login of their owner. The notes of the six quirks stay, nothing reads them.

USE `acore_world`;

DELETE FROM `npc_vendor` WHERE `entry` = 880002 AND `item` BETWEEN 910001 AND 910010;
DELETE FROM `item_template` WHERE `entry` BETWEEN 910001 AND 910010;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970221 AND 970230;
