-- Broken Isles (1220): rest areas of the inns, mailboxes that a source knows and no zone has. Built by w_places.py.
-- After the five zones' files (02, 04). The triggers need AreaTrigger.csv's rows in the client, else nobody rests.
-- areatrigger_tavern.faction: 2 Alliance, 4 Horde, 6 both. Restart needed (loaded at the start).

DELETE FROM `areatrigger` WHERE `entry` IN (11100, 11101, 11102, 11103, 11104, 11105, 11106, 11107, 11108, 11109, 11110, 11111, 11112, 11113, 11114, 11115, 11116, 11117, 11118, 11119, 11120, 11121, 11122);
INSERT INTO `areatrigger` (`entry`, `map`, `x`, `y`, `z`, `radius`, `length`, `width`, `height`, `orientation`) VALUES
(11100, 1220, -10.3715, 6712.16, 53.5977, 15, 0, 0, 0, 0),
(11101, 1220, 185.953, 6344.39, -30.2295, 15, 0, 0, 0, 0),
(11102, 1220, -814.8566, 6094.1031, 11.406, 0, 35.69, 34.6597, 18.7753, 1.0908),
(11103, 1220, -62.13, 7000.73, 19.81, 15, 0, 0, 0, 0),
(11104, 1220, 676.315, 6659.4, 59.6743, 15, 0, 0, 0, 0),
(11105, 1220, 3738.7519, 4983.8453, 681.8114, 0, 24.5706, 20.9278, 21.0328, 1.764),
(11106, 1220, 5830.41, 4606.63, 629.856, 15, 0, 0, 0, 0),
(11107, 1220, 5654.9654, 3622.3995, 251.6134, 0, 43.6581, 34.8222, 33.5644, 1.4486),
(11108, 1220, 4485.81, 4862.89, 662.244, 15, 0, 0, 0, 0),
(11109, 1220, 5070.53, 5586.42, 114.444, 15, 0, 0, 0, 0),
(11110, 1220, 2959.4475, 3828.168, 1357.6056, 0, 24.5706, 20.9278, 21.0328, 2.1031),
(11111, 1220, 3232.59, 1520.59, 183.404, 15, 0, 0, 0, 0),
(11112, 1220, 3214.08, 3085.05, 440.258, 15, 0, 0, 0, 0),
(11113, 1220, 3974.07, 2892.37, 241.829, 15, 0, 0, 0, 0),
(11114, 1220, 337.3935, 3930.6353, 13.9869, 0, 26.8836, 21.9938, 25.7454, 1.021),
(11115, 1220, 1750.29, 4581.98, 124.122, 15, 0, 0, 0, 0),
(11116, 1220, 152.075, 5279.28, 0.8731, 15, 0, 0, 0, 0),
(11117, 1220, 865.693, 3643.2, 98.1833, 15, 0, 0, 0, 0),
(11118, 1220, 1749.11, 4632.26, 124.213, 15, 0, 0, 0, 0),
(11119, 1220, 1634.4806, 2684.3798, 41.4648, 0, 36.6427, 23.7092, 38.0277, 2.1904),
(11120, 1220, 1959.8114, 6933.65, 60.654, 0, 31.8554, 27.1775, 15.906, 1.5184),
(11121, 1220, 1849.84, 6396.9, 61.7323, 15, 0, 0, 0, 0),
(11122, 1220, 3139.7631, 5783.6124, 315.9954, 0, 38.6811, 41.2965, 18.0002, 2.5133);

DELETE FROM `areatrigger_tavern` WHERE `id` IN (11100, 11101, 11102, 11103, 11104, 11105, 11106, 11107, 11108, 11109, 11110, 11111, 11112, 11113, 11114, 11115, 11116, 11117, 11118, 11119, 11120, 11121, 11122);
INSERT INTO `areatrigger_tavern` (`id`, `name`, `faction`) VALUES
(11100, 'DC1220 - Crumbled Palace - Nalysse Dawnsorrow', 6),
(11101, 'DC1220 - Nar''thalas Academy - Filrich', 6),
(11102, 'DC1220 - Shackle''s Den - Gentle Rosh', 6),
(11103, 'DC1220 - Illidari Stand - Belath Dawnblade', 6),
(11104, 'DC1220 - Azurewing Repose - Berazus', 6),
(11105, 'DC1220 - Riverbend - Kola Watermane', 6),
(11106, 'DC1220 - Stonedark Grotto - Margul', 6),
(11107, 'DC1220 - Prepfoot Compound - Chaff Prepfoot', 6),
(11108, 'DC1220 - Nesingwary''s Retreat - Greta Stonebrow', 6),
(11109, 'DC1220 - Felbane Camp - Marius Felbane', 6),
(11110, 'DC1220 - Ironhorn Enclave - Burnedhoof the Retired', 6),
(11111, 'DC1220 - Valdisdall - Riala the Hearthwatcher', 6),
(11112, 'DC1220 - Skyfire Triage Camp - Commander Lorna Crowley', 2),
(11113, 'DC1220 - Forsaken Foothold - Quartermaster Ricard', 4),
(11114, 'DC1220 - The Waning Crescent - Maribeth', 6),
(11115, 'DC1220 - Shal''Aran - Maribeth', 6),
(11116, 'DC1220 - Felsoul Advance - Maribeth', 6),
(11117, 'DC1220 - Astravar Harbor - Felu''delan', 6),
(11118, 'DC1220 - Shal''Aran - First Arcanist Thalyssra', 6),
(11119, 'DC1220 - Jandvik - Markus Hjolbruk', 6),
(11120, 'DC1220 - Steelclaw Vale - Sasha Morningdew', 6),
(11121, 'DC1220 - Lightsong - Khardon Timberdawn', 6),
(11122, 'DC1220 - Starsong Refuge - Faeolas Nightwhisper', 6);

DELETE FROM `gameobject_template` WHERE `entry` IN (268703, 260310, 266891);
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`) VALUES
(268703, 19, 15246, 'Mailbox', 1),
(260310, 19, 29515, 'Mailbox', 0.59),
(266891, 19, 37136, 'Mailbox', 1);

DELETE FROM `gameobject` WHERE `guid` IN (5716000, 5716001, 5716002, 5716003);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(5716000, 268703, 1220, 7543, 8554, 1, 1, -1523.48, 3329.27, 108.508, 3.3188, 0, 0, 0.9961, -0.0885, 180, 255, 1, '', NULL, 'DC1220 mailbox - Deliverance Point (bfa 268703)'),
(5716001, 142109, 1220, 7334, 7535, 1, 1, 1373.33, 7154.68, 61.8721, 4.0928, 0, 0, 0.889, -0.4579, 180, 255, 1, '', NULL, 'DC1220 mailbox - Challiane''s Terrace (reforged 251831)'),
(5716002, 260310, 1220, 7503, 7709, 1, 1, 3669.62, 4828.67, 688.917, 4.2412, 0, 0, 0.8526, -0.5225, 180, 255, 1, '', NULL, 'DC1220 mailbox - Riverbend (reforged 260310)'),
(5716003, 266891, 1220, 7334, 7355, 1, 1, 5.5972, 6740.45, 55.5592, 2.8449, 0, 0, 0.989, 0.1478, 180, 255, 1, '', NULL, 'DC1220 mailbox - Crumbled Palace (reforged 266891)');
