-- Eight objects of the Broken Isles wait for a click, but had a kind that the client never lets anybody click (5, generic). They get kind 22 like our other portals.
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 2026_12_24_13_objects_without_a_click_undo.sql

-- Antorus: the portal to Eonar (277474), back to the hub (277381) and to the battlefield (277475). A raid with a player in it could not go on after Hasabel
UPDATE `gameobject_template` SET `type` = 22 WHERE `entry` IN (277381, 277474, 277475) AND `type` = 5;

-- 41452 Feline Frantic: crate, barrel, wagon and bench of the camp
UPDATE `gameobject_template` SET `type` = 22 WHERE `entry` IN (248014, 248015, 248016, 248021) AND `type` = 5;

-- 44084 Vengeance for Margaux and 42834 Intense Concentration: the teleporter out of the vineyard
UPDATE `gameobject_template` SET `type` = 22 WHERE `entry` = 253134 AND `type` = 5;

-- The clients keep the old kind in their cache. A higher number makes them read everything anew at the next login
UPDATE `version` SET `cache_id` = 83 WHERE `cache_id` < 83;
