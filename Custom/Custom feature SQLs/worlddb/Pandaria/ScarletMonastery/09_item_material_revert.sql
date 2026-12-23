-- Undo of 09_item_material.sql
UPDATE `item_template` SET `Material` = 0 WHERE `entry` IN (87282,87388) AND `Material` = 1;
