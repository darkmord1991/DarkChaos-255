-- Undo of step 1 of the Broken Isles port (BlackRookHold).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10760, 10761);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10760, 10761);

-- creature: 201 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5930901, 5930902, 5930904, 5930905, 5930906, 5930907, 5930908, 5930909, 5930910, 5930911, 5930912, 5930913, 5930914, 5930915, 5930916, 5930917, 5930918, 5930919, 5930920, 5930921, 5930922, 5930923, 5930924, 5930925, 5930926, 5930927, 5930928, 5930929, 5930930, 5930931, 5930932, 5930933, 5930934, 5930935, 5930936, 5930937, 5930938, 5930939, 5930940, 5930941, 5930942, 5930943, 5930944, 5930945, 5930946, 5930947, 5930948, 5930949, 5930950, 5930951, 5930952, 5930953, 5930954, 5930955, 5930956, 5930957, 5930958, 5930959, 5930960, 5930961, 5930962, 5930963, 5930964, 5930965, 5930966, 5930967, 5930968, 5930969, 5930970, 5930971, 5930972, 5930973, 5930974, 5930975, 5930976, 5930977, 5930978, 5930979, 5930980, 5930981, 5930982, 5930983, 5930984, 5930985, 5930986, 5930987, 5930988, 5930989, 5930990, 5930991, 5930992, 5930993, 5930994, 5930995, 5930996, 5930997, 5930998, 5930999, 5931000, 5931001, 5931002, 5931003, 5931004, 5931005, 5931006, 5931007, 5931008, 5931010, 5931011, 5931012, 5931013, 5931014, 5931015, 5931016, 5931017, 5931018, 5931019, 5931020, 5931021, 5931022, 5931023, 5931024, 5931025, 5931026, 5931027, 5931028, 5931029, 5931030, 5931031, 5931032, 5931033, 5931034, 5931035, 5931036, 5931037, 5931038, 5931039, 5931040, 5931041, 5931042, 5931043, 5931044, 5931045, 5931046, 5931047, 5931048, 5931049, 5931050, 5931051, 5931052, 5931053, 5931054, 5931055, 5931056, 5931057, 5931058, 5931059, 5931060, 5931061, 5931062, 5931063, 5931064, 5931065, 5931066, 5931067, 5931068, 5931069, 5931070, 5931071, 5931072, 5931073, 5931074, 5931075, 5931076, 5931077, 5931078, 5931079, 5931080, 5931081, 5931082, 5931083, 5931084, 5931085, 5931086, 5931087, 5931088, 5931089, 5931090, 5931091, 5931092, 5931093, 5931094, 5931095, 5931096, 5931097, 5931098, 5931099, 5931100, 5931101, 5931102)
    AND `id` IN (98201, 98243, 98275, 98280, 98362, 98366, 98368, 98370, 98521, 98538, 98542, 98677, 98681, 98691, 98696, 98706, 98792, 98810, 98813, 98900, 98949, 98970, 100759, 101839, 102094, 102095, 102781, 102788, 103102, 103662, 103857, 112725);
DELETE FROM `creature` WHERE `guid` IN (5931103)
    AND `id` IN (102095);

-- creature_addon: 106 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5930904, 5930911, 5930913, 5930916, 5930920, 5930921, 5930922, 5930924, 5930927, 5930929, 5930931, 5930934, 5930937, 5930938, 5930939, 5930940, 5930941, 5930942, 5930943, 5930944, 5930945, 5930946, 5930947, 5930948, 5930949, 5930950, 5930951, 5930952, 5930953, 5930954, 5930955, 5930957, 5930958, 5930959, 5930960, 5930961, 5930962, 5930963, 5930964, 5930966, 5930967, 5930968, 5930969, 5930973, 5930974, 5930975, 5930976, 5930979, 5930980, 5930981, 5930982, 5930983, 5930984, 5930985, 5930986, 5930988, 5930989, 5930990, 5930991, 5930992, 5930993, 5930994, 5930995, 5930996, 5930997, 5930998, 5930999, 5931000, 5931001, 5931002, 5931004, 5931006, 5931007, 5931010, 5931011, 5931012, 5931015, 5931016, 5931018, 5931020, 5931021, 5931022, 5931023, 5931024, 5931028, 5931030, 5931032, 5931033, 5931034, 5931035, 5931037, 5931038, 5931039, 5931041, 5931048, 5931051, 5931052, 5931054, 5931055, 5931056, 5931057, 5931059, 5931061, 5931071, 5931073, 5931085);

-- creature_equip_template: 24 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100485 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 101028 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 101054 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102094 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102095 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102788 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112725 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98243 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98275 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98366 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98368 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98370 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98521 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98538 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98691 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98696 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98706 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98810 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98949 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98965 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98970 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99426 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99857 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99858 AND `ID` IN (1);

-- creature_loot_template: 222 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 100485 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100485 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100485 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100485 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101839 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101839 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102094 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102094 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102094 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102094 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102094 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102094 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102095 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102095 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102095 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102095 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102095 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102095 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102781 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102781 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102788 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102788 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112725 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112725 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112725 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112725 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112725 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112725 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98243 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98275 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98275 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98275 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98275 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98275 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98275 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 121219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98280 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98366 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98366 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98366 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98366 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98366 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98366 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98368 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98368 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98368 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98368 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98368 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98368 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 121166 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98370 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 121184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 121213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98521 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 121184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 121192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 121212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98538 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 134437 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 134442 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 134469 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 136714 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 136976 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 136977 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 139241 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 139242 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 139245 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 139246 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98542 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98677 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98677 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98677 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98677 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98681 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98691 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98691 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98691 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98691 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98691 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98691 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 134412 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 134419 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 134440 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 134490 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 134519 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 136724 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 136978 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98696 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98706 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98706 AND `Item` = 132232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98706 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98706 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98706 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98706 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98792 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98792 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98792 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98792 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98792 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98792 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98810 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98810 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98810 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98810 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98810 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98810 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 140220 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98813 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 141291 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98900 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134362 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134373 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134390 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134391 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134426 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134483 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134507 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 134528 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 136715 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 136979 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98949 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 127930 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134384 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134394 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134431 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134451 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134477 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134499 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 134510 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 136716 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 136717 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 136718 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 136770 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 137272 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 137694 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 137858 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 137931 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 139240 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 139243 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 139244 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 139247 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 139453 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 141592 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 142543 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 142545 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 142546 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 143628 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98970 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 127930 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134358 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134370 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134384 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134394 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134431 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134451 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134477 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134499 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 134510 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 136716 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 136770 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 137694 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 137858 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 137931 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 139240 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 139243 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 139244 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 139247 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 141592 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99611 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);

-- creature_model_info: 41 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (42742, 55150, 63994, 64476, 64480, 64482, 64483, 64484, 64485, 64620, 65054, 65304, 65718, 65743, 65762, 65785, 65786, 65787, 65812, 65814, 65833, 65837, 65950, 65951, 65954, 65995, 66032, 66164, 66209, 66281, 66853, 67478, 67488, 67518, 67783, 68011, 68012, 68013, 68014, 72237, 885901);

-- creature_questitem: 9 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98542 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98813 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98970 AND `Idx` IN (0, 1, 2, 3, 4);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99611 AND `Idx` IN (0);

-- creature_template: 48 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (98201, 98243, 98275, 98280, 98362, 98366, 98368, 98370, 98521, 98538, 98542, 98677, 98681, 98691, 98696, 98706, 98792, 98810, 98813, 98900, 98949, 98965, 98970, 99090, 99426, 99611, 99664, 99857, 99858, 100436, 100485, 100486, 100759, 100861, 100994, 101008, 101028, 101054, 101839, 102094, 102095, 102781, 102788, 103102, 103662, 103857, 111706, 112725);

-- creature_template_addon: 37 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (98201, 98243, 98275, 98280, 98362, 98366, 98368, 98370, 98521, 98538, 98542, 98677, 98681, 98691, 98696, 98706, 98792, 98810, 98813, 98900, 98949, 98965, 98970, 100759, 100861, 101008, 101054, 101839, 102094, 102095, 102781, 102788, 103102, 103662, 103857, 111706, 112725);

-- creature_template_model: 55 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100436 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100485 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100486 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100759 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100861 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100994 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101008 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101028 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101054 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101839 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102094 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102095 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102781 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102788 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103102 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103662 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103857 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111706 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112725 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98243 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98275 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98280 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98362 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98368 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98370 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98521 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98538 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98542 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98681 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98696 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98706 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98792 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98810 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98813 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98900 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98949 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98965 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98970 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99090 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99426 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99611 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99664 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99857 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99858 AND `Idx` IN (0);

-- creature_template_movement: 4 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (99664, 100759, 103662, 103857);

-- creature_text: 52 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 101028 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101028 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101054 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101054 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101054 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101054 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98521 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98542 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98542 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98542 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98542 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98696 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98706 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98792 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98792 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98810 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98900 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98949 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98965 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98965 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 98965 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98965 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98970 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98970 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98970 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98970 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99426 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99611 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99611 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 99611 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99611 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99611 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99611 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99857 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99857 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99858 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99858 AND `GroupID` = 1 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1501);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1501);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6203);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 26 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5930901, 5930902, 5930903, 5930904, 5930905, 5930906, 5930907, 5930908, 5930909, 5930910, 5930911, 5930912, 5930913, 5930915, 5930916, 5930917, 5930918, 5930919, 5930921, 5930922, 5930923, 5930925, 5930927, 5930928, 5930929, 5930930)
    AND `id` IN (205036, 205037, 205038, 205044, 245079, 245080, 245104, 245105, 246409, 246410, 246505, 246669, 247399, 247400, 247401, 247402, 247403, 247404, 247405, 247406, 247407, 247498, 252247, 252327, 252328, 253921);

-- gameobject_template: 21 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (245079, 245080, 245104, 245105, 246409, 246410, 246505, 246669, 247399, 247400, 247401, 247402, 247403, 247404, 247405, 247406, 247407, 247498, 252327, 252328, 253921);

-- gameobject_template_addon: 17 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (245079, 245080, 245104, 245105, 247399, 247400, 247401, 247402, 247403, 247404, 247405, 247406, 247407, 247498, 252327, 252328, 253921);

-- gossip_menu: 1 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 20737 AND `TextID` IN (31129);

-- gossip_menu_option: 1 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20737 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6203 AND `GhostZone` IN (7805);

-- instance_encounters: 12 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3120, 3121, 3122, 3123, 3124, 3125, 3126, 3127, 3128, 3129, 3130, 3131);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1501);

-- item_template: 7 rows out, 23 rows back
DELETE FROM `item_template` WHERE `entry` IN (127930, 134412, 134419, 134426, 134437, 134440, 134442, 134469, 134483, 134490, 134507, 134519, 134528, 136714, 136715, 136724, 136976, 136977, 136978, 136979, 137694, 137858, 137931, 138988, 139241, 139242, 139245, 139246, 139319, 139453);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(134412, 4, 1, -1, 'Cloak of Unwavering Loyalty', 149804, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134419, 4, 1, -1, 'Slippers of Heedless Sacrifice', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134426, 4, 1, -1, 'Collar of Raking Claws', 145266, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134437, 4, 1, -1, 'Harrowing Soulspun Bracers', 145268, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134440, 4, 2, -1, 'Soulstarve Hood', 144655, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134442, 4, 2, -1, 'Tooled Rivermoor Boots', 144668, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134469, 4, 3, -1, 'Midnight Reaper Handwraps', 145338, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134483, 4, 3, -1, 'Fel-Hammered Greaves', 145341, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134490, 4, 0, -1, 'Ring of Contempt', 9408440, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134507, 4, 4, -1, 'Leadfoot Earthshakers', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134519, 4, 4, -1, 'Ravencrest Bonecrush Gauntlets', 145043, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134528, 4, 0, -1, 'Band of Callous Dominance', 9408438, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136714, 4, 0, -1, 'Amalgam''s Seventh Spine', 8457655, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136715, 4, 0, -1, 'Spiked Counterweight', 9120362, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136724, 4, 3, -1, 'Soul-Torn Fury Cinch', 151514, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136976, 4, 4, -1, 'Etheldrin''s Breastplate', 145042, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136977, 4, 1, -1, 'Shadowfeather Shawl', 149774, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136978, 4, 0, -1, 'Ember of Nullification', 9362632, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136979, 4, 2, -1, 'Shorn Batbrood Cuffs', 144658, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139241, 4, 4, -1, 'Rook Footman''s Warboots', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139242, 4, 2, -1, 'Raven''s Veil Gloves', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139245, 4, 3, -1, 'Shadow Archer''s Spaulders', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139246, 4, 1, -1, 'Ravencourt Formal Robes', 145270, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1204, 1205);

-- npc_text: 1 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (31129);

-- pickpocketing_loot_template: 18 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98810 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151163);

-- skinning_loot_template: 6 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98813 AND `Item` IN (124113, 124124, 124438, 124439, 129746, 129888);

-- smart_scripts: 57 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931078 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931078 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931078 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931078 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931078 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931082 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931082 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931082 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931082 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931082 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931082 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931084 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931084 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931084 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931084 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931084 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931084 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931086 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = -5931086 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100485 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100485 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100486 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101839 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102094 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102095 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102781 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102788 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102788 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112725 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112725 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 245104 AND `source_type` = 1 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 245105 AND `source_type` = 1 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 245105 AND `source_type` = 1 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 246505 AND `source_type` = 1 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 247402 AND `source_type` = 1 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 247498 AND `source_type` = 1 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98243 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98243 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98275 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98275 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98280 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98366 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98368 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98370 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98370 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98521 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98521 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98538 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98538 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98677 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98677 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98681 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98691 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98706 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98706 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98810 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98810 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_area: 1 rows out, 0 rows back
DELETE FROM `spell_area` WHERE `spell` = 199368 AND `area` = 7805 AND `quest_start` = 0 AND `aura_spell` = 0 AND `racemask` = 0 AND `gender` IN (2);

-- spell_cone: 4 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (197974, 200261, 200344, 200914);

-- spell_dbc: 117 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (188338, 193633, 194774, 194956, 194960, 194966, 194969, 194981, 195254, 195943, 196078, 196517, 196587, 196588, 196589, 196590, 196883, 196916, 196925, 196930, 197367, 197394, 197418, 197429, 197478, 197484, 197546, 197687, 197696, 197703, 197797, 197821, 197974, 198073, 198079, 198080, 198114, 198245, 198446, 198499, 198501, 198502, 198635, 198641, 198781, 198782, 198820, 198833, 198835, 198911, 198961, 198984, 199064, 199092, 199097, 199143, 199160, 199168, 199193, 199243, 199368, 199567, 199663, 200084, 200099, 200105, 200248, 200261, 200291, 200325, 200343, 200344, 200345, 200643, 200784, 200913, 200914, 200958, 201061, 201062, 201063, 201064, 201070, 201139, 201141, 201244, 201733, 202019, 203163, 204063, 204064, 205210, 205211, 205212, 214001, 214002, 214003, 215377, 222378, 222388, 222397, 222417, 224188, 224426, 224427, 224428, 225573, 225578, 225732, 225908, 225909, 225917, 225962, 225963, 225998, 227913, 241672);

-- spell_script_names: 11 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 194960 AND `ScriptName` IN ('spell_brh_soul_echo_hit');
DELETE FROM `spell_script_names` WHERE `spell_id` = 198820 AND `ScriptName` IN ('spell_brh_dark_strip');
DELETE FROM `spell_script_names` WHERE `spell_id` = 199567 AND `ScriptName` IN ('spell_brh_dark_strip');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200105 AND `ScriptName` IN ('spell_brh_sacrifice_soul');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200343 AND `ScriptName` IN ('spell_brh_arrow_barrage');
DELETE FROM `spell_script_names` WHERE `spell_id` = 201139 AND `ScriptName` IN ('spell_brh_brutal_assault');
DELETE FROM `spell_script_names` WHERE `spell_id` = 201733 AND `ScriptName` IN ('spell_brh_stinging_swarm');
DELETE FROM `spell_script_names` WHERE `spell_id` = 203163 AND `ScriptName` IN ('spell_brh_sic_bats');
DELETE FROM `spell_script_names` WHERE `spell_id` = 214001 AND `ScriptName` IN ('spell_brh_leap');
DELETE FROM `spell_script_names` WHERE `spell_id` = 225917 AND `ScriptName` IN ('spell_brh_internal_rupture');
DELETE FROM `spell_script_names` WHERE `spell_id` = 225962 AND `ScriptName` IN ('spell_brh_leap');

-- waypoint_data: 60 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59309130 AND `point` IN (1, 10, 11, 12, 13, 14, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59309840 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59310180 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59310200 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59310390 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59310510 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59310590 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59310610 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59310710 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 59310730 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
