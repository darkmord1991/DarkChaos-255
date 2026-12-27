-- =============================================================================
-- Rares: one hour in place of five minutes (order of 2026-12-25)
-- =============================================================================
-- 36 more rares of maps 752 and 753 came back after 300 seconds, the default of their import. They stand at one place at
-- a time already, so only the time changes: 3600 seconds, as for the rares in 2026_12_25_01_rares_one_place_at_a_time.sql.
--
--   * The five Madexx (five colours) share one pool: one of them at a time, then an hour.
--   * Sambas has five places. Four of them have 20 hours from their source and keep them; only the fifth had 300.
--
-- Independent of file 01, in any order. Works from the next server start. Can be run twice.
-- Undo: the file of the same name with _undo.
-- =============================================================================

-- ---- Uldum, Tanaris and Un'Goro (map 752): 17 rares
-- Slaverjaw, Fronkle the Disturbed, Andre Firebeard, Madexx, Ravasaur Matriarch, Clutchmother Zavas, Gruff,
-- King Mosh, Uhk'loc, Jin'Zallah the Sandbringer, Cyclok the Mad, Emberwing, Murderous Blisterpaw
UPDATE `creature` SET `spawntimesecs` = 3600 WHERE `id` IN (
  39185, 44714, 44759, 50154, 51401, 51402, 51403, 51404, 4206581, 4206582, 4206583, 4206584,
  4206585, 4208200, 4208202, 4208207, 4208208)
  AND `guid` IN (
  10189294, 10216883, 10217021, 7746474, 7746475, 7746476, 7746477, 7746478, 7748765, 7748766,
  7748767, 7748768, 7748769, 7748770, 7748771, 7748772, 7748773, 7748774, 7748775, 7748776,
  7748777, 7748778, 7748779, 7748780, 7748781, 7748782, 7748783, 7748784, 10055481, 10055482,
  10055483, 10055484, 10055485, 10061335, 10061338, 10061344, 10061345)
  AND `spawntimesecs` = 300;

-- ---- Twilight Highlands and neighbours (map 753): 19 rares
-- Morick Darkbrew, Ashtail, Sagepaw, Grizlak, Optimo, Nix, Geoshaper Maren, Sambas, Boss Galgosh, Kubb, War Golem,
-- Barnabus, Anathemus, Digmaster Shovelphlange, Shleipnarr, Hematos, Volchan, Shanda the Spinner, Emogg the Crusher
UPDATE `creature` SET `spawntimesecs` = 3600 WHERE `id` IN (
  45369, 45380, 45384, 45398, 45399, 45402, 45404, 50159, 4301398, 4301425, 4302751, 4302753,
  4302754, 4307057, 4308280, 4308976, 4310119, 4314266, 4314267)
  AND `guid` IN (
  14219862, 14220020, 14220087, 14220183, 14220184, 14220186, 14220260, 8246487, 14008954, 14010397,
  14021737, 14021744, 14021747, 14057286, 14061380, 14065550, 14068479, 14077577, 14077579)
  AND `spawntimesecs` = 300;
