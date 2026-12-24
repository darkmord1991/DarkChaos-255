-- Undo of step 1 of the Broken Isles port (SeatOfTheTriumvirate).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10940, 10941);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10940, 10941);

-- creature: 298 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6020901, 6020902, 6020905, 6020906, 6020907, 6020909, 6020910, 6020911, 6020912, 6020913, 6020915, 6020916, 6020917, 6020927, 6020928, 6020930, 6020931, 6020932, 6020933, 6020934, 6020935, 6020936, 6020937, 6020938, 6020939, 6020940, 6020942, 6020944, 6020947, 6020948, 6020949, 6020951, 6020955, 6020956, 6020957, 6020958, 6020959, 6020960, 6020961, 6020962, 6020963, 6020965, 6020968, 6020971, 6020972, 6020973, 6020974, 6020976, 6020977, 6020978, 6020979, 6020984, 6020986, 6020987, 6020988, 6020993, 6020995, 6020996, 6020999, 6021001, 6021004, 6021005, 6021031, 6021043, 6021044, 6021045, 6021046, 6021047, 6021048, 6021050, 6021052, 6021053, 6021054, 6021055, 6021057, 6021058, 6021060, 6021061, 6021062, 6021063, 6021088, 6021099, 6021102, 6021105, 6021107, 6021111, 6021112, 6021113, 6021115, 6021116, 6021117, 6021118, 6021120, 6021121, 6021123, 6021127, 6021130, 6021131, 6021138, 6021139, 6021140, 6021141, 6021142, 6021143, 6021145, 6021148, 6021151, 6021152, 6021154, 6021155, 6021156, 6021158, 6021159, 6021160, 6021163, 6021164, 6021165, 6021166, 6021170, 6021174, 6021176, 6021177, 6021178, 6021179, 6021180, 6021182, 6021183, 6021184, 6021185, 6021186, 6021188, 6021189, 6021190, 6021191, 6021192, 6021193, 6021195, 6021196, 6021197, 6021198, 6021199, 6021200, 6021201, 6021202, 6021203, 6021204, 6021206, 6021207, 6021209, 6021211, 6021212, 6021213, 6021214, 6021216, 6021219, 6021220, 6021221, 6021222, 6021224, 6021225, 6021227, 6021228, 6021229, 6021230, 6021231, 6021233, 6021234, 6021236, 6021237, 6021238, 6021240, 6021241, 6021244, 6021245, 6021246, 6021247, 6021250, 6021253, 6021255, 6021257, 6021258, 6021259, 6021260, 6021261, 6021262, 6021265, 6021267, 6021268, 6021269, 6021271, 6021272, 6021274, 6021275, 6021277, 6021278, 6021279, 6021281, 6021282, 6021283, 6021284)
    AND `id` IN (122056, 122313, 122322, 122398, 122403, 122407, 122408, 122410, 122413, 122421, 122478, 122560, 124171, 125493, 125495, 125504, 125505, 125855, 126211, 126249);
DELETE FROM `creature` WHERE `guid` IN (6021285, 6021286, 6021287, 6021288, 6021289, 6021293, 6021295, 6021296, 6021297, 6021298, 6021299, 6021302, 6021305, 6021308, 6021310, 6021312, 6021313, 6021314, 6021315, 6021316, 6021317, 6021318, 6021319, 6021320, 6021322, 6021323, 6021325, 6021326, 6021327, 6021328, 6021329, 6021331, 6021332, 6021334, 6021336, 6021337, 6021338, 6021339, 6021341, 6021342, 6021343, 6021346, 6021347, 6021348, 6021350, 6021351, 6021352, 6021353, 6021354, 6021355, 6021357, 6021358, 6021359, 6021360, 6021361, 6021362, 6021364, 6021365, 6021366, 6021370, 6021372, 6021385, 6021386, 6021388, 6021390, 6021392, 6021394, 6021396, 6021398, 6021399, 6021401, 6021402, 6021406, 6021407, 6021408, 6021409, 6021412, 6021413, 6021417, 6021422, 6021451, 6021454, 6021456, 6021461, 6021464, 6021466, 6021475, 6021526, 6021527, 6021534, 6021546, 6021548, 6021549, 6021550, 6021551, 6021558, 6021559, 6024221)
    AND `id` IN (122316, 122401, 122403, 122404, 122405, 122407, 122408, 122413, 122421, 122423, 122478, 124729, 124947, 125493, 125495, 125504, 125505, 125620, 125855, 126249);

-- creature_addon: 297 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6020901, 6020902, 6020905, 6020906, 6020907, 6020909, 6020910, 6020911, 6020912, 6020913, 6020915, 6020916, 6020917, 6020927, 6020928, 6020930, 6020931, 6020932, 6020933, 6020934, 6020935, 6020936, 6020937, 6020938, 6020939, 6020940, 6020942, 6020944, 6020947, 6020948, 6020949, 6020951, 6020955, 6020956, 6020957, 6020958, 6020959, 6020960, 6020961, 6020962, 6020963, 6020965, 6020968, 6020971, 6020972, 6020973, 6020974, 6020976, 6020977, 6020978, 6020979, 6020984, 6020986, 6020987, 6020988, 6020993, 6020995, 6020996, 6020999, 6021001, 6021004, 6021005, 6021031, 6021043, 6021044, 6021045, 6021046, 6021047, 6021048, 6021050, 6021052, 6021053, 6021054, 6021055, 6021057, 6021058, 6021060, 6021061, 6021062, 6021063, 6021088, 6021099, 6021102, 6021105, 6021107, 6021111, 6021112, 6021113, 6021115, 6021116, 6021117, 6021118, 6021120, 6021121, 6021123, 6021127, 6021130, 6021131, 6021138, 6021139, 6021140, 6021141, 6021142, 6021143, 6021145, 6021148, 6021151, 6021152, 6021154, 6021155, 6021156, 6021158, 6021159, 6021160, 6021163, 6021164, 6021165, 6021166, 6021170, 6021174, 6021176, 6021177, 6021178, 6021179, 6021180, 6021182, 6021183, 6021184, 6021185, 6021186, 6021188, 6021189, 6021190, 6021191, 6021192, 6021193, 6021195, 6021196, 6021197, 6021198, 6021199, 6021200, 6021201, 6021202, 6021203, 6021204, 6021206, 6021207, 6021209, 6021211, 6021212, 6021213, 6021214, 6021216, 6021219, 6021220, 6021221, 6021222, 6021224, 6021225, 6021227, 6021228, 6021229, 6021230, 6021231, 6021233, 6021234, 6021236, 6021237, 6021238, 6021240, 6021241, 6021244, 6021245, 6021246, 6021247, 6021250, 6021253, 6021255, 6021257, 6021258, 6021259, 6021260, 6021261, 6021262, 6021265, 6021267, 6021268, 6021269, 6021271, 6021272, 6021274, 6021275, 6021277, 6021278, 6021279, 6021281, 6021282, 6021283, 6021284);
DELETE FROM `creature_addon` WHERE `guid` IN (6021285, 6021286, 6021287, 6021288, 6021289, 6021293, 6021295, 6021296, 6021297, 6021298, 6021299, 6021302, 6021305, 6021308, 6021310, 6021312, 6021313, 6021314, 6021315, 6021316, 6021317, 6021318, 6021319, 6021320, 6021322, 6021323, 6021325, 6021326, 6021327, 6021328, 6021329, 6021331, 6021332, 6021334, 6021336, 6021337, 6021338, 6021339, 6021341, 6021342, 6021343, 6021346, 6021347, 6021348, 6021350, 6021351, 6021352, 6021353, 6021354, 6021355, 6021357, 6021358, 6021359, 6021360, 6021361, 6021362, 6021364, 6021365, 6021366, 6021370, 6021372, 6021385, 6021386, 6021388, 6021390, 6021392, 6021394, 6021396, 6021398, 6021399, 6021401, 6021402, 6021406, 6021407, 6021408, 6021409, 6021412, 6021413, 6021417, 6021422, 6021451, 6021454, 6021456, 6021461, 6021464, 6021466, 6021475, 6021526, 6021527, 6021534, 6021546, 6021548, 6021549, 6021550, 6021551, 6021558, 6021559);

-- creature_equip_template: 11 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122316 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122401 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122403 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122404 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122405 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 123187 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 123743 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125099 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125840 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125871 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125872 AND `ID` IN (1);

-- creature_loot_template: 152 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151299 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151305 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151309 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151310 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151316 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151317 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151325 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151332 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151333 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 151338 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122056 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151300 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151304 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151308 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151312 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151315 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151320 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151326 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151329 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151331 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 151336 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122313 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151303 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151307 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151314 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151318 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151321 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151323 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151327 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151330 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 151337 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122316 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122322 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122322 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122322 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122398 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122398 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122398 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122398 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122398 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122401 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122401 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122401 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122403 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122403 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122403 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122404 AND `Item` = 151146 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122404 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122404 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122404 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121334 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121335 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121337 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121339 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121340 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121343 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121344 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121348 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121353 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121354 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121357 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121358 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121359 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121362 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121363 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121364 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121365 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121366 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121369 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121371 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 121373 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 144345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 153202 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122405 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122407 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122407 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122407 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122407 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122407 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122408 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122408 AND `Item` = 132185 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122408 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122408 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122408 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122410 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122410 AND `Item` = 132230 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122410 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122410 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122410 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122413 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122413 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122413 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122421 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122421 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122421 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122423 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122423 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122423 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122478 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122478 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122478 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122478 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122478 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122560 AND `Item` = 124117 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122560 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122560 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122560 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122560 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122560 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122571 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122571 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122571 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122571 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122571 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124171 AND `Item` = 121333 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124171 AND `Item` = 121337 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124171 AND `Item` = 121370 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124171 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124171 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124171 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151090 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151301 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151302 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151311 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151313 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151319 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151322 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151324 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151328 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151339 AND `Reference` = 0 AND `GroupId` IN (1);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 151340 AND `Reference` = 0 AND `GroupId` IN (2);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124729 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124947 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124947 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124967 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124967 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124967 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125620 AND `Item` = 124124 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125620 AND `Item` = 140227 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125620 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125620 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125860 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125860 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125860 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125860 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125860 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);

-- creature_model_info: 41 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (29209, 56285, 74905, 74907, 75003, 75005, 75011, 75012, 75244, 75479, 76272, 76423, 76471, 76542, 76587, 76593, 76601, 76602, 76613, 76771, 76899, 76900, 76939, 77103, 77177, 77871, 78130, 78182, 78264, 78274, 78415, 78427, 78499, 78500, 78502, 78509, 78511, 78530, 78651, 78752, 80259);

-- creature_questender: 2 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` IN (47654, 48231);

-- creature_questitem: 8 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 122407 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 122410 AND `Idx` IN (0, 1);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 124729 AND `Idx` IN (0, 1, 2, 3);

-- creature_queststarter: 2 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` IN (47654, 48231);

-- creature_template: 60 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (122056, 122058, 122313, 122316, 122319, 122322, 122398, 122401, 122403, 122404, 122405, 122407, 122408, 122410, 122413, 122421, 122423, 122478, 122482, 122560, 122571, 122716, 122827, 122832, 123008, 123050, 123054, 123187, 123743, 123744, 123767, 124171, 124427, 124729, 124734, 124745, 124947, 124964, 124967, 125099, 125102, 125104, 125340, 125493, 125495, 125504, 125505, 125606, 125615, 125620, 125840, 125855, 125857, 125860, 125871, 125872, 125873, 125981, 126211, 126249);

-- creature_template_addon: 46 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (122056, 122058, 122313, 122316, 122319, 122322, 122398, 122401, 122403, 122404, 122405, 122407, 122408, 122410, 122413, 122421, 122423, 122478, 122482, 122560, 122571, 122832, 123008, 123187, 123743, 123744, 123767, 124171, 124729, 124734, 124947, 125099, 125102, 125104, 125340, 125493, 125495, 125504, 125505, 125855, 125857, 125860, 125871, 125872, 126211, 126249);

-- creature_template_model: 67 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122056 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122058 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122313 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122316 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122319 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122322 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122401 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122403 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122404 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122405 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122407 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122408 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122410 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122413 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122421 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122423 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122478 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122482 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122560 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122571 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122716 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122827 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122832 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123008 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123054 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123187 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123743 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123744 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123767 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124171 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124427 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124729 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124734 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124745 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124947 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124964 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124967 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125099 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125102 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125104 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125340 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125493 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125495 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125504 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125505 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125606 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125615 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125620 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125840 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125855 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125857 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125860 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125871 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125872 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125873 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125981 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126211 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126249 AND `Idx` IN (0);

-- creature_template_movement: 7 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (122410, 125493, 125495, 125504, 125505, 125855, 126211);

-- creature_text: 35 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 122056 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122056 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122056 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122056 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122313 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122313 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122313 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122313 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122316 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122316 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122316 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122316 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122316 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123187 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123187 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123743 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123743 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123743 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123767 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123767 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123767 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124745 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125099 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125099 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125620 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125620 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125620 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125840 AND `GroupID` = 0 AND `ID` IN (0);

-- dc_dungeon_mythic_profile: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_mythic_profile` WHERE `map_id` IN (1753);

-- dc_dungeon_npc_mapping: 1 rows out, 0 rows back
DELETE FROM `dc_dungeon_npc_mapping` WHERE `map_id` = 1753 AND `quest_master_entry` IN (700100);

-- dc_dungeon_quest_mapping: 2 rows out, 0 rows back
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 47654 AND `dungeon_id` IN (1753);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` = 48231 AND `dungeon_id` IN (1753);

-- dc_mplus_dungeons: 1 rows out, 0 rows back
DELETE FROM `dc_mplus_dungeons` WHERE `dungeon_id` IN (1753);

-- dungeon_access_template: 3 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6212);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 8 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6020001, 6020902, 6020903, 6020904, 6020905, 6020906, 6020907, 6020908)
    AND `id` IN (252145, 252245, 272062, 272918, 272950, 272954, 273661, 273789);

-- gameobject_loot_template: 1 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 272918 AND `Item` IN (152202);

-- gameobject_questitem: 1 rows out, 0 rows back
DELETE FROM `gameobject_questitem` WHERE `GameObjectEntry` = 272918 AND `Idx` IN (0);

-- gameobject_template: 7 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (252145, 272062, 272918, 272950, 272954, 273661, 273789);

-- gameobject_template_addon: 7 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (252145, 272062, 272918, 272950, 272954, 273661, 273789);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6212 AND `GhostZone` IN (8910);

-- instance_encounters: 12 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3480, 3481, 3482, 3483, 3484, 3485, 3486, 3487, 3488, 3489, 3490, 3491);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1753);

-- item_template: 6 rows out, 39 rows back
DELETE FROM `item_template` WHERE `entry` IN (151090, 151299, 151300, 151301, 151302, 151303, 151304, 151305, 151307, 151308, 151309, 151310, 151311, 151312, 151313, 151314, 151315, 151316, 151317, 151318, 151319, 151320, 151321, 151322, 151323, 151324, 151325, 151326, 151327, 151328, 151329, 151330, 151331, 151332, 151333, 151336, 151337, 151338, 151339, 151340, 151774, 151775, 152202, 152203, 152939);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(151299, 4, 1, -1, 'Viceroy''s Umbral Mantle', 163724, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151300, 4, 1, -1, 'Handwraps of the Ascended', 163721, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151301, 4, 1, -1, 'Slippers of Growing Despair', 163720, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151302, 4, 1, -1, 'Cord of Unraveling Reality', 163719, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151303, 4, 1, -1, 'Voidbender Robe', 163726, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151304, 4, 1, -1, 'Subjugator''s Leggings', 163723, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151305, 4, 1, -1, 'Entropic Wristwraps', 163725, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151307, 4, 0, -1, 'Void Stalker''s Contract', 8237018, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151308, 4, 0, -1, 'Eredath Seal of Nobility', 9408441, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151309, 4, 0, -1, 'Necklace of the Twisting Void', 9360014, 3, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151310, 4, 0, -1, 'Reality Breacher', 9119888, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151311, 4, 0, -1, 'Band of the Triumvirate', 9408436, 3, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151312, 4, 0, -1, 'Ampoule of Pure Void', 9379235, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151313, 4, 2, -1, 'Vest of the Void''s Embrace', 167466, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151314, 4, 2, -1, 'Shifting Stalker Hide Pants', 161772, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151315, 4, 2, -1, 'Bracers of Dark Binding', 161774, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151316, 4, 2, -1, 'Cinch of the Umbral Lasher', 161771, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151317, 4, 2, -1, 'Footpads of Seeping Dread', 161773, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151318, 4, 2, -1, 'Gloves of the Dark Shroud', 161775, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151319, 4, 2, -1, 'Twilight''s Edge Spaulders', 163850, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151320, 4, 3, -1, 'Void-Coated Stompers', 163820, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151321, 4, 3, -1, 'Darkfang Scale Wristguards', 163826, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151322, 4, 3, -1, 'Void-Touched Grips', 163822, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151323, 4, 3, -1, 'Pauldrons of the Void Hunter', 163825, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151324, 4, 3, -1, 'Helm of Shadowy Descent', 188863, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151325, 4, 3, -1, 'Void-Linked Robe', 163827, 3, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151326, 4, 3, -1, 'Waistguard of Bound Energy', 163819, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151327, 4, 4, -1, 'Girdle of the Shadowguard', 163913, 3, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151328, 4, 4, -1, 'Vambraces of Lost Hope', 163446, 3, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151329, 4, 4, -1, 'Breastplate of the Dark Touch', 167474, 3, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151330, 4, 4, -1, 'Trap Jammers', 163854, 3, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151331, 4, 4, -1, 'Pauldrons of the Broken', 163858, 3, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151332, 4, 4, -1, 'Voidclaw Gauntlets', 163856, 3, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151333, 4, 4, -1, 'Crown of the Dark Envoy', 163857, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151336, 4, 2, -1, 'Voidlashed Hood', 665329, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151337, 4, 1, -1, 'Shadow-Weaver''s Crown', 684998, 3, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151338, 4, 3, -1, 'Leggings of Shifting Darkness', 163824, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151339, 4, 4, -1, 'Legplates of Ultimate Sacrifice', 163444, 3, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151340, 4, 0, -1, 'Echo of L''ura', 9708140, 3, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1535, 1536);

-- pickpocketing_loot_template: 64 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 122403 AND `Item` IN (151153, 151154, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 122404 AND `Item` IN (136560, 136569, 151146, 151149, 151150, 151151, 151152, 151154, 151155, 151157, 151162);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 122405 AND `Item` IN (151146, 151148, 151151, 151153, 151154, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 122413 AND `Item` IN (151146, 151147, 151151, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 122421 AND `Item` IN (136560, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151154, 151155, 151156, 151157, 151775);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 122423 AND `Item` IN (136569, 151147, 151148, 151150, 151151, 151152, 151154, 151155, 151156, 151774, 151775);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 124171 AND `Item` IN (136560, 136569, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151154, 151155, 151157, 151158, 151159, 151774);

-- quest_details: 1 rows out, 0 rows back
DELETE FROM `quest_details` WHERE `ID` IN (47654);

-- quest_offer_reward: 2 rows out, 0 rows back
DELETE FROM `quest_offer_reward` WHERE `ID` IN (47654, 48231);

-- quest_request_items: 2 rows out, 0 rows back
DELETE FROM `quest_request_items` WHERE `ID` IN (47654, 48231);

-- quest_template: 2 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (47654, 48231);

-- quest_template_addon: 2 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (47654, 48231);

-- skinning_loot_template: 12 rows out, 0 rows back
DELETE FROM `skinning_loot_template` WHERE `Entry` = 122407 AND `Item` IN (124113, 124124, 124438, 124439, 129746);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 122408 AND `Item` IN (151566, 151568);
DELETE FROM `skinning_loot_template` WHERE `Entry` = 122410 AND `Item` IN (124113, 124124, 124438, 124439, 129746);

-- smart_scripts: 33 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122322 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122322 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122398 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122398 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122398 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122401 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122401 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122403 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122403 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122404 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122405 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122405 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122407 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122408 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122413 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122421 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122421 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122421 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122478 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 122560 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123050 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124947 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124947 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124967 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125620 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125620 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125620 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 12562000 AND `source_type` = 9 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125857 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125857 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125981 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125981 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125981 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);

-- spell_cone: 4 rows out, 0 rows back
DELETE FROM `spell_cone` WHERE `ID` IN (245706, 245803, 246134, 248067);

-- spell_dbc: 137 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (241896, 243890, 244061, 244087, 244433, 244579, 244588, 244599, 244602, 244603, 244618, 244621, 244653, 244731, 244732, 244750, 244751, 244770, 244789, 244906, 244916, 244924, 245029, 245164, 245177, 245178, 245187, 245236, 245241, 245242, 245244, 245289, 245393, 245396, 245522, 245584, 245585, 245601, 245647, 245648, 245649, 245650, 245651, 245655, 245656, 245706, 245722, 245727, 245735, 245736, 245742, 245746, 245748, 245753, 245774, 245775, 245778, 245780, 245802, 245803, 245903, 246026, 246134, 246135, 246136, 246258, 246312, 246324, 246326, 246677, 246688, 246697, 246900, 246913, 246922, 246943, 247038, 247145, 247157, 247180, 247207, 247245, 247246, 247795, 247816, 247831, 247835, 247840, 247870, 247878, 247915, 247930, 247948, 248055, 248067, 248128, 248129, 248130, 248133, 248144, 248184, 248227, 248228, 248232, 248239, 248249, 248460, 248733, 248736, 248804, 248829, 248831, 249009, 249057, 249058, 249082, 249133, 249298, 249306, 249335, 249336, 249952, 249955, 250027, 250188, 250193, 250318, 250639, 250640, 250641, 250643, 250644, 250654, 253834, 254020, 254727, 254732);

-- spell_script_names: 5 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 244916 AND `ScriptName` IN ('spell_sott_void_lashing');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245584 AND `ScriptName` IN ('spell_sott_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245774 AND `ScriptName` IN ('spell_sott_second_spell');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246677 AND `ScriptName` IN ('spell_sott_suppression_field');
DELETE FROM `spell_script_names` WHERE `spell_id` = 248128 AND `ScriptName` IN ('spell_sott_darkened_remnant');

-- vehicle_accessory: 4 rows out, 0 rows back
DELETE FROM `vehicle_accessory` WHERE `guid` = 6021031 AND `seat_id` IN (0, 1, 2, 3);

-- waypoint_data: 61 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 60209420 AND `point` IN (1, 2, 3, 4, 5, 6, 7);
DELETE FROM `waypoint_data` WHERE `id` = 60209470 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60211270 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60211480 AND `point` IN (1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60212670 AND `point` IN (1, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60213120 AND `point` IN (1, 10, 2, 3, 4, 5, 6, 7, 8, 9);
DELETE FROM `waypoint_data` WHERE `id` = 60214070 AND `point` IN (1, 2, 3, 4, 5, 6);
