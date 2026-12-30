-- Deepholm (map 646): 40 abilities for 30 kinds of creatures (about 900 of them)
--
-- 16 of the kinds had no ability at all (Stone Trogg Ambusher, Jade Rager, Crimson Shale Spider, Fungal Terror and others), 14 lacked
-- some. 21 rows follow Neltharion's data, 19 follow SylvaniaCore's (both named in the comments). Every spell exists on our server and in
-- both clients. The hits are small (parts of a weapon hit, or flat values under 4,000) and the stuns last 4 seconds, with one exception:
-- Earth Spike (80117) sets off 90302 and hits for 19,500 to 23,000 of the 73,000 health a character has here. It takes 3 seconds and
-- strikes a spot one can leave. It therefore comes once in 20 to 26 seconds from ordinary enemies (the sources: every 7 to 15) and
-- once in 13 to 16 from Avalanchion, Golgarok and the Desecrated Earthrager.
-- Can be run again. Works from the next server start. Undo: 52_abilities_revert.sql.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND (`entryorguid`, `id`) IN ((42525, 1), (42525, 2), (42607, 0), (42824, 0), (42824, 1), (42916, 2), (42917, 0), (42917, 1), (42917, 2), (42924, 0), (42924, 1), (43026, 0), (43134, 0), (43134, 1), (43134, 2), (43138, 4), (43234, 1), (43514, 1), (43616, 0), (43616, 1), (43954, 0), (44035, 1), (44076, 0), (44079, 0), (44151, 2), (44152, 3), (44220, 0), (44257, 3), (44259, 0), (44372, 2), (44372, 3), (44425, 0), (44668, 1), (44678, 1), (44683, 3), (44988, 0), (47071, 0), (47072, 0), (50059, 0), (50059, 1));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42525, 0, 1, 0, 0, 0, 100, 0, 2000, 2000, 4000, 4000, 0, 0, 11, 86570, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42525 - ability 86570 (Neltharion)'),
(42525, 0, 2, 0, 0, 0, 100, 0, 5000, 5000, 10000, 10000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 17, 0, 20, 1, 0, 0, 0, 0, 0, 'Deepholm 42525 - ability 86571 (Neltharion)'),
(42607, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 33912, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42607 - ability 33912 (SylvaniaCore)'),
(42824, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 36513, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42824 - ability 36513 (SylvaniaCore)'),
(42824, 0, 1, 0, 0, 0, 100, 0, 10000, 10000, 16000, 19000, 0, 0, 11, 36631, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42824 - ability 36631 (SylvaniaCore)'),
(42916, 0, 2, 0, 0, 0, 40, 0, 5000, 7000, 5000, 7000, 0, 0, 11, 76622, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42916 - ability 76622 (Neltharion)'),
(42917, 0, 0, 0, 9, 0, 100, 0, 0, 0, 15000, 25000, 0, 5, 11, 32916, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42917 - ability 32916 (SylvaniaCore)'),
(42917, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 11977, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42917 - ability 11977 (SylvaniaCore)'),
(42917, 0, 2, 0, 2, 0, 100, 0, 0, 40, 22000, 25000, 0, 0, 11, 86817, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42917 - ability 86817 (SylvaniaCore)'),
(42924, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3500, 4100, 0, 0, 11, 38557, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42924 - ability 38557 (SylvaniaCore)'),
(42924, 0, 1, 0, 9, 0, 100, 0, 0, 0, 15000, 16000, 0, 5, 11, 58461, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 42924 - ability 58461 (SylvaniaCore)'),
(43026, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 82841, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43026 - ability 82841 (SylvaniaCore)'),
(43134, 0, 0, 0, 0, 0, 100, 0, 8000, 8000, 20000, 22000, 0, 0, 11, 13730, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43134 - ability 13730 (SylvaniaCore)'),
(43134, 0, 1, 0, 9, 0, 100, 0, 0, 0, 15000, 25000, 0, 5, 11, 9080, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43134 - ability 9080 (SylvaniaCore)'),
(43134, 0, 2, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 57846, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43134 - ability 57846 (SylvaniaCore)'),
(43138, 0, 4, 0, 0, 0, 100, 0, 5000, 8000, 13000, 18000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43138 - ability 79872 (Neltharion)'),
(43234, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43234 - ability 80117 (Neltharion)'),
(43514, 0, 1, 0, 0, 0, 100, 0, 6800, 8300, 13600, 19700, 0, 0, 11, 79797, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43514 - ability 79797 (Neltharion)'),
(43616, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43616 - ability 80117 (SylvaniaCore)'),
(43616, 0, 1, 0, 9, 0, 100, 0, 0, 0, 15000, 25000, 0, 20, 11, 6533, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43616 - ability 6533 (SylvaniaCore)'),
(43954, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 15000, 18000, 0, 0, 11, 35244, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 43954 - ability 35244 (SylvaniaCore)'),
(44035, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 15000, 18000, 0, 0, 11, 35244, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44035 - ability 35244 (SylvaniaCore)'),
(44076, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44076 - ability 80117 (Neltharion)'),
(44079, 0, 0, 0, 0, 0, 100, 0, 20000, 25000, 21000, 26000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44079 - ability 79872 (Neltharion)'),
(44151, 0, 2, 0, 0, 0, 100, 0, 15000, 20000, 15000, 20000, 0, 0, 11, 83015, 1, 0, 0, 0, 0, 17, 5, 25, 1, 0, 0, 0, 0, 0, 'Deepholm 44151 - ability 83015 (Neltharion)'),
(44152, 0, 3, 0, 0, 0, 100, 0, 6500, 8900, 7300, 16500, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44152 - ability 79872 (Neltharion)'),
(44220, 0, 0, 0, 0, 0, 100, 0, 8000, 9000, 20000, 26000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44220 - ability 79872 (Neltharion)'),
(44257, 0, 3, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44257 - ability 80117 (Neltharion)'),
(44259, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 20000, 26000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44259 - ability 80117 (Neltharion)'),
(44372, 0, 2, 0, 0, 0, 100, 0, 5000, 8000, 13000, 16000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44372 - ability 80117 (Neltharion)'),
(44372, 0, 3, 0, 0, 0, 100, 0, 15000, 20000, 12000, 20000, 0, 0, 11, 79872, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44372 - ability 79872 (Neltharion)'),
(44425, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 15000, 20000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44425 - ability 86571 (Neltharion)'),
(44668, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 8000, 15000, 0, 0, 11, 79925, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44668 - ability 79925 (Neltharion)'),
(44678, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 8000, 15000, 0, 0, 11, 79925, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44678 - ability 79925 (Neltharion)'),
(44683, 0, 3, 0, 0, 0, 100, 0, 5000, 8000, 13000, 16000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44683 - ability 80117 (Neltharion)'),
(44988, 0, 0, 0, 0, 0, 100, 0, 0, 0, 3400, 4700, 0, 0, 11, 9613, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 44988 - ability 9613 (SylvaniaCore)'),
(47071, 0, 0, 0, 0, 0, 100, 0, 10000, 14000, 10000, 14000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 47071 - ability 86571 (Neltharion)'),
(47072, 0, 0, 0, 0, 0, 100, 0, 4000, 10000, 14000, 15000, 0, 0, 11, 86571, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 47072 - ability 86571 (Neltharion)'),
(50059, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 13000, 16000, 0, 0, 11, 80117, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 50059 - ability 80117 (SylvaniaCore)'),
(50059, 0, 1, 0, 0, 0, 100, 0, 4000, 7000, 10000, 12000, 0, 0, 11, 80182, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Deepholm 50059 - ability 80182 (SylvaniaCore)');
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (42525, 42607, 42824, 42917, 42924, 43026, 43134, 43616, 43954, 44076, 44220, 44425, 44988, 47071, 47072, 50059);
