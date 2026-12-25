-- Arenas 2/5: the six arenas exist, but nobody is sent there by the queue (acore_world).
-- ONLY WHILE THE SERVER IS DOWN for the build with dc_arenas.cpp: the old program stops at the start with these rows.
-- Weight 0 keeps them out of the random choice; .skirmish TV and so on work. 04 puts them into the rotation.
-- Written by tools/ar_sql.py.

DELETE FROM `battleground_template` WHERE `ID` IN (41, 42, 43, 44, 45, 46);
INSERT INTO `battleground_template` (`ID`, `MinPlayersPerTeam`, `MaxPlayersPerTeam`, `MinLvl`, `MaxLvl`, `AllianceStartLoc`,
  `AllianceStartO`, `HordeStartLoc`, `HordeStartO`, `StartMaxDist`, `Weight`, `ScriptName`, `Comment`) VALUES
  (41, 0, 5, 10, 255, 4136, 3.18322, 4137, 0.00581, 0, 0, '', 'Tol\'viron Arena (arena)'),
  (42, 0, 5, 10, 255, 4534, 0.00015, 4535, 3.14653, 0, 0, '', 'The Tiger\'s Peak (arena)'),
  (43, 0, 5, 10, 255, 5121, 6.25222, 5122, 3.67622, 0, 0, '', 'Black Rook Hold Arena (arena)'),
  (44, 0, 5, 10, 255, 5307, 1.54549, 5308, 4.68315, 0, 0, '', 'Ashamane\'s Fall (arena)'),
  (45, 0, 5, 10, 255, 5126, 2.07432, 5127, 5.28536, 0, 0, '', 'Nagrand Arena, Legion (arena)'),
  (46, 0, 5, 10, 255, 5816, 5.44091, 5817, 2.29828, 0, 0, '', 'Blade\'s Edge Arena, Legion (arena)');

UPDATE `command` SET `help` = 'Syntax: .skirmish [arena] [XvX] [Nick1] [Nick2] ... [NickN]\n[arena] can be "all" or comma-separated list of possible arenas (NA, BE, RL, DS, RV, TV, TP, BRH, AF, NA2, BE2).\n[XvX] can be 1v1, 2v2, 3v3, 5v5. After [XvX] specify enough nicknames for that mode.' WHERE `name` = 'skirmish';
