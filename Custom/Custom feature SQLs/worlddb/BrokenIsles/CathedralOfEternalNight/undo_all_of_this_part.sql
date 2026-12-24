-- Undo of step 1 of the Broken Isles port (CathedralOfEternalNight).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10920, 10921);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10920, 10921);

-- creature: 308 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6010901, 6010902, 6010903, 6010904, 6010905, 6010907, 6010908, 6010909, 6010910, 6010911, 6010912, 6010913, 6010914, 6010915, 6010916, 6010917, 6010918, 6010919, 6010920, 6010921, 6010922, 6010923, 6010924, 6010925, 6010926, 6010927, 6010928, 6010929, 6010930, 6010931, 6010932, 6010933, 6010934, 6010935, 6010936, 6010937, 6010938, 6010939, 6010940, 6010941, 6010942, 6010943, 6010944, 6010945, 6010946, 6010947, 6010948, 6010949, 6010950, 6010951, 6010952, 6010953, 6010954, 6010955, 6010956, 6010957, 6010958, 6010959, 6010960, 6010961, 6010962, 6010963, 6010964, 6010965, 6010966, 6010967, 6010968, 6010969, 6010970, 6010971, 6010972, 6010973, 6010974, 6010975, 6010976, 6010977, 6010978, 6010979, 6010980, 6010981, 6010982, 6010983, 6010984, 6010985, 6010986, 6010987, 6010988, 6010989, 6010990, 6010991, 6010992, 6010993, 6010994, 6010995, 6010996, 6010997, 6010998, 6010999, 6011000, 6011001, 6011002, 6011003, 6011004, 6011005, 6011006, 6011007, 6011008, 6011009, 6011010, 6011011, 6011012, 6011013, 6011014, 6011015, 6011016, 6011017, 6011018, 6011019, 6011020, 6011021, 6011022, 6011023, 6011024, 6011025, 6011026, 6011027, 6011028, 6011029, 6011030, 6011031, 6011032, 6011033, 6011034, 6011035, 6011036, 6011037, 6011038, 6011039, 6011040, 6011041, 6011042, 6011043, 6011044, 6011045, 6011046, 6011047, 6011048, 6011049, 6011050, 6011051, 6011052, 6011053, 6011054, 6011055, 6011056, 6011057, 6011058, 6011059, 6011060, 6011061, 6011062, 6011063, 6011064, 6011065, 6011066, 6011067, 6011068, 6011069, 6011070, 6011071, 6011072, 6011073, 6011075, 6011077, 6011078, 6011080, 6011081, 6011082, 6011083, 6011084, 6011085, 6011087, 6011088, 6011090, 6011091, 6011092, 6011093, 6011094, 6011095, 6011097, 6011098, 6011099, 6011100, 6011101, 6011102, 6011103, 6011104, 6011105, 6011106, 6011107)
    AND `id` IN (117193, 118690, 118700, 118703, 118704, 118714, 118716, 118717, 118719, 118723, 118724, 119147, 119768, 119777, 119897, 119923, 119930, 119952, 119977, 119978, 120257, 120312, 120366, 120371, 120374, 120550, 120556, 120770, 120778, 120779, 120792, 120793, 121023, 121231, 121318, 121553, 121569, 121695, 121711, 122236, 122237, 122238);
DELETE FROM `creature` WHERE `guid` IN (6011108, 6011109, 6011110, 6011111, 6011112, 6011113, 6011114, 6011115, 6011116, 6011117, 6011118, 6011119, 6011120, 6011121, 6011122, 6011123, 6011124, 6011125, 6011126, 6011127, 6011128, 6011129, 6011130, 6011131, 6011132, 6011133, 6011134, 6011135, 6011136, 6011137, 6011138, 6011139, 6011140, 6011141, 6011142, 6011143, 6011144, 6011145, 6011146, 6011147, 6011148, 6011149, 6011150, 6011151, 6011152, 6011153, 6011154, 6011155, 6011156, 6011157, 6011158, 6011159, 6011160, 6011161, 6011162, 6011163, 6011165, 6011166, 6011167, 6011168, 6011169, 6011170, 6011171, 6011172, 6011173, 6011174, 6011175, 6011176, 6011177, 6011178, 6011179, 6011180, 6011181, 6011182, 6011183, 6011184, 6011185, 6011186, 6011187, 6011188, 6011189, 6011190, 6011191, 6011192, 6011193, 6011194, 6011198, 6011214, 6011215, 6011216, 6011217, 6011218, 6011219, 6011220, 6011221, 6011222, 6011223, 6011224, 6011225, 6011226, 6011227, 6011228, 6011229, 6011230, 6011231, 6011232, 6011233, 6011234)
    AND `id` IN (116944, 117194, 118418, 118705, 118706, 118712, 118713, 118717, 118719, 118804, 118884, 119147, 120257, 120371, 120373, 120405, 120776, 120792, 121982, 122085);

-- creature_addon: 24 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6010920, 6010922, 6010925, 6010929, 6010932, 6010933, 6010935, 6010936, 6010942, 6010943, 6010960, 6010962, 6010966, 6010967, 6010973, 6010976, 6011032, 6011034, 6011055, 6011100, 6011101, 6011107, 6011120, 6011144);

-- creature_equip_template: 24 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117194 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 117855 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118690 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118703 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118704 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118724 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 118804 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119147 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119157 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119768 AND `ID` IN (1, 2, 3);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119923 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 119952 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120312 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120374 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120550 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120770 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120776 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120778 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120779 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 120792 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121710 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 121982 AND `ID` IN (1);

-- creature_loot_template: 230 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144473 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144478 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144480 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144486 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144487 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144494 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144501 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 144502 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 116944 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144468 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144469 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144470 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144477 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144483 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144490 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144491 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144497 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 144498 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117193 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 142119 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144471 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144472 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144479 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144482 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144484 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144485 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144492 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144493 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 144499 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 117194 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118690 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 141035 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118700 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118703 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118703 AND `Item` = 137841 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118703 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118703 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118704 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118705 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118705 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118705 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118705 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118705 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118705 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 141043 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118706 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118712 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118712 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118712 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118713 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118713 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118713 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118714 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118714 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118714 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118714 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118714 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118714 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 124101 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 129288 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118716 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118717 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118717 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118719 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118719 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118723 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118723 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 136561 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118724 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144474 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144475 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144476 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144481 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144488 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144489 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144495 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144496 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144500 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 144503 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 118804 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 138010 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119923 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 129746 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119930 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119952 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119952 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119952 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119952 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119952 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119952 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119977 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119977 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119977 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119977 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119977 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119977 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 132220 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 119978 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120366 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120366 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120366 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120366 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120366 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120371 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120371 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120374 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120374 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120374 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120374 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120374 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120374 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 129746 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 141035 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120405 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120550 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120550 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120550 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120550 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120550 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120550 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120556 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120556 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120770 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120770 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120778 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120778 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120779 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120779 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120779 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120779 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120779 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144463 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144464 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144465 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144473 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144478 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144480 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144486 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144487 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144494 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144501 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 144502 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 120793 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121553 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121553 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121553 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121553 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121553 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121553 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121569 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121569 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121569 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121569 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121569 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121569 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121711 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121711 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121711 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121711 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121711 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 121711 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);

-- creature_model_info: 56 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (38795, 57446, 61125, 61981, 63759, 64145, 64476, 64809, 65782, 65834, 66118, 67270, 67636, 68032, 68246, 71685, 71753, 71875, 71944, 73362, 74146, 74482, 74522, 74639, 74870, 74871, 74933, 74934, 74939, 74999, 75495, 75613, 75823, 75824, 75825, 75826, 75828, 75829, 75830, 75831, 75854, 75988, 76017, 76018, 76022, 76079, 76261, 76504, 76617, 76629, 76632, 888301, 888302, 888303, 888304, 888305);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (46244);

-- creature_questitem: 30 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 116944 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 117193 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 118700 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 118716 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 119930 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 119977 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 119978 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 120405 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 120556 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 121231 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 121318 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 121553 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 121569 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 121711 AND `Idx` IN (0, 1);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (46244);

-- creature_template: 81 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (116944, 117124, 117193, 117194, 117590, 117855, 118418, 118690, 118700, 118703, 118704, 118705, 118706, 118712, 118713, 118714, 118716, 118717, 118719, 118723, 118724, 118797, 118801, 118802, 118804, 118834, 118884, 119144, 119146, 119147, 119157, 119169, 119768, 119777, 119883, 119897, 119923, 119930, 119952, 119977, 119978, 120014, 120016, 120110, 120257, 120312, 120366, 120371, 120373, 120374, 120405, 120550, 120556, 120646, 120650, 120770, 120776, 120778, 120779, 120792, 120793, 121023, 121102, 121167, 121231, 121234, 121318, 121364, 121384, 121392, 121553, 121554, 121569, 121695, 121710, 121711, 121982, 122085, 122236, 122237, 122238);

-- creature_template_addon: 10 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (117590, 118418, 119768, 119777, 120556, 120776, 120793, 121023, 121231, 121982);

-- creature_template_model: 109 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116944 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117124 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117193 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117194 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117590 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117855 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118418 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118690 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118700 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118703 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118704 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118705 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118706 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118712 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118713 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118714 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118716 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118717 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118719 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118724 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118797 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118801 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118802 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118834 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 118884 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119144 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119146 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119147 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119157 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119169 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119768 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119777 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119883 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119897 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119923 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119930 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119952 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119977 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 119978 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120014 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120016 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120110 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120257 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120312 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120371 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120373 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120374 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120405 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120550 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120556 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120646 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120650 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120770 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120776 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120778 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120779 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120792 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 120793 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121023 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121102 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121167 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121231 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121234 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121318 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121364 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121384 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121392 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121553 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121695 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121710 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121711 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121982 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122085 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122236 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122237 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122238 AND `Idx` IN (0, 1);

-- creature_template_movement: 4 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (120556, 120793, 121231, 121982);

-- creature_text: 43 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 116944 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116944 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116944 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 116944 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117193 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117193 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117193 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117193 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117194 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117194 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117194 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 117194 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 117194 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118690 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118703 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118703 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118705 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118712 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118713 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118714 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118719 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118723 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118804 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 118884 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 119169 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 119923 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 119952 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 119978 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 120312 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 120312 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 120792 AND `GroupID` = 3 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1677);

-- dc_dungeon_npc_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1677 AND `quest_master_entry` IN (700100);

-- dc_dungeon_quest_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 46244 AND `dungeon_id` IN (1677);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1677);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6211);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 23 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6010001, 6010901, 6010902, 6010904, 6010905, 6010906, 6010907, 6010908, 6010909, 6010910, 6010911, 6010912, 6010913, 6010914, 6010915, 6010916, 6010917, 6010918, 6010919, 6010920, 6010921, 6010922, 6010923)
    AND `id` IN (252245, 268372, 268373, 268374, 268375, 268680, 268708, 268709, 268710, 268711, 268712, 268713, 268714, 269042, 269121, 269122, 269173, 269221, 269222, 269223, 269224, 269939);

-- gameobject_template: 22 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (252245, 268372, 268373, 268374, 268375, 268680, 268708, 268709, 268710, 268711, 268712, 268713, 268714, 269042, 269121, 269122, 269173, 269221, 269222, 269223, 269224, 269939);

-- gameobject_template_addon: 16 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (252245, 268372, 268373, 268374, 268375, 268680, 268709, 268710, 268711, 268712, 268713, 268714, 269042, 269121, 269122, 269221);

-- gossip_menu: 1 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 20834 AND `TextID` IN (31290);

-- gossip_menu_option: 1 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20834 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6211 AND `GhostZone` IN (8527);

-- instance_encounters: 12 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3440, 3441, 3442, 3443, 3444, 3445, 3446, 3447, 3448, 3449, 3450, 3451);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1677);

-- item_template: 9 rows out, 36 rows back
DELETE FROM `item_template` WHERE `entry` IN (129128, 129131, 129288, 132219, 132220, 144463, 144464, 144465, 144468, 144469, 144470, 144471, 144472, 144473, 144474, 144475, 144476, 144477, 144478, 144479, 144480, 144481, 144482, 144483, 144484, 144485, 144486, 144487, 144488, 144489, 144490, 144491, 144492, 144493, 144494, 144495, 144496, 144497, 144498, 144499, 144500, 144501, 144502, 144503, 146696);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(144468, 4, 1, -1, 'Felpruner''s Shroud', 160386, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144469, 4, 1, -1, 'Caretaker''s Budding Mantle', 160341, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144470, 4, 1, -1, 'Grovetender''s Handwraps', 160337, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144471, 4, 1, -1, 'Pulverizing Felsoles', 160336, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144472, 4, 1, -1, 'Thrashbite''s Cummerbund', 160335, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144473, 4, 1, -1, 'Nathrezim Acolyte''s Robes', 160344, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144474, 4, 1, -1, 'Sheer Felwoven Hosiery', 160340, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144475, 4, 1, -1, 'Dark Mistress'' Cuffs', 160343, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144476, 4, 1, -1, 'Cloak of the Unending Assault', 699526, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144477, 4, 0, -1, 'Splinters of Agronox', 8132106, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144478, 4, 0, -1, 'Band of Dark Solitude', 9408448, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144479, 4, 0, -1, 'Master Thrasher''s Lockcollar', 9360005, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144480, 4, 0, -1, 'Dreadstone of Endless Shadows', 8133265, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144481, 4, 0, -1, 'Ring of Fel Domination', 9408459, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144482, 4, 0, -1, 'Fel-Oiled Infernal Machine', 8133872, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144483, 4, 2, -1, 'Spore-Coated Vest', 160421, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144484, 4, 2, -1, 'Tattered Scornful Leggings', 160424, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144485, 4, 2, -1, 'Mo''arg Heavyweight''s Wristwraps', 160426, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144486, 4, 2, -1, 'Cerulean Shadowfade Belt', 160417, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144487, 4, 2, -1, 'Treads of Creeping Shadows', 160420, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144488, 4, 2, -1, 'Feaster Hide Gloves', 160422, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144489, 4, 2, -1, 'Shoulderguards of Legion Domination', 160425, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144490, 4, 3, -1, 'Corruption-Fused Stompers', 160459, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144491, 4, 3, -1, 'Choking Vine Bindings', 160465, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144492, 4, 3, -1, 'Chain-Draped Gauntlets', 160461, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144493, 4, 3, -1, 'Link-Lashed Spaulders', 160464, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144494, 4, 3, -1, 'Imposing Dreadsoul Headgear', 160462, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144495, 4, 3, -1, 'Domatrax''s Chain Hauberk', 160460, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144496, 4, 3, -1, 'Burning Chain Waistguard', 160458, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144497, 4, 4, -1, 'Petrified Husk Girdle', 160510, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144498, 4, 4, -1, 'Vambraces of Fel Crust', 160519, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144499, 4, 4, -1, 'Tenderized Breastplate', 160512, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144500, 4, 4, -1, 'Two-Toed Thrashstompers', 160511, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144501, 4, 4, -1, 'Dread Commander''s Pauldrons', 160518, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144502, 4, 4, -1, 'Shadowed Grips of the Nathrezim', 160513, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(144503, 4, 4, -1, 'Helm of Domatrax', 180911, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1487, 1488);

-- npc_spellclick_spells: 3 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 118418 AND `spell_id` IN (234114);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 118884 AND `spell_id` IN (190910);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 121553 AND `spell_id` IN (46598);

-- npc_text: 1 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (31290);

-- pickpocketing_loot_template: 229 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 118690 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 118703 AND `Item` IN (136557, 136558, 136567, 136569, 136575, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 118704 AND `Item` IN (136561, 136569, 139781, 151146, 151147, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 118714 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 118719 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 118724 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 119923 AND `Item` IN (136545, 136556, 136561, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 119952 AND `Item` IN (136545, 136556, 136561, 151146, 151147, 151148, 151150, 151151, 151152, 151153, 151154, 151155, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 120366 AND `Item` IN (136545, 136556, 136561, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151154, 151155, 151156);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 120374 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 120550 AND `Item` IN (136561, 139781, 151147, 151149, 151151, 151152, 151153, 151155);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 120770 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 120778 AND `Item` IN (136545, 136556, 136569, 151146, 151147, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 120779 AND `Item` IN (136545, 136556, 136561, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151163);

-- quest_details: 1 rows out, 0 rows back
DELETE FROM `quest_details` WHERE `ID` IN (46244);

-- quest_offer_reward: 1 rows out, 0 rows back
DELETE FROM `quest_offer_reward` WHERE `ID` IN (46244);

-- quest_request_items: 1 rows out, 0 rows back
DELETE FROM `quest_request_items` WHERE `ID` IN (46244);

-- quest_template: 1 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (46244);

-- quest_template_addon: 1 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (46244);

-- skinning_loot_template: 28 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 118700 AND `Item` IN (124113, 124124, 124438, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 119930 AND `Item` IN (124113, 124124, 124438, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 120405 AND `Item` IN (124113, 124124, 124438, 124439, 129746, 129864);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 120556 AND `Item` IN (124113, 124124, 124438, 124439);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 121553 AND `Item` IN (124113, 124124, 124438, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 121569 AND `Item` IN (124113, 124438, 124439);

-- smart_scripts: 59 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 117124 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118690 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118700 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118703 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118703 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118703 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118704 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118704 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118706 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118706 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118712 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118713 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118713 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118713 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118714 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118716 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118717 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118719 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118723 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118723 AND `source_type` = 0 AND `id` = 1 AND `link` IN (3);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118723 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118723 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118724 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118724 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118801 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 118802 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119144 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119157 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119923 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119923 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119930 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119952 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119952 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 119977 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120016 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120366 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120374 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120405 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120550 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120556 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120646 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120770 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120770 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120778 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120779 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 120779 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121167 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121167 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121167 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121364 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121364 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121384 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121384 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121392 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121392 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121553 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121553 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121569 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 121569 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_cone: 7 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (233155, 236543, 236975, 237596, 237599, 238653, 239558);

-- spell_dbc: 141 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (190910, 193800, 233155, 233175, 233176, 233177, 233196, 233201, 233205, 233206, 233963, 234011, 234018, 234034, 234083, 234107, 234114, 234217, 234370, 234382, 234413, 234705, 234817, 234819, 234824, 234830, 234875, 235751, 235822, 235827, 235862, 235881, 236233, 236242, 236370, 236482, 236524, 236543, 236551, 236566, 236592, 236639, 236640, 236737, 236954, 236966, 236975, 237276, 237312, 237320, 237391, 237394, 237558, 237565, 237566, 237567, 237568, 237573, 237577, 237578, 237596, 237599, 237726, 238315, 238406, 238410, 238462, 238469, 238480, 238483, 238484, 238489, 238543, 238583, 238598, 238653, 238654, 238655, 238673, 238678, 238685, 238688, 239022, 239037, 239052, 239101, 239113, 239165, 239188, 239201, 239217, 239232, 239235, 239236, 239237, 239238, 239288, 239320, 239323, 239326, 239339, 239340, 239350, 239484, 239485, 239558, 240061, 240063, 240276, 240279, 240439, 240547, 240738, 240864, 240905, 240948, 240951, 241001, 241351, 241382, 241598, 241607, 241609, 241622, 241817, 241937, 242022, 242170, 242724, 242760, 242772, 242792, 243107, 243124, 243152, 243157, 243158, 243489, 243490, 243491, 243613);

-- spell_script_names: 26 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 233155 AND `ScriptName` IN ('spell_cen_carrion_swarm');
DELETE FROM `spell_script_names` WHERE `spell_id` = 233196 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 233963 AND `ScriptName` IN ('spell_cen_demonic_upheaval');
DELETE FROM `spell_script_names` WHERE `spell_id` = 234107 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 234817 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 236233 AND `ScriptName` IN ('spell_cen_shadow_blast');
DELETE FROM `spell_script_names` WHERE `spell_id` = 236524 AND `ScriptName` IN ('spell_cen_poisonous_spores');
DELETE FROM `spell_script_names` WHERE `spell_id` = 236543 AND `ScriptName` IN ('spell_cen_felsoul_cleave');
DELETE FROM `spell_script_names` WHERE `spell_id` = 236737 AND `ScriptName` IN ('spell_cen_fel_strike');
DELETE FROM `spell_script_names` WHERE `spell_id` = 237566 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238469 AND `ScriptName` IN ('spell_cen_scornful_charge');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238480 AND `ScriptName` IN ('spell_cen_animated_books');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238483 AND `ScriptName` IN ('spell_cen_animated_books', 'spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238484 AND `ScriptName` IN ('spell_cen_beguiling_biography');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238489 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238653 AND `ScriptName` IN ('spell_cen_shadow_wave');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238678 AND `ScriptName` IN ('spell_cen_animated_books');
DELETE FROM `spell_script_names` WHERE `spell_id` = 238685 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 239165 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 239217 AND `ScriptName` IN ('spell_cen_blinding_glare');
DELETE FROM `spell_script_names` WHERE `spell_id` = 239236 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 240951 AND `ScriptName` IN ('spell_cen_destructive_rampage');
DELETE FROM `spell_script_names` WHERE `spell_id` = 241598 AND `ScriptName` IN ('spell_cen_shadow_wall');
DELETE FROM `spell_script_names` WHERE `spell_id` = 242022 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 242772 AND `ScriptName` IN ('spell_cen_hits_with_second_spell');

-- waypoint_data: 79 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 60109200 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8);
DELETE FROM `waypoint_data` WHERE `id` = 60109320 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60109360 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 60109420 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 60109600 AND `point` IN (4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 60109620 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8);
DELETE FROM `waypoint_data` WHERE `id` = 60110320 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60110340 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 60110550 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60111000 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60111010 AND `point` IN (1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60111070 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60111200 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60111440 AND `point` IN (1, 2);
