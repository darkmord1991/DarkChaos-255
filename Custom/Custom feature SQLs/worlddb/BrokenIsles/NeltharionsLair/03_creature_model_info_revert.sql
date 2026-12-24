-- Revert of 03_creature_model_info.sql: removes the 33 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (32660, 33425, 34068, 37550, 48169, 56815, 62386, 62390, 62391,
    62392, 63017, 63061, 63690, 64336, 64606, 64665, 64667, 64679, 64690, 64776, 64783, 65050, 65780, 65783, 65795,
    66336, 66603, 66920, 67568, 67591, 69863, 70784, 73206);
