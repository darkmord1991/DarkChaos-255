-- Undo of step 1 of the Broken Isles port (VaultOfTheWardens).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10720, 10721);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10720, 10721);

-- creature: 298 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5910901, 5910902, 5910903, 5910904, 5910905, 5910906, 5910907, 5910908, 5910909, 5910910, 5910911, 5910912, 5910913, 5910914, 5910915, 5910916, 5910917, 5910918, 5910919, 5910921, 5910923, 5910924, 5910925, 5910926, 5910927, 5910929, 5910930, 5910931, 5910932, 5910933, 5910934, 5910935, 5910937, 5910939, 5910940, 5910941, 5910943, 5910944, 5910945, 5910946, 5910947, 5910948, 5910949, 5910950, 5910951, 5910953, 5910954, 5910955, 5910956, 5910957, 5910958, 5910959, 5910961, 5910963, 5910964, 5910966, 5910967, 5910968, 5910969, 5910970, 5910972, 5910973, 5910974, 5910975, 5910977, 5910979, 5910980, 5910981, 5910982, 5910983, 5910984, 5910987, 5910989, 5910990, 5910991, 5910992, 5910993, 5910994, 5910995, 5910996, 5910997, 5910998, 5911000, 5911001, 5911004, 5911007, 5911008, 5911009, 5911010, 5911011, 5911012, 5911013, 5911014, 5911015, 5911016, 5911018, 5911021, 5911022, 5911023, 5911026, 5911027, 5911028, 5911029, 5911030, 5911031, 5911034, 5911035, 5911036, 5911037, 5911039, 5911040, 5911041, 5911042, 5911043, 5911044, 5911045, 5911046, 5911047, 5911048, 5911049, 5911052, 5911053, 5911054, 5911059, 5911062, 5911064, 5911065, 5911066, 5911067, 5911068, 5911069, 5911070, 5911071, 5911072, 5911073, 5911074, 5911075, 5911076, 5911083, 5911084, 5911085, 5911086, 5911087, 5911088, 5911089, 5911090, 5911091, 5911092, 5911093, 5911094, 5911095, 5911096, 5911097, 5911098, 5911099, 5911100, 5911101, 5911102, 5911103, 5911105, 5911106, 5911107, 5911108, 5911109, 5911110, 5911111, 5911112, 5911113, 5911114, 5911115, 5911116, 5911117, 5911118, 5911119, 5911120, 5911121, 5911122, 5911123, 5911124, 5911125, 5911126, 5911127, 5911128, 5911129, 5911130, 5911131, 5911132, 5911133, 5911134, 5911135, 5911136, 5911137, 5911138, 5911139, 5911140, 5911141, 5911142, 5911143, 5911144, 5911145)
    AND `id` IN (95885, 95886, 95887, 95888, 96015, 96480, 96524, 96584, 96587, 96657, 97677, 97678, 98118, 98177, 98271, 98272, 98533, 98926, 98954, 98963, 99013, 99018, 99198, 99277, 99806, 99837, 99870, 99956, 104341);
DELETE FROM `creature` WHERE `guid` IN (5911146, 5911147, 5911148, 5911149, 5911150, 5911151, 5911152, 5911153, 5911154, 5911155, 5911156, 5911157, 5911158, 5911159, 5911160, 5911161, 5911162, 5911163, 5911164, 5911165, 5911166, 5911167, 5911168, 5911169, 5911170, 5911171, 5911172, 5911173, 5911174, 5911175, 5911176, 5911177, 5911178, 5911179, 5911180, 5911181, 5911184, 5911185, 5911186, 5911187, 5911188, 5911189, 5911190, 5911191, 5911192, 5911193, 5911194, 5911195, 5911196, 5911197, 5911198, 5911199, 5911200, 5911201, 5916318, 5916323, 5916337, 5916341, 5916345, 5916350, 5916412, 5916413, 5916414, 5916449, 5916450, 5916451, 5916460, 5916464, 5916465, 5916467, 5916469, 5916475, 5916482, 5916484, 5916485, 5916487, 5916489, 5916490, 5916492, 5916493, 5916502, 5916503, 5916504, 5916507, 5916515, 5916520, 5916521, 5916522, 5916523, 5916531, 5916580, 5916590, 5916604, 5916607, 5916609, 5916613, 5916614, 5916615)
    AND `id` IN (96480, 98963, 99649, 99872, 99953, 100364, 100525, 102566, 102583, 102584, 120300);

-- creature_addon: 3 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5910974, 5911088, 5911092);

-- creature_equip_template: 21 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100351 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100364 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 103860 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95885 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95888 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96584 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96657 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98177 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98272 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98926 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98954 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99013 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99018 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99198 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99644 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99645 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99676 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99728 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99870 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99872 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99956 AND `ID` IN (1);

-- creature_loot_template: 170 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 100364 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100364 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102566 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102566 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102566 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102566 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102566 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 121002 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102583 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102584 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102584 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 134362 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 134369 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 134390 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 134398 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 137502 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 137509 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 137517 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 137524 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 137532 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 137537 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95885 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137504 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137505 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137510 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137512 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137519 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137520 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137523 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137526 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137535 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 137539 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95886 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137506 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137513 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137516 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137527 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137533 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137536 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 137540 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95887 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 127931 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 134356 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 134371 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 134386 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 134392 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137507 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137508 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137514 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137515 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137521 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137522 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137528 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137529 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137531 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137541 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137852 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 137930 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95888 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 137503 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 137511 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 137518 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 137525 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 137530 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 137538 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96015 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 121050 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 140220 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96480 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 121358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 141285 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96584 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96587 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96657 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 121044 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97677 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 121005 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 141285 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97678 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98177 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98177 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98177 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98177 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98533 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98533 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98533 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98533 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98533 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98533 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 121023 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 121360 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98926 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 121051 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 121054 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 121361 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98954 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98963 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98963 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99649 AND `Item` = 121055 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99649 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99649 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99649 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99649 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99649 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 136558 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 880230 AND `Reference` = 880230 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99956 AND `Item` = 880730 AND `Reference` = 880730 AND `GroupId` IN (0);

-- creature_model_info: 63 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (31671, 32708, 41155, 58479, 62277, 62511, 62786, 64253, 64432, 64441, 64442, 64476, 64480, 64482, 64719, 64727, 64805, 64973, 65074, 65155, 65542, 65666, 65890, 65894, 65898, 65922, 65926, 66018, 66204, 66403, 66406, 66480, 66531, 66611, 66736, 66917, 67182, 67229, 67347, 67618, 67798, 68018, 70372, 70373, 70670, 70673, 70674, 70675, 70676, 70677, 70678, 70679, 70680, 73258, 73259, 73260, 73347, 75725, 75726, 75727, 885301, 885302, 885303);

-- creature_questitem: 13 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 102583 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95887 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95888 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96015 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99675 AND `Idx` IN (0, 1, 2);

-- creature_template: 77 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (95878, 95883, 95885, 95886, 95887, 95888, 96015, 96241, 96480, 96524, 96584, 96587, 96657, 96933, 97576, 97677, 97678, 98082, 98118, 98177, 98187, 98271, 98272, 98533, 98926, 98940, 98954, 98963, 99013, 99018, 99198, 99233, 99240, 99277, 99644, 99645, 99649, 99651, 99655, 99657, 99675, 99676, 99678, 99704, 99728, 99806, 99837, 99870, 99872, 99953, 99956, 99957, 100336, 100351, 100364, 100525, 101591, 102310, 102566, 102583, 102584, 102637, 103342, 103860, 104293, 104341, 107594, 120300, 5900001, 5900002, 5900003, 5900004, 5900005, 5900006, 5900007, 5900008, 5900009);

-- creature_template_addon: 45 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (95885, 95886, 95887, 95888, 96015, 96480, 96524, 96584, 96587, 96657, 97677, 97678, 98118, 98177, 98271, 98272, 98533, 98926, 98954, 98963, 99013, 99018, 99198, 99240, 99277, 99644, 99645, 99649, 99678, 99704, 99806, 99837, 99870, 99872, 99953, 99956, 100336, 100364, 100525, 102566, 102583, 102584, 103860, 104341, 120300);

-- creature_template_model: 93 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100336 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100351 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100364 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100525 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101591 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102310 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102566 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102583 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102584 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102637 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103342 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103860 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104293 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104341 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107594 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120300 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900001 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900005 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900006 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900007 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900008 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 5900009 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95878 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95883 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95885 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95886 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95887 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95888 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96015 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96241 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96480 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96524 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96584 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96587 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96657 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96933 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97576 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97678 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98082 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98118 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98177 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98187 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98271 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98272 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98533 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98926 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98940 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98954 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98963 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99018 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99198 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99233 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99240 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99277 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99644 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99645 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99649 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99651 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99655 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99657 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99675 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99676 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99678 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99704 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99806 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99837 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99870 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99872 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99953 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99956 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99957 AND `Idx` IN (0);

-- creature_template_movement: 6 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (99657, 5900001, 5900003, 5900006, 5900008, 5900009);

-- creature_text: 59 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 102583 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103860 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103860 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103860 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95885 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95886 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95887 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95888 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96015 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96015 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96015 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96015 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96657 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99013 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99013 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99013 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99240 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99645 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99651 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99657 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99676 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99704 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99728 AND `GroupID` = 4 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1493);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1493);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6201);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 106 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5910901, 5910903, 5910904, 5910905, 5910906, 5910907, 5910908, 5910909, 5910910, 5910911, 5910912, 5910914, 5910915, 5910917, 5910918, 5910919, 5910922, 5910923, 5910924, 5910925, 5910926, 5910927, 5910930, 5910931, 5910932, 5910933, 5910934, 5910935, 5910936, 5910937, 5910938, 5910939, 5910940, 5910941, 5910942, 5910943, 5910944, 5910945, 5910946, 5910947, 5910948, 5910949, 5910950, 5910951, 5910952, 5910953, 5910954, 5910955, 5910956, 5910957, 5910958, 5910959, 5910960, 5910961, 5910962, 5910963, 5910964, 5910965, 5910966, 5910967, 5910968, 5910969, 5910970, 5910971, 5910972, 5910973, 5910974, 5910975, 5910976, 5910977, 5910978, 5910979, 5910980, 5910981, 5910982, 5910983, 5910984, 5910985, 5910986, 5910987, 5910988, 5910989, 5910990, 5910991, 5910992, 5910993, 5910994, 5910995, 5910996, 5910997, 5910998, 5910999, 5911000, 5911001, 5911007, 5916304, 5916308, 5916317, 5916389, 5916390, 5916392, 5916395, 5916396, 5916397, 5916398, 5916399)
    AND `id` IN (214885, 243907, 243921, 243922, 244409, 245518, 246042, 246047, 246048, 246049, 246053, 246054, 246055, 246057, 246058, 246059, 246060, 246061, 246062, 246063, 246064, 246065, 246066, 246067, 246068, 246069, 246070, 246071, 246072, 246073, 246074, 246075, 246076, 246077, 246078, 246079, 246080, 246081, 246082, 246083, 246084, 246085, 246086, 246087, 246088, 246089, 246090, 246091, 246092, 246093, 246094, 246095, 246096, 246097, 246098, 246099, 246100, 246101, 246102, 246110, 246111, 246112, 246113, 246418, 246506, 246507, 246508, 246509, 246510, 246511, 246512, 246513, 246514, 246515, 246516, 246517, 246727, 247080, 247081, 247082);

-- gameobject_template: 81 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (243907, 243921, 243922, 244409, 245335, 245518, 246042, 246047, 246048, 246049, 246053, 246054, 246055, 246057, 246058, 246059, 246060, 246061, 246062, 246063, 246064, 246065, 246066, 246067, 246068, 246069, 246070, 246071, 246072, 246073, 246074, 246075, 246076, 246077, 246078, 246079, 246080, 246081, 246082, 246083, 246084, 246085, 246086, 246087, 246088, 246089, 246090, 246091, 246092, 246093, 246094, 246095, 246096, 246097, 246098, 246099, 246100, 246101, 246102, 246110, 246111, 246112, 246113, 246418, 246506, 246507, 246508, 246509, 246510, 246511, 246512, 246513, 246514, 246515, 246516, 246517, 246727, 247010, 247080, 247081, 247082);

-- gameobject_template_addon: 74 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (246042, 246047, 246048, 246049, 246053, 246054, 246055, 246057, 246058, 246059, 246060, 246061, 246062, 246063, 246064, 246065, 246066, 246067, 246068, 246069, 246070, 246071, 246072, 246073, 246074, 246075, 246076, 246077, 246078, 246079, 246080, 246081, 246082, 246083, 246084, 246085, 246086, 246087, 246088, 246089, 246090, 246091, 246092, 246093, 246094, 246095, 246096, 246097, 246098, 246099, 246100, 246101, 246102, 246110, 246111, 246112, 246113, 246418, 246506, 246507, 246508, 246509, 246510, 246511, 246512, 246513, 246514, 246515, 246516, 246517, 246727, 247080, 247081, 247082);

-- gossip_menu: 1 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 19363 AND `TextID` IN (28532);

-- gossip_menu_option: 1 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 19363 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6201 AND `GhostZone` IN (7787);

-- instance_encounters: 15 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3040, 3041, 3042, 3043, 3044, 3045, 3046, 3047, 3048, 3049, 3050, 3051, 3052, 3053, 3054);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1493);

-- item_template: 8 rows out, 42 rows back
DELETE FROM `item_template` WHERE `entry` IN (127931, 134371, 134390, 134398, 137502, 137503, 137504, 137505, 137506, 137507, 137508, 137509, 137510, 137511, 137512, 137513, 137514, 137515, 137516, 137517, 137518, 137519, 137520, 137521, 137522, 137523, 137524, 137525, 137526, 137527, 137528, 137529, 137530, 137531, 137532, 137533, 137535, 137536, 137537, 137538, 137539, 137540, 137541, 137852, 137930, 138397, 138989, 141307, 141308, 141309);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(134371, 4, 2, -1, 'Felbat Leather Gloves', 145319, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134390, 4, 3, -1, 'Mardum Chain Vest', 145678, 2, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134398, 4, 1, -1, 'Netherwhisper Wristguard', 145842, 2, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137502, 4, 1, -1, 'Hood of Indignation', 145266, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137503, 4, 1, -1, 'Amice of Cruel Laughter', 145269, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137504, 4, 1, -1, 'Flameheart Vestment', 145264, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137505, 4, 1, -1, 'Leggings of the Third Degree', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137506, 4, 1, -1, 'Gloves of Unseen Evil', 145265, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137507, 4, 1, -1, 'Waistband of Spiritual Doom', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137508, 4, 1, -1, 'Shadewalker Footwraps', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137509, 4, 2, -1, 'Glaivemaster''s Studded Grips', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137510, 4, 2, -1, 'Charskin Mantle', 144657, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137511, 4, 2, -1, 'Hood of the Blind Executioner', 144655, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137512, 4, 2, -1, 'Flame Juggler''s Armbands', 144658, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137513, 4, 2, -1, 'Girdle of Lidless Sight', 150751, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137514, 4, 2, -1, 'Chestguard of Insidious Desire', 144653, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137515, 4, 2, -1, 'Warden''s Martial Greaves', 144656, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137516, 4, 3, -1, 'Collar of Blindsight', 145339, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137517, 4, 3, -1, 'Striders of Furious Flight', 145457, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137518, 4, 3, -1, 'Leggings of Biting Links', 145341, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137519, 4, 3, -1, 'Lavabreaker Gauntlets', 145338, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137520, 4, 3, -1, 'Permafrost Waistband', 151514, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137521, 4, 3, -1, 'Shoulderguards of Shunned Duty', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137522, 4, 3, -1, 'Bracers of Twisted Revelation', 145342, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137523, 4, 4, -1, 'Magmacrusher Girdle', 145040, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137524, 4, 4, -1, 'Mortar Guard Shoulderplates', 145046, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137525, 4, 4, -1, 'Blood-Spattered Gauntlets', 145043, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137526, 4, 4, -1, 'Crown of Ash', 685013, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137527, 4, 4, -1, 'Polished Jade Chestguard', 145042, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137528, 4, 4, -1, 'Legguards of Illusory Burdens', 145045, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137529, 4, 4, -1, 'Pathfinders of Dark Omens', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137530, 4, 1, -1, 'Drape of Vile Misfortune', 149778, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137531, 4, 1, -1, 'Cloak of Enthralling Darkness', 153595, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137532, 4, 0, -1, 'Seal of Saltheril', 9408437, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137533, 4, 0, -1, 'Ring of Minute Mirrors', 8801523, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137535, 4, 0, -1, 'Lavadrip Pendant', 8512473, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137536, 4, 0, -1, 'Pendant of the Watchful Eye', 9360033, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137537, 4, 0, -1, 'Tirathon''s Betrayal', 9362640, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137538, 4, 0, -1, 'Orb of Torment', 9362655, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137539, 4, 0, -1, 'Faulty Countermeasure', 8237468, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137540, 4, 0, -1, 'Concave Reflecting Lens', 8458243, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137541, 4, 0, -1, 'Moonlit Prism', 8463883, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1043, 1044);

-- npc_spellclick_spells: 4 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 100525 AND `spell_id` IN (228210);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 103342 AND `spell_id` IN (228210);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 98082 AND `spell_id` IN (203928);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 99240 AND `spell_id` IN (200364);

-- npc_text: 1 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (28532);

-- pickpocketing_loot_template: 218 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102566 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151146, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96480 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96584 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161, 151163, 151165);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96587 AND `Item` IN (136545, 136556, 136561, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96657 AND `Item` IN (136545, 136556, 136561, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151157, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97678 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151146, 151148, 151149, 151150, 151152, 151153, 151154, 151156, 151157, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98177 AND `Item` IN (136545, 136559, 136561, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98533 AND `Item` IN (136545, 136556, 139781, 151146, 151147, 151148, 151149, 151150, 151152, 151153, 151154, 151155, 151157, 151158, 151159, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98926 AND `Item` IN (136545, 136559, 136561, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98954 AND `Item` IN (136546, 136547, 136562, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99649 AND `Item` IN (136545, 136556, 136561, 136571, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99956 AND `Item` IN (136557, 136558, 136567, 136575, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151156, 151157, 151159, 151161);

-- skinning_loot_template: 6 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102583 AND `Item` IN (124113, 124124, 124438, 124439, 129746, 129888);

-- smart_scripts: 45 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102566 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102566 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102583 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102583 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102584 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96480 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96587 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96587 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96587 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96657 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96657 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98954 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98963 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98963 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99644 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99644 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99644 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99645 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99645 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99645 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99645 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99649 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99649 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99651 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99651 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99651 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99655 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99657 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99657 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99657 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99675 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99675 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99676 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99676 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99676 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99676 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99678 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99704 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99704 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99704 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99704 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99704 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99728 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99728 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99728 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);

-- spell_cone: 1 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (191538);

-- spell_dbc: 201 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (184167, 184406, 188341, 189469, 190830, 190833, 190836, 191159, 191166, 191169, 191235, 191463, 191524, 191527, 191531, 191534, 191538, 191595, 191639, 191641, 191642, 191678, 191684, 191735, 191743, 191766, 191767, 191823, 191941, 191948, 191999, 192502, 192503, 192504, 192517, 192519, 192520, 192522, 192571, 192621, 192622, 192631, 192656, 192750, 192752, 193069, 193164, 193209, 193210, 193238, 193354, 193373, 193443, 193502, 193559, 193565, 193578, 193607, 193608, 193609, 193610, 193612, 193613, 193953, 193968, 193969, 193973, 194035, 194036, 194037, 194064, 194070, 194074, 194149, 194323, 194333, 194588, 194591, 194592, 194611, 194675, 194682, 194773, 194806, 194814, 194816, 194836, 194849, 194853, 194880, 194942, 194946, 195032, 195034, 195170, 195187, 195188, 195189, 195213, 195227, 195332, 195937, 196155, 196156, 196157, 196159, 196206, 196207, 196208, 196242, 196252, 196508, 196787, 196796, 196797, 196821, 196993, 197009, 197010, 197250, 197251, 197334, 197422, 197442, 197454, 197506, 197513, 197541, 197802, 197823, 197890, 197897, 197941, 199172, 199915, 199916, 199917, 199919, 200354, 200364, 200562, 200888, 200898, 200904, 200905, 200981, 201042, 201359, 201488, 201523, 202003, 202046, 202169, 202455, 202606, 202607, 202608, 202615, 202658, 202661, 202663, 202716, 202717, 202728, 202740, 202780, 202862, 202913, 202919, 202920, 203419, 203685, 203926, 203928, 204294, 204461, 204491, 204879, 204899, 204905, 204984, 205004, 205733, 206019, 206020, 206387, 206470, 206472, 206567, 210136, 210137, 210202, 213397, 213576, 213583, 213628, 213685, 214739, 214771, 214988);
DELETE FROM `spell_dbc` WHERE `ID` IN (228210);

-- spell_script_names: 9 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 191639 AND `ScriptName` IN ('spell_votw_nightmares');
DELETE FROM `spell_script_names` WHERE `spell_id` = 191743 AND `ScriptName` IN ('spell_votw_deafening_screech');
DELETE FROM `spell_script_names` WHERE `spell_id` = 191941 AND `ScriptName` IN ('spell_votw_darkstrikes');
DELETE FROM `spell_script_names` WHERE `spell_id` = 191948 AND `ScriptName` IN ('spell_votw_darkstrike');
DELETE FROM `spell_script_names` WHERE `spell_id` = 193069 AND `ScriptName` IN ('spell_votw_nightmares');
DELETE FROM `spell_script_names` WHERE `spell_id` = 195032 AND `ScriptName` IN ('spell_votw_radiation');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200904 AND `ScriptName` IN ('spell_votw_sapped_soul');
DELETE FROM `spell_script_names` WHERE `spell_id` = 206019 AND `ScriptName` IN ('spell_votw_corrupted_touch');
DELETE FROM `spell_script_names` WHERE `spell_id` = 213397 AND `ScriptName` IN ('spell_votw_deepening_shadows');

-- waypoint_data: 14 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59109740 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59110880 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59110920 AND `point` IN (1, 2, 3, 4, 5, 6);
