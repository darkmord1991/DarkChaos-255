-- DarkChaos professions phase 4.6 (profession titles): undo
-- Apply to acore_world, then restart the worldserver. Granted titles stay with the characters.

DELETE FROM `chartitles_dbc` WHERE `ID` IN (241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254);
