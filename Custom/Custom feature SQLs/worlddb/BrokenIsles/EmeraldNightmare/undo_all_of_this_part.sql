-- Undo of step 1 of the Broken Isles port (EmeraldNightmare).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10960, 10961);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10960, 10961);

-- creature: 484 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6030903, 6030904, 6030905, 6030906, 6030907, 6030908, 6030909, 6030910, 6030911, 6030912, 6030913, 6030914, 6030915, 6030916, 6030917, 6030918, 6030920, 6030921, 6030922, 6030923, 6030924, 6030925, 6030926, 6030927, 6030928, 6030929, 6030930, 6030931, 6030932, 6030933, 6030934, 6030935, 6030936, 6030937, 6030938, 6030939, 6030940, 6030941, 6030942, 6030943, 6030944, 6030945, 6030946, 6030947, 6030948, 6030949, 6030950, 6030951, 6030952, 6030953, 6030954, 6030955, 6030956, 6030957, 6030958, 6030959, 6030960, 6030961, 6030962, 6030963, 6030964, 6030965, 6030966, 6030967, 6030968, 6030969, 6030970, 6030971, 6030972, 6030973, 6030974, 6030975, 6030976, 6030977, 6030978, 6030979, 6030980, 6030981, 6030982, 6030983, 6030984, 6030985, 6030986, 6030987, 6030988, 6030992, 6030993, 6030994, 6030995, 6030996, 6030997, 6030998, 6030999, 6031000, 6031001, 6031002, 6031003, 6031004, 6031005, 6031006, 6031007, 6031008, 6031009, 6031010, 6031011, 6031012, 6031013, 6031014, 6031015, 6031016, 6031017, 6031018, 6031019, 6031020, 6031021, 6031023, 6031024, 6031025, 6031026, 6031027, 6031028, 6031029, 6031030, 6031031, 6031032, 6031033, 6031034, 6031035, 6031036, 6031037, 6031038, 6031039, 6031040, 6031041, 6031042, 6031043, 6031044, 6031045, 6031046, 6031047, 6031048, 6031049, 6031050, 6031051, 6031052, 6031053, 6031054, 6031055, 6031056, 6031057, 6031058, 6031059, 6031060, 6031061, 6031062, 6031063, 6031064, 6031065, 6031066, 6031067, 6031068, 6031069, 6031070, 6031071, 6031072, 6031073, 6031074, 6031075, 6031076, 6031077, 6031078, 6031079, 6031080, 6031082, 6031083, 6031084, 6031085, 6031086, 6031087, 6031088, 6031089, 6031090, 6031093, 6031094, 6031095, 6031096, 6031097, 6031098, 6031099, 6031101, 6031102, 6031103, 6031104, 6031105, 6031106, 6031107, 6031108, 6031109, 6031110, 6031111)
    AND `id` IN (100497, 102672, 102679, 103378, 103395, 103396, 106482, 111263, 111333, 111354, 111355, 111412, 111528, 111535, 111567, 111852, 111856, 111858, 112153, 112162, 112290, 112303, 112307, 113088, 113089, 113090, 113091, 113092, 113093, 113103, 113106, 113108, 113113, 113203, 113520, 113575);
DELETE FROM `creature` WHERE `guid` IN (6031112, 6031114, 6031115, 6031116, 6031117, 6031118, 6031119, 6031120, 6031121, 6031122, 6031123, 6031124, 6031125, 6031127, 6031128, 6031129, 6031130, 6031131, 6031132, 6031133, 6031135, 6031136, 6031137, 6031138, 6031139, 6031140, 6031141, 6031142, 6031143, 6031144, 6031145, 6031146, 6031147, 6031148, 6031149, 6031150, 6031151, 6031153, 6031154, 6031155, 6031156, 6031158, 6031159, 6031160, 6031162, 6031163, 6031164, 6031165, 6031166, 6031167, 6031168, 6031169, 6031170, 6031171, 6031172, 6031173, 6031174, 6031175, 6031176, 6031177, 6031178, 6031179, 6031180, 6031181, 6031182, 6031183, 6031184, 6031185, 6031186, 6031187, 6031188, 6031189, 6031190, 6031191, 6031192, 6031193, 6031194, 6031195, 6031196, 6031197, 6031198, 6031199, 6031200, 6031201, 6031202, 6031203, 6031204, 6031205, 6031206, 6031207, 6031208, 6031209, 6031210, 6031211, 6031212, 6031214, 6031215, 6031216, 6031217, 6031218, 6031219, 6031220, 6031221, 6031222, 6031223, 6031224, 6031225, 6031226, 6031227, 6031228, 6031229, 6031230, 6031231, 6031233, 6031234, 6031235, 6031236, 6031237, 6031238, 6031239, 6031240, 6031241, 6031242, 6031243, 6031244, 6031245, 6031246, 6031247, 6031248, 6031249, 6031250, 6031251, 6031252, 6031253, 6031254, 6031255, 6031256, 6031257, 6031258, 6031259, 6031260, 6031261, 6031262, 6031263, 6031264, 6031265, 6031266, 6031267, 6031268, 6031269, 6031270, 6031271, 6031272, 6031273, 6031274, 6031275, 6031276, 6034076, 6034077, 6034078, 6034079, 6034080, 6034081, 6034082, 6034083, 6034084, 6034085, 6034086, 6034087, 6034088, 6034089, 6034090, 6034091, 6034092, 6034093, 6034094, 6034095, 6034096, 6034097, 6034098, 6034099, 6034100, 6034101, 6034102, 6034103, 6034104, 6034105, 6034106, 6034107, 6034108, 6034109, 6034110, 6034111, 6034112, 6034113, 6034171, 6034172, 6034173, 6034174, 6034175)
    AND `id` IN (721, 883, 11822, 11956, 11957, 49735, 49844, 105393, 105906, 106087, 106510, 108540, 109249, 111860, 111933, 112039, 112078, 112118, 112143, 112168, 112201, 113040, 113041, 113048, 113049, 113050, 113091, 113093, 113103, 113106, 113108, 113520, 113920);
DELETE FROM `creature` WHERE `guid` IN (6034176, 6034177, 6034178, 6034179, 6034180, 6034181, 6034182, 6034183, 6034184, 6034185, 6034186, 6034187, 6034188, 6034189, 6034190, 6034191, 6034192, 6034193, 6034194, 6034195, 6034196, 6034197, 6034198, 6034199, 6034200, 6034201, 6034202, 6034203, 6034204, 6034205, 6034206, 6034207, 6034208, 6034209, 6034210, 6034211, 6034213, 6034214, 6034215, 6034216, 6034217, 6034218, 6034219, 6034220, 6034221, 6034222, 6034223, 6034224, 6034225, 6034226, 6034227, 6034228, 6034229, 6034230, 6034231, 6034232, 6034233, 6034234, 6034235, 6034236, 6034237, 6034238, 6034239, 6034240, 6034241, 6034242, 6034243, 6034244, 6034245, 6034246, 6034247, 6034248, 6034249, 6034250, 6034251, 6034252, 6034253, 6034254, 6034255, 6034256, 6034257, 6034271, 6034272, 6034273)
    AND `id` IN (11822, 49735, 103769, 104548, 104636, 109249, 109847, 112260, 112261, 112263, 112320, 113048, 113049, 113050);

-- creature_addon: 211 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6030903, 6030908, 6030910, 6030914, 6030922, 6030924, 6030925, 6030926, 6030927, 6030928, 6030929, 6030930, 6030931, 6030935, 6030936, 6030937, 6030939, 6030940, 6030942, 6030945, 6030946, 6030948, 6030950, 6030955, 6030959, 6030960, 6030962, 6030964, 6030967, 6030969, 6030976, 6030981, 6030985, 6030986, 6030987, 6030992, 6030993, 6030994, 6030995, 6030996, 6030997, 6030998, 6030999, 6031000, 6031001, 6031002, 6031003, 6031004, 6031006, 6031007, 6031009, 6031010, 6031011, 6031012, 6031013, 6031014, 6031015, 6031017, 6031018, 6031019, 6031020, 6031021, 6031023, 6031024, 6031025, 6031026, 6031027, 6031028, 6031029, 6031030, 6031031, 6031032, 6031033, 6031034, 6031035, 6031036, 6031037, 6031038, 6031039, 6031040, 6031041, 6031042, 6031043, 6031044, 6031045, 6031046, 6031047, 6031048, 6031049, 6031050, 6031051, 6031052, 6031053, 6031056, 6031057, 6031058, 6031059, 6031060, 6031061, 6031062, 6031063, 6031064, 6031065, 6031066, 6031067, 6031068, 6031069, 6031070, 6031071, 6031072, 6031073, 6031074, 6031076, 6031077, 6031078, 6031080, 6031082, 6031083, 6031084, 6031085, 6031086, 6031087, 6031088, 6031089, 6031090, 6031093, 6031094, 6031095, 6031096, 6031097, 6031098, 6031099, 6031101, 6031102, 6031103, 6031104, 6031105, 6031106, 6031107, 6031108, 6031109, 6031110, 6031111, 6031112, 6031114, 6031115, 6031116, 6031117, 6031118, 6031119, 6031120, 6031121, 6031122, 6031123, 6031124, 6031125, 6031133, 6031138, 6031143, 6031144, 6031145, 6031147, 6031148, 6031150, 6031156, 6031162, 6031173, 6031175, 6031178, 6031179, 6031181, 6031182, 6031184, 6031186, 6031190, 6031193, 6031197, 6031200, 6031205, 6031208, 6031212, 6031214, 6031215, 6031221, 6031225, 6031226, 6031227, 6031228, 6031231, 6031233, 6031234, 6031237, 6031240, 6031242, 6031245, 6031250, 6031251, 6031256, 6031264, 6031274);
DELETE FROM `creature_addon` WHERE `guid` IN (6031276, 6034080, 6034099, 6034172, 6034181, 6034182, 6034193, 6034203, 6034248, 6034250, 6034252);

-- creature_equip_template: 48 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105495 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 106831 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111354 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111355 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111856 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 111858 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112153 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112162 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112260 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 112261 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113090 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1505495 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1506831 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511354 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511355 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511856 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1511858 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512153 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512162 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512260 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1512261 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1513090 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1605495 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1606831 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611354 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611355 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611856 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1611858 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612153 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612162 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612260 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1612261 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1613090 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1705495 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1706831 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711354 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711355 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711856 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1711858 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712153 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712162 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712260 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1712261 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1713090 AND `ID` IN (1);

-- creature_loot_template: 206 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 100497 AND `Item` = 470003 AND `Reference` = 470003 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102672 AND `Item` = 470000 AND `Reference` = 470000 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102679 AND `Item` = 136903 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102679 AND `Item` = 470004 AND `Reference` = 470004 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103769 AND `Item` = 470006 AND `Reference` = 470006 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105393 AND `Item` = 470001 AND `Reference` = 470001 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 106087 AND `Item` = 470002 AND `Reference` = 470002 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111004 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111004 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111004 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111004 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111333 AND `Item` = 132166 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111333 AND `Item` = 132167 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111333 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111333 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111333 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111354 AND `Item` = 132166 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111354 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111354 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111354 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 132166 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 132167 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 132749 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (7);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111355 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111528 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111528 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111528 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111528 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111567 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111567 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111567 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111852 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111852 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111852 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111852 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111856 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111856 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111856 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111858 AND `Item` = 138006 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111858 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111858 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111858 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111860 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111933 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111933 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111933 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111933 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111933 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 132225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111975 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111980 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111980 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111980 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111980 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111980 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 111980 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112039 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112039 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112039 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112039 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112039 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112118 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112118 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112118 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112118 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112143 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112143 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112143 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112153 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112153 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112153 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112153 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112153 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 138006 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 140222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 140226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112162 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112260 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112260 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112260 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112260 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112261 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112261 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112261 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112261 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112261 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112290 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112290 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112290 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112290 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112290 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112290 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112303 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112303 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112320 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112320 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112320 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112320 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 112320 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113040 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113040 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113040 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113040 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113040 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113040 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 121331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113041 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113088 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113088 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113088 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113089 AND `Item` = 138007 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113089 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113089 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113089 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113090 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113090 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113090 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113091 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113091 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113091 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113091 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113092 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113092 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113092 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113093 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113093 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113093 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113093 AND `Item` = 132186 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113093 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113093 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113103 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113103 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113103 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113103 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113106 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113106 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113106 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113106 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 132166 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 132167 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 132749 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113113 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113920 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113920 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113920 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113920 AND `Item` = 470049 AND `Reference` = 470049 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113920 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113920 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1500497 AND `Item` = 470003 AND `Reference` = 470003 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1502672 AND `Item` = 470000 AND `Reference` = 470000 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1502679 AND `Item` = 136903 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1502679 AND `Item` = 470004 AND `Reference` = 470004 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1503769 AND `Item` = 470006 AND `Reference` = 470006 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1505393 AND `Item` = 470001 AND `Reference` = 470001 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1506087 AND `Item` = 470002 AND `Reference` = 470002 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1600497 AND `Item` = 470053 AND `Reference` = 470053 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1602672 AND `Item` = 470050 AND `Reference` = 470050 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1602679 AND `Item` = 136903 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1602679 AND `Item` = 470054 AND `Reference` = 470054 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1603769 AND `Item` = 470056 AND `Reference` = 470056 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1605393 AND `Item` = 470051 AND `Reference` = 470051 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1606087 AND `Item` = 470052 AND `Reference` = 470052 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1700497 AND `Item` = 470053 AND `Reference` = 470053 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1702672 AND `Item` = 470050 AND `Reference` = 470050 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1702679 AND `Item` = 136903 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1702679 AND `Item` = 470054 AND `Reference` = 470054 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1703769 AND `Item` = 470056 AND `Reference` = 470056 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1705393 AND `Item` = 470051 AND `Reference` = 470051 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1706087 AND `Item` = 470052 AND `Reference` = 470052 AND `GroupId` IN (0);

-- creature_model_info: 89 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (38795, 41485, 43214, 43560, 45564, 45886, 45887, 49124, 62198, 62261, 63266, 64539, 64540, 64775, 65064, 65258, 65636, 65922, 66106, 66676, 66740, 67296, 67297, 67745, 67747, 67748, 67749, 67790, 68005, 68077, 68417, 68620, 68656, 68680, 68964, 68972, 68977, 69051, 69096, 69115, 69158, 69215, 69316, 69474, 69554, 69595, 69641, 69643, 69680, 69684, 69739, 69817, 69844, 69879, 69880, 69881, 69882, 69925, 70004, 70085, 70108, 70142, 70155, 70237, 70393, 70606, 70947, 70958, 71539, 71621, 71690, 71808, 71922, 71937, 71945, 72009, 72012, 72021, 72084, 72236, 72624, 72640, 72644, 72647, 72845, 73008, 888901, 888902, 888903);

-- creature_questitem: 31 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 102672 AND `Idx` IN (0, 1, 2, 3, 4);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 103769 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 104636 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 105393 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 111852 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 111975 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 112143 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 113040 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 113088 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 113534 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 113920 AND `Idx` IN (0, 1);

-- creature_template: 383 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (49735, 100497, 100576, 102672, 102679, 102681, 102682, 102683, 102804, 102998, 103044, 103080, 103095, 103096, 103097, 103100, 103145, 103378, 103395, 103396, 103691, 103694, 103695, 103697, 103769, 104096, 104422, 104548, 104592, 104636, 105245, 105304, 105322, 105343, 105383, 105393, 105468, 105494, 105495, 105591, 105604, 105611, 105721, 105906, 106087, 106167, 106304, 106311, 106350, 106427, 106482, 106510, 106562, 106659, 106667, 106809, 106831, 106895, 106898, 106899, 107459, 107767, 108040, 108540, 109249, 109519, 109847, 111004, 111005, 111263, 111333, 111350, 111354, 111355, 111370, 111398, 111405, 111412, 111413, 111439, 111528, 111535, 111567, 111852, 111856, 111858, 111860, 111933, 111975, 111980, 112015, 112039, 112078, 112118, 112143, 112153, 112162, 112168, 112178, 112201, 112260, 112261, 112263, 112290, 112303, 112307, 112320, 112474, 113040, 113041, 113048, 113049, 113050, 113088, 113089, 113090, 113091, 113092, 113093, 113103, 113106, 113108, 113113, 113203, 113520, 113534, 113575, 113920, 1500497, 1500576, 1502672, 1502679, 1502681, 1502682, 1502683, 1503044, 1503100, 1503145, 1503691, 1503694, 1503695, 1503769, 1504592, 1504636, 1505304, 1505322, 1505343, 1505383, 1505393, 1505468, 1505494, 1505495, 1505591, 1505611, 1505721, 1505906, 1506087, 1506304, 1506311, 1506482, 1506667, 1506809, 1506831, 1507459, 1508040, 1508540, 1511004, 1511263, 1511333, 1511350, 1511354, 1511355, 1511370, 1511398, 1511405, 1511413, 1511528, 1511567, 1511852, 1511856, 1511858, 1511860, 1511933, 1511975, 1511980, 1512039, 1512078, 1512118, 1512143, 1512153, 1512162, 1512178, 1512201, 1512260, 1512261, 1512290, 1512303, 1512320, 1513040, 1513041);
DELETE FROM `creature_template` WHERE `entry` IN (1513048, 1513088, 1513089, 1513090, 1513091, 1513092, 1513093, 1513103, 1513106, 1513113, 1513520, 1513534, 1513920, 1600497, 1600576, 1602672, 1602679, 1602681, 1602682, 1602683, 1603044, 1603100, 1603145, 1603691, 1603694, 1603695, 1603769, 1604592, 1604636, 1605304, 1605322, 1605343, 1605383, 1605393, 1605468, 1605494, 1605495, 1605591, 1605611, 1605721, 1605906, 1606087, 1606304, 1606311, 1606482, 1606667, 1606809, 1606831, 1607459, 1608040, 1608540, 1611004, 1611263, 1611333, 1611350, 1611354, 1611355, 1611370, 1611398, 1611405, 1611413, 1611528, 1611567, 1611852, 1611856, 1611858, 1611860, 1611933, 1611975, 1611980, 1612039, 1612078, 1612118, 1612143, 1612153, 1612162, 1612178, 1612201, 1612260, 1612261, 1612290, 1612303, 1612320, 1613040, 1613041, 1613048, 1613088, 1613089, 1613090, 1613091, 1613092, 1613093, 1613103, 1613106, 1613113, 1613520, 1613534, 1613920, 1700497, 1700576, 1702672, 1702679, 1702681, 1702682, 1702683, 1703044, 1703100, 1703145, 1703691, 1703694, 1703695, 1703769, 1704592, 1704636, 1705304, 1705322, 1705343, 1705383, 1705393, 1705468, 1705494, 1705495, 1705591, 1705611, 1705721, 1705906, 1706087, 1706304, 1706311, 1706482, 1706667, 1706809, 1706831, 1707459, 1708040, 1708540, 1711004, 1711263, 1711333, 1711350, 1711354, 1711355, 1711370, 1711398, 1711405, 1711413, 1711528, 1711567, 1711852, 1711856, 1711858, 1711860, 1711933, 1711975, 1711980, 1712039, 1712078, 1712118, 1712143, 1712153, 1712162, 1712178, 1712201, 1712260, 1712261, 1712290, 1712303, 1712320, 1713040, 1713041, 1713048, 1713088, 1713089, 1713090, 1713091, 1713092, 1713093, 1713103, 1713106, 1713113, 1713520, 1713534, 1713920);

-- creature_template_addon: 246 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (49735, 100497, 102672, 102679, 102681, 102682, 102998, 103378, 103395, 103396, 103769, 104548, 105245, 105304, 105322, 105343, 105383, 105393, 105591, 105906, 106087, 106482, 106510, 107459, 107767, 108540, 109847, 111004, 111263, 111333, 111350, 111354, 111355, 111370, 111398, 111405, 111412, 111413, 111439, 111528, 111535, 111567, 111852, 111856, 111858, 111860, 111933, 111975, 111980, 112039, 112078, 112118, 112143, 112153, 112162, 112168, 112290, 112303, 112307, 113040, 113041, 113088, 113089, 113090, 113091, 113092, 113093, 113103, 113106, 113108, 113113, 113203, 113520, 113575, 113920, 1500497, 1502672, 1502679, 1502681, 1502682, 1503769, 1505304, 1505322, 1505343, 1505383, 1505393, 1505591, 1505906, 1506087, 1506482, 1507459, 1508540, 1511004, 1511263, 1511333, 1511350, 1511354, 1511355, 1511370, 1511398, 1511405, 1511413, 1511528, 1511567, 1511852, 1511856, 1511858, 1511860, 1511933, 1511975, 1511980, 1512039, 1512078, 1512118, 1512143, 1512153, 1512162, 1512290, 1512303, 1513040, 1513041, 1513088, 1513089, 1513090, 1513091, 1513092, 1513093, 1513103, 1513106, 1513113, 1513520, 1513920, 1600497, 1602672, 1602679, 1602681, 1602682, 1603769, 1605304, 1605322, 1605343, 1605383, 1605393, 1605591, 1605906, 1606087, 1606482, 1607459, 1608540, 1611004, 1611263, 1611333, 1611350, 1611354, 1611355, 1611370, 1611398, 1611405, 1611413, 1611528, 1611567, 1611852, 1611856, 1611858, 1611860, 1611933, 1611975, 1611980, 1612039, 1612078, 1612118, 1612143, 1612153, 1612162, 1612290, 1612303, 1613040, 1613041, 1613088, 1613089, 1613090, 1613091, 1613092, 1613093, 1613103, 1613106, 1613113, 1613520, 1613920, 1700497, 1702672, 1702679, 1702681, 1702682, 1703769, 1705304, 1705322, 1705343, 1705383, 1705393);
DELETE FROM `creature_template_addon` WHERE `entry` IN (1705591, 1705906, 1706087, 1706482, 1707459, 1708540, 1711004, 1711263, 1711333, 1711350, 1711354, 1711355, 1711370, 1711398, 1711405, 1711413, 1711528, 1711567, 1711852, 1711856, 1711858, 1711860, 1711933, 1711975, 1711980, 1712039, 1712078, 1712118, 1712143, 1712153, 1712162, 1712290, 1712303, 1713040, 1713041, 1713088, 1713089, 1713090, 1713091, 1713092, 1713093, 1713103, 1713106, 1713113, 1713520, 1713920);

-- creature_template_model: 461 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100497 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100576 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102672 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102679 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102681 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102804 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102998 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103044 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103080 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103095 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103096 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103097 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103100 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103145 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103378 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103395 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103396 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103694 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103695 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103697 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104096 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104422 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104548 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104592 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104636 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105245 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105322 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105343 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105383 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105393 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105494 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105591 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105604 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105611 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106087 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106167 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106304 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106311 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106350 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106427 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106510 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106562 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106659 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106667 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106831 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106895 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106898 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 106899 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107459 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107767 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108040 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108540 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109249 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109519 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 109847 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111005 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111350 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111354 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111355 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111370 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111405 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111412 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111413 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111439 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111535 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111567 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111852 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111858 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111860 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111933 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111980 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112015 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112039 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112078 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112118 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112143 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112153 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112162 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112168 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112178 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112260 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112261 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112263 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112290 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112307 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112320 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 112474 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113048 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113049 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113050 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113088 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113089 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113090 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113091 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113092 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113093 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113103 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113106 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113108 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113113 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113203 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113520 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113575 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1500497 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1500576 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1502672 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1502679 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1502681 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1502682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1502683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503044 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503100 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503145 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503694 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503695 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1503769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504592 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1504636 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505322 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505343 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505383 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505393 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505494 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505591 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505611 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1505906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506087 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506304 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506311 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506667 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1506831 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1507459 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508040 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1508540 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511350 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511354 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511355 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511370 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511405 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511413 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511567 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511852 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511858 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511860 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511933 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1511980 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512039 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512078 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512118 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512143 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512153 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512162 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512178 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512260 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512261 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512290 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1512320 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513048 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513088 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513089 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513090 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513091 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513092 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513093 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513103 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513106 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513113 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513520 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1513920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1600497 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1600576 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1602672 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1602679 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1602681 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1602682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1602683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603044 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603100 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603145 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603694 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603695 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1603769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604592 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1604636 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605322 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605343 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605383 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605393 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605494 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605591 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605611 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1605906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606087 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606304 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606311 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606667 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1606831 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1607459 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608040 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1608540 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611350 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611354 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611355 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611370 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611405 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611413 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611567 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611852 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611858 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611860 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611933 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1611980 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612039 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612078 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612118 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612143 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612153 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612162 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612178 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612260 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612261 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612290 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1612320 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613048 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613088 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613089 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613090 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613091 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613092 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613093 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613103 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613106 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613113 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613520 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1613920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1700497 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1700576 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1702672 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1702679 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1702681 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1702682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1702683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703044 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703100 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703145 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703694 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703695 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1703769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704592 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1704636 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705322 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705343 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705383 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705393 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705494 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705591 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705611 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705721 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1705906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706087 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706304 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706311 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706667 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1706831 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1707459 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708040 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1708540 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711350 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711354 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711355 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711370 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711405 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711413 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711567 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711852 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711858 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711860 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711933 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1711980 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712039 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712078 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712118 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712143 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712153 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712162 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712178 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712201 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712260 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712261 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712290 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1712320 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713040 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713041 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713048 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713088 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713089 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713090 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713091 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713092 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713093 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713103 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713106 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713113 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713520 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1713920 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 49735 AND `Idx` IN (0, 1, 2);

-- creature_template_movement: 50 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (102679, 102681, 102682, 102683, 105245, 106087, 106809, 111567, 111852, 112201, 112303, 113040, 113050, 113103, 1502679, 1502681, 1502682, 1502683, 1506087, 1506809, 1511567, 1511852, 1512201, 1512303, 1513040, 1513103, 1602679, 1602681, 1602682, 1602683, 1606087, 1606809, 1611567, 1611852, 1612201, 1612303, 1613040, 1613103, 1702679, 1702681, 1702682, 1702683, 1706087, 1706809, 1711567, 1711852, 1712201, 1712303, 1713040, 1713103);

-- creature_template_spell: 1 rows out, 0 rows back
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 112474 AND `Index` IN (0);

-- creature_text: 87 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 3 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100497 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 17 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 19 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 20 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 24 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 45 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 49 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102672 AND `GroupID` = 82 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102679 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102679 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102679 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102679 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102681 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102681 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102682 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102682 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102682 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102683 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102683 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103769 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103769 AND `GroupID` = 1 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 103769 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103769 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103769 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103769 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104636 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105304 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105393 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105495 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105906 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106087 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 106482 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 111263 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 111263 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 111263 AND `GroupID` = 3 AND `ID` IN (0);

-- dc_vault_raid_item_level: 4 rows out, 0 rows back
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1520 AND `difficulty` IN (0, 1, 2, 3);

-- dungeon_access_template: 4 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300, 301);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (5687);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 38 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6030901, 6030902, 6030903, 6030904, 6030905, 6030906, 6030907, 6030908, 6030909, 6030910, 6030911, 6030912, 6030913, 6030914, 6030915, 6030916, 6030917, 6030918, 6030919, 6030920, 6030921, 6030922, 6030923, 6030924, 6030925, 6030926, 6030927, 6030928, 6030929, 6030930, 6030931, 6030932, 6030933, 6030934, 6030935, 6030936, 6033636, 6033637)
    AND `id` IN (177280, 248848, 248849, 248850, 248925, 248926, 248927, 248928, 248929, 251533, 251534, 251535, 251536, 251555, 251980, 251995, 251997, 252003, 252004, 252006, 252042, 252043, 253129, 254247, 254248, 254249, 254270, 254271, 254272, 254273, 255000, 260550, 260551, 260552);

-- gameobject_loot_template: 4 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1654168 AND `Item` IN (470005);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1754168 AND `Item` IN (470055);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1854168 AND `Item` IN (470055);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 254168 AND `Item` IN (470005);

-- gameobject_template: 36 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (248848, 248849, 248850, 248925, 248926, 248927, 248928, 248929, 251533, 251534, 251535, 251536, 251555, 251980, 251995, 251997, 252003, 252004, 252006, 252042, 252043, 254168, 254247, 254248, 254249, 254270, 254271, 254272, 254273, 255000, 260550, 260551, 260552, 1654168, 1754168, 1854168);

-- gameobject_template_addon: 28 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (248848, 248849, 248850, 248925, 248926, 248927, 248928, 248929, 251533, 251534, 251535, 251536, 251555, 251980, 251995, 251997, 252004, 252006, 252042, 252043, 254270, 254271, 254272, 254273, 255000, 260550, 260551, 260552);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 5687 AND `GhostZone` IN (8026);

-- instance_encounters: 28 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3520, 3521, 3522, 3523, 3524, 3525, 3526, 3527, 3528, 3529, 3530, 3531, 3532, 3533, 3534, 3535, 3536, 3537, 3538, 3539, 3540, 3541, 3542, 3543, 3544, 3545, 3546, 3547);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1520);

-- item_template: 241 rows out, 87 rows back
DELETE FROM `item_template` WHERE `entry` IN (136413, 136820, 136903, 137748, 137749, 138211, 138212, 138214, 138215, 138216, 138217, 138218, 138219, 138220, 138221, 138222, 138224, 138225, 138827, 139187, 139188, 139189, 139190, 139191, 139192, 139193, 139194, 139195, 139196, 139197, 139198, 139199, 139200, 139201, 139202, 139203, 139204, 139205, 139206, 139207, 139208, 139209, 139211, 139212, 139213, 139214, 139215, 139216, 139217, 139218, 139219, 139220, 139221, 139222, 139224, 139225, 139226, 139227, 139228, 139229, 139230, 139231, 139232, 139233, 139234, 139235, 139236, 139237, 139238, 139239, 139248, 139320, 139321, 139322, 139323, 139324, 139325, 139326, 139327, 139328, 139329, 139330, 139332, 139333, 139334, 139335, 139336, 139635, 139636, 139637, 139640, 139671, 139672, 140654, 140993, 140996, 141006, 141303, 141304, 141305, 141694, 141695, 141696, 455000, 455001, 455002, 455003, 455004, 455005, 455006, 455007, 455008, 455009, 455010, 455011, 455012, 455013, 455014, 455015, 455016, 455017, 455018, 455019, 455020, 455021, 455022, 455023, 455024, 455025, 455026, 455027, 455028, 455029, 455030, 455031, 455032, 455033, 455034, 455035, 455036, 455037, 455038, 455039, 455040, 455041, 455042, 455043, 455044, 455045, 455046, 455047, 455048, 455049, 455050, 455051, 455052, 455053, 455054, 455055, 455056, 455057, 455058, 455059, 455060, 455061, 455062, 455063, 455064, 455065, 455066, 455067, 455068, 455069, 455070, 455071, 455072, 455073, 455074, 455075, 455076, 455077, 455078, 455079, 455080, 455081, 455082, 455083, 455084, 455085, 455086, 455087, 455088, 455089, 455090, 455091, 455092, 455093, 455094, 455095, 455096);
DELETE FROM `item_template` WHERE `entry` IN (455097, 455098, 455099, 455100, 455101, 455102, 455103, 455104, 455105, 455106, 455107, 455108, 455109, 455110, 455111, 455112, 455113, 455114, 455115, 455116, 455117, 455118, 455119, 455120, 455121, 455122, 455123, 455124, 455125, 455126, 455127, 455128, 455129, 455130, 455131, 455132, 455133, 455134, 455135, 455136, 455137, 455138, 455139, 455140, 455141, 455142, 455143, 455144, 455145, 455146, 455147, 455148, 455149, 455150, 455151, 455152, 455153, 455154, 455155, 455156, 455157, 455158, 455159, 455160, 455161, 455162, 455163, 455164, 455165, 455166, 455167, 455168, 455169, 455170, 455171, 455172, 455173, 455174, 455175, 455176, 455177, 455178, 455179, 455180, 455181, 455182, 455183, 455184, 455185, 455186, 455187, 455188, 455189, 455190, 455191, 455192, 455193, 455194, 455195, 455196, 455197, 455198, 455199, 455200, 455201, 455202, 455203, 455204, 455205, 455206, 455207, 455208, 455209, 455210, 455211, 455212, 455213, 455214, 455215, 455216, 455217, 455218, 455219, 455220, 455221, 455222, 455223, 455224);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(138211, 4, 3, -1, 'Malignant Sabatons', 150577, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138212, 4, 1, -1, 'Handwraps of Delusional Power', 155149, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138214, 4, 3, -1, 'Gauntlets of the Demented Mind', 153739, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138215, 4, 1, -1, 'Dreamscale Inlaid Vestments', 157325, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138216, 4, 4, -1, 'Horror Inscribed Chestguard', 150624, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138217, 4, 1, -1, 'Pliable Spider Silk Cinch', 153491, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138218, 4, 4, -1, 'Dragonbone Wristclamps', 154502, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138219, 4, 2, -1, 'Dragonspur Wristguards', 153445, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138220, 4, 0, -1, 'Mindrend Band', 9391763, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138221, 4, 1, -1, 'Gossamer-Spun Greatcloak', 153887, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138222, 4, 0, -1, 'Vial of Nightmare Fog', 8132378, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138224, 4, 0, -1, 'Unstable Horrorslime', 9357800, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(138225, 4, 0, -1, 'Phantasmal Echo', 8135994, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139187, 4, 1, -1, 'Clasp of Cosmic Insignificance', 149574, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139188, 4, 1, -1, 'Celestially Aligned Hood', 151197, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139189, 4, 1, -1, 'Hood of Darkened Visions', 150195, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139190, 4, 1, -1, 'Ragged Horrorweave Leggings', 149572, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139191, 4, 1, -1, 'Ancient Dreamwoven Mantle', 153497, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139192, 4, 1, -1, 'Mantle of Perpetual Bloom', 151199, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139193, 4, 1, -1, 'Maddening Robe of Secrets', 149575, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139194, 4, 1, -1, 'Cozy Dryad Hoof-Socks', 151194, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139195, 4, 1, -1, 'Crimson Wool-Lined Slippers', 153786, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139196, 4, 1, -1, 'Ragged Fur Wristwraps', 151200, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139197, 4, 2, -1, 'Lifeless Buckled Girdle', 155980, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139198, 4, 2, -1, 'Forest-Lord''s Waistwrap', 686192, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139199, 4, 2, -1, 'Boots of Endless Betrayal', 157753, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139200, 4, 2, -1, 'Stained Maggot Squishers', 156419, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139201, 4, 2, -1, 'Splotched Bloodfur Leggings', 157812, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139202, 4, 2, -1, 'Dreamsculptor''s Gloves', 155604, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139203, 4, 2, -1, 'Repulsive Leathery Pants', 155937, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139204, 4, 2, -1, 'Mask of Multitudinous Eyes', 154484, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139205, 4, 2, -1, 'Cowl of Fright', 684994, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139206, 4, 2, -1, 'Otherworldy Leather Mantle', 154483, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139207, 4, 2, -1, 'Grove Keeper''s Robe', 155603, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139208, 4, 2, -1, 'Scarred Ragefang Chestpiece', 155982, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139209, 4, 2, -1, 'Wristwraps of Broken Trust', 155939, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139211, 4, 3, -1, 'Laughing Sister''s Pouch-Chain', 150576, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139212, 4, 3, -1, 'Creeping String of Larva', 686204, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139213, 4, 3, -1, 'Gauntlets of Malevolent Intent', 156323, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139214, 4, 3, -1, 'Greyed Dragonscale Coif', 150580, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139215, 4, 3, -1, 'Singular Chain Leggings', 153765, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139216, 4, 3, -1, 'Disjointed Linkage Leggings', 155698, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139217, 4, 3, -1, 'Matted Fur Pauldrons', 150582, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139218, 4, 3, -1, 'Thorny Bramblemail Pauldrons', 153741, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139219, 4, 3, -1, 'Black Venom Sabatons', 153834, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139220, 4, 3, -1, 'Scored Ironclaw Sabatons', 153834, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139221, 4, 3, -1, 'Patient Ambusher''s Hauberk', 155726, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139222, 4, 3, -1, 'Manacles of the Nightmare Colossus', 153743, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139224, 4, 4, -1, 'Insect-Etched Chestplate', 155135, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139225, 4, 4, -1, 'Fitted Ironbark Gauntlets', 157595, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139226, 4, 4, -1, 'Primal Gauntlets of Rage', 157595, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139227, 4, 4, -1, 'Waistplate of Nameless Horror', 150659, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139228, 4, 4, -1, 'Eon-Tempered Waistplate', 685861, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139229, 4, 4, -1, 'Venom-Fanged Barbute', 150628, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139230, 4, 4, -1, 'Storm-Battered Legplates', 150629, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139231, 4, 4, -1, 'Crown of Steely Brambles', 150462, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139232, 4, 4, -1, 'Midnight Herald''s Pauldrons', 150630, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139233, 4, 4, -1, 'Pauldrons of Shifting Runes', 150461, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139234, 4, 4, -1, 'Trampling Warboots', 157600, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139235, 4, 4, -1, 'Wristclamps of Mad Dreams', 150631, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139236, 4, 0, -1, 'Grubby Silver Ring', 9391736, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139237, 4, 0, -1, 'Dreadful Cyclopean Signet', 9391744, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139238, 4, 0, -1, 'Twice-Warped Azsharan Signet', 9391756, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139239, 4, 0, -1, 'Cursed Beartooth Necklace', 9360040, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139248, 4, 1, -1, 'Evergreen Vinewrap Drape', 151532, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139320, 4, 0, -1, 'Ravaged Seed Pod', 8656441, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139321, 4, 0, -1, 'Swarming Plaguehive', 8538518, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139322, 4, 0, -1, 'Cocoon of Enforced Solitude', 8237430, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139323, 4, 0, -1, 'Twisting Wind', 8132119, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139324, 4, 0, -1, 'Goblet of Nightmarish Ichor', 8132789, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139325, 4, 0, -1, 'Spontaneous Appendages', 8254105, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139326, 4, 0, -1, 'Wriggling Sinew', 8134895, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139327, 4, 0, -1, 'Unbridled Fury', 8132126, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139328, 4, 0, -1, 'Ursoc''s Rending Paw', 8132143, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139329, 4, 0, -1, 'Bloodthirsty Instinct', 8132139, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139330, 4, 0, -1, 'Heightened Senses', 8132160, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139332, 4, 0, -1, 'Blackened Portalstone Necklace', 9360018, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139333, 4, 0, -1, 'Horn of Cenarius', 8237378, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139334, 4, 0, -1, 'Nature''s Call', 8236150, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139335, 4, 0, -1, 'Grotesque Statuette', 8134908, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139336, 4, 0, -1, 'Bough of Corruption', 8135162, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140993, 4, 1, -1, 'Gloves of Murmured Promises', 151196, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(140996, 4, 2, -1, 'Grips of Silent Screams', 156101, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(141006, 4, 2, -1, 'The First Satyr''s Spaulders', 185102, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(141694, 4, 3, -1, 'Gauntlets of Fractured Dreams', 153739, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(141695, 4, 4, -1, 'Tarnished Dreamkeeper''s Gauntlets', 157595, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(141696, 4, 0, -1, 'Pendant of Liquid Horror', 9360046, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1348, 1349);

-- npc_spellclick_spells: 7 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 106350 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 109519 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 111263 AND `spell_id` IN (222693);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 111439 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1511263 AND `spell_id` IN (222693);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1611263 AND `spell_id` IN (222693);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 1711263 AND `spell_id` IN (222693);

-- pickpocketing_loot_template: 103 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111856 AND `Item` IN (136554, 136570, 136596, 151147, 151149, 151150, 151151, 151152, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 111858 AND `Item` IN (136552, 136554, 136565, 136596, 151147, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112153 AND `Item` IN (136552, 136554, 136565, 136569, 136570, 136596, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112162 AND `Item` IN (136552, 136554, 136565, 136596, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112260 AND `Item` IN (136550, 136554, 136569, 151146, 151147, 151152, 151155, 151156, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 112261 AND `Item` IN (136550, 136554, 136565, 151150, 151151, 151152, 151154, 151155, 151156);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 113089 AND `Item` IN (136550, 136569, 151146, 151147, 151148, 151150, 151151, 151153, 151154, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 113090 AND `Item` IN (136550, 136554, 136565, 151146, 151147, 151148, 151149, 151151, 151152, 151153, 151154, 151155, 151156);

-- reference_loot_template: 304 rows out, 0 rows back
DELETE FROM `reference_loot_template` WHERE `Entry` = 470000 AND `Item` IN (139191, 139197, 139200, 139212, 139214, 139224, 139235, 139236, 139320, 139321, 455001, 455004, 455007, 455010, 455013, 455016, 455022, 455024);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470001 AND `Item` IN (139187, 139188, 139202, 139206, 139213, 139215, 139227, 139233, 139237, 139324, 139325, 139326, 455028, 455031, 455034, 455037, 455040, 455043, 455047, 455052, 455054);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470002 AND `Item` IN (138217, 138221, 139190, 139204, 139209, 139219, 139221, 139229, 139230, 139322, 139323, 455057, 455058, 455063, 455066, 455069, 455072, 455075, 455078, 455082, 455085, 455087);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470003 AND `Item` IN (139195, 139196, 139201, 139208, 139217, 139220, 139226, 139234, 139239, 139327, 139328, 139329, 139330, 455091, 455094, 455097, 455100, 455103, 455106, 455114, 455116);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470004 AND `Item` IN (138211, 138212, 138214, 138215, 138216, 138218, 138219, 138220, 138222, 138224, 138225, 139205, 455118, 455122, 455126, 455129, 455132, 455139, 455142, 455144);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470005 AND `Item` IN (139192, 139194, 139198, 139207, 139211, 139218, 139225, 139231, 139248, 139333, 139334, 455148, 455151, 455154, 455157, 455160, 455163, 455166, 455167, 455173, 455175, 455177);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470006 AND `Item` IN (139189, 139193, 139199, 139203, 139216, 139222, 139228, 139232, 139238, 139332, 139335, 139336, 141006, 455181, 455184, 455187, 455190, 455193, 455196, 455203, 455206, 455208, 455210, 455212);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470049 AND `Item` IN (140993, 140996, 141694, 141695, 141696, 455215, 455218, 455221);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470050 AND `Item` IN (455000, 455002, 455003, 455005, 455006, 455008, 455009, 455011, 455012, 455014, 455015, 455017, 455018, 455019, 455020, 455021, 455023, 455025);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470051 AND `Item` IN (455026, 455027, 455029, 455030, 455032, 455033, 455035, 455036, 455038, 455039, 455041, 455042, 455044, 455045, 455046, 455048, 455049, 455050, 455051, 455053, 455055);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470052 AND `Item` IN (455056, 455059, 455060, 455061, 455062, 455064, 455065, 455067, 455068, 455070, 455071, 455073, 455074, 455076, 455077, 455079, 455080, 455081, 455083, 455084, 455086, 455088);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470053 AND `Item` IN (455089, 455090, 455092, 455093, 455095, 455096, 455098, 455099, 455101, 455102, 455104, 455105, 455107, 455108, 455109, 455110, 455111, 455112, 455113, 455115, 455117);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470054 AND `Item` IN (455119, 455120, 455121, 455123, 455124, 455125, 455127, 455128, 455130, 455131, 455133, 455134, 455135, 455136, 455137, 455138, 455140, 455141, 455143, 455145);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470055 AND `Item` IN (455146, 455147, 455149, 455150, 455152, 455153, 455155, 455156, 455158, 455159, 455161, 455162, 455164, 455165, 455168, 455169, 455170, 455171, 455172, 455174, 455176, 455178);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470056 AND `Item` IN (455179, 455180, 455182, 455183, 455185, 455186, 455188, 455189, 455191, 455192, 455194, 455195, 455197, 455198, 455199, 455200, 455201, 455202, 455204, 455205, 455207, 455209, 455211, 455213);

-- skinning_loot_template: 1 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 111852 AND `Item` IN (124115);

-- smart_scripts: 74 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 103697 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105343 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 2 AND `link` IN (3);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 3 AND `link` IN (4);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 4 AND `link` IN (5);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 5 AND `link` IN (6);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111263 AND `source_type` = 0 AND `id` = 6 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111333 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111333 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111350 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111354 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111354 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111354 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111354 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111355 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111370 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111370 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111398 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111398 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111405 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111405 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111405 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111413 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111528 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111528 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111528 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111856 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111856 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111858 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111858 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111860 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111860 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111933 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 111933 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112039 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112039 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112118 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112153 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112153 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112153 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112162 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112162 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112178 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112178 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112178 AND `source_type` = 0 AND `id` = 2 AND `link` IN (3);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112178 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112260 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112261 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112261 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112290 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112290 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112320 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112474 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112474 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112474 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 112474 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113041 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113088 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113088 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113088 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113089 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113089 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113090 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113091 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113092 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113113 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113203 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113920 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113920 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113920 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 251980 AND `source_type` = 1 AND `id` = 0 AND `link` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 251980 AND `source_type` = 1 AND `id` = 1 AND `link` IN (0);

-- spell_dbc: 468 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (178200, 189960, 192808, 192809, 192810, 192813, 192861, 192862, 197942, 197943, 197960, 197969, 197980, 197982, 198006, 198099, 198108, 198109, 198388, 199237, 202977, 202978, 203028, 203044, 203045, 203096, 203097, 203102, 203110, 203121, 203124, 203125, 203151, 203153, 203552, 203646, 203647, 203667, 203672, 203687, 203690, 203766, 203768, 203770, 203771, 203787, 203788, 203817, 203827, 203828, 203837, 203840, 203888, 203897, 203950, 204008, 204009, 204010, 204040, 204044, 204078, 204084, 204100, 204109, 204110, 204463, 204470, 204504, 204617, 204719, 204729, 204731, 204767, 204777, 204859, 205270, 205283, 205297, 205300, 205334, 205337, 205341, 205588, 205595, 205612, 205739, 205741, 205771, 205870, 206000, 206002, 206005, 206109, 206242, 206308, 206369, 206651, 206652, 206653, 206656, 206797, 206879, 206920, 207409, 207573, 207830, 207853, 207859, 208288, 208322, 208363, 208385, 208431, 208685, 208689, 208697, 208748, 208860, 208929, 208931, 209034, 209158, 209288, 209294, 209443, 209464, 209467, 209469, 209471, 209915, 209966, 210099, 210203, 210204, 210228, 210229, 210264, 210279, 210290, 210302, 210308, 210311, 210315, 210326, 210331, 210340, 210342, 210547, 210617, 210619, 210644, 210675, 210780, 210781, 210792, 210850, 210861, 210863, 210864, 210866, 210877, 210931, 210948, 210984, 211073, 211124, 211156, 211178, 211188, 211192, 211196, 211368, 211471, 211472, 211498, 211507, 211612, 211619, 211802, 211878, 211939, 211989, 211990, 212124, 212174, 212187, 212191, 212231, 212233, 212235, 212238, 212241, 212242, 212243, 212364, 212466, 212467, 212585, 212588, 212589);
DELETE FROM `spell_dbc` WHERE `ID` IN (212590, 212591, 212630, 212639, 212707, 212709, 212726, 212853, 212886, 212942, 213123, 213124, 213143, 213515, 213936, 214249, 214308, 214348, 214454, 214460, 214505, 214529, 214712, 214713, 215099, 215106, 215128, 215143, 215233, 215234, 215288, 215300, 215307, 215443, 215449, 215460, 215461, 215581, 215582, 216510, 217368, 217435, 217987, 218606, 220189, 221028, 221033, 221035, 221036, 221059, 221835, 221869, 222037, 222043, 222082, 222085, 222086, 222110, 222115, 222687, 222693, 222696, 222716, 222719, 222760, 222771, 222786, 222813, 222814, 222879, 222925, 222932, 222934, 222939, 222996, 222999, 223000, 223029, 223038, 223057, 223121, 223180, 223181, 223201, 223381, 223392, 223400, 223417, 223419, 223423, 223506, 223565, 223572, 223590, 223647, 223650, 223697, 223699, 223704, 223912, 223914, 223918, 223923, 223944, 224200, 224308, 224508, 224649, 224881, 224929, 224933, 224937, 224938, 224939, 224942, 225042, 225048, 225067, 225073, 225079, 225081, 225230, 225249, 225262, 225263, 225296, 225324, 225325, 225329, 225699, 225758, 225898, 226017, 226073, 226184, 226194, 226935, 226936, 497943, 497960, 497969, 497980, 498099, 498109, 499237, 502978, 503028, 503045, 503097, 503102, 503121, 503124, 503125, 503151, 503153, 503646, 503690, 503766, 503770, 503771, 503787, 503788, 503817, 503827, 503828, 503897, 504044, 504470, 504767, 504777, 504859, 505300, 505341, 505595, 505741, 505870, 506369, 506651, 506652, 506656, 506879, 506920, 507573, 507830, 507853, 507859, 508385, 508685, 508689, 508697, 508860, 508929, 509034, 509158, 509294, 509469, 509471, 510228, 510264, 510279);
DELETE FROM `spell_dbc` WHERE `ID` IN (510302, 510311, 510315, 510619, 510850, 510931, 510984, 511073, 511156, 511178, 511196, 511368, 511471, 511472, 511507, 512238, 512709, 512853, 512886, 512942, 513124, 513936, 514308, 514348, 514529, 514712, 515128, 515143, 515233, 515460, 515461, 515582, 517987, 521028, 521036, 521059, 522037, 522043, 522086, 522110, 522760, 522786, 522934, 522939, 522996, 523000, 523029, 523038, 523201, 523381, 523392, 523506, 523565, 523572, 523697, 523699, 523704, 523923, 525042, 525067, 525073, 525081, 525249, 525263, 525296, 525329, 526935, 526936);

-- spell_script_names: 15 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 197969 AND `ScriptName` IN ('spell_en_shared_damage_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 197980 AND `ScriptName` IN ('spell_en_shared_damage_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 206005 AND `ScriptName` IN ('spell_xavius_dream_simulacrum_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 206651 AND `ScriptName` IN ('spell_xavius_soul_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 208929 AND `ScriptName` IN ('spell_ilgynoth_spew_corruption_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 209158 AND `ScriptName` IN ('spell_xavius_soul_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 211939 AND `ScriptName` IN ('spell_cenarius_ancient_dream_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 222082 AND `ScriptName` IN ('spell_en_hateful_rebuke_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 222719 AND `ScriptName` IN ('spell_en_befoulment_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 223650 AND `ScriptName` IN ('spell_en_shared_damage_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 497969 AND `ScriptName` IN ('spell_en_shared_damage_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 497980 AND `ScriptName` IN ('spell_en_shared_damage_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 506651 AND `ScriptName` IN ('spell_xavius_soul_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 508929 AND `ScriptName` IN ('spell_ilgynoth_spew_corruption_dc');
DELETE FROM `spell_script_names` WHERE `spell_id` = 509158 AND `ScriptName` IN ('spell_xavius_soul_dc');

-- spelldifficulty_dbc: 130 rows out, 0 rows back
DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (197943, 197960, 197969, 197980, 198099, 198109, 199237, 202978, 203028, 203045, 203097, 203102, 203121, 203124, 203125, 203151, 203153, 203646, 203690, 203766, 203770, 203771, 203787, 203788, 203817, 203827, 203828, 203897, 204044, 204470, 204767, 204777, 204859, 205300, 205341, 205595, 205741, 205870, 206369, 206651, 206652, 206656, 206879, 206920, 207573, 207830, 207853, 207859, 208385, 208685, 208689, 208697, 208860, 208929, 209034, 209158, 209294, 209469, 209471, 210228, 210264, 210279, 210302, 210311, 210315, 210619, 210850, 210931, 210984, 211073, 211156, 211178, 211196, 211368, 211471, 211472, 211507, 212238, 212709, 212853, 212886, 212942, 213124, 213936, 214308, 214348, 214529, 214712, 215128, 215143, 215233, 215460, 215461, 215582, 217987, 221028, 221036, 221059, 222037, 222043, 222086, 222110, 222760, 222786, 222934, 222939, 222996, 223000, 223029, 223038, 223201, 223381, 223392, 223506, 223565, 223572, 223697, 223699, 223704, 223923, 225042, 225067, 225073, 225081, 225249, 225263, 225296, 225329, 226935, 226936);

-- waypoint_data: 167 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 60309370 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60309460 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60309590 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60310010 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60310200 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60310610 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 60311250 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60311780 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 60311790 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60311900 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60311930 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60312050 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312120 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312140 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312150 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60312210 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312260 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312270 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60312330 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312340 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60312400 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312420 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 60312450 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60312640 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60340800 AND `point` IN (1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60340990 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60341720 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60341810 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60341820 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 60341930 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 60342030 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 60342480 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60342500 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60342520 AND `point` IN (1, 2, 3, 4, 5);
