-- Undo of step 1 of the Broken Isles port (DarkheartThicket).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10740, 10741);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10740, 10741);

-- creature: 366 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (5920901, 5920902, 5920903, 5920904, 5920905, 5920906, 5920907, 5920908, 5920909, 5920910, 5920911, 5920912, 5920913, 5920914, 5920915, 5920916, 5920917, 5920918, 5920919, 5920920, 5920921, 5920922, 5920923, 5920924, 5920925, 5920926, 5920927, 5920928, 5920929, 5920930, 5920931, 5920932, 5920933, 5920934, 5920935, 5920936, 5920937, 5920938, 5920939, 5920940, 5920941, 5920942, 5920943, 5920944, 5920945, 5920946, 5920947, 5920948, 5920949, 5920950, 5920951, 5920952, 5920953, 5920954, 5920955, 5920956, 5920957, 5920958, 5920959, 5920960, 5920961, 5920962, 5920963, 5920964, 5920965, 5920966, 5920967, 5920968, 5920969, 5920970, 5920971, 5920972, 5920973, 5920974, 5920975, 5920976, 5920977, 5920978, 5920979, 5920980, 5920981, 5920982, 5920983, 5920984, 5920985, 5920986, 5920987, 5920988, 5920989, 5920990, 5920991, 5920992, 5920993, 5920994, 5920995, 5920996, 5920997, 5920998, 5920999, 5921000, 5921001, 5921002, 5921003, 5921004, 5921005, 5921006, 5921007, 5921008, 5921009, 5921010, 5921011, 5921012, 5921013, 5921014, 5921015, 5921016, 5921017, 5921018, 5921019, 5921020, 5921021, 5921022, 5921023, 5921024, 5921025, 5921026, 5921027, 5921028, 5921029, 5921030, 5921031, 5921032, 5921033, 5921034, 5921035, 5921036, 5921037, 5921038, 5921039, 5921040, 5921041, 5921042, 5921043, 5921044, 5921045, 5921046, 5921047, 5921048, 5921049, 5921050, 5921051, 5921052, 5921053, 5921054, 5921055, 5921056, 5921057, 5921058, 5921059, 5921060, 5921061, 5921062, 5921063, 5921064, 5921065, 5921066, 5921067, 5921068, 5921069, 5921070, 5921071, 5921072, 5921073, 5921074, 5921075, 5921076, 5921077, 5921078, 5921079, 5921080, 5921081, 5921082, 5921083, 5921084, 5921085, 5921086, 5921087, 5921088, 5921089, 5921090, 5921091, 5921092, 5921093, 5921094, 5921095, 5921096, 5921097, 5921098, 5921099, 5921100)
    AND `id` IN (95766, 95769, 95771, 95772, 95779, 96512, 99200, 99358, 99359, 99360, 99365, 99366, 100400, 100404, 100526, 100527, 100529, 100531, 100533, 100539, 101641, 101679, 101991, 102851, 103344);
DELETE FROM `creature` WHERE `guid` IN (5921101, 5921102, 5921103, 5921104, 5921105, 5921106, 5921107, 5921108, 5921109, 5921110, 5921111, 5921112, 5921113, 5921114, 5921115, 5921116, 5921117, 5921118, 5921119, 5921120, 5921121, 5921122, 5921123, 5921124, 5921125, 5921126, 5921127, 5921128, 5921129, 5921130, 5921131, 5921132, 5921133, 5921134, 5921135, 5921136, 5921137, 5921138, 5921139, 5921140, 5921143, 5921146, 5921147, 5921149, 5921153, 5921154, 5921156, 5921157, 5921158, 5921160, 5921162, 5921169, 5921170, 5921177, 5921180, 5921184, 5926308, 5926345, 5926360, 5926403, 5926477, 5926521, 5926522, 5926523, 5926524, 5926525, 5926526, 5926527, 5926528, 5926530, 5926531, 5926532, 5926533, 5926534, 5926535, 5926536, 5926537, 5926538, 5926539, 5926540, 5926541, 5926542, 5926543, 5926544, 5926545, 5926546, 5926547, 5926548, 5926549, 5926550, 5926551, 5926552, 5926554, 5926555, 5926556, 5926557, 5926558, 5926559, 5926560, 5926562, 5926565, 5926566, 5926573, 5926574, 5926578, 5926579, 5926580, 5926581, 5926582, 5926589, 5926591, 5926592, 5926593, 5926595, 5926597, 5926600, 5926601, 5926605, 5926606, 5926608, 5926609, 5926611, 5926612, 5926613, 5926614, 5926616, 5926617, 5926618, 5926619, 5926620, 5926621, 5926622, 5926623, 5926624, 5926625, 5926626, 5926627, 5926628, 5926629, 5926630, 5926631, 5926632, 5926633, 5926634, 5926635, 5926636, 5926637, 5926638, 5926639, 5926640, 5926641, 5926642, 5926643, 5926644, 5926645, 5926646, 5926647, 5926648, 5926649, 5926650, 5926651, 5926652, 5926707, 5926708, 5926709, 5926710)
    AND `id` IN (99192, 99360, 99365, 99366, 100400, 100403, 100526, 100527, 100529, 100531, 100533, 100539, 101072, 107638, 111042);

-- creature_addon: 193 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (5920902, 5920903, 5920904, 5920905, 5920906, 5920907, 5920908, 5920909, 5920910, 5920911, 5920912, 5920914, 5920915, 5920916, 5920917, 5920918, 5920919, 5920921, 5920922, 5920923, 5920925, 5920926, 5920927, 5920928, 5920929, 5920930, 5920931, 5920932, 5920933, 5920934, 5920936, 5920937, 5920938, 5920939, 5920940, 5920941, 5920943, 5920944, 5920945, 5920946, 5920947, 5920949, 5920950, 5920951, 5920952, 5920953, 5920954, 5920955, 5920956, 5920960, 5920961, 5920962, 5920963, 5920964, 5920965, 5920966, 5920967, 5920969, 5920970, 5920971, 5920973, 5920974, 5920975, 5920976, 5920979, 5920980, 5920981, 5920982, 5920983, 5920984, 5920987, 5920988, 5920989, 5920990, 5920991, 5920994, 5920995, 5920997, 5920998, 5920999, 5921000, 5921001, 5921003, 5921004, 5921005, 5921007, 5921008, 5921009, 5921010, 5921012, 5921015, 5921016, 5921017, 5921018, 5921019, 5921020, 5921021, 5921033, 5921034, 5921035, 5921036, 5921037, 5921038, 5921039, 5921040, 5921041, 5921042, 5921043, 5921044, 5921045, 5921046, 5921047, 5921048, 5921049, 5921050, 5921051, 5921052, 5921053, 5921054, 5921055, 5921056, 5921058, 5921059, 5921060, 5921061, 5921063, 5921064, 5921065, 5921067, 5921070, 5921072, 5921074, 5921078, 5921080, 5921085, 5921088, 5921089, 5921091, 5921092, 5921094, 5921096, 5921098, 5921100, 5921103, 5921104, 5921105, 5921106, 5921107, 5921108, 5921109, 5921110, 5921112, 5921113, 5921114, 5921115, 5921116, 5921117, 5921118, 5921119, 5921120, 5921121, 5921122, 5921123, 5921125, 5921126, 5921127, 5921129, 5921130, 5921131, 5921132, 5921133, 5921134, 5921135, 5921136, 5921137, 5921138, 5921139, 5921140, 5921146, 5921147, 5921149, 5921153, 5921154, 5921156, 5921157, 5921158, 5921160, 5921162, 5921169, 5921170, 5921177, 5921180, 5921184);

-- creature_equip_template: 10 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100400 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100403 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 100539 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 101679 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 102277 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 107638 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 95771 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 96512 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99358 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 99366 AND `ID` IN (1);

-- creature_loot_template: 263 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100526 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 121168 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 121170 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100527 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100529 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100529 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100529 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100529 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100529 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100529 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 121193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 121208 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 121215 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100531 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 121212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 140225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100532 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100539 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100539 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100539 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100539 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100539 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 100539 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 127037 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101641 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121168 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121170 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121171 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121177 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121184 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121332 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121365 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 121411 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 141291 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101679 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 121171 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 121183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 141291 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 101991 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 121280 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 121299 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 121319 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 121325 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 134452 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 134500 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 134531 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 137304 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 137305 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 137306 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 103344 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 121212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 137311 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 113398 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 124115 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95766 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 121185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 121192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 121386 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 132225 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 141291 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95769 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121167 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121179 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121208 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121341 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121346 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121352 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 121371 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 124118 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 132193 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 141290 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95771 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 124113 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 124120 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 127037 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95772 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 121182 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 124118 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 124121 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 132192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 95779 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 134423 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 134429 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 134487 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 134520 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 137300 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 137301 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 139058 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 139071 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 139077 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 139086 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 96512 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 121276 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 121293 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 121316 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 121326 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 128595 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 134405 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 134448 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 134462 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 134504 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 134537 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137314 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137315 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137319 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137320 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137321 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137322 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137853 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 137876 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99192 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 134461 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 134464 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 137309 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 137310 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 137311 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 137312 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 139056 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 139070 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 139082 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 139089 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99200 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 121171 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 121356 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 121372 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 121373 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99358 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 121183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 121207 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99359 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99360 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99360 AND `Item` = 132219 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99360 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99360 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99360 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 140224 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99365 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 121189 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 121192 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 138817 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 880235 AND `Reference` = 880235 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 99366 AND `Item` = 880735 AND `Reference` = 880735 AND `GroupId` IN (0);

-- creature_model_info: 45 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (47926, 60365, 61828, 63668, 64385, 64486, 64535, 64536, 64539, 64540, 64541, 66073, 66131, 66633, 66636, 66637, 66638, 66639, 66738, 66739, 66740, 67054, 67272, 67273, 67296, 67297, 67790, 67817, 67818, 68127, 69455, 69687, 69688, 69689, 69815, 69818, 69819, 69820, 69907, 69908, 71636, 71675, 71688, 71689, 885601);

-- creature_questitem: 37 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 100526 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 101641 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 103344 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95766 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95769 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95772 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 95779 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 96512 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99192 AND `Idx` IN (0, 1, 2, 3, 4, 5);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99200 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 99360 AND `Idx` IN (0, 1);

-- creature_template: 47 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (95766, 95769, 95771, 95772, 95779, 96512, 99192, 99200, 99358, 99359, 99360, 99365, 99366, 100400, 100403, 100404, 100526, 100527, 100528, 100529, 100531, 100532, 100533, 100539, 100652, 100739, 100763, 100960, 100991, 101072, 101074, 101329, 101641, 101642, 101679, 101739, 101756, 101958, 101991, 102277, 102851, 102962, 103344, 107288, 107638, 111042, 113398);

-- creature_template_addon: 33 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (95766, 95769, 95771, 95772, 95779, 96512, 99192, 99200, 99358, 99359, 99360, 99365, 99366, 100400, 100403, 100404, 100526, 100527, 100529, 100531, 100533, 100539, 100652, 101072, 101329, 101641, 101642, 101679, 101991, 102851, 103344, 107638, 111042);

-- creature_template_model: 66 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100400 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100403 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100404 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100526 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100527 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100528 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100529 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100531 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100533 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100539 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100652 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100763 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100960 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 100991 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101072 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101074 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101329 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101641 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101642 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101679 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101756 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101958 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 101991 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102277 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102851 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 102962 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 103344 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107288 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 107638 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 111042 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 113398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95766 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95769 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95771 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95772 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 95779 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 96512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99200 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99358 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99359 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99365 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 99366 AND `Idx` IN (0);

-- creature_template_movement: 3 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (95769, 101072, 111042);

-- creature_text: 26 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 100403 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 100652 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103344 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103344 AND `GroupID` = 1 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 103344 AND `GroupID` = 2 AND `ID` IN (0, 1, 2, 3);
DELETE FROM `creature_text` WHERE `CreatureID` = 103344 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103344 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 103344 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 107638 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 95779 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 96512 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99192 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99192 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 99200 AND `GroupID` = 0 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1466);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1466);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6202);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 21 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (5920901, 5920902, 5920903, 5920904, 5920905, 5920906, 5920907, 5920908, 5920909, 5920910, 5920911, 5920912, 5920913, 5920914, 5920915, 5920916, 5920917, 5920918, 5920919, 5920920, 5920921)
    AND `id` IN (252248, 254849, 254850, 254851, 254855, 254984, 254985, 254986, 254987, 254988, 254989, 254990, 254991, 254992, 254993, 254994, 254995, 254996, 254997, 254998, 254999);

-- gameobject_template: 20 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (254849, 254850, 254851, 254855, 254984, 254985, 254986, 254987, 254988, 254989, 254990, 254991, 254992, 254993, 254994, 254995, 254996, 254997, 254998, 254999);

-- gameobject_template_addon: 20 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (254849, 254850, 254851, 254855, 254984, 254985, 254986, 254987, 254988, 254989, 254990, 254991, 254992, 254993, 254994, 254995, 254996, 254997, 254998, 254999);

-- gossip_menu: 1 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 20530 AND `TextID` IN (30737);

-- gossip_menu_option: 1 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20530 AND `OptionID` IN (0);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6202 AND `GhostZone` IN (7673);

-- instance_encounters: 12 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3080, 3081, 3082, 3083, 3084, 3085, 3086, 3087, 3088, 3089, 3090, 3091);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1466);

-- item_template: 4 rows out, 33 rows back
DELETE FROM `item_template` WHERE `entry` IN (121179, 121184, 121316, 121325, 134405, 134423, 134429, 134448, 134452, 134461, 134462, 134464, 134487, 134500, 134504, 134520, 134531, 134537, 136578, 137211, 137300, 137301, 137304, 137305, 137306, 137309, 137310, 137311, 137312, 137314, 137315, 137319, 137320, 137321, 137322, 138270, 140313);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(121179, 4, 0, -1, 'Mark of Malorne', 9394966, 2, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 2, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(121184, 4, 2, -1, 'Smolderhide Britches', 143740, 2, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(121316, 4, 3, -1, 'Vilescale Bracers', 145683, 2, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(121325, 4, 1, -1, 'Terrorweave Gloves', 145837, 2, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134405, 4, 1, -1, 'Cloak of Fading Echoes', 153575, 3, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134423, 4, 1, -1, 'Poisonroot Belt', 145262, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134429, 4, 2, -1, 'Grove Darkener''s Treads', 144668, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134448, 4, 2, -1, 'Ashen Satyr Leggings', 144656, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134452, 4, 2, -1, 'Epaulets of Desiccated Foliage', 144657, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134461, 4, 2, -1, 'Thermal Bindings', 144658, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134462, 4, 3, -1, 'Dream Bolstered Chestguard', 145337, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134464, 4, 3, -1, 'Whelp Handler''s Lined Boots', 145457, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134487, 4, 0, -1, 'Arch-Druid''s Tainted Seal', 9408435, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134500, 4, 4, -1, 'Breastplate of Preservation', 145042, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134504, 4, 4, -1, 'Curserunner Soulcrushers', 145041, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134520, 4, 4, -1, 'Thornscar Wristguards', 145047, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134531, 4, 0, -1, 'Band of Twisted Bark', 9408434, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(134537, 4, 0, -1, 'Signet of the Highborne Magi', 9408456, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137300, 4, 3, -1, 'Gloves of Wretched Lesions', 145338, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137301, 4, 0, -1, 'Corrupted Starlight', 9362631, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137304, 4, 1, -1, 'Oakheart''s Trunkwarmers', 145267, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137305, 4, 3, -1, 'Blighted Grasp Bracers', 145342, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137306, 4, 0, -1, 'Oakheart''s Gnarled Root', 9357816, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137309, 4, 1, -1, 'Slipstream Shoulderpads', 145269, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137310, 4, 4, -1, 'Greatbelt of Disruption', 145040, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137311, 4, 0, -1, 'Chain of the Green Flight', 9360037, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137312, 4, 0, -1, 'Nightmare Egg Shell', 8443378, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137314, 4, 1, -1, 'Wristbands of Cursed Torment', 145268, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137315, 4, 0, -1, 'Writhing Heart of Darkness', 8136150, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137319, 4, 1, -1, 'Paranoid Sprinters', 145263, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137320, 4, 2, -1, 'Gloves of Vile Defiance', 144654, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137321, 4, 3, -1, 'Burning Sky Pauldrons', 145340, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(137322, 4, 4, -1, 'Mantle of the Resolute Champion', 145046, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1201, 1202);

-- npc_spellclick_spells: 2 rows out, 0 rows back
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 101329 AND `spell_id` IN (46598);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 101641 AND `spell_id` IN (46598);

-- npc_text: 1 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (30737);

-- pickpocketing_loot_template: 152 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 100527 AND `Item` IN (136545, 136556, 136561, 136569, 136571, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151161, 151163);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 100539 AND `Item` IN (136545, 136556, 136561, 136571, 151146, 151147, 151148, 151149, 151150, 151151, 151153, 151154, 151155, 151156, 151157, 151159, 151160);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 101679 AND `Item` IN (136550, 136554, 136565, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 95771 AND `Item` IN (136550, 136554, 136565, 136569, 136573, 139781, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99358 AND `Item` IN (136550, 136554, 136565, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99359 AND `Item` IN (136550, 136554, 136565, 136573, 139781, 151115, 151146, 151147, 151148, 151149, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151160, 151164);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99365 AND `Item` IN (136545, 136556, 136561, 136569, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151159);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 99366 AND `Item` IN (136545, 136556, 136561, 136569, 151115, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151159);

-- skinning_loot_template: 39 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 100526 AND `Item` IN (124113, 124124, 124438, 124439, 129746, 129888);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 101641 AND `Item` IN (124113, 124117, 124438, 124439);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95766 AND `Item` IN (124115, 124124, 124438, 129746, 129894);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95769 AND `Item` IN (124113, 124124, 124438, 129746, 129888);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95772 AND `Item` IN (124113, 124117, 124124, 124438, 124439, 129746, 129888);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 95779 AND `Item` IN (124113, 124118, 124124, 124438, 124439, 129746, 129888, 129900);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 99200 AND `Item` IN (124115, 124438, 124439, 129746);

-- smart_scripts: 36 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100526 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100527 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100527 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100529 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100531 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100531 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100531 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100532 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100532 AND `source_type` = 0 AND `id` = 1 AND `link` IN (2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100532 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100539 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100539 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 100539 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101641 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101641 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101642 AND `source_type` = 0 AND `id` = 0 AND `link` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101642 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101679 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101679 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 101991 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 102277 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113398 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113398 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 113398 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95766 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95769 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95771 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95771 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95772 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95779 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 95779 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99358 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99358 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99365 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99366 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 99366 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);

-- spell_cone: 4 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (191326, 198376, 200589, 204667);

-- spell_dbc: 125 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (165950, 165953, 191325, 191326, 196346, 196348, 196354, 196376, 197642, 197709, 198095, 198269, 198360, 198376, 198379, 198386, 198387, 198400, 198401, 198402, 198408, 198432, 198464, 198477, 198723, 198904, 198910, 198916, 198937, 198953, 199060, 199063, 199067, 199304, 199313, 199345, 199389, 199458, 199460, 199752, 200050, 200111, 200182, 200185, 200238, 200243, 200273, 200289, 200329, 200448, 200580, 200589, 200618, 200620, 200630, 200631, 200642, 200658, 200666, 200684, 200686, 200687, 200768, 200769, 200770, 200771, 201123, 201129, 201145, 201191, 201226, 201227, 201229, 201231, 201250, 201251, 201257, 201272, 201273, 201298, 201361, 201365, 201399, 201400, 201411, 201517, 201564, 201837, 201839, 201842, 201858, 201885, 201892, 201902, 203257, 204243, 204246, 204402, 204502, 204511, 204574, 204611, 204613, 204643, 204658, 204666, 204667, 204852, 208677, 212464, 212786, 212788, 212797, 217699, 218587, 218987, 218993, 220369, 220855, 221057, 221062, 221063, 221067, 221315, 225562);

-- spell_script_names: 14 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 191325 AND `ScriptName` IN ('spell_dht_breath_of_corruption');
DELETE FROM `spell_script_names` WHERE `spell_id` = 191326 AND `ScriptName` IN ('spell_dht_breath_hit');
DELETE FROM `spell_script_names` WHERE `spell_id` = 196376 AND `ScriptName` IN ('spell_dht_grievous_tear');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200243 AND `ScriptName` IN ('spell_dht_waking_nightmare');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200289 AND `ScriptName` IN ('spell_dht_growing_paranoia');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200618 AND `ScriptName` IN ('spell_dht_frantic_leap');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200658 AND `ScriptName` IN ('spell_dht_star_shower');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200684 AND `ScriptName` IN ('spell_dht_nightmare_toxin');
DELETE FROM `spell_script_names` WHERE `spell_id` = 200769 AND `ScriptName` IN ('spell_dht_charge_line');
DELETE FROM `spell_script_names` WHERE `spell_id` = 201229 AND `ScriptName` IN ('spell_dht_charge_line');
DELETE FROM `spell_script_names` WHERE `spell_id` = 201839 AND `ScriptName` IN ('spell_dht_curse_of_isolation');
DELETE FROM `spell_script_names` WHERE `spell_id` = 204243 AND `ScriptName` IN ('spell_dht_tormenting_eye');
DELETE FROM `spell_script_names` WHERE `spell_id` = 204611 AND `ScriptName` IN ('spell_dht_crushing_grip');
DELETE FROM `spell_script_names` WHERE `spell_id` = 204658 AND `ScriptName` IN ('spell_dht_crushing_throw');

-- vehicle_accessory: 2 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 5920915 AND `seat_id` IN (0, 1);

-- waypoint_data: 40 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 59209550 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 59209750 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 59209900 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 59210800 AND `point` IN (1, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59211000 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 59211090 AND `point` IN (1, 2, 3);
DELETE FROM `waypoint_data` WHERE `id` = 59211270 AND `point` IN (1, 2, 3);
