-- Revert of 03_creature_model_info.sql: removes the 39 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (29934, 31183, 45494, 45568, 51124, 51219, 51409, 55459, 55460,
    60790, 61620, 65110, 65114, 65145, 65146, 66063, 66152, 66153, 66163, 66397, 66499, 66508, 66509, 66510, 66511,
    66534, 66535, 66536, 66741, 66813, 66815, 66819, 66820, 67197, 67254, 69148, 885001, 885002, 885003);
