-- Takes back 02_battlegrounds.sql. Needed before an older worldserver program is started.
-- Written by tools/ar_sql.py.

DELETE FROM `battleground_template` WHERE `ID` IN (41, 42, 43, 44, 45, 46);

UPDATE `command` SET `help` = 'Syntax: .skirmish [arena] [XvX] [Nick1] [Nick2] ... [NickN]\n[arena] can be "all" or comma-separated list of possible arenas (NA, BE, RL, DS, RV).\n[XvX] can be 1v1, 2v2, 3v3, 5v5. After [XvX] specify enough nicknames for that mode.' WHERE `name` = 'skirmish';
