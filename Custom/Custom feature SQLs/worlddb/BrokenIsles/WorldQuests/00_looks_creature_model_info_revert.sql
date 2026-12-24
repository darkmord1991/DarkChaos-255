-- Revert of 03_creature_model_info.sql: removes the 13 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (60399, 66181, 67129, 67541, 67881, 68613, 68615, 69849, 70058,
    70702, 70726, 70811, 73924);
