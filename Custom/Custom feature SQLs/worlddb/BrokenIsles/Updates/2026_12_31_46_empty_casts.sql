-- Broken Isles: working spells for 18 kinds of enemies whose only spells did nothing (257 of them on the map; world database).
--
-- Their Legion spells work through a script that was never carried over: the enemy moved its hands and nobody was hurt.
-- Each gets the spell of a close relative on the islands instead:
-- * Hatecoil Stormcaller 88087: Call Lightning (Timeworn Stormcaller)
-- * Hatecoil Spitespeaker 89025: Water Bolt (Salteye Tide-Shaman)
-- * Restless Ancestor 93094: Wild Punch (Tideskorn Worker)
-- * Forsaken Dreadwing 95030: Bloodletting Bite (the other Forsaken Dreadwings)
-- * Keeper Selentia 99524: Devouring Shadows (Addled Shrinekeeper)
-- * Withered Husk 100014: Throw Rock (the rock throw of the Rumblers)
-- * Gilnean Swiftclaw 102866: Flanking Shred (Gilnean Feralheart)
-- * Gilnean Mauler 102867: Flanking Shred, Broad Slash (Gilnean Feralheart, Gilnean Armsman)
-- * Gilnean Wizard 102876: Arcane Blast, Arcane Barrage (Gilnean Arcanist)
-- * Grim Inquisitor 103231: Searing Gaze (Felshade Oculus)
-- * Captain Blackmaw 103653: Broad Slash, Flanking Shred (Gilnean Armsman, Gilnean Feralheart)
-- * Darkfiend Despoiler 106764: Dread Strike (Darkfiend Dreadbringer)
-- * Highlands Runehorn 108538: Gore (Thunderhorn)
-- * Darkfire Felwing 111508: Fel Spit, Sonic Scream (Felwing)
-- * Cinderwing 111674: Fel Spit, Sonic Scream (Felwing)
-- * Hatecoil Spitespeaker (world quest) 8450600: Water Bolt (Salteye Tide-Shaman)
-- * Grim Inquisitor (world quest) 8450700: Searing Gaze (Felshade Oculus)
-- * Darkfiend Despoiler (world quest) 8464200: Dread Strike (Darkfiend Dreadbringer)
-- Where the relative has another level or hits too hard, the amount is set here: a strike 4 to 8 % of a player's health at that level,
-- damage over time 12 %, more for the elites Darkfire Felwing and Cinderwing.
-- Not touched: enemies that cannot be fought or are friendly (Great Eagle, Wild Plains Runehorn, Hrafsir, the druids, dryads, priestesses and
-- ancients of Val'sharah) and does, fawns and bear cubs. The Restless Ancestor keeps its sign that it can be laid to rest, Keeper Selentia her quest credit.
-- Works from the next start of the server. Can be run again. Undo: 2026_12_31_46_empty_casts_undo.sql.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` IN (88087, 89025, 95030, 99524, 100014, 103231, 106764, 108538, 8450600, 8450700, 8464200) AND `id` IN (0)) OR (`entryorguid` IN (102866, 102867, 102876, 103653, 111508) AND `id` IN (0, 1)) OR (`entryorguid` IN (111674) AND `id` IN (0, 1, 2)) OR (`entryorguid` IN (93094) AND `id` IN (3)));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(88087, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 3500, 0, 0, 11, 157534, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hatecoil Stormcaller - In Combat - Cast ''Call Lightning'' (DC)'),
(89025, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 3500, 0, 0, 218, 32011, 64, 13, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hatecoil Spitespeaker - In Combat - Cast ''Water Bolt'' (DC)'),
(93094, 0, 3, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 0, 0, 11, 198577, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Restless Ancestor - In Combat - Cast ''Wild Punch'' (DC)'),
(95030, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 0, 0, 11, 166347, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Forsaken Dreadwing - In Combat - Cast ''Bloodletting Bite'' (DC)'),
(99524, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 0, 0, 218, 188858, 0, 2980, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Keeper Selentia - In Combat - Cast ''Devouring Shadows'' (DC)'),
(100014, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 3500, 0, 0, 218, 36645, 64, 14, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Withered Husk - In Combat - Cast ''Throw Rock'' (DC)'),
(102866, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 9000, 12000, 0, 0, 11, 203898, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Swiftclaw - In Combat - Cast ''Flanking Shred'' (DC)'),
(102867, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 9000, 12000, 0, 0, 11, 203898, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Mauler - In Combat - Cast ''Flanking Shred'' (DC)'),
(102867, 0, 1, 0, 0, 0, 100, 0, 7000, 9000, 12000, 14000, 0, 0, 11, 203294, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Mauler - In Combat - Cast ''Broad Slash'' (DC)'),
(102876, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 3000, 4000, 0, 0, 11, 203765, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Wizard - In Combat - Cast ''Arcane Blast'' (DC)'),
(102876, 0, 1, 0, 0, 0, 100, 0, 12000, 13000, 13000, 14000, 0, 0, 11, 203767, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gilnean Wizard - In Combat - Cast ''Arcane Barrage'' (DC)'),
(103231, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 9000, 13000, 0, 0, 218, 188513, 0, 6100, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Grim Inquisitor - In Combat - Cast ''Searing Gaze'' (DC)'),
(103653, 0, 0, 0, 0, 0, 100, 0, 6000, 7000, 12000, 14000, 0, 0, 11, 203294, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Captain Blackmaw - In Combat - Cast ''Broad Slash'' (DC)'),
(103653, 0, 1, 0, 0, 0, 100, 0, 3000, 4000, 9000, 12000, 0, 0, 11, 203898, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Captain Blackmaw - In Combat - Cast ''Flanking Shred'' (DC)'),
(106764, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 0, 0, 218, 188907, 0, 9900, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkfiend Despoiler - In Combat - Cast ''Dread Strike'' (DC)'),
(108538, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 0, 0, 11, 197863, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Highlands Runehorn - In Combat - Cast ''Gore'' (DC)'),
(111508, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 15000, 18000, 0, 0, 218, 213598, 0, 2030, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkfire Felwing - In Combat - Cast ''Fel Spit'' (DC)'),
(111508, 0, 1, 0, 0, 0, 100, 0, 10000, 12000, 20000, 24000, 0, 0, 218, 213600, 0, 9700, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkfire Felwing - In Combat - Cast ''Sonic Scream'' (DC)'),
(111674, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 14000, 17000, 0, 0, 218, 213598, 0, 3010, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Cinderwing - In Combat - Cast ''Fel Spit'' (DC)'),
(111674, 0, 1, 0, 0, 0, 100, 0, 9000, 11000, 18000, 22000, 0, 0, 218, 213600, 0, 14000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Cinderwing - In Combat - Cast ''Sonic Scream'' (DC)'),
(8450600, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3000, 3500, 0, 0, 218, 32011, 64, 13, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hatecoil Spitespeaker - In Combat - Cast ''Water Bolt'' (DC)'),
(8450700, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 9000, 13000, 0, 0, 218, 188513, 0, 8500, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Grim Inquisitor - In Combat - Cast ''Searing Gaze'' (DC)'),
(8464200, 0, 0, 0, 0, 0, 100, 0, 3000, 5000, 12000, 15000, 0, 0, 218, 188907, 0, 10500, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkfiend Despoiler - In Combat - Cast ''Dread Strike'' (DC)');
