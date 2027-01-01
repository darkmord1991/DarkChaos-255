-- Zul'Aman (map 826): takes back 07_loot.sql
--
-- Needs a restart.
-- Written by tools/world_make_sql.py: change the tools, not this file.

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (7586648, 7586667, 7586672, 7587021);
DELETE FROM `creature_loot_template` WHERE `Entry` BETWEEN 7400000 AND 7599999;
DELETE FROM `reference_loot_template` WHERE `Entry` IN (7400000, 7400001, 7400002);
