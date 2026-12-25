-- Undo of 2026_12_24_13_objects_without_a_click.sql. For the database acore_world. Can be run again. Takes effect at the next restart.
UPDATE `gameobject_template` SET `type` = 5 WHERE `entry` IN (277381, 277474, 277475, 248014, 248015, 248016, 248021, 253134) AND `type` = 22;
UPDATE `version` SET `cache_id` = 84 WHERE `cache_id` = 83;
