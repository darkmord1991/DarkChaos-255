-- Undo of step 1 of the Broken Isles port (HallsOfValor).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10820, 10821);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10820, 10821);

-- creature: 168 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5960905, 5960913, 5960920, 5960921, 5960925, 5960927, 5960929, 5960931, 5960932, 5960935, 5960938, 5960941, 5960956, 5960961, 5960963, 5960967, 5960968, 5960969, 5960970, 5960971, 5960972, 5960973, 5960974, 5960975, 5960976, 5960977, 5960978, 5960979, 5960980, 5960981, 5960982, 5960983, 5960984, 5960985, 5960986, 5960987, 5960988, 5960989, 5960990, 5960991, 5960992, 5960993, 5960994, 5960995, 5960996, 5960997, 5960998, 5960999, 5961000, 5961001, 5961002, 5961003, 5961004, 5961005, 5961006, 5961007, 5961008, 5961009, 5961010, 5961011, 5961012, 5961013, 5961014, 5961015, 5961016, 5961017, 5961018, 5961019, 5961021, 5961022, 5961023, 5961024, 5961026, 5961027, 5961028, 5961029, 5961030, 5961031, 5961032, 5961033, 5961034, 5961035, 5961036, 5961037, 5961038, 5961039, 5961040, 5961041, 5961042, 5961043, 5961044, 5961045, 5961046, 5961047, 5961048, 5961049, 5961050, 5961051, 5961052, 5961053, 5961054, 5961055, 5961056, 5961057, 5961058, 5961059, 5961060, 5961061, 5961062, 5961063, 5961064, 5961065, 5961066, 5961067, 5961068, 5961069, 5961070, 5961071, 5961072, 5961073, 5961074, 5961075, 5961076, 5961077, 5961078, 5961079, 5961080, 5961081, 5961082, 5961083, 5961084, 5961085, 5961086, 5961087, 5961088, 5961089, 5961090, 5961091, 5961092, 5961093, 5961094, 5961095, 5961096, 5961097, 5961098, 5961099, 5961100, 5961101, 5961102, 5961103, 5961104, 5961105, 5961106, 5961107, 5961108, 5961109, 5961110, 5961111, 5961112, 5963669, 5963727, 5963752, 5963753, 5963754, 5963755, 5963882, 5963883, 5963884)
    AND `id` IN (93628, 94960, 95674, 95675, 95676, 95832, 95833, 95834, 95842, 95843, 96574, 96608, 96609, 96611, 96640, 96648, 96664, 96677, 96934, 97068, 97081, 97083, 97084, 97087, 97197, 97202, 97219, 99804, 99868, 99891, 101637, 101639, 101697, 101712, 103801);

-- creature_addon: 69 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5960905, 5960913, 5960920, 5960921, 5960929, 5960932, 5960935, 5960938, 5960941, 5960956, 5960961, 5960967, 5960968, 5960969, 5960970, 5960972, 5960973, 5960974, 5960975, 5960977, 5960978, 5960979, 5960981, 5960982, 5960983, 5960984, 5960985, 5960986, 5960988, 5960990, 5960991, 5960992, 5960994, 5960996, 5960998, 5960999, 5961000, 5961001, 5961002, 5961004, 5961005, 5961006, 5961008, 5961009, 5961010, 5961011, 5961012, 5961014, 5961015, 5961018, 5961019, 5961022, 5961023, 5961024, 5961026, 5961027, 5961052, 5961053, 5961054, 5961055, 5961056, 5961057, 5961058, 5961059, 5961060, 5961061, 5961065, 5961068, 5961088);

-- creature_equip_template: 19 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 101637 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 101639 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 94960 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 94968 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95675 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95832 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95833 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95842 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95843 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96640 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96648 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96934 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97081 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97083 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97084 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97087 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97202 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 97219 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99804 AND `ID` IN (1);

-- creature_loot_template: 224 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 101637 AND `Item` = 121152 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101637 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101637 AND `Item` = 141287 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101637 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101637 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 121355 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 141286 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 141287 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101639 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 94960 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 94960 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95674 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95674 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 133617 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 133623 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 133630 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 133638 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 133641 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 134182 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 134193 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 134212 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 134222 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 136775 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95675 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121132 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121159 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121336 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121338 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121369 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 140224 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 141286 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95832 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 133613 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 133620 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 133622 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 133646 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 133679 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 134186 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 134196 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 134209 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 134219 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 136772 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95833 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121116 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121122 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121133 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121158 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 121410 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95834 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121122 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121132 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121133 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121161 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121162 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121338 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121342 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121350 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121367 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121368 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121369 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 121397 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 132207 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 140226 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95842 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95843 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95843 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121128 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121151 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121159 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121360 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 121368 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 140220 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96574 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96608 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96609 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96609 AND `Item` = 132186 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96609 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96609 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96609 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 121118 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 124119 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 132186 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96611 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 121342 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 121347 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 121394 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96640 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96648 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96648 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 121364 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96664 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 121114 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 121154 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 124118 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 132186 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96677 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 121361 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96934 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97068 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97068 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97068 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97068 AND `Item` = 132207 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97068 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97068 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97081 AND `Item` = 121122 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97081 AND `Item` = 121125 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97081 AND `Item` = 121127 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97081 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97081 AND `Item` = 121372 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97081 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97083 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97084 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97084 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97087 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97087 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97087 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97197 AND `Item` = 121160 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97197 AND `Item` = 121373 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97197 AND `Item` = 124437 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97197 AND `Item` = 141287 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97197 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97197 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97202 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97202 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97219 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 97219 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99804 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99804 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99804 AND `Item` = 132225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99804 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99804 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99828 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99828 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99828 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99828 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99828 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 133609 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 133615 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 133626 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 133633 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 133639 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 136773 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 136975 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99868 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99891 AND `Item` = 121117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99891 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99891 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99891 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99891 AND `Item` = 880245 AND `Reference` = 880245 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99891 AND `Item` = 880745 AND `Reference` = 880745 AND `GroupId` IN (0);

-- creature_model_info: 50 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (41014, 45090, 62350, 63123, 63124, 64200, 64208, 64464, 64575, 64593, 65782, 65809, 65853, 65873, 67203, 67230, 67274, 67275, 67276, 67277, 67278, 67279, 67281, 67282, 67283, 67429, 67449, 67773, 68863, 68913, 68916, 70154, 70266, 70645, 70780, 70781, 70782, 70976, 70977, 72718, 74225, 74439, 74440, 74478, 74490, 886801, 886802, 886803, 886804, 886805);

-- creature_questender: 1 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (40072);

-- creature_questitem: 57 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101637 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101639 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 103801 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95674 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95675 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95832 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95833 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95834 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95842 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95843 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96574 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96608 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96609 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96611 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96640 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96664 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96677 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97068 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97081 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97083 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97084 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97087 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 97197 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99828 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99868 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99891 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99922 AND `Idx` IN (0);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (40072);

-- creature_template: 47 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (94960, 94968, 95674, 95675, 95676, 95832, 95833, 95834, 95842, 95843, 96574, 96608, 96609, 96611, 96640, 96648, 96664, 96677, 96934, 97068, 97081, 97083, 97084, 97087, 97197, 97202, 97219, 97788, 97960, 98364, 99804, 99828, 99868, 99891, 99922, 100575, 100956, 101326, 101459, 101637, 101639, 101697, 101712, 102019, 103801, 6650001, 6650002);

-- creature_template_addon: 39 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (94960, 94968, 95674, 95675, 95676, 95832, 95833, 95834, 95842, 95843, 96574, 96608, 96609, 96611, 96640, 96648, 96664, 96677, 96934, 97068, 97081, 97083, 97084, 97087, 97197, 97202, 97219, 97788, 97960, 99804, 99828, 99868, 99891, 101459, 101637, 101639, 101697, 101712, 103801);

-- creature_template_model: 58 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100575 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100956 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101326 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101459 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101637 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101639 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101697 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101712 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102019 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103801 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 6650001 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 6650002 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 94960 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 94968 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95674 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95675 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95676 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95832 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95833 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95834 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95842 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95843 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96574 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96608 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96609 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96611 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96640 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96648 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96664 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96677 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96934 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97068 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97081 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97083 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97084 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97087 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97197 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97202 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97219 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97788 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 97960 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 98364 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99804 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99828 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99868 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99891 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99922 AND `Idx` IN (0);

-- creature_template_movement: 6 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (96648, 97068, 97788, 99891, 6650001, 6650002);

-- creature_text: 66 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 101326 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 94960 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 94960 AND `GroupID` = 1 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 94960 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 94960 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 94960 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95674 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95674 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95675 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95675 AND `GroupID` = 1 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 95675 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95675 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 95675 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 7 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95676 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95833 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95833 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 95833 AND `GroupID` = 2 AND `ID` IN (0, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 95834 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95842 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95843 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95843 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95843 AND `GroupID` = 5 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 96574 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96640 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97081 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97081 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97081 AND `GroupID` = 5 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 97083 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97083 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97083 AND `GroupID` = 5 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 97084 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97084 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97084 AND `GroupID` = 5 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 97087 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97197 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97202 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97202 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97219 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 97219 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98364 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 98364 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99868 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99868 AND `GroupID` = 1 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1477);

-- dc_dungeon_npc_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1477 AND `quest_master_entry` IN (700100);

-- dc_dungeon_quest_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 40072 AND `dungeon_id` IN (1477);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1477);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6206);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 44 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5960901, 5960902, 5960903, 5960904, 5960905, 5960906, 5960907, 5960908, 5960909, 5960910, 5960911, 5960912, 5960913, 5960914, 5960915, 5960916, 5960917, 5960918, 5960919, 5960920, 5960921, 5960922, 5960923, 5960924, 5960925, 5960926, 5960927, 5960928, 5960929, 5960930, 5960931, 5960932, 5960933, 5960934, 5960935, 5960936, 5960937, 5960938, 5960939, 5960940, 5960941, 5963614, 5963615, 5963623)
    AND `id` IN (244664, 245695, 245696, 245697, 245698, 245699, 245700, 245701, 245702, 245847, 245884, 246144, 246145, 246272, 251991, 252145, 258968);

-- gameobject_loot_template: 28 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 245847 AND `Item` IN (127933, 133610, 133631, 133647, 133765, 133767, 134180, 134192, 134207, 134217, 136776, 136777, 137607, 137857, 137911, 139280, 139281, 139282, 139283);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 258968 AND `Item` IN (133621, 133628, 133642, 133805, 134179, 134194, 134213, 134216, 136774);

-- gameobject_questender: 1 rows out, 0 rows back
DELETE FROM `gameobject_questender` WHERE `id` = 251991 AND `quest` IN (40072);

-- gameobject_questitem: 9 rows out, 0 rows back
DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 245847 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 258968 AND `Idx` IN (0, 1, 2);

-- gameobject_template: 16 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (244664, 245695, 245696, 245697, 245698, 245699, 245700, 245701, 245702, 245847, 245884, 246144, 246145, 246272, 251991, 258968);

-- gameobject_template_addon: 16 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (244664, 245695, 245696, 245697, 245698, 245699, 245700, 245701, 245702, 245847, 245884, 246144, 246145, 246272, 251991, 258968);

-- gossip_menu: 4 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 18848 AND `TextID` IN (27457);
DELETE FROM `gossip_menu` WHERE `MenuID` = 18849 AND `TextID` IN (27457);
DELETE FROM `gossip_menu` WHERE `MenuID` = 18850 AND `TextID` IN (27457);
DELETE FROM `gossip_menu` WHERE `MenuID` = 18851 AND `TextID` IN (27457);

-- gossip_menu_option: 4 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 18848 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 18849 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 18850 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 18851 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6206 AND `GhostZone` IN (7672);

-- instance_encounters: 15 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3240, 3241, 3242, 3243, 3244, 3245, 3246, 3247, 3248, 3249, 3250, 3251, 3252, 3253, 3254);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1477);

-- item_template: 14 rows out, 37 rows back
DELETE FROM `item_template` WHERE `entry` IN (127933, 129207, 129293, 129920, 131928, 132866, 133609, 133610, 133613, 133615, 133617, 133620, 133621, 133622, 133623, 133626, 133628, 133630, 133631, 133633, 133638, 133639, 133641, 133642, 133646, 133647, 133679, 133765, 133767, 133802, 133805, 134209, 134217, 135575, 136772, 136773, 136774, 136775, 136776, 136777, 136784, 136975, 137607, 137857, 137911, 139280, 139281, 139282, 139283, 139469, 139485);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(133609, 4, 1, -1, 'Silken Bloodscent Gloves', 145265, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133610, 4, 1, -1, 'Leggings of Swirling Runes', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133613, 4, 1, -1, 'Solsten''s Arcing Runecord', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133615, 4, 2, -1, 'Hide of Fenryr', 144653, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133617, 4, 2, -1, 'Cruel Vice Grips', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133620, 4, 2, -1, 'Amice of the Enlightened', 144657, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133621, 4, 2, -1, 'Adorned Guardian''s Bracers', 144658, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133622, 4, 3, -1, 'Thunderfused Val''kyr Hauberk', 145337, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133623, 4, 3, -1, 'Felstep Footguards', 145457, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133626, 4, 3, -1, 'Runebands of the Worthy', 145342, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133628, 4, 4, -1, 'Battleborne Sentinel Gauntlets', 145043, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133630, 4, 4, -1, 'Greaves of the God-King', 145045, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133631, 4, 4, -1, 'Pauldrons of the All-Father', 145046, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133633, 4, 0, -1, 'Wolfstride Pendant', 9359992, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133638, 4, 0, -1, 'Woe-Bearer''s Band', 9408447, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133639, 4, 1, -1, 'Goldscar Pelt', 149791, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133641, 4, 0, -1, 'Eye of Skovald', 8136030, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133642, 4, 0, -1, 'Horn of Valor', 8134229, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133646, 4, 0, -1, 'Mote of Sanctification', 8535593, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133647, 4, 0, -1, 'Gift of Radiance', 8612968, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133679, 4, 0, -1, 'Val''kyr Ascension Signet', 9408458, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133765, 4, 1, -1, 'Cape of Valarjar Courage', 153578, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133767, 4, 0, -1, 'Pendant of the Stormforger', 9360043, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(133805, 4, 3, -1, 'Thundercaller''s Chain', 151514, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134209, 4, 3, -1, 'Tideskorn Gauntlets', 145679, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134217, 4, 1, -1, 'Bonespeaker Gloves', 145837, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136772, 4, 4, -1, 'Valkyra Protector Greatboots', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136773, 4, 4, -1, 'Greatbelt of Alpha Dominance', 145040, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136774, 4, 1, -1, 'Cushioned Treads of Glory', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136775, 4, 1, -1, 'Infernal Mantle of Conquest', 145269, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136776, 4, 2, -1, 'Bjorn''s Hunting Strap', 150751, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136777, 4, 3, -1, 'Collar of Honorable Exultation', 145339, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(136975, 4, 0, -1, 'Hunger of the Pack', 8236305, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139280, 4, 1, -1, 'Treads of Light', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139281, 4, 2, -1, 'Glory Seeker''s Helm', 144655, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139282, 4, 3, -1, 'Solid Gold Bracelets', 144569, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(139283, 4, 4, -1, 'Wristbands of Magnificent Splendor', 145047, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1193, 1194);

-- npc_spellclick_spells: 6 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 101697 AND `spell_id` IN (197575);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 101712 AND `spell_id` IN (197577);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 97068 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 97788 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 98364 AND `spell_id` IN (193783);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 99804 AND `spell_id` IN (46598);

-- npc_text: 1 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (27457);

-- pickpocketing_loot_template: 315 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 101637 AND `Item` IN (136544, 136551, 136564, 136574, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 101639 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95832 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159, 151160, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95834 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95842 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95843 AND `Item` IN (136544, 136551, 136564, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96574 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96640 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96664 AND `Item` IN (136544, 136551, 136564, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 96934 AND `Item` IN (136544, 136564, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97081 AND `Item` IN (136544, 136551, 136564, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151162, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97083 AND `Item` IN (136544, 136551, 136564, 136574, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97084 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97087 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 97197 AND `Item` IN (136544, 136551, 136564, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151165);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99804 AND `Item` IN (136544, 136551, 136564, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158);

-- skinning_loot_template: 54 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96608 AND `Item` IN (124113, 124117, 124124, 124438, 124439, 129746, 129888, 129904);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96609 AND `Item` IN (124113, 124119, 124124, 124439, 129746, 129888);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96611 AND `Item` IN (124113, 124119, 124124, 124439, 129746, 129888, 139893);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 96677 AND `Item` IN (124113, 124118, 124124, 124438, 124439, 129746, 129888);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 97068 AND `Item` IN (124115, 124124, 124438, 124439, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99828 AND `Item` IN (124113, 124124, 124438, 129888, 139894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99868 AND `Item` IN (124113, 124117, 124124, 124438, 124439, 129746, 129864, 129904);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99891 AND `Item` IN (124115, 124124, 124438, 124439, 129746, 129862, 129894);

-- smart_scripts: 37 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100956 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100956 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100956 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101637 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101639 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101639 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95832 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95832 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95834 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95834 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95842 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95842 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96574 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96574 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96608 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96609 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96611 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96611 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96611 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96640 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96640 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96640 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96664 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96677 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96677 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96934 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 96934 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97068 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97068 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97087 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 97197 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99828 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99891 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99891 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99891 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99891 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99891 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);

-- spell_cone: 5 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (192018, 193092, 198888, 199146, 199210);

-- spell_custom_attr: 1 rows out, 0 rows back
DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (196512);

-- spell_dbc: 131 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (185425, 188347, 188404, 190225, 190434, 191284, 191401, 191450, 191475, 191851, 191899, 191924, 191929, 191976, 192008, 192018, 192048, 192067, 192132, 192133, 192147, 192158, 192163, 192206, 192288, 192563, 192565, 192569, 192961, 193092, 193214, 193233, 193234, 193235, 193659, 193660, 193668, 193686, 193704, 193765, 193769, 193781, 193783, 193826, 193827, 194112, 194754, 195160, 195942, 196194, 196496, 196497, 196512, 196543, 196801, 196828, 196838, 197556, 197558, 197575, 197577, 197961, 197963, 197964, 197965, 197966, 197967, 197996, 198058, 198059, 198072, 198077, 198078, 198088, 198263, 198595, 198599, 198605, 198745, 198750, 198888, 198892, 198895, 198899, 198903, 198931, 198934, 198944, 198962, 199033, 199034, 199050, 199090, 199146, 199151, 199184, 199186, 199210, 199247, 199248, 199341, 199361, 199590, 199591, 199592, 199593, 199652, 199674, 199726, 199741, 199745, 199747, 199772, 199787, 199805, 200020, 200561, 200611, 200682, 200901, 200922, 200969, 200988, 201215, 202160, 203800, 207708, 207753, 207766, 221872, 225330);

-- spell_script_names: 5 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 192048 AND `ScriptName` IN ('spell_hov_expel_light');
DELETE FROM `spell_script_names` WHERE `spell_id` = 192158 AND `ScriptName` IN ('spell_hov_sanctify');
DELETE FROM `spell_script_names` WHERE `spell_id` = 193827 AND `ScriptName` IN ('spell_hov_ragnarok_wave');
DELETE FROM `spell_script_names` WHERE `spell_id` = 198599 AND `ScriptName` IN ('spell_hov_thunderstrike');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200682 AND `ScriptName` IN ('spell_hov_eye_of_the_storm');

-- vehicle_accessory: 9 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960905 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960920 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960941 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960956 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960961 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960975 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5960979 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5961067 AND `seat_id` IN (0);
DELETE FROM `vehicle_accessory` WHERE `guid` = 5961102 AND `seat_id` IN (0);

-- waypoint_data: 63 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59609820 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59609910 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59610020 AND `point` IN (1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59610180 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8);
DELETE FROM `waypoint_data` WHERE `id` = 59610270 AND `point` IN (1, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 2, 20, 21, 22, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59610650 AND `point` IN (1, 10, 11, 12, 13, 14, 2, 3, 4, 5, 6, 7, 8, 9);
