-- Revert of 03_creature_model_info.sql: removes the 21 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (38845, 62703, 64808, 67466, 68225, 69803, 69816, 69849, 70163,
    70164, 70165, 70659, 70775, 70946, 70975, 71277, 71534, 71550, 72025, 880013, 890401);
