-- Revert of 03_creature_model_info.sql: removes the 41 rows it wrote. None of these display ids had a row before.

DELETE FROM `creature_model_info` WHERE `DisplayID` IN (42742, 55150, 63994, 64476, 64480, 64482, 64483, 64484, 64485,
    64620, 65054, 65304, 65718, 65743, 65762, 65785, 65786, 65787, 65812, 65814, 65833, 65837, 65950, 65951, 65954,
    65995, 66032, 66164, 66209, 66281, 66853, 67478, 67488, 67518, 67783, 68011, 68012, 68013, 68014, 72237, 885901);
