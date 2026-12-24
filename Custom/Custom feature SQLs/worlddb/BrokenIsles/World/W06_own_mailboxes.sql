-- Broken Isles (1220): OWN mailboxes for inns that have none in any source. Built by w_places.py.
-- Not Legion's: leave the file out if mail at every inn is not wanted. After the zones' files and W05.

DELETE FROM `gameobject` WHERE `guid` IN (5716050, 5716051, 5716052, 5716053, 5716054, 5716055, 5716056, 5716057, 5716058, 5716059, 5716060, 5716061, 5716062, 5716063, 5716064);
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(5716050, 255795, 1220, 7334, 7352, 1, 1, 185.8568, 6348.3888, -30.3129, 4.7364, 0, 0, 0.6986, -0.7156, 180, 255, 1, '', NULL, 'DC1220 mailbox - Nar''thalas Academy (own place beside Filrich)'),
(5716051, 260302, 1220, 7503, 7709, 1, 1, 3742.5423, 4985.7458, 672.1107, 3.6611, 0, 0, 0.9665, -0.2568, 180, 255, 1, '', NULL, 'DC1220 mailbox - Riverbend (own place beside Kola Watermane)'),
(5716052, 260302, 1220, 7503, 7725, 1, 1, 5833.1703, 4603.735, 629.7726, 2.3324, 0, 0, 0.9193, 0.3937, 180, 255, 1, '', NULL, 'DC1220 mailbox - Stonedark Grotto (own place beside Margul)'),
(5716053, 260302, 1220, 7503, 7733, 1, 1, 4489.9279, 4860.0539, 662.1219, 2.5385, 0, 0, 0.9549, 0.297, 180, 255, 1, '', NULL, 'DC1220 mailbox - Nesingwary''s Retreat (own place beside Greta Stonebrow)'),
(5716054, 260302, 1220, 7503, 8256, 1, 1, 5067.0611, 5584.4283, 114.3564, 0.5212, 0, 0, 0.2577, 0.9662, 180, 255, 1, '', NULL, 'DC1220 mailbox - Felbane Camp (own place beside Marius Felbane)'),
(5716055, 260302, 1220, 7503, 7662, 1, 1, 2963.0189, 3830.1774, 1348.5389, 3.7202, 0, 0, 0.9584, -0.2853, 180, 255, 1, '', NULL, 'DC1220 mailbox - Ironhorn Enclave (own place beside Burnedhoof the Retired)'),
(5716056, 266466, 1220, 7541, 7555, 1, 1, 3216.8128, 3082.1291, 440.2146, 2.3229, 0, 0, 0.9174, 0.398, 180, 255, 1, '', NULL, 'DC1220 mailbox - Skyfire Triage Camp (own place beside Commander Lorna Crowley)'),
(5716057, 266466, 1220, 7541, 7564, 1, 1, 3977.6985, 2890.6865, 241.7051, 2.7072, 0, 0, 0.9765, 0.2155, 180, 255, 1, '', NULL, 'DC1220 mailbox - Forsaken Foothold (own place beside Quartermaster Ricard)'),
(5716058, 257977, 1220, 7637, 8434, 1, 1, 342.0512, 3926.0978, 3.234, 1.8866, 0, 0, 0.8095, 0.5871, 180, 255, 1, '', NULL, 'DC1220 mailbox - The Waning Crescent (own place beside Maribeth)'),
(5716059, 257977, 1220, 7637, 8481, 1, 1, 155.6193, 5281.1342, 0.7285, 3.6236, 0, 0, 0.9711, -0.2387, 180, 255, 1, '', NULL, 'DC1220 mailbox - Felsoul Advance (own place beside Maribeth)'),
(5716060, 257977, 1220, 7637, 8395, 1, 1, 867.3075, 3646.8597, 98.1, 4.2969, 0, 0, 0.8377, -0.5461, 180, 255, 1, '', NULL, 'DC1220 mailbox - Astravar Harbor (own place beside Felu''delan)'),
(5716061, 257977, 1220, 7637, 7940, 1, 1, 1638.3609, 2678.6541, 24.5907, 2.1776, 0, 0, 0.8861, 0.4636, 180, 255, 1, '', NULL, 'DC1220 mailbox - Jandvik (own place beside Markus Hjolbruk)'),
(5716062, 142109, 1220, 7558, 7559, 1, 1, 1958.2442, 6937.1471, 55.7617, 1.0827, 0, 0, 0.5153, 0.857, 180, 255, 1, '', NULL, 'DC1220 mailbox - Steelclaw Vale (own place beside Sasha Morningdew)'),
(5716063, 142109, 1220, 7558, 8322, 1, 1, 1925.2302, 7176.9795, 140.628, 4.6973, 0, 0, 0.7124, -0.7018, 180, 255, 1, '', NULL, 'DC1220 mailbox - Wileywisp Den (own place beside Gerdes the Drowsy)'),
(5716064, 142109, 1220, 7558, 8272, 1, 1, 1848.6305, 6393.0872, 61.6568, 1.2636, 0, 0, 0.5906, 0.807, 180, 255, 1, '', NULL, 'DC1220 mailbox - Lightsong (own place beside Khardon Timberdawn)');
