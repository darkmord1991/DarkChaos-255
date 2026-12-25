-- Takes back 05_arenas_above_level_80.sql.
-- Written by tools/ar_sql.py.

UPDATE `battleground_template` SET `MaxLvl` = 80 WHERE `ID` IN (4, 5, 6, 8, 10, 11);
