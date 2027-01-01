-- The Stonecore (map 725): the real width of five attacks that go to the front
--
-- The import lost these angles, so the server used 104 degrees for all of them. Corborus' Thrashing Charge (30 degrees in the
-- Cataclysm client) became so wide that nobody could step out of it in its 2.9 seconds. On heroic it deals 141,000 to 159,000:
-- in the bot runs of 2026-12-31 and 2027-01-01 it killed the whole group 62 of 62 times.
-- Source: SpellTargetRestrictions.dbc of the 4.3.4 client; 0 there means 60 degrees.
--
-- For the database acore_world. Can be run again. Takes effect at the next restart, or at once with ".reload spell_cone".

DELETE FROM `spell_cone` WHERE `ID` IN (79923, 80195, 80807, 81828, 92640, 92651, 92656);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(79923, 10), -- Flay (Stonecore Flayer)
(80195, 60), -- Shockwave (Stonecore Bruiser)
(92640, 60), -- Shockwave, heroic
(80807, 60), -- Sand Blast (Slabhide)
(92656, 60), -- Sand Blast, heroic
(81828, 30), -- Thrashing Charge (Corborus)
(92651, 30); -- Thrashing Charge, heroic
