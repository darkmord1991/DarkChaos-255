-- DarkChaos professions: takes Blood Spirit off the Artisan Quartermaster again (undoes
-- rev_1796410922034284200.sql). Apply to acore_world, then restart the worldserver (or .reload npc_vendor).

DELETE FROM `npc_vendor` WHERE `entry` = 360000 AND `item` = 80433;
