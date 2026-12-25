-- Takes back 04_into_rotation.sql.
-- Written by tools/ar_sql.py.

UPDATE `battleground_template` SET `Weight` = 0 WHERE `ID` IN (41, 42, 43, 44, 45, 46);
