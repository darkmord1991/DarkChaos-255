-- Revert of 03_creature_model_info.sql: removes the 41 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (29209, 56285, 74905, 74907, 75003, 75005, 75011, 75012, 75244,
    75479, 76272, 76423, 76471, 76542, 76587, 76593, 76601, 76602, 76613, 76771, 76899, 76900, 76939, 77103, 77177,
    77871, 78130, 78182, 78264, 78274, 78415, 78427, 78499, 78500, 78502, 78509, 78511, 78530, 78651, 78752, 80259);
