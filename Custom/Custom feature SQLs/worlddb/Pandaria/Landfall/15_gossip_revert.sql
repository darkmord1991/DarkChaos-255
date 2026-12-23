-- Pandaria, patch 5.1 landfall: takes back 15_gossip.sql

DELETE FROM `gossip_menu` WHERE `MenuID` IN (67386,67628,67767,67880,68908);

DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (67386,67628,67767,67880,68908);

DELETE FROM `creature_text` WHERE `CreatureID` IN (67801,67940);

DELETE FROM `npc_vendor` WHERE `entry` IN (67775,67776,69059,69060);
