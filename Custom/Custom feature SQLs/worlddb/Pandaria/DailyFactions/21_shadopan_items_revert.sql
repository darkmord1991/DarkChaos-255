-- Pandaria, daily hubs of 230: Shado-Pan (Townlong Steppes): takes back 21_shadopan_items.sql

DELETE FROM `item_template` WHERE `entry` IN (86532);

UPDATE `item_template` SET `spellid_1` = 122157 WHERE `entry` = 83134;
UPDATE `item_template` SET `spellid_2` = 127154 WHERE `entry` = 87768;
UPDATE `item_template` SET `spellid_2` = 129932 WHERE `entry` = 89305;
UPDATE `item_template` SET `spellid_2` = 129935 WHERE `entry` = 89306;
UPDATE `item_template` SET `spellid_2` = 129934 WHERE `entry` = 89307;
UPDATE `item_template` SET `startquest` = 0 WHERE `entry` = 89317;
