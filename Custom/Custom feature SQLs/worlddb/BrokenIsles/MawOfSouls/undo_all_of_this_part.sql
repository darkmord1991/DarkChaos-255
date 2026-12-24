-- Undo of step 1 of the Broken Isles port (MawOfSouls).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10840, 10841);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10840, 10841);

-- creature: 97 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5970904, 5970905, 5970906, 5970907, 5970908, 5970909, 5970910, 5970911, 5970912, 5970913, 5970914, 5970915, 5970916, 5970917, 5970918, 5970919, 5970920, 5970921, 5970922, 5970923, 5970924, 5970925, 5970926, 5970927, 5970928, 5970929, 5970930, 5970931, 5970932, 5970933, 5970934, 5970935, 5970936, 5970937, 5970938, 5970939, 5970940, 5970941, 5970942, 5970943, 5970944, 5970945, 5970946, 5970947, 5970948, 5970949, 5970950, 5970951, 5970952, 5970953, 5970954, 5970955, 5970956, 5970957, 5970959, 5970960, 5970961, 5970962, 5970963, 5970964, 5970965, 5970966, 5970967, 5970968, 5970969, 5970971, 5970972, 5970973, 5970974, 5970975, 5970976, 5970977, 5970978, 5970980, 5970981, 5970982, 5970983, 5970984, 5970985, 5970986, 5970987, 5970988, 5970989, 5970990, 5970991, 5970992, 5970993, 5970995, 5970996, 5970997, 5971040, 5973684, 5976356, 5976366, 5976375, 5976380, 5976402)
    AND `id` IN (96754, 96756, 96759, 97043, 97097, 97119, 97163, 97182, 97185, 97200, 97365, 98291, 98919, 98973, 99188, 102104, 102108, 102326, 102375, 102742, 102769, 102830, 102894, 102896, 103115, 104906, 114712);

-- creature_addon: 69 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5970904, 5970905, 5970906, 5970907, 5970908, 5970910, 5970912, 5970914, 5970915, 5970917, 5970918, 5970919, 5970920, 5970921, 5970922, 5970923, 5970924, 5970926, 5970930, 5970932, 5970935, 5970936, 5970937, 5970938, 5970939, 5970940, 5970941, 5970942, 5970943, 5970944, 5970945, 5970948, 5970949, 5970952, 5970953, 5970955, 5970956, 5970957, 5970959, 5970961, 5970962, 5970964, 5970965, 5970966, 5970967, 5970968, 5970969, 5970971, 5970972, 5970973, 5970975, 5970976, 5970977, 5970978, 5970980, 5970981, 5970982, 5970984, 5970985, 5970986, 5970987, 5970990, 5970991, 5970992, 5970993, 5970995, 5970996, 5970997, 5971040);

-- creature_equip_template: 21 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102104 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102326 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102375 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102894 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102896 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114712 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96754 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96756 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97043 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97097 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97182 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97185 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97200 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97365 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98291 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98919 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 98973 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99033 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99188 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99307 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99447 AND `ID` IN (1);

-- creature_loot_template: 145 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 102104 AND `Item` = 121111 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102104 AND `Item` = 121150 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102104 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102104 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102104 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 121152 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 121156 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 121161 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 121357 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 102375 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114712 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114712 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 133611 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 133632 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 133645 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 133771 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 134183 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 134197 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 134211 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 134218 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 137324 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 137325 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96754 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 133614 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 133616 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 133625 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 133629 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 133637 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 133644 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 134179 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 134199 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 134210 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 134217 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96756 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133608 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133618 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133634 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133636 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133683 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133684 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133769 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 133770 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 134184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 134195 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 134214 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 134221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 137329 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 137331 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 137332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 137333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 137334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96759 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 121111 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 121351 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97043 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97097 AND `Item` = 121162 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97097 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97097 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97097 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97097 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 121111 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 121157 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97119 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97163 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97163 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97163 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97163 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97163 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97182 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97182 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97182 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97182 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97185 AND `Item` = 121129 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97185 AND `Item` = 121132 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97185 AND `Item` = 121347 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97185 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97185 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97185 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 121127 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 121138 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 121164 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 121368 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 140221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 141286 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97200 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97365 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97365 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97365 AND `Item` = 141286 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97365 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97365 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 121111 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 121349 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 121357 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 121359 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98919 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98973 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 98973 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 121131 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 121372 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 140222 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99033 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99188 AND `Item` = 121161 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99188 AND `Item` = 121359 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99188 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99188 AND `Item` = 141287 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99188 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99188 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99307 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99307 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99307 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99307 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);

-- creature_model_info: 31 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (30710, 64200, 64208, 64467, 65043, 65079, 65214, 65215, 65778, 65823, 66090, 66091, 66102, 66103, 66119, 66121, 66181, 66183, 66184, 66238, 66346, 66495, 66618, 66619, 66852, 67179, 67556, 70528, 70529, 887101, 887102);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (43596);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (43596);

-- creature_template: 44 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (96754, 96756, 96759, 97043, 97097, 97119, 97163, 97182, 97185, 97200, 97208, 97365, 98246, 98291, 98363, 98693, 98761, 98919, 98973, 98989, 99033, 99188, 99307, 99447, 99578, 99801, 100188, 100354, 100360, 100362, 102104, 102108, 102306, 102326, 102375, 102742, 102769, 102830, 102894, 102896, 103115, 104906, 114712, 6800001);

-- creature_template_addon: 38 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (96754, 96756, 96759, 97043, 97097, 97119, 97163, 97182, 97185, 97200, 97208, 97365, 98291, 98363, 98761, 98919, 98973, 98989, 99033, 99188, 99307, 99801, 100188, 100354, 100360, 100362, 102104, 102108, 102326, 102375, 102742, 102769, 102830, 102894, 102896, 103115, 104906, 114712);

-- creature_template_model: 47 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100188 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100354 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100362 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102104 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102108 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102306 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102326 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102375 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102742 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102830 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102894 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102896 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103115 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 104906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114712 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 6800001 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96754 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96756 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96759 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97043 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97097 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97119 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97163 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97182 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97185 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97200 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97208 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97365 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98246 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98291 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98363 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98693 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98761 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98919 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98973 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98989 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99033 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99188 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99307 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99447 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99578 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99801 AND `Idx` IN (0);

-- creature_template_movement: 8 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (96759, 97163, 98363, 99801, 100360, 100362, 102896, 104906);

-- creature_text: 51 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 102104 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 102108 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104906 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104906 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 104906 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96754 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96754 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96754 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96754 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96754 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96754 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 3 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96756 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96759 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97043 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97043 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97043 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97043 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97097 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97200 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97200 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99188 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99307 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99307 AND `GroupID` = 1 AND `ID` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_text` WHERE `CreatureID` = 99307 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99801 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99801 AND `GroupID` = 1 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1492);

-- dc_dungeon_npc_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1492 AND `quest_master_entry` IN (700100);

-- dc_dungeon_quest_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 43596 AND `dungeon_id` IN (1492);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1492);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6207);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 38 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5970901, 5970902, 5970903, 5970904, 5970905, 5970906, 5970907, 5970908, 5970909, 5970910, 5970911, 5970914, 5970915, 5970917, 5970918, 5970919, 5970920, 5970921, 5970923, 5970924, 5970925, 5970926, 5970928, 5970929, 5970931, 5970932, 5970935, 5970936, 5970937, 5970938, 5973613, 5973622, 5973626, 5973627, 5973632, 5973633, 5976338, 5976346)
    AND `id` IN (224697, 245062, 245063, 245064, 245065, 245066, 245067, 246036, 246435, 246834, 246835, 246836, 246837, 246838, 246839, 246840, 246841, 246842, 246843, 246844, 246888, 246889, 246890, 246947, 246985, 246986, 246987, 246988, 246989, 247041, 251963, 252145, 253001, 265476, 265477, 267034);

-- gameobject_loot_template: 19 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 246036 AND `Item` IN (127932, 133608, 133618, 133634, 133636, 133769, 133770, 134184, 134195, 134214, 134221, 136696, 137329, 137331, 137332, 137333, 137334, 137848, 137899);

-- gameobject_questitem: 6 rows out, 0 rows back
DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 246036 AND `Idx` IN (0, 1, 2, 3, 4, 5);

-- gameobject_template: 35 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (224697, 245062, 245063, 245064, 245065, 245066, 245067, 246036, 246435, 246834, 246835, 246836, 246837, 246838, 246839, 246840, 246841, 246842, 246843, 246844, 246888, 246889, 246890, 246947, 246985, 246986, 246987, 246988, 246989, 247041, 251963, 253001, 265476, 265477, 267034);

-- gameobject_template_addon: 34 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (224697, 245062, 245063, 245064, 245065, 245066, 245067, 246036, 246435, 246834, 246835, 246836, 246837, 246838, 246839, 246840, 246841, 246842, 246843, 246844, 246888, 246889, 246890, 246947, 246985, 246986, 246987, 246988, 246989, 247041, 251963, 253001, 265476, 265477);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6207 AND `GhostZone` IN (7812);

-- instance_encounters: 9 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3280, 3281, 3282, 3283, 3284, 3285, 3286, 3287, 3288);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1492);

-- item_template: 6 rows out, 23 rows back
DELETE FROM `item_template` WHERE `entry` IN (124025, 127932, 133608, 133611, 133614, 133616, 133618, 133625, 133629, 133632, 133634, 133636, 133637, 133644, 133645, 133769, 133770, 133771, 136696, 137324, 137325, 137329, 137331, 137332, 137333, 137334, 137848, 137899, 140162);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(133608, 4, 1, -1, 'Mistbound Helarjar Footwraps', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133611, 4, 1, -1, 'Soul-Stitched Robes', 145270, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133614, 4, 1, -1, 'Frost-Stricken Cuffs', 145268, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133616, 4, 2, -1, 'Legwraps of Unworthy Souls', 144656, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133618, 4, 2, -1, 'Kraken Hide Helm', 144655, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133625, 4, 3, -1, 'Shoulderguards of Bane', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133629, 4, 4, -1, 'Crown of Fallen Kings', 685013, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133632, 4, 4, -1, 'Void-Touched Wristplates', 145047, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133634, 4, 0, -1, 'Grasping Tentacle Loop', 9027832, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133636, 4, 0, -1, 'Brysngamen, Torc of Helheim', 9360039, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133637, 4, 0, -1, 'Utgarde Royal Signet', 9408445, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133644, 4, 0, -1, 'Memento of Angerboda', 8339292, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133645, 4, 0, -1, 'Naglfar Fare', 8900319, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133769, 4, 3, -1, 'Tempered Seaborne Leggings', 145341, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133770, 4, 4, -1, 'Slack Tide Girdle', 145040, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133771, 4, 1, -1, 'Seacursed Wrap', 153584, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137324, 4, 2, -1, 'Bleak Underworld Treads', 144668, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137325, 4, 3, -1, 'Afterlife Manacles', 145342, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137329, 4, 0, -1, 'Figurehead of the Naglfar', 8463493, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137331, 4, 1, -1, 'Belt of Eternal Torment', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137332, 4, 2, -1, 'Mantle of the Dark Sea', 144657, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137333, 4, 3, -1, 'Seaworthy Deck Hands', 145338, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137334, 4, 4, -1, 'Salt-Laden Stompers', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1191, 1192);

-- npc_spellclick_spells: 2 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 102108 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 97043 AND `spell_id` IN (46598);

-- pickpocketing_loot_template: 249 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102104 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102375 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161, 151162, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 102896 AND `Item` IN (139781);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114712 AND `Item` IN (136551, 151147, 151150, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97043 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151160, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97097 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97182 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151146, 151147, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97185 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97200 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151160, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97365 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 98919 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99033 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99188 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99307 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151163);

-- smart_scripts: 37 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102104 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102104 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102375 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102375 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102375 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114712 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114712 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97043 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97043 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97043 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97097 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97097 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97119 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97163 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97182 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97182 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97182 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97185 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97185 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97200 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97200 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97365 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97365 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97365 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98919 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98919 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98919 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98973 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 98973 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99033 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99033 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99033 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99188 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99188 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99188 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99447 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99447 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_cone: 3 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (194099, 199061, 227234);

-- spell_dbc: 112 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (184517, 185539, 188344, 191835, 191889, 192016, 192019, 193211, 193364, 193460, 193465, 193513, 193566, 193594, 193977, 194099, 194101, 194106, 194216, 194218, 194231, 194232, 194259, 194260, 194266, 194325, 194327, 194345, 194375, 194381, 194414, 194442, 194506, 194583, 194610, 194615, 194640, 194657, 194663, 194665, 194667, 194674, 194734, 195031, 195033, 195035, 195036, 195038, 195167, 195219, 195279, 195293, 195309, 195460, 195517, 195933, 196024, 196025, 196209, 196210, 196450, 196534, 196885, 197112, 197117, 197262, 197264, 197734, 197805, 197858, 198180, 198330, 198395, 198405, 198407, 198410, 198414, 198495, 198520, 198551, 198580, 198752, 198891, 199061, 199185, 199250, 199327, 199519, 199589, 199867, 200194, 200208, 201397, 201567, 202088, 202098, 202365, 202408, 202470, 202472, 203038, 203058, 203602, 203605, 203816, 204001, 207772, 209496, 227233, 227234, 239777, 241140);

-- spell_script_names: 5 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 195031 AND `ScriptName` IN ('spell_mos_defiant_strike');
DELETE FROM `spell_script_names` WHERE `spell_id` = 197262 AND `ScriptName` IN ('spell_mos_taint_of_the_sea');
DELETE FROM `spell_script_names` WHERE `spell_id` = 198752 AND `ScriptName` IN ('spell_mos_fracture');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200208 AND `ScriptName` IN ('spell_mos_brackwater_blast');
DELETE FROM `spell_script_names` WHERE `spell_id` = 202098 AND `ScriptName` IN ('spell_mos_brackwater_barrage');

-- spell_target_position: 1 rows out, 0 rows back
DELETE FROM `spell_target_position` WHERE `ID` = 241140 AND `EffectIndex` IN (0);

-- vehicle_accessory: 3 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 5970907 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5970913 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5970928 AND `seat_id` IN (0);

-- waypoint_data: 7 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59709610 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59709730 AND `point` IN (1, 2, 3, 4);
