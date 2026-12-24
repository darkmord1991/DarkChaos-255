-- Revert of 03_creature_model_info.sql: removes the 31 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (30710, 64200, 64208, 64467, 65043, 65079, 65214, 65215, 65778,
    65823, 66090, 66091, 66102, 66103, 66119, 66121, 66181, 66183, 66184, 66238, 66346, 66495, 66618, 66619, 66852,
    67179, 67556, 70528, 70529, 887101, 887102);
