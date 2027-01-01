-- Mount Hyjal (750), the shrine of the wolf god: his ten quests exist twice, for the Alliance as Goldrinn and for the Horde as Lo'Gosh. The
-- import had lost the faction, so everybody was offered both rows of the same story. The factions are those of the Cataclysm data (there 25354
-- is open to all, its nine sisters are Horde). No other quest depends on these 20, and the phases of the shrine take either side. Quests that
-- somebody holds already can still be finished and handed in. Works from the next restart.
-- Alliance: Goldrinn
UPDATE `quest_template` SET `AllowableRaces` = 908069965 WHERE `ID` IN (25268, 25271, 25273, 25278, 25280, 25352, 25353, 25611, 25618, 25623) AND `AllowableRaces` = 0;
-- Horde: Lo'Gosh
UPDATE `quest_template` SET `AllowableRaces` = 1237320626 WHERE `ID` IN (25269, 25270, 25272, 25277, 25279, 25354, 25355, 25612, 25617, 25624) AND `AllowableRaces` = 0;
