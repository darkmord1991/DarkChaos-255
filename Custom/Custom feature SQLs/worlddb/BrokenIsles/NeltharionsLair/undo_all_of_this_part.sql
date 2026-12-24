-- Undo of step 1 of the Broken Isles port (NeltharionsLair).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 3 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10800, 10801, 10802);

-- areatrigger_teleport: 3 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10800, 10801, 10802);

-- creature: 213 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5950001, 5950002, 5950922, 5950923, 5950924, 5950930, 5950938, 5950940, 5950941, 5950942, 5950943, 5950944, 5950945, 5950946, 5950947, 5950948, 5950949, 5950953, 5950954, 5950955, 5950956, 5950957, 5950958, 5950959, 5950960, 5950961, 5950962, 5950963, 5950964, 5950965, 5950966, 5950967, 5950968, 5950969, 5950970, 5950971, 5950972, 5950973, 5950974, 5950975, 5950976, 5950977, 5950978, 5950979, 5950982, 5950986, 5950988, 5950989, 5950990, 5950996, 5950997, 5950998, 5951006, 5951007, 5951008, 5951009, 5951010, 5951011, 5951012, 5951013, 5951016, 5951017, 5951018, 5951026, 5951027, 5951028, 5951029, 5951030, 5951031, 5951032, 5951033, 5951034, 5951035, 5951036, 5951037, 5951038, 5951039, 5951040, 5951041, 5951042, 5951043, 5951044, 5951045, 5951046, 5951047, 5951048, 5951049, 5951050, 5951051, 5951052, 5951053, 5951054, 5951055, 5951056, 5951057, 5951058, 5951059, 5951060, 5951061, 5951062, 5951063, 5951075, 5951077, 5951078, 5951081, 5951082, 5951083, 5951084, 5951085, 5951086, 5951087, 5951088, 5951089, 5951090, 5951091, 5951092, 5951093, 5951094, 5951095, 5951096, 5951097, 5951098, 5951099, 5951100, 5951101, 5951102, 5951103, 5951104, 5951106, 5951107, 5951108, 5951109, 5951110, 5951111, 5951112, 5951113, 5951114, 5951115, 5951116, 5951117, 5951118, 5951119, 5951120, 5951121, 5951122, 5951123, 5951124, 5951125, 5951126, 5953651, 5953666, 5953667, 5953693, 5953694, 5953695, 5953696, 5953697, 5953698, 5953699, 5956323, 5956338, 5956339, 5956360, 5956362, 5956363, 5956393, 5956395, 5956396, 5956398, 5956399, 5956401, 5956402, 5956403, 5956404, 5956405, 5956406, 5956407, 5956409, 5956411, 5956413, 5956414, 5956415, 5956416, 5956417, 5956418, 5956419, 5956420, 5956421, 5956422, 5956423, 5956427, 5956428, 5956431, 5956432, 5956435, 5956436, 5956437, 5956438, 5956443, 5956463)
    AND `id` IN (90997, 90998, 91000, 91001, 91003, 91004, 91005, 91006, 91007, 91008, 91332, 92350, 92387, 92473, 92610, 96247, 98384, 98406, 100700, 100701, 100713, 101437, 101438, 102228, 102232, 102253, 102287, 102404, 103459, 105633, 105636, 105720, 105738, 105741, 105766, 105778, 111746, 111861, 111882, 113204, 113206, 113506, 113526);
DELETE FROM `creature` WHERE `guid` IN (5956464, 5956465, 5956466, 5956467, 5956470, 5956471, 5956472, 5956475, 5956478, 5956479, 5956480, 5956508, 5956513)
    AND `id` IN (90997, 102430);

-- creature_addon: 38 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5950945, 5950946, 5950947, 5950948, 5950949, 5950953, 5950954, 5950955, 5950956, 5950957, 5950958, 5950959, 5950960, 5950961, 5950962, 5950963, 5950964, 5950965, 5950966, 5950967, 5950968, 5950969, 5950970, 5950971, 5950972, 5950973, 5950974, 5950978, 5950979, 5951016, 5951017, 5951041, 5956362, 5956363, 5956404, 5956406, 5956414, 5956435);

-- creature_equip_template: 13 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100701 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102404 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105633 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105636 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105720 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 105738 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 113526 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 90997 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 90998 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 91007 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 91332 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 92350 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 92610 AND `ID` IN (1);

-- creature_loot_template: 215 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 100713 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100713 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101437 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101437 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 121103 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101438 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 121056 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 121059 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 121069 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 121347 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 134420 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102232 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102253 AND `Item` = 121076 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102253 AND `Item` = 121096 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102253 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102253 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102253 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 121056 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 121071 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 121072 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 121097 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 121109 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102287 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 121063 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 121072 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 121365 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 121367 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102404 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102430 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102430 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103459 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103459 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103459 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103459 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103459 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105633 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105633 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105636 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105636 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105636 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105636 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105636 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 121070 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 121079 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 140226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105720 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105766 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 105766 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90997 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90997 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90997 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90997 AND `Item` = 141060 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90997 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90997 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 138004 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 141060 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 141919 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 90998 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 121059 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 121078 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91000 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91001 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91001 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 134427 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 134481 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 134491 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 137336 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 137337 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 137338 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 139095 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 139105 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 139121 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 139130 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91003 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 134141 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 134152 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 134164 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 134177 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 134443 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 134530 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 137341 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 137342 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 137344 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 137354 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91004 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 134408 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 134416 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 134458 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 134511 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 134524 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 137348 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 137349 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91005 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91006 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91006 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91006 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91006 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91006 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91006 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 127928 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 128765 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134135 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134154 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134166 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134171 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134420 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134455 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134470 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134474 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134495 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 134517 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137352 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137353 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137355 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137357 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137854 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137864 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 137912 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91007 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121096 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121101 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121336 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121360 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121364 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121368 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121369 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 121372 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 133820 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 140220 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 140221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 141288 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91008 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 121072 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 121349 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 140224 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 91332 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 121056 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 121338 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 121351 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 140226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92350 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121074 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121075 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121096 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121105 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 121368 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 133820 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 92610 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96247 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98406 AND `Item` = 121083 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98406 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98406 AND `Item` = 132184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98406 AND `Item` = 132190 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98406 AND `Item` = 880240 AND `Reference` = 880240 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98406 AND `Item` = 880740 AND `Reference` = 880740 AND `GroupId` IN (0);

-- creature_model_info: 33 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (32660, 33425, 34068, 37550, 48169, 56815, 62386, 62390, 62391, 62392, 63017, 63061, 63690, 64336, 64606, 64665, 64667, 64679, 64690, 64776, 64783, 65050, 65780, 65783, 65795, 66336, 66603, 66920, 67568, 67591, 69863, 70784, 73206);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (39781);

-- creature_questitem: 21 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101438 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 102287 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 103459 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91000 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91003 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91004 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91006 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 91007 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 98406 AND `Idx` IN (0, 1);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (39781);

-- creature_template: 55 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (90997, 90998, 91000, 91001, 91003, 91004, 91005, 91006, 91007, 91008, 91332, 92350, 92387, 92473, 92610, 96247, 97720, 98081, 98384, 98406, 100700, 100701, 100713, 100818, 101075, 101437, 101438, 101445, 101476, 101593, 102228, 102232, 102253, 102287, 102295, 102404, 102430, 103459, 105300, 105633, 105636, 105720, 105738, 105741, 105766, 105778, 105811, 108926, 111746, 111861, 111882, 113204, 113206, 113506, 113526);

-- creature_template_addon: 47 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (90997, 90998, 91000, 91001, 91003, 91004, 91005, 91006, 91007, 91008, 91332, 92350, 92387, 92473, 92610, 96247, 98384, 98406, 100700, 100701, 100713, 100818, 101075, 101437, 101438, 102228, 102232, 102253, 102287, 102404, 102430, 103459, 105300, 105633, 105636, 105720, 105738, 105741, 105766, 105778, 111746, 111861, 111882, 113204, 113206, 113506, 113526);

-- creature_template_model: 78 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100700 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100701 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100713 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100818 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101075 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101437 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101438 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101445 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101593 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102228 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102232 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102253 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102287 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102295 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102404 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102430 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103459 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105300 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105633 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105636 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105738 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105741 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105766 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105778 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 105811 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 108926 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111746 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111861 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111882 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113204 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113206 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113506 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113526 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 90997 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 90998 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91000 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91001 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91003 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91004 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91005 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91006 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91007 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91008 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 91332 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 92350 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 92387 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 92473 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 92610 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96247 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98081 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98384 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98406 AND `Idx` IN (0);

-- creature_template_movement: 1 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (91005);

-- creature_text: 18 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 101075 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101075 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 101476 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102295 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105633 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 105636 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91003 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91003 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91003 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91004 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91004 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91004 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91005 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91005 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91007 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91007 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91007 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 91332 AND `GroupID` = 4 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1458);

-- dc_dungeon_npc_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1458 AND `quest_master_entry` IN (700100);

-- dc_dungeon_quest_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 39781 AND `dungeon_id` IN (1458);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1458);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6205);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 27 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5950902, 5950903, 5950904, 5950905, 5950906, 5950907, 5950908, 5950909, 5950910, 5950911, 5950912, 5950913, 5950914, 5950915, 5950916, 5950917, 5950920, 5950921, 5950922, 5950923, 5950924, 5950926, 5950927, 5950928, 5950929, 5950933, 5953614)
    AND `id` IN (241700, 248763, 248764, 248765, 248851, 248871, 250548, 251734, 251735, 252248, 254854);

-- gameobject_questender: 1 rows out, 0 rows back
DELETE FROM `gameobject_questender` WHERE `id` = 250548 AND `quest` IN (39781);

-- gameobject_template: 10 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (241700, 248763, 248764, 248765, 248851, 248871, 250548, 251734, 251735, 254854);

-- gameobject_template_addon: 8 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (248763, 248764, 248765, 248851, 248871, 251734, 251735, 254854);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6205 AND `GhostZone` IN (7546);

-- instance_encounters: 12 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3200, 3201, 3202, 3203, 3204, 3205, 3206, 3207, 3208, 3209, 3210, 3211);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1458);

-- item_template: 9 rows out, 30 rows back
DELETE FROM `item_template` WHERE `entry` IN (127928, 134152, 134408, 134416, 134420, 134427, 134443, 134455, 134458, 134470, 134474, 134481, 134491, 134495, 134511, 134517, 134524, 134530, 136579, 136580, 137336, 137337, 137338, 137341, 137342, 137344, 137348, 137349, 137352, 137353, 137354, 137355, 137357, 137854, 137864, 137912, 138999, 140212, 140311);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(134152, 4, 2, -1, 'Steelgazer Hide Hood', 145320, 2, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134408, 4, 1, -1, 'Putrid Carapace', 149760, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134416, 4, 1, -1, 'Offal Galoshes', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134420, 4, 1, -1, 'Gloves of the Mountain Conquest', 145265, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134427, 4, 1, -1, 'Riverrider Legwraps', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134443, 4, 2, -1, 'Gravelworn Handguards', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134455, 4, 2, -1, 'Sinister Ashfall Cord', 150751, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134458, 4, 2, -1, 'Wristbands of Rousing Violence', 144658, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134470, 4, 3, -1, 'Mountain Throne Coif', 145339, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134474, 4, 3, -1, 'Faultline Leggings', 145341, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134481, 4, 3, -1, 'Boulderbuckle Strap', 151514, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134491, 4, 0, -1, 'Understone Gorget', 9360041, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134495, 4, 0, -1, 'Chain of the Underking', 9360034, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134511, 4, 4, -1, 'Subterranean Horror Faceguard', 685013, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134517, 4, 4, -1, 'Tremorguard Pauldrons', 145046, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134524, 4, 0, -1, 'Band of the Wyrm Matron', 9408449, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134530, 4, 0, -1, 'Loop of Vitriolic Intent', 9408452, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137336, 4, 2, -1, 'Vest of Rupturing Diamonds', 144653, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137337, 4, 4, -1, 'Deepfurrow Bracers', 145047, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137338, 4, 0, -1, 'Shard of Rokmora', 8133450, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137341, 4, 1, -1, 'Cragshaper''s Fitted Hood', 145266, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137342, 4, 4, -1, 'Rock Solid Legplates', 145045, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137344, 4, 0, -1, 'Talisman of the Cragshaper', 9362654, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137348, 4, 3, -1, 'Gauntlets of Innumerable Barbs', 145338, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137349, 4, 0, -1, 'Naraxas'' Spiked Tongue', 8134895, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137352, 4, 1, -1, 'Tunic of Smoldering Ire', 145264, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137353, 4, 2, -1, 'Charskin Legguards', 144656, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137354, 4, 3, -1, 'Tunic of Screaming Earth', 145337, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137355, 4, 4, -1, 'Rumblestone Gauntlets', 145043, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137357, 4, 0, -1, 'Mark of Dargrul', 9362634, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1206, 1207);

-- npc_spellclick_spells: 2 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 102287 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 92473 AND `spell_id` IN (183213);

-- npc_vendor: 7 rows out, 0 rows back
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 133888 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 133889 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 133890 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 133891 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 133892 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 133893 AND `ExtendedCost` IN (0);
DELETE FROM `npc_vendor` WHERE `entry` = 111746 AND `item` = 140212 AND `ExtendedCost` IN (0);

-- pickpocketing_loot_template: 162 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102232 AND `Item` IN (136549, 136550, 136563, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102253 AND `Item` IN (136549, 136550, 151146, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102404 AND `Item` IN (136549, 136550, 136563, 136569, 136573, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105636 AND `Item` IN (136549, 136550, 136563, 136569, 136573, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 105720 AND `Item` IN (136549, 136550, 151146, 151147, 151148, 151149, 151150, 151152, 151153, 151154, 151155, 151156, 151157, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 90997 AND `Item` IN (136549, 136550, 136563, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 90998 AND `Item` IN (136549, 136550, 136563, 136569, 136573, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 91008 AND `Item` IN (136549, 136550, 136563, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 91332 AND `Item` IN (136549, 136550, 136563, 139781, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 92350 AND `Item` IN (136549, 136550, 136563, 136569, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);

-- skinning_loot_template: 43 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101438 AND `Item` IN (123919, 124124, 124498, 124501, 132216, 132217, 132233);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 102287 AND `Item` IN (124115, 124124, 124438, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 103459 AND `Item` IN (124115, 124124, 124438, 124439, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91000 AND `Item` IN (123919, 124124, 124498, 124501, 132216, 132217, 132233);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91003 AND `Item` IN (123918, 132216, 132217, 132233);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 91006 AND `Item` IN (124115, 124124, 124438, 124439, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 98406 AND `Item` IN (124115, 124124, 124438, 129746, 129862, 129865, 129894, 139894);

-- smart_scripts: 6 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101437 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102232 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102232 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102295 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102295 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 105778 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);

-- spell_dbc: 123 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (183088, 183095, 183100, 183213, 183401, 183433, 183438, 183465, 183526, 183527, 183633, 186269, 187714, 187716, 187793, 188114, 188169, 188207, 188332, 188493, 188587, 192799, 193267, 193270, 193271, 193273, 193375, 193376, 193505, 193585, 193639, 193941, 194755, 195939, 197920, 198024, 198028, 198428, 198475, 198496, 198510, 198564, 198565, 198569, 198616, 198631, 198717, 198719, 198963, 199176, 199178, 199246, 199705, 199775, 199997, 199999, 200000, 200154, 200247, 200338, 200367, 200404, 200551, 200637, 200641, 200672, 200700, 200721, 200722, 200723, 200732, 201953, 201959, 201983, 202075, 202084, 202181, 202230, 202231, 203229, 204029, 205549, 205609, 209390, 209394, 209608, 209625, 209641, 209902, 209906, 209921, 209930, 209947, 209964, 210150, 210159, 210164, 215929, 216249, 216250, 216290, 216292, 216359, 216369, 216373, 216374, 216375, 216376, 216385, 216797, 217011, 217090, 222709, 222774, 222788, 222898, 226287, 226296, 226304, 226347, 226361, 226385, 226406);

-- spell_proc: 1 rows out, 0 rows back
DELETE FROM `spell_proc` WHERE `SpellId` IN (187714);

-- spell_script_names: 3 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 200404 AND `ScriptName` IN ('spell_nl_magma_wave');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200721 AND `ScriptName` IN ('spell_nl_landslide');
DELETE FROM `spell_script_names` WHERE `spell_id` = 217090 AND `ScriptName` IN ('spell_nl_magma_wave');

-- vehicle_accessory: 3 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 5953651 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5953666 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5953667 AND `seat_id` IN (0);

-- waypoint_data: 272 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59509490 AND `point` IN (0, 1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59509590 AND `point` IN (0, 1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59509600 AND `point` IN (0, 1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 3, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 4, 40, 41, 42, 43, 44, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59509620 AND `point` IN (0, 1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 3, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 4, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 5, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 6, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 7, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 8, 80, 81, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59510160 AND `point` IN (0, 1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59510170 AND `point` IN (0, 1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59510410 AND `point` IN (0, 1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 3, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 4, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 5, 50, 51, 52, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59563620 AND `point` IN (1, 2, 3, 4, 5, 6);
DELETE FROM `waypoint_data` WHERE `id` = 59563630 AND `point` IN (1, 2, 3, 4, 5);
DELETE FROM `waypoint_data` WHERE `id` = 59564040 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59564060 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59564140 AND `point` IN (1, 2);
DELETE FROM `waypoint_data` WHERE `id` = 59564350 AND `point` IN (1, 2, 3);
