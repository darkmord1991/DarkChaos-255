-- Undo of 10_wolf_shrine_factions.sql
UPDATE `quest_template` SET `AllowableRaces` = 0 WHERE `ID` IN (25268, 25271, 25273, 25278, 25280, 25352, 25353, 25611, 25618, 25623) AND `AllowableRaces` = 908069965;
UPDATE `quest_template` SET `AllowableRaces` = 0 WHERE `ID` IN (25269, 25270, 25272, 25277, 25279, 25354, 25355, 25612, 25617, 25624) AND `AllowableRaces` = 1237320626;
