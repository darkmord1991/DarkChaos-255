-- Emerald Sanctum: takes back 21_rare_vethiss.sql
DELETE FROM `pool_creature` WHERE `guid` = 16520010 AND `pool_entry` = 300040;
DELETE FROM `creature` WHERE `guid` = 16520010 AND `id` = 4030151;
