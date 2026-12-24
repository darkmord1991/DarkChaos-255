-- Undo of step 1 of the Broken Isles port (TheArcway).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10880, 10881);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10880, 10881);

-- creature: 290 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5990901, 5990902, 5990903, 5990904, 5990906, 5990907, 5990908, 5990909, 5990910, 5990911, 5990912, 5990913, 5990914, 5990915, 5990916, 5990917, 5990919, 5990920, 5990921, 5990922, 5990924, 5990925, 5990926, 5990927, 5990928, 5990929, 5990930, 5990931, 5990932, 5990934, 5990935, 5990936, 5990937, 5990938, 5990939, 5990940, 5990942, 5990944, 5990945, 5990946, 5990948, 5990949, 5990952, 5990953, 5990955, 5990957, 5990958, 5990960, 5990961, 5990962, 5990964, 5990965, 5990966, 5990967, 5990968, 5990969, 5990970, 5990971, 5990972, 5990973, 5990974, 5990975, 5990976, 5990977, 5990978, 5990979, 5990980, 5990981, 5990983, 5990984, 5990985, 5990986, 5990987, 5990989, 5990990, 5990991, 5990993, 5990994, 5990995, 5990996, 5990997, 5990998, 5990999, 5991000, 5991001, 5991002, 5991003, 5991004, 5991005, 5991006, 5991007, 5991008, 5991009, 5991010, 5991011, 5991012, 5991013, 5991014, 5991015, 5991016, 5991017, 5991018, 5991019, 5991020, 5991021, 5991022, 5991023, 5991024, 5991025, 5991026, 5991028, 5991029, 5991030, 5991032, 5991033, 5991034, 5991035, 5991036, 5991037, 5991038, 5991039, 5991040, 5991041, 5991042, 5991043, 5991044, 5991045, 5991046, 5991047, 5991049, 5991050, 5991051, 5991052, 5991053, 5991054, 5991055, 5991056, 5991057, 5991058, 5991059, 5991060, 5991061, 5991063, 5991064, 5991065, 5991067, 5991068, 5991069, 5991070, 5991071, 5991072, 5991073, 5991074, 5991075, 5991076, 5991077, 5991078, 5991079, 5991080, 5991081, 5991082, 5991083, 5991084, 5991085, 5991086, 5991087, 5991088, 5991089, 5991090, 5991091, 5991092, 5991093, 5991094, 5991095, 5991096, 5991098, 5991099, 5991100, 5991101, 5991102, 5991103, 5991104, 5991105, 5991106, 5991107, 5991108, 5991109, 5991110, 5991111, 5991115, 5991120, 5991122, 5991123, 5991124, 5991126, 5991127, 5991130, 5991131, 5991132, 5991135)
    AND `id` IN (98206, 98425, 98728, 98732, 98733, 98756, 98770, 98772, 102351, 102541, 105493, 105617, 105629, 105651, 105682, 105706, 105848, 105876, 105915, 105921, 105952, 106013, 106059);
DELETE FROM `creature` WHERE `guid` IN (5991136, 5991137, 5991139, 5991141, 5991143, 5991144, 5991152, 5991156, 5991158, 5991161, 5991162, 5991164, 5991165, 5991168, 5991169, 5991170, 5991171, 5991173, 5991174, 5991175, 5991176, 5991180, 5991181, 5991182, 5991183, 5991185, 5991186, 5991188, 5991189, 5991191, 5991193, 5991195, 5991196, 5991198, 5991199, 5991200, 5991201, 5991202, 5991203, 5991204, 5991205, 5991206, 5991207, 5991208, 5991209, 5991210, 5991212, 5991213, 5991214, 5991215, 5991216, 5991217, 5991218, 5991219, 5991220, 5991221, 5991222, 5991223, 5991224, 5991225, 5991226, 5991227, 5991229, 5991230, 5991231, 5991232, 5991233, 5991234, 5991235, 5991236, 5991237, 5991238, 5991239, 5991240, 5991241, 5991242, 5991243, 5991244, 5991245, 5991246, 5991247, 5991248, 5991249, 5991250, 5991251, 5991252, 5991253, 5991258, 5991260, 5991262)
    AND `id` IN (98203, 98205, 98207, 98208, 98733, 98734, 98756, 98772, 99446, 102351, 105493, 105845, 105848, 105876, 106013, 106059, 110833);

-- creature_addon: 290 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5990901, 5990902, 5990903, 5990904, 5990906, 5990907, 5990908, 5990909, 5990910, 5990911, 5990912, 5990913, 5990914, 5990915, 5990916, 5990917, 5990919, 5990920, 5990921, 5990922, 5990924, 5990925, 5990926, 5990927, 5990928, 5990929, 5990930, 5990931, 5990932, 5990934, 5990935, 5990936, 5990937, 5990938, 5990939, 5990940, 5990942, 5990944, 5990945, 5990946, 5990948, 5990949, 5990952, 5990953, 5990955, 5990957, 5990958, 5990960, 5990961, 5990962, 5990964, 5990965, 5990966, 5990967, 5990968, 5990969, 5990970, 5990971, 5990972, 5990973, 5990974, 5990975, 5990976, 5990977, 5990978, 5990979, 5990980, 5990981, 5990983, 5990984, 5990985, 5990986, 5990987, 5990989, 5990990, 5990991, 5990993, 5990994, 5990995, 5990996, 5990997, 5990998, 5990999, 5991000, 5991001, 5991002, 5991003, 5991004, 5991005, 5991006, 5991007, 5991008, 5991009, 5991010, 5991011, 5991012, 5991013, 5991014, 5991015, 5991016, 5991017, 5991018, 5991019, 5991020, 5991021, 5991022, 5991023, 5991024, 5991025, 5991026, 5991028, 5991029, 5991030, 5991032, 5991033, 5991034, 5991035, 5991036, 5991037, 5991038, 5991039, 5991040, 5991041, 5991042, 5991043, 5991044, 5991045, 5991046, 5991047, 5991049, 5991050, 5991051, 5991052, 5991053, 5991054, 5991055, 5991056, 5991057, 5991058, 5991059, 5991060, 5991061, 5991063, 5991064, 5991065, 5991067, 5991068, 5991069, 5991070, 5991071, 5991072, 5991073, 5991074, 5991075, 5991076, 5991077, 5991078, 5991079, 5991080, 5991081, 5991082, 5991083, 5991084, 5991085, 5991086, 5991087, 5991088, 5991089, 5991090, 5991091, 5991092, 5991093, 5991094, 5991095, 5991096, 5991098, 5991099, 5991100, 5991101, 5991102, 5991103, 5991104, 5991105, 5991106, 5991107, 5991108, 5991109, 5991110, 5991111, 5991115, 5991120, 5991122, 5991123, 5991124, 5991126, 5991127, 5991130, 5991131, 5991132, 5991135);
DELETE FROM `creature_addon` WHERE `guid` IN (5991136, 5991137, 5991139, 5991141, 5991143, 5991144, 5991152, 5991156, 5991158, 5991161, 5991162, 5991164, 5991165, 5991168, 5991169, 5991170, 5991171, 5991173, 5991174, 5991175, 5991176, 5991180, 5991181, 5991182, 5991183, 5991185, 5991186, 5991188, 5991189, 5991191, 5991193, 5991195, 5991196, 5991198, 5991199, 5991200, 5991201, 5991202, 5991203, 5991204, 5991205, 5991206, 5991207, 5991208, 5991209, 5991210, 5991212, 5991213, 5991214, 5991215, 5991216, 5991217, 5991218, 5991219, 5991220, 5991221, 5991222, 5991223, 5991224, 5991225, 5991226, 5991227, 5991229, 5991230, 5991231, 5991232, 5991233, 5991234, 5991235, 5991236, 5991237, 5991238, 5991239, 5991240, 5991241, 5991242, 5991243, 5991244, 5991245, 5991246, 5991247, 5991248, 5991249, 5991250, 5991251, 5991252, 5991253, 5991258, 5991260, 5991262);

-- creature_equip_template: 7 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105617 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105682 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105915 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105921 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98206 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98208 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98770 AND `ID` IN (1);

-- creature_loot_template: 302 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 102351 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102351 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102351 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102351 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102351 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102351 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 151157 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105617 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105629 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105629 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105629 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105629 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105629 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105629 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 121264 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 151157 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105651 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105682 AND `Item` = 121236 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105682 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105682 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105682 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105682 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105682 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105706 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105706 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105706 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105706 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105706 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105706 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105876 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105876 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105876 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105876 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105876 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121228 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121240 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121241 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121247 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121248 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121260 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121263 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121264 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121265 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121266 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121267 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121268 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121270 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121271 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121274 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121275 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121336 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121337 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121347 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121351 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121352 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121359 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121361 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121363 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121364 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121365 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121367 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121369 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121371 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121372 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121373 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 121400 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 140221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 140222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 140225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 141292 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 141293 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105915 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121224 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121228 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121232 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121235 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121238 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121241 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121242 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121244 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121260 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121261 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121262 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121263 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121264 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121265 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121266 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121267 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121270 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121273 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121274 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121275 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121336 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121337 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121342 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121347 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121349 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121351 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121352 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121357 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121359 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121360 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121361 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121363 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121365 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121367 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121369 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121371 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121372 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 121373 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 134402 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 140222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 140225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 140226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 141292 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 141293 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105921 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105952 AND `Item` = 121227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105952 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105952 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105952 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105952 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105952 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106059 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134269 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134280 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134298 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134309 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134421 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134467 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134501 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 134526 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 137397 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 137398 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98203 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 134402 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 134424 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 134453 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 134463 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 134488 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 134522 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 137400 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98205 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134359 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134373 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134387 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134396 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134449 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134509 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 134533 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 137404 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 137405 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 137406 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98206 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 133766 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 134410 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 134435 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 134472 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 134540 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 136969 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 137409 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 137410 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98207 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134267 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134286 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134297 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134304 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134413 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134444 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134475 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 134518 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137413 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137415 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137416 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137417 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137418 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137419 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 137897 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98208 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98425 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98425 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98425 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98425 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98425 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98728 AND `Item` = 121239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98728 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98728 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98728 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98732 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98733 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98733 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98733 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98733 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98733 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 132213 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98756 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98759 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98759 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98759 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98759 AND `Item` = 134540 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98759 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98759 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 136569 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98770 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);

-- creature_model_info: 43 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (33012, 34772, 35924, 36399, 39908, 46333, 48081, 55131, 62184, 62186, 63997, 63998, 64693, 65130, 65211, 65741, 65791, 65792, 65793, 65794, 65901, 65920, 66118, 66236, 66332, 66364, 67378, 67930, 68016, 68734, 69416, 69432, 69433, 69434, 69435, 70083, 70160, 70161, 70253, 70254, 887701, 887702, 887703);

-- creature_questitem: 9 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 102351 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98208 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98732 AND `Idx` IN (0);

-- creature_template: 48 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (98203, 98205, 98206, 98207, 98208, 98425, 98426, 98435, 98728, 98732, 98733, 98734, 98756, 98759, 98770, 98772, 98776, 99446, 99560, 99628, 99847, 100342, 100393, 102351, 102541, 102849, 103130, 105493, 105617, 105629, 105651, 105682, 105706, 105845, 105848, 105876, 105915, 105921, 105952, 106013, 106059, 106546, 106567, 106754, 106757, 110833, 110863, 110966);

-- creature_template_addon: 38 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (98203, 98205, 98206, 98207, 98208, 98425, 98426, 98435, 98728, 98732, 98733, 98734, 98756, 98759, 98770, 98772, 99446, 99628, 100393, 102351, 102541, 103130, 105493, 105617, 105629, 105651, 105682, 105706, 105845, 105848, 105876, 105915, 105921, 105952, 106013, 106059, 110833, 110966);

-- creature_template_model: 61 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100342 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100393 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102351 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102541 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102849 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103130 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105493 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105617 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105629 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105651 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105706 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105845 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105848 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105876 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105915 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105921 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105952 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106059 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106546 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106567 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106754 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106757 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110833 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110863 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 110966 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98203 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98205 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98206 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98207 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98208 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98425 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98426 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98435 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98728 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98732 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98733 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98734 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98756 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98759 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98770 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98772 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98776 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99446 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99560 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99628 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99847 AND `Idx` IN (0);

-- creature_template_movement: 5 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (98759, 98772, 100342, 100393, 110966);

-- creature_text: 25 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 98203 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98203 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98203 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 98203 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98206 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98207 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98208 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99560 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99628 AND `GroupID` = 0 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1516);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1516);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6209);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 19 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5990901, 5990902, 5990903, 5990904, 5990905, 5990906, 5990907, 5990908, 5990909, 5990910, 5990911, 5990912, 5990913, 5990914, 5990915, 5990916, 5990917, 5990918, 5996320)
    AND `id` IN (245968, 248997, 250272, 250273, 250274, 250275, 250276, 250277, 250278, 250434, 250633, 250634, 250635, 250636, 250637, 251641, 252164, 252247);

-- gameobject_loot_template: 1 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 251641 AND `Item` IN (138394);

-- gameobject_questitem: 1 rows out, 0 rows back
DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 251641 AND `Idx` IN (0);

-- gameobject_template: 17 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (245968, 248997, 250272, 250273, 250274, 250275, 250276, 250277, 250278, 250434, 250633, 250634, 250635, 250636, 250637, 251641, 252164);

-- gameobject_template_addon: 17 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (245968, 248997, 250272, 250273, 250274, 250275, 250276, 250277, 250278, 250434, 250633, 250634, 250635, 250636, 250637, 251641, 252164);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6209 AND `GhostZone` IN (7855);

-- instance_encounters: 15 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3360, 3361, 3362, 3363, 3364, 3365, 3366, 3367, 3368, 3369, 3370, 3371, 3372, 3373, 3374);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1516);

-- item_template: 5 rows out, 38 rows back
DELETE FROM `item_template` WHERE `entry` IN (129356, 133766, 134267, 134304, 134402, 134410, 134413, 134421, 134424, 134435, 134444, 134449, 134453, 134463, 134467, 134472, 134475, 134488, 134501, 134509, 134518, 134522, 134526, 134533, 134540, 136969, 137397, 137398, 137400, 137404, 137405, 137406, 137409, 137410, 137413, 137415, 137416, 137417, 137418, 137419, 137897, 139787, 146678);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(133766, 4, 0, -1, 'Nether Anti-Toxin', 8237076, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134267, 4, 4, -1, 'Arcane Defender''s Breastplate', 145076, 2, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134304, 4, 1, -1, 'Manawracker Crown', 685079, 2, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134402, 4, 1, -1, 'Cape of Rigid Order', 149800, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134410, 4, 1, -1, 'Cloak of Mana-Spun Silk', 153592, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134413, 4, 1, -1, 'Fluxflow Robes', 145270, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134421, 4, 1, -1, 'Ink-Smudged Handwraps', 145265, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134424, 4, 1, -1, 'Collar of Enclosure', 145266, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134435, 4, 1, -1, 'Tunnel Fiend Bracers', 145268, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134444, 4, 2, -1, 'Mana-Lanced Gloves', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134449, 4, 2, -1, 'Bloodclaw Leggings', 144656, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134453, 4, 2, -1, 'Spaulders of Aberrant Inhibition', 144657, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134463, 4, 3, -1, 'Decontaminated Chain Tunic', 145337, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134467, 4, 3, -1, 'Nether Mindsnappers', 145338, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134472, 4, 3, -1, 'Arcane Exterminator''s Shoulderguards', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134475, 4, 3, -1, 'Mute Erasure Legguards', 145341, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134488, 4, 0, -1, 'Stabilized Energy Pendant', 9360046, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134501, 4, 4, -1, 'Crackling Overcharge Chestguard', 145042, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134509, 4, 4, -1, 'Fists of the Legion', 145043, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134518, 4, 4, -1, 'Frozen Pendulum Shoulderguards', 145046, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134522, 4, 4, -1, 'Detention Wristclamps', 145047, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134526, 4, 0, -1, 'Gnawed Thumb Ring', 9408451, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134533, 4, 0, -1, 'Ring of Looming Menace', 9408461, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134540, 4, 0, -1, 'Ring of Twisted Webbing', 8133404, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137397, 4, 2, -1, 'Tunnel Trudger Footguards', 144668, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137398, 4, 0, -1, 'Portable Manacracker', 9362637, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137400, 4, 0, -1, 'Coagulated Nightwell Residue', 9362657, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137404, 4, 1, -1, 'Legwraps of Reverberating Shadows', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137405, 4, 3, -1, 'Remorseless Chain Armbands', 145342, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137406, 4, 0, -1, 'Terrorbound Nexus', 9362639, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137409, 4, 2, -1, 'Manafang Waistguard', 150751, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137410, 4, 4, -1, 'Greathelm of Barbed Chelicerae', 685013, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137413, 4, 1, -1, 'Time-Breached Waistband', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137415, 4, 2, -1, 'Gaze of Fleeting Hours', 144655, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137416, 4, 3, -1, 'Chain of Causal Links', 151514, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137417, 4, 4, -1, 'Treads of Fates Entwined', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137418, 4, 0, -1, 'Erratically Ticking Talisman', 9360030, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137419, 4, 0, -1, 'Chrono Shard', 9362650, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1189, 1190);

-- pickpocketing_loot_template: 198 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105617 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105629 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151162, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105651 AND `Item` IN (136545, 136556, 136561, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105682 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151156, 151157, 151159, 151160, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105706 AND `Item` IN (136545, 136556, 136561, 136571, 139781, 151146, 151147, 151148, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105915 AND `Item` IN (136557, 136558, 136567, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105921 AND `Item` IN (136557, 136558, 136567, 136569, 136575, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151160, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105952 AND `Item` IN (136553, 136560, 136567, 136569, 136570, 136598, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151161, 151165);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98733 AND `Item` IN (136553, 136560, 136567, 136569, 136570, 136598, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98770 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151163);

-- skinning_loot_template: 10 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102351 AND `Item` IN (124113, 124120, 124124, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98732 AND `Item` IN (124113, 124124, 124438, 124439, 129746);

-- smart_scripts: 47 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102351 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 103130 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 103130 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105617 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105617 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105617 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105629 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105651 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105651 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105682 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105682 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105706 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105706 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105876 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105915 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105915 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105915 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105921 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105921 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105952 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105952 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105952 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106059 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106059 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106546 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106546 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106546 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106567 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106567 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106567 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106754 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106757 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 106757 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98435 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98728 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98728 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98732 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98732 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98733 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98733 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98756 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98756 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98770 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98770 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98776 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98776 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98776 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);

-- spell_cone: 1 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (199812);

-- spell_dbc: 147 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (146599, 193852, 193938, 193942, 194006, 194732, 195362, 195516, 195523, 195791, 195804, 195808, 195826, 196068, 196070, 196074, 196115, 196142, 196213, 196357, 196392, 196396, 196549, 196562, 196570, 196804, 196805, 196806, 196824, 196877, 196882, 197542, 197573, 197579, 197765, 197776, 197786, 197787, 197788, 197810, 199811, 199812, 199864, 199956, 200024, 200036, 200040, 200227, 200230, 200237, 200284, 202156, 202158, 202218, 202223, 202476, 202490, 202679, 202974, 202975, 203087, 203090, 203139, 203176, 203254, 203592, 203593, 203649, 203833, 203835, 203878, 203882, 203914, 203922, 203952, 203957, 209227, 209448, 209504, 209826, 209828, 209833, 209834, 209858, 210069, 210645, 210662, 210684, 210688, 211004, 211007, 211037, 211064, 211079, 211115, 211125, 211191, 211198, 211202, 211204, 211205, 211217, 211476, 211501, 211543, 211571, 211632, 211744, 211752, 211757, 211758, 211761, 211762, 211767, 211769, 211771, 211775, 211776, 211777, 211778, 211785, 211835, 211852, 211874, 211875, 211917, 211933, 211950, 212030, 212071, 214709, 217705, 220441, 220443, 220481, 220482, 220500, 220533, 220569, 220581, 220597, 220763, 220788, 220871, 220875, 224425, 239181);

-- waypoint_data: 41 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59909060 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59909200 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59909270 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 59909670 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910000 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59910230 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59910330 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910400 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910500 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910600 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910670 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910700 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59910770 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59911150 AND `point` IN (1, 2, 3, 4, 5);
