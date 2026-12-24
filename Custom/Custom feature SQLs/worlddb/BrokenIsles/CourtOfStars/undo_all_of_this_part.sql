-- Undo of step 1 of the Broken Isles port (CourtOfStars).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10860, 10861);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10860, 10861);

-- creature: 439 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5980001, 5980002, 5980003, 5980901, 5980902, 5980903, 5980904, 5980905, 5980906, 5980907, 5980908, 5980909, 5980910, 5980911, 5980912, 5980913, 5980914, 5980915, 5980916, 5980917, 5980918, 5980919, 5980920, 5980921, 5980922, 5980923, 5980925, 5980926, 5980927, 5980928, 5980929, 5980930, 5980931, 5980932, 5980933, 5980934, 5980935, 5980936, 5980937, 5980938, 5980939, 5980940, 5980942, 5980943, 5980944, 5980945, 5980946, 5980947, 5980948, 5980949, 5980950, 5980951, 5980952, 5980953, 5980954, 5980955, 5980956, 5980957, 5980958, 5980959, 5980960, 5980961, 5980962, 5980963, 5980964, 5980965, 5980966, 5980967, 5980968, 5980969, 5980970, 5980971, 5980972, 5980973, 5980974, 5980975, 5980976, 5980977, 5980978, 5980979, 5980980, 5980981, 5980982, 5980983, 5980984, 5980985, 5980986, 5980987, 5980988, 5980989, 5980990, 5980991, 5980992, 5980993, 5980994, 5980995, 5980996, 5980997, 5980998, 5980999, 5981000, 5981001, 5981002, 5981003, 5981004, 5981005, 5981006, 5981007, 5981008, 5981009, 5981010, 5981011, 5981012, 5981013, 5981014, 5981015, 5981016, 5981017, 5981018, 5981019, 5981020, 5981021, 5981022, 5981023, 5981024, 5981025, 5981026, 5981027, 5981028, 5981029, 5981030, 5981031, 5981032, 5981033, 5981034, 5981035, 5981036, 5981037, 5981039, 5981040, 5981041, 5981042, 5981043, 5981044, 5981045, 5981046, 5981047, 5981048, 5981049, 5981050, 5981051, 5981052, 5981053, 5981054, 5981055, 5981056, 5981057, 5981058, 5981060, 5981061, 5981062, 5981063, 5981064, 5981065, 5981066, 5981067, 5981068, 5981069, 5981070, 5981071, 5981072, 5981073, 5981074, 5981075, 5981076, 5981077, 5981078, 5981079, 5981080, 5981081, 5981082, 5981083, 5981084, 5981085, 5981086, 5981087, 5981088, 5981089, 5981090, 5981091, 5981092, 5981093, 5981094, 5981095, 5981096, 5981097, 5981098, 5981099, 5981100, 5981101)
    AND `id` IN (104215, 104217, 104245, 104246, 104247, 104251, 104270, 104273, 104274, 104275, 104277, 104278, 104295, 104300, 104694, 104695, 104696, 105699, 105703, 105704, 105705, 105715, 105729, 107324, 107435, 107470, 107471, 107472, 107486, 111362, 111363, 111364, 111365, 111366, 111367, 111372, 111563, 111572, 111575, 113617);
DELETE FROM `creature` WHERE `guid` IN (5981102, 5981103, 5981104, 5981105, 5981107, 5981108, 5981109, 5981110, 5981111, 5981112, 5981113, 5981114, 5981115, 5981116, 5981117, 5981118, 5981119, 5981120, 5981121, 5981122, 5981123, 5981124, 5981125, 5981126, 5981127, 5981128, 5981129, 5981130, 5981131, 5981132, 5981133, 5981134, 5981135, 5981136, 5981137, 5981138, 5981139, 5981140, 5981141, 5981142, 5981143, 5981144, 5981145, 5981146, 5981147, 5981148, 5981149, 5981150, 5981151, 5981152, 5981153, 5981154, 5981155, 5981156, 5981157, 5981158, 5981159, 5981160, 5981161, 5981162, 5981163, 5981164, 5981165, 5981166, 5981167, 5981168, 5981169, 5981170, 5981171, 5981172, 5981173, 5981174, 5981175, 5981176, 5981177, 5981178, 5981179, 5981180, 5981181, 5981182, 5981183, 5981184, 5981185, 5981186, 5981187, 5981188, 5981189, 5981190, 5981191, 5981192, 5981193, 5981194, 5981195, 5981196, 5981197, 5981199, 5981200, 5981201, 5981202, 5981203, 5981204, 5981205, 5981206, 5981207, 5981208, 5981209, 5981210, 5981211, 5981212, 5981213, 5981214, 5981215, 5981216, 5981217, 5981218, 5981219, 5981220, 5981221, 5981222, 5981223, 5981224, 5981225, 5981226, 5981227, 5981228, 5981230, 5981231, 5981232, 5981233, 5981234, 5981235, 5981236, 5981237, 5981238, 5981239, 5981240, 5981241, 5981242, 5981243, 5981244, 5981245, 5981246, 5981247, 5981248, 5981250, 5981251, 5981252, 5981253, 5981254, 5981255, 5981256, 5981257, 5981258, 5981259, 5981260, 5981261, 5981262, 5981263, 5981264, 5981265, 5981266, 5981267, 5981268, 5981269, 5981270, 5981271, 5981272, 5981273, 5981274, 5981275, 5981276, 5981277, 5981278, 5981279, 5981280, 5981281, 5981282, 5981283, 5981284, 5981285, 5981286, 5981287, 5981288, 5981289, 5981290, 5981291, 5981292, 5981293, 5981294, 5981295, 5981296, 5981297, 5981298, 5981299, 5981300, 5981301, 5981304, 5981305, 5981306, 5981307)
    AND `id` IN (104245, 104246, 104247, 104251, 104270, 104277, 104295, 104300, 104694, 104695, 104696, 105215, 105249, 105410, 105699, 105703, 105704, 105705, 105715, 105719, 106024, 106110, 106296, 107324, 107470, 107471, 107472, 107756, 108419, 110560, 110958, 110959, 110960, 111362, 111363, 111364, 111365, 111366, 111937, 112697, 112699);
DELETE FROM `creature` WHERE `guid` IN (5981308, 5981310, 5981311, 5981312, 5981313, 5981314, 5981315, 5981316, 5981317, 5981318, 5981319, 5981320, 5981321, 5981323, 5981324, 5981325, 5981326, 5981327, 5981328, 5981329, 5981330, 5981331, 5981333, 5981334, 5981335, 5981336, 5981337, 5981338, 5981339, 5981340, 5981341, 5981342, 5981344, 5983794, 5983857, 5983890, 5983936, 5983947, 5986375)
    AND `id` IN (104218, 104694, 104695, 104696, 105117, 105157, 105160, 106112, 106113, 106468, 107470, 107471, 107472, 107756, 108406, 110959, 110960);

-- creature_addon: 291 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5980901, 5980902, 5980903, 5980904, 5980905, 5980906, 5980907, 5980908, 5980909, 5980910, 5980911, 5980912, 5980913, 5980914, 5980915, 5980916, 5980917, 5980918, 5980919, 5980920, 5980921, 5980922, 5980923, 5980925, 5980927, 5980930, 5980931, 5980933, 5980936, 5980938, 5980942, 5980945, 5980948, 5980950, 5980951, 5980952, 5980953, 5980954, 5980955, 5980957, 5980958, 5980959, 5980960, 5980962, 5980967, 5980971, 5980972, 5980975, 5980978, 5980988, 5980989, 5980990, 5980991, 5980992, 5980993, 5980994, 5980995, 5980996, 5980998, 5980999, 5981001, 5981003, 5981005, 5981006, 5981009, 5981011, 5981013, 5981014, 5981016, 5981017, 5981018, 5981020, 5981021, 5981022, 5981025, 5981026, 5981027, 5981029, 5981030, 5981031, 5981032, 5981034, 5981035, 5981036, 5981037, 5981039, 5981040, 5981042, 5981048, 5981049, 5981050, 5981051, 5981052, 5981055, 5981056, 5981060, 5981061, 5981062, 5981063, 5981064, 5981065, 5981066, 5981067, 5981068, 5981070, 5981071, 5981072, 5981074, 5981076, 5981078, 5981079, 5981080, 5981081, 5981082, 5981083, 5981085, 5981086, 5981087, 5981092, 5981093, 5981096, 5981100, 5981102, 5981103, 5981104, 5981108, 5981112, 5981113, 5981114, 5981115, 5981116, 5981117, 5981118, 5981119, 5981121, 5981124, 5981129, 5981130, 5981132, 5981133, 5981134, 5981135, 5981136, 5981140, 5981141, 5981143, 5981146, 5981147, 5981148, 5981149, 5981151, 5981152, 5981153, 5981156, 5981157, 5981159, 5981160, 5981161, 5981162, 5981163, 5981165, 5981166, 5981167, 5981169, 5981170, 5981173, 5981176, 5981177, 5981178, 5981181, 5981183, 5981184, 5981186, 5981187, 5981188, 5981189, 5981190, 5981191, 5981193, 5981194, 5981195, 5981196, 5981197, 5981199, 5981201, 5981202, 5981205, 5981206, 5981212, 5981214, 5981217, 5981219, 5981220, 5981230, 5981231, 5981232, 5981233, 5981234, 5981235, 5981236);
DELETE FROM `creature_addon` WHERE `guid` IN (5981237, 5981238, 5981239, 5981240, 5981241, 5981242, 5981243, 5981244, 5981245, 5981246, 5981247, 5981248, 5981250, 5981251, 5981252, 5981253, 5981255, 5981256, 5981258, 5981259, 5981261, 5981264, 5981265, 5981266, 5981267, 5981268, 5981269, 5981270, 5981271, 5981272, 5981273, 5981274, 5981275, 5981276, 5981277, 5981278, 5981279, 5981280, 5981284, 5981285, 5981286, 5981287, 5981288, 5981289, 5981290, 5981291, 5981292, 5981293, 5981294, 5981295, 5981296, 5981297, 5981298, 5981299, 5981300, 5981301, 5981304, 5981305, 5981306, 5981307, 5981308, 5981310, 5981311, 5981312, 5981313, 5981314, 5981315, 5981316, 5981318, 5981319, 5981320, 5981321, 5981323, 5981324, 5981325, 5981326, 5981327, 5981328, 5981329, 5981330, 5981331, 5981333, 5981334, 5981335, 5981336, 5981337, 5981338, 5981340, 5981341, 5981342, 5981344);

-- creature_equip_template: 10 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104215 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104217 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104218 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104246 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104247 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104251 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104273 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 104278 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 106468 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111563 AND `ID` IN (1);

-- creature_loot_template: 148 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 134268 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 134280 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 134296 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 134308 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 134415 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 134480 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 137480 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 137482 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 137483 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 137484 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104215 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134360 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134374 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134385 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134392 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134460 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134473 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134503 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 134529 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 137485 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 137488 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104217 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 127926 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134271 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134287 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134298 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134310 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134432 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134447 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134513 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 134542 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137486 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137487 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137489 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137496 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137497 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137498 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 137499 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 140757 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104218 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104246 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104246 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104246 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104246 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104246 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 1155 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104247 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121243 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121260 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121263 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121265 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121269 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121271 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121338 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 121371 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 140221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 140222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104251 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104270 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104270 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104270 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104270 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104270 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104270 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104273 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104273 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104273 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104274 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104274 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104274 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104275 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104275 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104275 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104275 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104275 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104275 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (7);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104277 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104278 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104278 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104278 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104295 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104295 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104295 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104300 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104300 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104300 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 104300 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105699 AND `Item` = 121273 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105699 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105699 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105699 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105699 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105699 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105703 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105703 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105703 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105703 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105704 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105704 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105704 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105705 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105705 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105705 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105715 AND `Item` = 121221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105715 AND `Item` = 121232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105715 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105715 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105715 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105715 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111563 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111563 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111563 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112668 AND `Item` = 121240 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112668 AND `Item` = 121262 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112668 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112668 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112668 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112668 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);

-- creature_model_info: 118 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (31773, 31774, 45494, 54282, 55561, 59119, 61928, 62513, 63588, 64620, 66257, 66276, 66278, 66560, 66579, 66592, 66917, 67390, 68418, 68521, 68548, 68553, 68554, 68764, 68765, 68991, 68992, 68993, 69032, 69054, 69057, 69263, 69267, 69465, 69467, 69492, 69493, 69533, 69606, 69609, 69610, 69852, 69927, 69961, 69962, 69963, 69964, 69965, 69966, 69967, 69968, 69970, 69971, 69972, 69973, 69974, 69975, 69976, 69977, 70025, 70026, 70029, 70030, 70033, 70034, 70035, 70036, 70037, 70038, 70039, 70075, 70076, 70077, 70078, 70079, 70080, 70081, 70082, 70089, 70090, 70091, 70092, 70093, 70095, 70096, 70097, 70098, 70100, 70101, 70102, 70103, 70112, 70113, 70114, 70115, 70123, 70210, 70534, 70561, 70562, 70563, 70564, 70565, 70566, 70567, 70583, 70592, 70594, 70628, 71560, 71814, 71815, 72182, 72185, 887401, 887402, 887403, 887404);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 97140 AND `quest` IN (43314);

-- creature_questitem: 12 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 104215 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 104218 AND `Idx` IN (0, 1, 2, 3, 4);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 104277 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 105699 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 105703 AND `Idx` IN (0);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 97140 AND `quest` IN (43314);

-- creature_template: 96 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (102537, 104215, 104217, 104218, 104245, 104246, 104247, 104251, 104270, 104273, 104274, 104275, 104277, 104278, 104295, 104300, 104384, 104694, 104695, 104696, 104918, 105117, 105157, 105160, 105215, 105249, 105264, 105296, 105410, 105699, 105703, 105704, 105705, 105715, 105719, 105729, 105754, 106024, 106110, 106112, 106113, 106296, 106468, 106584, 106585, 107141, 107151, 107281, 107324, 107393, 107404, 107406, 107408, 107409, 107410, 107411, 107412, 107413, 107414, 107416, 107417, 107418, 107419, 107422, 107424, 107435, 107470, 107471, 107472, 107486, 107756, 108151, 108406, 108419, 110403, 110443, 110560, 110958, 110959, 110960, 111362, 111363, 111364, 111365, 111366, 111367, 111372, 111563, 111572, 111575, 111937, 112668, 112687, 112697, 112699, 113617);

-- creature_template_addon: 67 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (104215, 104217, 104218, 104245, 104246, 104247, 104251, 104270, 104273, 104274, 104275, 104277, 104278, 104295, 104300, 104694, 104695, 104696, 105117, 105160, 105215, 105249, 105410, 105699, 105703, 105704, 105705, 105715, 105719, 105729, 106024, 106110, 106112, 106113, 106296, 106468, 107141, 107151, 107281, 107324, 107435, 107470, 107471, 107472, 107486, 107756, 108406, 108419, 110443, 110560, 110958, 110959, 110960, 111362, 111363, 111364, 111365, 111366, 111367, 111372, 111563, 111572, 111575, 111937, 112697, 112699, 113617);

-- creature_template_model: 168 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102537 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104215 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104217 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104218 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104245 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104246 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104247 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104251 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104270 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104273 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104274 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104275 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104277 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104278 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104300 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104384 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104694 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104695 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104696 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104918 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105117 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105157 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105160 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105215 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105249 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105264 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105296 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105410 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105699 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105703 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105704 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105705 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105715 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105719 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105729 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105754 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106024 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106110 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106112 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106113 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106296 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106584 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106585 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107141 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107151 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107281 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107324 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107393 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107404 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107406 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107408 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107409 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107410 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107411 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107412 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107413 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107414 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107416 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107417 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107418 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107419 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107422 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107424 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107435 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107470 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107471 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107472 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107486 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107756 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108151 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108406 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108419 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110403 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110443 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110560 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110958 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110959 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110960 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111362 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111363 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111364 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111365 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111367 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111372 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111563 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111572 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111575 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111937 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112668 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112687 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112697 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112699 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113617 AND `Idx` IN (0, 1, 2, 3);

-- creature_text: 80 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 104215 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104215 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104215 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104215 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104215 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 4 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104217 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 3 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 4 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104218 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104245 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104251 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104278 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 104694 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104694 AND `GroupID` = 3 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 104695 AND `GroupID` = 3 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 104696 AND `GroupID` = 3 AND `ID` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_text` WHERE `CreatureID` = 105296 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105296 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105296 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105296 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106112 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 106113 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106468 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106468 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 107324 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 107435 AND `GroupID` = 0 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 107435 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 107435 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 107470 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 107472 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110443 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110443 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110443 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110443 AND `GroupID` = 3 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 110958 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 110959 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 110960 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 112697 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 112699 AND `GroupID` = 3 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1571);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1571);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6208);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 27 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5980902, 5980904, 5980906, 5980907, 5980908, 5980909, 5980910, 5980911, 5980912, 5980913, 5980914, 5980920, 5980921, 5980922, 5980923, 5980924, 5980925, 5980926, 5980927, 5980928, 5980929, 5980930, 5980931, 5980932, 5980933, 5980934, 5980935)
    AND `id` IN (249386, 250613, 250614, 250615, 250616, 250617, 250618, 250619, 250620, 250621, 250622, 250623, 250624, 250625, 251846, 251847, 251848, 251849, 252245, 252966, 252967, 253046, 253922, 253955, 265469, 265470, 266919);

-- gameobject_template: 23 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (249386, 250613, 250614, 250615, 250616, 250617, 250618, 250619, 250620, 250621, 250622, 250623, 250624, 250625, 251846, 251847, 251848, 251849, 252966, 252967, 253046, 253922, 266919);

-- gameobject_template_addon: 10 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (249386, 251846, 251847, 251848, 251849, 252966, 252967, 253046, 253922, 266919);

-- gossip_menu: 27 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 19515 AND `TextID` IN (28836);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19558 AND `TextID` IN (28918);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19564 AND `TextID` IN (28928);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19722 AND `TextID` IN (29253);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19728 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19729 AND `TextID` IN (29228);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19730 AND `TextID` IN (29227);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19731 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19734 AND `TextID` IN (29220);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19748 AND `TextID` IN (29229);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19749 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19750 AND `TextID` IN (29230);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19751 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19752 AND `TextID` IN (29231);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19753 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19754 AND `TextID` IN (29232);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19755 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19756 AND `TextID` IN (29233);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19757 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19758 AND `TextID` IN (29234);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19759 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19760 AND `TextID` IN (29235);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19761 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19762 AND `TextID` IN (29236);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19763 AND `TextID` IN (29218);
DELETE FROM `gossip_menu` WHERE `MenuID` = 19764 AND `TextID` IN (29265);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20738 AND `TextID` IN (31130);

-- gossip_menu_option: 15 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19515 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19558 AND `OptionID` IN (1);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19722 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19728 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19731 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19749 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19751 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19753 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19755 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19757 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19759 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19761 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19763 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19764 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20738 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6208 AND `GhostZone` IN (8079);

-- instance_encounters: 9 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3320, 3321, 3322, 3323, 3324, 3325, 3326, 3327, 3328);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1571);

-- item_template: 5 rows out, 25 rows back
DELETE FROM `item_template` WHERE `entry` IN (121243, 127926, 133806, 134280, 134415, 134432, 134447, 134460, 134473, 134480, 134503, 134513, 134529, 134542, 137480, 137482, 137483, 137484, 137485, 137486, 137487, 137488, 137489, 137496, 137497, 137498, 137499, 140421, 140757, 146680);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(121243, 4, 2, -1, 'Ambervale Shoulders', 145331, 2, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134280, 4, 2, -1, 'Swordsinger''s Wristguards', 145323, 2, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134415, 4, 1, -1, 'Arcanist''s Resonant Robes', 145270, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134432, 4, 1, -1, 'Amice of the Unfurling Tempest', 145269, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134447, 4, 2, -1, 'Veil of Unseen Strikes', 144655, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134460, 4, 2, -1, 'Fevermelt Legguards', 144656, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134473, 4, 3, -1, 'Collar of Fiery Allegiance', 145339, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134480, 4, 3, -1, 'Epaulets of Deceitful Intent', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134503, 4, 4, -1, 'Inferno Breastplate', 145042, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134513, 4, 4, -1, 'Helmet of Reverent Loyalty', 685013, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134529, 4, 0, -1, 'Chain of Scorched Bones', 9360042, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134542, 4, 0, -1, 'Jeweled Signet of Melandrus', 9408457, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137480, 4, 2, -1, 'Guileful Intruder Handguards', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137482, 4, 4, -1, 'Duskwatch Guard''s Boots', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137483, 4, 1, -1, 'Cape of the Duskwatch', 149759, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137484, 4, 0, -1, 'Flask of the Solemn Night', 8132377, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137485, 4, 0, -1, 'Infernal Writ', 8134945, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137486, 4, 0, -1, 'Windscar Whetstone', 8519378, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137487, 4, 0, -1, 'Strand of the Stars', 9360036, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137488, 4, 1, -1, 'Cord of Wicked Pyromania', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137489, 4, 3, -1, 'Arcane-Bound Gale Chain', 151514, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137496, 4, 1, -1, 'Suramar Magistrate Leggings', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137497, 4, 2, -1, 'Footpads of the Swift Balestra', 144668, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137498, 4, 3, -1, 'Luminous Bladesworn Hauberk', 145337, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137499, 4, 4, -1, 'Roaring Breeze Waistguard', 145040, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1318, 1319);

-- npc_spellclick_spells: 9 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 104215 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 104218 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 104245 AND `spell_id` IN (210253);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 104384 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 105264 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 105715 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 105754 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 107141 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 107281 AND `spell_id` IN (46598);

-- npc_text: 18 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (28836, 28918, 28928, 29218, 29220, 29227, 29228, 29229, 29230, 29231, 29232, 29233, 29234, 29235, 29236, 29253, 29265, 31130);

-- pickpocketing_loot_template: 189 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104246 AND `Item` IN (136557, 136558, 136567, 136569, 136575, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104247 AND `Item` IN (136557, 136558, 136567, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104251 AND `Item` IN (136557, 136558, 136567, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104273 AND `Item` IN (136545, 136556, 136561, 139781, 151147, 151149, 151150, 151151, 151152, 151153, 151154, 151156, 151157, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104275 AND `Item` IN (136545, 136556, 136561, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151156, 151158, 151159, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104277 AND `Item` IN (124113, 124438, 124439, 129860);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104278 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104295 AND `Item` IN (136545, 136556, 136561, 136571, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 104300 AND `Item` IN (136545, 136556, 136561, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105699 AND `Item` IN (124113, 124438, 124439, 129860);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105715 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111563 AND `Item` IN (136557, 136558, 136567, 136569, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160);

-- quest_details: 1 rows out, 0 rows back
DELETE FROM `quest_details` WHERE `ID` IN (43314);

-- quest_offer_reward: 1 rows out, 0 rows back
DELETE FROM `quest_offer_reward` WHERE `ID` IN (43314);

-- quest_request_items: 1 rows out, 0 rows back
DELETE FROM `quest_request_items` WHERE `ID` IN (43314);

-- quest_template: 1 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (43314);

-- quest_template_addon: 1 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (43314);

-- skinning_loot_template: 6 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 105703 AND `Item` IN (124113, 124120, 124124, 124439, 129746, 129888);

-- smart_scripts: 30 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104246 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104246 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104247 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104247 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104270 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104270 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104277 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104277 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104295 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104295 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104300 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 104300 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105699 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105703 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105704 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105705 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105715 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105715 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106585 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107470 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107471 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107472 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 107486 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110958 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110959 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 110960 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111563 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111563 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113617 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113617 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_area: 5 rows out, 0 rows back
DELETE FROM `spell_area` WHERE `spell` = 211081 AND `area` = 8079 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 211084 AND `area` = 8079 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 211093 AND `area` = 8079 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 211102 AND `area` = 8079 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);
DELETE FROM `spell_area` WHERE `spell` = 213213 AND `area` = 8079 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);

-- spell_cone: 7 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (206574, 206580, 207979, 209027, 209628, 212031, 214688);

-- spell_dbc: 139 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (165091, 188326, 206309, 206574, 206580, 206888, 207221, 207261, 207278, 207806, 207815, 207819, 207850, 207881, 207887, 207906, 207907, 207979, 207980, 207981, 208165, 208182, 208275, 208378, 208561, 208631, 208676, 208900, 209027, 209033, 209036, 209378, 209404, 209410, 209435, 209438, 209477, 209485, 209495, 209515, 209516, 209519, 209524, 209602, 209613, 209614, 209628, 209667, 209671, 209676, 209678, 209712, 209713, 209717, 209719, 209722, 209723, 209741, 209742, 210129, 210140, 210143, 210253, 210257, 210261, 210270, 210319, 210435, 210534, 210860, 211081, 211084, 211093, 211102, 211293, 211296, 211298, 211299, 211303, 211384, 211387, 211401, 211406, 211408, 211457, 211464, 211470, 211473, 211477, 212031, 212479, 212480, 213080, 213089, 213095, 213096, 213097, 213098, 213099, 213100, 213101, 213102, 213103, 213104, 213105, 213106, 213107, 213108, 213213, 213233, 213304, 213954, 214688, 214690, 214692, 215204, 215238, 215252, 219475, 219477, 219483, 219488, 219496, 219498, 220629, 220633, 220697, 224329, 224330, 224333, 224374, 224375, 224376, 224377, 227147, 227148, 227258, 229799, 239195);

-- spell_target_position: 2 rows out, 0 rows back
DELETE FROM `spell_target_position` WHERE `ID` = 208631 AND `EffectIndex` IN (0);
DELETE FROM `spell_target_position` WHERE `ID` = 213233 AND `EffectIndex` IN (0);

-- vehicle_accessory: 7 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 5980923 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5981039 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5981070 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5981103 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5981113 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5981143 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5981195 AND `seat_id` IN (0);

-- waypoint_data: 87 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59809540 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59809600 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59809620 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59809720 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 59810010 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59810920 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 16, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59811130 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59811160 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8);
DELETE FROM `waypoint_data` WHERE `id` = 59811350 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 59811460 AND `point` IN (1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59811830 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59812170 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 59812190 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
