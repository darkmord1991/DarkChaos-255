-- Quest drops and friendly quest targets of the Broken Isles.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Items that a single enemy carries now always drop (only for characters on the quest, as before)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 86535 AND `Item` = 120359; -- Overseer Lykill: Lykill's Key (was 91.4 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 88090 AND `Item` = 120079; -- Fathom-Commander Zarrin: Head of Fathom-Commander Zarrin (was 78.8 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 89653 AND `Item` = 120940; -- Gangamesh: The Six Eyes of Gangamesh (was 59.5 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 90537 AND `Item` = 122394; -- Vintner Liastrin: Nightrose Recipe: Part 2, Preparation (was 41.3 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 90541 AND `Item` = 122393; -- Vintner Shalrala: Nightrose Recipe: Part 1, Ingredients (was 71.0 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 90547 AND `Item` = 122395; -- Grand Vintner Valiana: Nightrose Recipe: Part 3, Instructions (was 35.7 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 90734 AND `Item` = 128509; -- Gro Rumblehoof: Rumblehoof's Head (was 95.5 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 90747 AND `Item` = 128508; -- Slash Gutspill: Gutspill's Head (was 96.0 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 90902 AND `Item` = 122295; -- Dread-Rider Malwick: Transponder Battery (was 99.2 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 91517 AND `Item` = 124038; -- Stormbreaker Reykir: Enchanted Lodestone (was 97.5 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 91571 AND `Item` = 122746; -- Thane Wildsky: Head of Thane Wildsky (was 99.4 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 95935 AND `Item` = 128397; -- Ormgul the Pestilent: Bug Sprayer (was 99.1 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 96800 AND `Item` = 128753; -- Bluewax Skullcaptain: Skull of Bossing Around (was 99.6 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 97124 AND `Item` = 138022; -- Spitefeather: Spitefeather's Beak (was 71.2 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 97454 AND `Item` = 128933; -- Rashar: Rashar's Right Eye (was 87.1 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 107914 AND `Item` = 138023; -- Stonefang: Stonefang's Jaw (was 93.2 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 107917 AND `Item` = 138024; -- Steelscale: Steelscale's Fin (was 92.4 %)
UPDATE `creature_loot_template` SET `Chance` = 100 WHERE `Entry` = 108032 AND `Item` = 138150; -- Captain Broketooth: Broketooth's Ruby Amulet (was 85.6 %)

-- Friendly targets and quest givers that leave once they are helped or have told their part: back after one minute
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `guid` IN (
    5720336, 5720340, 5720348, 5720360, 5720369, 5720373, 5720384, 5720386, 5720738, 5720739, 5720740, 5720819, 5720820, 5720821, 5720828, 5720848,
    5720851, 5720856, 5720857, 5720867, 5720869, 5720871, 5720873, 5720877, 5720901, 5720922, 5720923, 5721209, 5721212, 5721239, 5721242, 5721243,
    5721244, 5721245, 5721552, 5721605, 5722370, 5722387, 5722390, 5722412, 5722450, 5722454, 5722469, 5722484, 5722525, 5722539, 5722542, 5722543,
    5722633, 5722641, 5722661, 5722674, 5722677, 5722678, 5722680, 5722691, 5722693, 5722696, 5722716, 5722719, 5722739, 5722760, 5722765, 5722856,
    5722860, 5723360, 5723375, 5725062, 5727845, 5727846, 5728298, 5728308, 5728313, 5728315, 5728321, 5728598, 5728998, 5729002, 5729006, 5729023,
    5729024, 5729029, 5729200, 5729369, 5729376, 5729380, 5729385, 5730649, 5730652, 5730653, 5730660, 5730662, 5730663, 5730670, 5730671, 5730673,
    5730674, 5730675, 5730686, 5730688, 5730691, 5730693, 5730694, 5730711, 5731493, 5731616, 5731617, 5731619, 5732813, 5732814, 5732815, 5732816,
    5732817, 5732818, 5734295, 5735914, 5737047, 5737050, 5737058, 5737062, 5737067, 5737071, 5737074, 5737079, 5737080, 5737081, 5737139, 5737355,
    5737359, 5738436, 5738447, 5738477, 5738527, 5738536, 5738563, 5738566, 5738620, 5738623, 5738645, 5738648, 5738653, 5739170, 5740671, 5740681,
    5740686, 5740697, 5741162, 5741332, 5741334, 5741353, 5741403, 5741411, 5741456, 5743149, 5743166, 5743170, 5743179, 5743183, 5743186, 5743192,
    5743197, 5743203, 5743217, 5743222, 5743230, 5743294, 5743315, 5743323, 5743338, 5743363, 5743389, 5743393, 5743417, 5743441, 5743464, 5743480,
    5743485, 5743488, 5743512, 5743520, 5743539, 5743542, 5743558, 5743616, 5743631, 5743645, 5743647, 5743649, 5743652, 5743659, 5759924, 5759927,
    5759930, 5759937, 5759946, 5759972, 5759974, 5759975, 5759977, 5759978, 5759980, 5759987, 5759990, 5759996, 5784313, 5784314, 5784315, 5784316,
    5786024, 5786025, 5786026, 5786027, 5786028, 5786029, 5786030, 5787087, 5787088, 5787089, 5787090, 5787091, 5787092, 5787093, 5787094, 5787095,
    5787096, 5787097, 5787098, 5787099, 5787100, 5789198, 5789206, 5789207, 5789209, 5789210, 5789212, 5789217, 5789218, 5789227, 5789231, 5789241,
    5789252, 5789265, 5789274, 5789278, 5789280, 5789284)
    AND `id` IN (
    89112, 89289, 90167, 90487, 90880, 91041, 92573, 95078, 95395, 95617, 96164, 96286, 99190, 99638, 99825, 99859, 100179, 100742, 103022, 103213,
    103529, 104810, 104844, 105640, 105644, 105653, 105654, 105655, 105656, 106720, 106765, 107254, 107463, 107498, 107633, 107961, 107962, 107964,
    107995, 115825, 115826, 117397, 117398);

-- Enemies with a rare drop and too few of them for two players: two minutes
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `guid` IN (
    5721964, 5721973, 5721981, 5721983, 5722013, 5722016, 5722030, 5722032, 5722295, 5722296, 5722315, 5722318, 5727815, 5727816, 5727818, 5727822,
    5727825, 5727828, 5727830, 5727834, 5727835, 5727842, 5727843, 5727844, 5736646, 5736648, 5736655, 5736659, 5736662, 5736674, 5736683, 5736684,
    5736689, 5736699, 5736701, 5736707, 5736713, 5736714, 5736715, 5736716, 5736727, 5736729)
    AND `id` IN (
    88086, 88087, 91459, 107852, 5700100);
