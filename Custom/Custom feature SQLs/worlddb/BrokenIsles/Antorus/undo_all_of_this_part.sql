-- Undo of step 1 of the Broken Isles port (Antorus).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (11040, 11041);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (11040, 11041);

-- conditions: 2 rows out, 0 rows back
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 122367 AND `SourceEntry` = 151742 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 7 AND `ConditionTarget` = 0 AND `ConditionValue1` = 165 AND `ConditionValue2` = 1 AND `ConditionValue3` IN (0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 122367 AND `SourceEntry` = 151745 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 7 AND `ConditionTarget` = 0 AND `ConditionValue1` = 165 AND `ConditionValue2` = 1 AND `ConditionValue3` IN (0);

-- creature: 411 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6070901, 6070902, 6070903, 6070904, 6070905, 6070906, 6070907, 6070908, 6070909, 6070910, 6070911, 6070913, 6070914, 6070916, 6070917, 6070919, 6070920, 6070921, 6070922, 6070923, 6070924, 6070926, 6070927, 6070928, 6070929, 6070932, 6070936, 6070938, 6070939, 6070944, 6070945, 6070947, 6070949, 6070952, 6070953, 6070954, 6070955, 6070956, 6070957, 6070959, 6070960, 6070962, 6070963, 6070964, 6070965, 6070967, 6070968, 6070969, 6070970, 6071043, 6071045, 6071046, 6071050, 6071051, 6071052, 6071053, 6071054, 6071055, 6071056, 6071057, 6071058, 6071059, 6071060, 6071061, 6071062, 6071063, 6071068, 6071069, 6071071, 6071073, 6071074, 6071075, 6071077, 6071078, 6071079, 6071080, 6071081, 6071082, 6071084, 6071085, 6071086, 6071087, 6071088, 6071089, 6071090, 6071091, 6071092, 6071099, 6071100, 6071101, 6071102, 6071103, 6071104, 6071105, 6071106, 6071109, 6071110, 6071111, 6071112, 6071113, 6071114, 6071115, 6071116, 6071117, 6071121, 6071122, 6071123, 6071127, 6071128, 6071129, 6071130, 6071131, 6071132, 6071134, 6071136, 6071137, 6071138, 6071139, 6071140, 6071141, 6071142, 6071143, 6071144, 6071145, 6071146, 6071148, 6071149, 6071150, 6071151, 6071152, 6071153, 6071154, 6071155, 6071157, 6071158, 6071159, 6071160, 6071161, 6071162, 6071170, 6071171, 6071172, 6071173, 6071174, 6071175, 6071176, 6071177, 6071189, 6071190, 6071191, 6071192, 6071195, 6071196, 6071197, 6071198, 6071199, 6071201, 6071202, 6071204, 6071205, 6071206, 6071215, 6071218, 6071219, 6071220, 6071221, 6071224, 6071225, 6071228, 6071230, 6071231, 6071232, 6071236, 6071237, 6071238, 6071239, 6071241, 6071242, 6071245, 6071246, 6071247, 6071248, 6071249, 6071250, 6071251, 6071252, 6071258, 6071259, 6071261, 6071263, 6071264, 6071265, 6071266, 6071267, 6071273, 6071274, 6071275, 6071276, 6071277, 6071278)
    AND `id` IN (122450, 123402, 123476, 123477, 123478, 123480, 124777, 124778, 124782, 124785, 124797, 125476, 125478, 125480, 125481, 125512, 125682, 125683, 125689, 125691, 125720, 126575, 126764, 126767, 126776, 127233, 127753, 127856, 127963, 128289, 128589, 129617, 129876);
DELETE FROM `creature` WHERE `guid` IN (6071279, 6071280, 6071281, 6071282, 6071290, 6071291, 6071292, 6071293, 6071295, 6071296, 6071297, 6071298, 6071299, 6071300, 6071301, 6071302, 6071303, 6071304, 6071305, 6071306, 6071307, 6071308, 6071309, 6071310, 6071311, 6071312, 6071313, 6071314, 6071315, 6071316, 6071317, 6071318, 6071319, 6071320, 6071321, 6071322, 6071324, 6071325, 6071326, 6071328, 6071329, 6071337, 6071338, 6071339, 6071340, 6071343, 6071344, 6071346, 6071347, 6071349, 6071350, 6071351, 6071369, 6071370, 6071371, 6071372, 6071373, 6071375, 6071376, 6071378, 6071380, 6071381, 6071382, 6071383, 6071385, 6071387, 6071388, 6071389, 6071390, 6071391, 6071392, 6071393, 6071394, 6071395, 6071396, 6071397, 6071398, 6071399, 6071400, 6071401, 6071402, 6071403, 6071405, 6071408, 6071410, 6071414, 6071415, 6071416, 6071419, 6071420, 6071421, 6071422, 6071425, 6071427, 6071428, 6071429, 6071430, 6071431, 6071432, 6071437, 6071438, 6071439, 6071440, 6071441, 6071444, 6071445, 6071447, 6071448, 6071451, 6071453, 6071459, 6071461, 6071462, 6071463, 6071464, 6071465, 6071466, 6071467, 6071468, 6071469, 6071472, 6071476, 6071477, 6071478, 6071479, 6071481, 6071482, 6071484, 6071486, 6071487, 6071488, 6071489, 6071496, 6071500, 6071501, 6071503, 6071504, 6071505, 6071506, 6071507, 6071508, 6071509, 6071510, 6071511, 6071512, 6071513, 6071516, 6071519, 6071520, 6071521, 6071524, 6071525, 6071527, 6071528, 6071530, 6071531, 6071532, 6071533, 6071534, 6071537, 6071538, 6071539, 6071540, 6071543, 6071544, 6071545, 6071546, 6071547, 6071548, 6071549, 6071550, 6071551, 6071552, 6071556, 6071557, 6071558, 6071559, 6071564, 6071571, 6071577, 6071584, 6071590, 6071591, 6071594, 6071596, 6071598, 6071599, 6071603, 6071622, 6071625, 6071627, 6071628, 6071629, 6071630, 6071643, 6071644, 6071645, 6071651, 6071659, 6071660)
    AND `id` IN (122135, 122477, 122578, 122637, 123532, 123533, 124158, 124778, 125476, 125478, 125480, 125481, 125535, 125545, 125547, 125549, 125569, 125570, 126333, 126409, 126527, 126558, 126678, 126982, 126989, 127050, 127213, 127230, 127231, 127235, 127681, 127717, 127723, 127724, 127725, 127732, 127753, 127754, 127763, 128060, 128095, 128289, 128303, 128304, 128311, 129050, 130192);
DELETE FROM `creature` WHERE `guid` IN (6071662, 6071665, 6071666, 6071667, 6071670, 6071671, 6071676, 6071677, 6071678, 6071721, 6071722)
    AND `id` IN (121975, 122104, 122366, 122500, 123680, 124828, 128060, 128095, 128304);

-- creature_addon: 2 rows out, 0 rows back
DELETE FROM `creature_addon` WHERE `guid` IN (6071476, 6071516);

-- creature_equip_template: 120 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122578 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122718 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 122890 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 123478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 123480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 123680 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 124158 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 124777 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 124778 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 124782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 124828 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125512 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125682 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125683 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 125689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 126333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 126558 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 126764 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 126767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 127233 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 127723 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 127724 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 127725 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 127732 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 128169 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 129050 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 129617 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 129876 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1522578 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1522718 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1522890 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1523478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1523480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1523680 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1524158 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1524777 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1524778 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1524782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1524828 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1525478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1525480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1525512 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1525682 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1525683 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1525689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1526333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1526558 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1526764 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1526767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1527233 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1527723 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1527724 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1527725 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1527732 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1528169 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1529050 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1529617 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1529876 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1622578 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1622718 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1622890 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1623478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1623480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1623680 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1624158 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1624777 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1624778 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1624782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1624828 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1625478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1625480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1625512 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1625682 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1625683 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1625689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1626333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1626558 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1626764 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1626767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1627233 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1627723 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1627724 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1627725 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1627732 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1628169 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1629050 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1629617 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1629876 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1722578 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1722718 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1722890 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1723478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1723480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1723680 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1724158 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1724777 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1724778 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1724782 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1724828 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1725478 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1725480 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1725512 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1725682 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1725683 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1725689 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1726333 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1726558 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1726764 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1726767 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1727233 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1727723 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1727724 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1727725 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1727732 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1728169 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1729050 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1729617 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1729876 AND `ID` IN (1);

-- creature_loot_template: 205 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 121975 AND `Item` = 470409 AND `Reference` = 470409 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122104 AND `Item` = 470403 AND `Reference` = 470403 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122366 AND `Item` = 470407 AND `Reference` = 470407 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122367 AND `Item` = 470402 AND `Reference` = 470402 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122450 AND `Item` = 470400 AND `Reference` = 470400 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122467 AND `Item` = 470408 AND `Reference` = 470408 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122477 AND `Item` = 470401 AND `Reference` = 470401 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 122578 AND `Item` = 470406 AND `Reference` = 470406 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123402 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123402 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123402 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123402 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123402 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123402 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123476 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123476 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123476 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123476 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123476 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123477 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123477 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123477 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123477 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123477 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123477 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123478 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123480 AND `Item` = 144345 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123480 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123480 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123480 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123480 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123532 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123532 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123532 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123532 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123532 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123532 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123533 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123533 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123533 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123533 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123533 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123533 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123680 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123680 AND `Item` = 132217 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123680 AND `Item` = 132233 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123680 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123680 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 123680 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 124158 AND `Item` = 470405 AND `Reference` = 470405 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125535 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125535 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125535 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125535 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125545 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125545 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125547 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125547 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125547 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125549 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125549 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125549 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125569 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125569 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125569 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125570 AND `Item` = 140221 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125570 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125570 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125570 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 125570 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126333 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126333 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126333 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126333 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126527 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126527 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126527 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126558 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126558 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126558 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126764 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126767 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126767 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126767 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126767 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126767 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126767 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 132197 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 126776 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127050 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127050 AND `Item` = 880255 AND `Reference` = 880255 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127050 AND `Item` = 880755 AND `Reference` = 880755 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127230 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127230 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127230 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127230 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127230 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127230 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127231 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127231 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127231 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127231 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127231 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127231 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 127925 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 138991 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 140764 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127233 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127235 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127235 AND `Item` = 132216 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127235 AND `Item` = 132234 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127235 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127235 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127235 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127723 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127723 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127723 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127723 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127723 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127723 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127724 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127724 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127724 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127724 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127724 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127725 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127732 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127732 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127732 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 127732 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 132749 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128060 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 132199 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 132200 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 132204 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 132749 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 137677 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 128095 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 129050 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 129050 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 129050 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 130192 AND `Item` = 151567 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 130192 AND `Item` = 470449 AND `Reference` = 470449 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 130192 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 130192 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1521975 AND `Item` = 470409 AND `Reference` = 470409 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522104 AND `Item` = 470403 AND `Reference` = 470403 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522366 AND `Item` = 470407 AND `Reference` = 470407 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522367 AND `Item` = 470402 AND `Reference` = 470402 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522450 AND `Item` = 470400 AND `Reference` = 470400 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522467 AND `Item` = 470408 AND `Reference` = 470408 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522477 AND `Item` = 470401 AND `Reference` = 470401 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1522578 AND `Item` = 470406 AND `Reference` = 470406 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1524158 AND `Item` = 470405 AND `Reference` = 470405 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1621975 AND `Item` = 470459 AND `Reference` = 470459 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622104 AND `Item` = 470453 AND `Reference` = 470453 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622366 AND `Item` = 470457 AND `Reference` = 470457 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622367 AND `Item` = 470452 AND `Reference` = 470452 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622450 AND `Item` = 470450 AND `Reference` = 470450 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622467 AND `Item` = 470458 AND `Reference` = 470458 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622477 AND `Item` = 470451 AND `Reference` = 470451 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1622578 AND `Item` = 470456 AND `Reference` = 470456 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1624158 AND `Item` = 470455 AND `Reference` = 470455 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1721975 AND `Item` = 470459 AND `Reference` = 470459 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722104 AND `Item` = 470453 AND `Reference` = 470453 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722366 AND `Item` = 470457 AND `Reference` = 470457 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722367 AND `Item` = 470452 AND `Reference` = 470452 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722450 AND `Item` = 470450 AND `Reference` = 470450 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722467 AND `Item` = 470458 AND `Reference` = 470458 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722477 AND `Item` = 470451 AND `Reference` = 470451 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1722578 AND `Item` = 470456 AND `Reference` = 470456 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1724158 AND `Item` = 470455 AND `Reference` = 470455 AND `GroupId` IN (0);

-- creature_model_info: 128 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (51658, 54860, 56044, 58329, 59158, 59954, 62227, 62543, 62544, 62701, 63101, 63463, 64754, 64755, 65202, 65203, 65204, 65834, 65891, 65922, 66003, 67127, 69978, 70159, 70434, 70435, 71764, 72896, 73021, 74146, 74446, 74870, 74928, 75582, 75780, 75811, 76255, 76264, 76272, 76327, 76534, 76570, 76917, 76918, 76919, 76921, 76922, 76938, 76990, 77004, 77007, 77019, 77029, 77105, 77124, 77134, 77142, 77147, 77161, 77168, 77295, 77296, 77299, 77321, 77324, 77357, 77358, 77538, 77571, 77653, 77748, 77796, 78031, 78194, 78207, 78229, 78333, 78486, 78488, 78489, 78490, 78491, 78492, 78493, 78505, 78506, 78507, 78648, 78705, 78709, 78814, 78817, 79045, 79293, 79294, 79556, 79579, 79610, 79723, 79794, 79842, 79846, 79852, 79936, 79937, 79938, 79939, 79940, 79941, 79942, 79943, 79944, 79945, 79992, 79994, 80581, 81040, 81054, 81327, 82242, 890101, 890102, 890103, 890104, 890105, 890106, 890107, 890108);

-- creature_template: 494 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (121975, 121985, 122104, 122135, 122211, 122212, 122213, 122333, 122366, 122367, 122369, 122450, 122467, 122468, 122469, 122477, 122494, 122500, 122532, 122533, 122543, 122554, 122555, 122558, 122559, 122578, 122585, 122637, 122643, 122718, 122739, 122761, 122773, 122778, 122783, 122867, 122890, 122897, 122992, 123013, 123020, 123191, 123223, 123398, 123402, 123451, 123452, 123476, 123477, 123478, 123480, 123503, 123532, 123533, 123680, 123702, 123726, 123760, 123906, 123921, 123929, 124158, 124164, 124166, 124207, 124227, 124288, 124298, 124424, 124445, 124550, 124704, 124777, 124778, 124782, 124785, 124797, 124828, 124889, 124962, 125319, 125476, 125478, 125480, 125481, 125512, 125535, 125545, 125547, 125549, 125569, 125570, 125682, 125683, 125689, 125691, 125720, 125837, 125885, 125886, 125893, 126266, 126267, 126268, 126333, 126409, 126527, 126558, 126575, 126678, 126764, 126767, 126776, 126982, 126989, 127050, 127192, 127213, 127230, 127231, 127233, 127235, 127681, 127717, 127723, 127724, 127725, 127732, 127753, 127754, 127763, 127809, 127856, 127963, 128060, 128095, 128169, 128289, 128303, 128304, 128311, 128589, 129050, 129386, 129617, 129635, 129722, 129876, 130192, 1521975, 1521985, 1522104, 1522135, 1522211, 1522212, 1522213, 1522333, 1522366, 1522367, 1522369, 1522450, 1522467, 1522468, 1522469, 1522477, 1522500, 1522532, 1522554, 1522578, 1522718, 1522773, 1522778, 1522783, 1522867, 1522890, 1522897, 1522992, 1523013, 1523020, 1523191, 1523223, 1523398, 1523402, 1523451, 1523452, 1523476, 1523477, 1523478, 1523480, 1523503, 1523532, 1523533, 1523680, 1523702, 1523726, 1523760, 1523906, 1523921, 1523929, 1524158);
DELETE FROM `creature_template` WHERE `entry` IN (1524164, 1524166, 1524207, 1524227, 1524445, 1524777, 1524778, 1524782, 1524785, 1524828, 1525476, 1525478, 1525480, 1525512, 1525535, 1525545, 1525547, 1525549, 1525569, 1525570, 1525682, 1525683, 1525689, 1525691, 1525720, 1525837, 1525885, 1525886, 1525893, 1526266, 1526267, 1526268, 1526333, 1526527, 1526558, 1526575, 1526764, 1526767, 1526776, 1526982, 1527050, 1527192, 1527230, 1527231, 1527233, 1527235, 1527723, 1527724, 1527725, 1527732, 1527809, 1527856, 1527963, 1528060, 1528095, 1528169, 1528289, 1528303, 1528304, 1528589, 1529050, 1529617, 1529876, 1530192, 1621975, 1621985, 1622104, 1622135, 1622211, 1622212, 1622213, 1622333, 1622366, 1622367, 1622369, 1622450, 1622467, 1622468, 1622469, 1622477, 1622500, 1622532, 1622554, 1622578, 1622718, 1622773, 1622778, 1622783, 1622867, 1622890, 1622897, 1622992, 1623013, 1623020, 1623191, 1623223, 1623398, 1623402, 1623451, 1623452, 1623476, 1623477, 1623478, 1623480, 1623503, 1623532, 1623533, 1623680, 1623702, 1623726, 1623760, 1623906, 1623921, 1623929, 1624158, 1624164, 1624166, 1624207, 1624227, 1624445, 1624777, 1624778, 1624782, 1624785, 1624828, 1625476, 1625478, 1625480, 1625512, 1625535, 1625545, 1625547, 1625549, 1625569, 1625570, 1625682, 1625683, 1625689, 1625691, 1625720, 1625837, 1625885, 1625886, 1625893, 1626266, 1626267, 1626268, 1626333, 1626527, 1626558, 1626575, 1626764, 1626767, 1626776, 1626982, 1627050, 1627192, 1627230, 1627231, 1627233, 1627235, 1627723, 1627724, 1627725, 1627732, 1627809, 1627856, 1627963, 1628060, 1628095, 1628169, 1628289, 1628303, 1628304, 1628589, 1629050, 1629617, 1629876, 1630192, 1721975, 1721985, 1722104, 1722135, 1722211, 1722212, 1722213, 1722333, 1722366, 1722367, 1722369, 1722450, 1722467, 1722468, 1722469, 1722477, 1722500, 1722532, 1722554, 1722578, 1722718);
DELETE FROM `creature_template` WHERE `entry` IN (1722773, 1722778, 1722783, 1722867, 1722890, 1722897, 1722992, 1723013, 1723020, 1723191, 1723223, 1723398, 1723402, 1723451, 1723452, 1723476, 1723477, 1723478, 1723480, 1723503, 1723532, 1723533, 1723680, 1723702, 1723726, 1723760, 1723906, 1723921, 1723929, 1724158, 1724164, 1724166, 1724207, 1724227, 1724445, 1724777, 1724778, 1724782, 1724785, 1724828, 1725476, 1725478, 1725480, 1725512, 1725535, 1725545, 1725547, 1725549, 1725569, 1725570, 1725682, 1725683, 1725689, 1725691, 1725720, 1725837, 1725885, 1725886, 1725893, 1726266, 1726267, 1726268, 1726333, 1726527, 1726558, 1726575, 1726764, 1726767, 1726776, 1726982, 1727050, 1727192, 1727230, 1727231, 1727233, 1727235, 1727723, 1727724, 1727725, 1727732, 1727809, 1727856, 1727963, 1728060, 1728095, 1728169, 1728289, 1728303, 1728304, 1728589, 1729050, 1729617, 1729876, 1730192);

-- creature_template_addon: 13 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (122450, 122773, 122778, 125481, 1522450, 1522773, 1522778, 1622450, 1622773, 1622778, 1722450, 1722773, 1722778);

-- creature_template_model: 642 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 121985 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122104 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122135 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122211 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122212 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122213 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122369 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122450 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122469 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122494 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122500 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122533 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122543 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122555 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122558 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122559 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122578 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122585 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122637 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122643 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122739 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122761 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122773 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122778 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122783 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122867 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122890 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122897 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 122992 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123020 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123191 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123223 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123402 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123451 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123452 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123478 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123480 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123503 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123532 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123533 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123680 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123702 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123921 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 123929 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124207 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124227 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124288 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124298 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124424 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124445 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124550 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124704 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124777 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124778 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124782 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124797 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124828 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124889 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 124962 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125319 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125478 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125480 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125481 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125535 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125547 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125549 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125570 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125837 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125885 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125886 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 125893 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126266 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126267 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126333 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126409 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126527 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126558 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126575 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126678 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126764 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126982 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 126989 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127213 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127230 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127231 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127233 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127235 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127681 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127717 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127724 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127725 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127732 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127753 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127754 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127763 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 127963 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128060 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128095 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128169 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128311 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 128589 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 129050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 129386 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 129617 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 129635 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 129722 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 129876 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 130192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1521985 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522104 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522135 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522211 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522212 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522213 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522369 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522450 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522469 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522500 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522578 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522773 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522778 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522783 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522867 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522890 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522897 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1522992 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523020 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523191 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523223 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523402 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523451 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523452 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523478 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523480 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523503 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523532 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523533 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523680 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523702 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523921 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1523929 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524207 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524227 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524445 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524777 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524778 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524782 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1524828 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525478 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525480 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525535 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525547 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525549 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525570 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525837 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525885 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525886 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1525893 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526266 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526267 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526333 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526527 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526558 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526575 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526764 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1526982 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527230 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527231 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527233 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527235 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527724 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527725 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527732 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1527963 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528060 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528095 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528169 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1528589 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1529050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1529617 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1529876 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1530192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1621985 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622104 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622135 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622211 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622212 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622213 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622369 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622450 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622469 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622500 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622578 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622773 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622778 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622783 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622867 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622890 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622897 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1622992 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623020 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623191 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623223 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623402 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623451 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623452 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623478 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623480 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623503 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623532 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623533 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623680 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623702 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623921 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1623929 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624207 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624227 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624445 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624777 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624778 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624782 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1624828 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625478 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625480 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625535 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625547 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625549 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625570 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625837 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625885 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625886 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1625893 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626266 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626267 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626333 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626527 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626558 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626575 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626764 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1626982 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627230 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627231 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627233 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627235 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627724 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627725 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627732 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1627963 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628060 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628095 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628169 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1628589 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1629050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1629617 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1629876 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1630192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721975 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1721985 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722104 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722135 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722211 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722212 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722213 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722333 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722366 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722367 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722369 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722450 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722467 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722468 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722469 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722500 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722554 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722578 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722718 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722773 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722778 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722783 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722867 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722890 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722897 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1722992 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723013 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723020 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723191 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723223 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723398 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723402 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723451 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723452 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723477 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723478 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723480 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723503 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723532 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723533 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723680 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723702 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723726 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723906 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723921 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1723929 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724158 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724164 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724166 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724207 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724227 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724445 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724777 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724778 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724782 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1724828 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725476 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725478 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725480 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725512 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725535 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725545 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725547 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725549 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725569 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725570 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725682 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725683 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725689 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725691 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725720 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725837 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725885 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725886 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1725893 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726266 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726267 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726333 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726527 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726558 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726575 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726764 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726767 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726776 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1726982 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727192 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727230 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727231 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727233 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727235 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727723 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727724 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727725 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727732 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727856 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1727963 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728060 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728095 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728169 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728289 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728303 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728304 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1728589 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1729050 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1729617 AND `Idx` IN (0, 1, 2, 3);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1729876 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1730192 AND `Idx` IN (0);

-- creature_template_movement: 3 rows out, 0 rows back
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (126989, 127213, 127763);

-- creature_text: 155 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 6 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 121975 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 10 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 2 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 5 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122104 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122135 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122211 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122211 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122212 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122212 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122213 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122213 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122333 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122366 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122366 AND `GroupID` = 1 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122366 AND `GroupID` = 2 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122366 AND `GroupID` = 3 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122366 AND `GroupID` = 4 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122367 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122369 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 1 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 2 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122450 AND `GroupID` = 8 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122467 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122468 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122468 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122469 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122477 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122477 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122500 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122532 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122554 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122554 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 1 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 2 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 7 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122578 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122739 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 122773 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123013 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123013 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123020 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 123020 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 0 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 2 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 3 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 4 AND `ID` IN (0, 1, 2);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124158 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124445 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124445 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124445 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124445 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 0 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 124828 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125480 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125480 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125885 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125885 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125885 AND `GroupID` = 2 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125885 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125885 AND `GroupID` = 4 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 125885 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 126267 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 126267 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 126268 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 126268 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 126764 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 127732 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 127732 AND `GroupID` = 3 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 128311 AND `GroupID` = 0 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 128311 AND `GroupID` = 1 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 128311 AND `GroupID` = 2 AND `ID` IN (0);

-- dc_vault_raid_item_level: 4 rows out, 0 rows back
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1712 AND `difficulty` IN (0, 1, 2, 3);

-- dungeon_access_template: 4 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300, 301);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (6161);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 53 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6020002, 6070902, 6070903, 6070904, 6070905, 6070906, 6070907, 6070908, 6070909, 6070910, 6070911, 6070912, 6070913, 6070914, 6070915, 6070916, 6070917, 6070918, 6070919, 6070920, 6070921, 6070922, 6070923, 6070924, 6070925, 6070926, 6070927, 6073608, 6073609, 6073610, 6073611, 6073612, 6073613, 6073614, 6073615, 6073616, 6073617, 6073619, 6073620, 6073621, 6073622, 6073623, 6073624, 6073625, 6073626, 6073627, 6073628, 6073630, 6073631, 6073651, 6073669, 6073670, 6073671)
    AND `id` IN (249386, 252245, 253128, 272485, 272486, 272683, 272716, 272717, 272718, 272719, 272720, 272721, 272722, 272723, 272759, 272868, 273016, 273017, 273686, 273687, 273688, 273911, 276288, 276289, 276290, 276292, 276293, 276294, 276474, 276475, 276476, 276477, 276916, 276917, 277132, 277133, 277179, 277180, 277335, 277381, 277474, 277475, 277476, 277477, 277521, 277531, 277660, 278488, 278815, 278828, 278829, 278830, 278831);

-- gameobject_loot_template: 8 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1676503 AND `Item` IN (470404);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1677355 AND `Item` IN (470410);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1776503 AND `Item` IN (470454);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1777355 AND `Item` IN (470460);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1876503 AND `Item` IN (470454);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1877355 AND `Item` IN (470460);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 276503 AND `Item` IN (470404);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 277355 AND `Item` IN (470410);

-- gameobject_template: 58 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (272485, 272486, 272683, 272716, 272717, 272718, 272719, 272720, 272721, 272722, 272723, 272759, 272868, 273016, 273017, 273686, 273687, 273688, 273911, 276288, 276289, 276290, 276292, 276293, 276294, 276474, 276475, 276476, 276477, 276503, 276916, 276917, 277132, 277133, 277179, 277180, 277335, 277355, 277381, 277474, 277475, 277476, 277477, 277521, 277531, 277660, 278488, 278815, 278828, 278829, 278830, 278831, 1676503, 1677355, 1776503, 1777355, 1876503, 1877355);

-- gameobject_template_addon: 15 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (272485, 272486, 272868, 273686, 273687, 273688, 273911, 277179, 277180, 277476, 277521, 277531, 277660, 278488, 278815);

-- gossip_menu: 8 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 21377 AND `TextID` IN (32550);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21551 AND `TextID` IN (32868);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21600 AND `TextID` IN (32868);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21675 AND `TextID` IN (33019);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21687 AND `TextID` IN (32550);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21688 AND `TextID` IN (32550);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21826 AND `TextID` IN (33356);
DELETE FROM `gossip_menu` WHERE `MenuID` = 21829 AND `TextID` IN (33359);

-- gossip_menu_option: 16 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21377 AND `OptionID` IN (0, 1, 2, 3);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21551 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21600 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21675 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21687 AND `OptionID` IN (0, 1, 2);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21688 AND `OptionID` IN (0, 1);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 21829 AND `OptionID` IN (0, 1, 2, 3);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 6161 AND `GhostZone` IN (8638);

-- instance_encounters: 44 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3680, 3681, 3682, 3683, 3684, 3685, 3686, 3687, 3688, 3689, 3690, 3691, 3692, 3693, 3694, 3695, 3696, 3697, 3698, 3699, 3700, 3701, 3702, 3703, 3704, 3705, 3706, 3707, 3708, 3709, 3710, 3711, 3712, 3713, 3714, 3715, 3716, 3717, 3718, 3719, 3720, 3721, 3722, 3723);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1712);

-- item_template: 519 rows out, 184 rows back
DELETE FROM `item_template` WHERE `entry` IN (151742, 151745, 151937, 151938, 151939, 151940, 151941, 151942, 151943, 151944, 151945, 151946, 151947, 151948, 151949, 151950, 151951, 151952, 151953, 151954, 151955, 151956, 151957, 151958, 151960, 151962, 151963, 151964, 151965, 151966, 151969, 151970, 151971, 151972, 151973, 151975, 151976, 151977, 151978, 151979, 151980, 151981, 151982, 151983, 151984, 151985, 151986, 151987, 151988, 151989, 151990, 151991, 151992, 151993, 151994, 151995, 151996, 151997, 151998, 151999, 152000, 152001, 152002, 152003, 152004, 152005, 152006, 152007, 152008, 152009, 152010, 152011, 152012, 152013, 152014, 152015, 152016, 152017, 152018, 152019, 152020, 152021, 152022, 152023, 152027, 152029, 152034, 152040, 152046, 152048, 152051, 152055, 152056, 152058, 152059, 152062, 152063, 152064, 152084, 152085, 152086, 152087, 152088, 152089, 152090, 152091, 152093, 152112, 152113, 152114, 152115, 152116, 152117, 152124, 152125, 152126, 152127, 152128, 152129, 152130, 152131, 152132, 152133, 152134, 152135, 152136, 152137, 152138, 152139, 152140, 152141, 152148, 152149, 152150, 152151, 152152, 152153, 152154, 152155, 152156, 152157, 152158, 152159, 152160, 152161, 152162, 152163, 152164, 152165, 152166, 152167, 152168, 152169, 152170, 152171, 152172, 152173, 152174, 152175, 152176, 152177, 152178, 152179, 152180, 152181, 152182, 152183, 152280, 152281, 152282, 152283, 152284, 152289, 152291, 152412, 152413, 152414, 152416, 152423, 152424, 152645, 152679, 152680, 152681, 152682, 152683, 152684, 152686, 152687, 152688, 152789, 152816, 153018, 153019, 153544, 154173, 154174, 154175, 154176, 154177);
DELETE FROM `item_template` WHERE `entry` IN (155831, 155846, 155847, 155848, 155849, 155850, 155851, 155852, 155853, 155854, 155855, 459000, 459001, 459002, 459003, 459004, 459005, 459006, 459007, 459008, 459009, 459010, 459011, 459012, 459013, 459014, 459015, 459016, 459017, 459018, 459019, 459020, 459021, 459022, 459023, 459024, 459025, 459026, 459027, 459028, 459029, 459030, 459031, 459032, 459034, 459035, 459036, 459037, 459038, 459039, 459040, 459041, 459042, 459043, 459044, 459045, 459046, 459047, 459048, 459049, 459050, 459051, 459052, 459053, 459054, 459055, 459056, 459057, 459058, 459059, 459060, 459061, 459062, 459063, 459064, 459065, 459066, 459067, 459068, 459069, 459070, 459071, 459072, 459073, 459074, 459075, 459076, 459077, 459078, 459079, 459080, 459081, 459082, 459083, 459084, 459085, 459086, 459087, 459088, 459089, 459090, 459091, 459092, 459093, 459094, 459095, 459096, 459097, 459098, 459099, 459100, 459101, 459102, 459103, 459104, 459105, 459106, 459107, 459108, 459109, 459110, 459111, 459112, 459113, 459114, 459115, 459116, 459117, 459118, 459119, 459120, 459121, 459122, 459123, 459124, 459125, 459126, 459127, 459128, 459129, 459130, 459131, 459132, 459133, 459134, 459135, 459136, 459137, 459138, 459139, 459140, 459141, 459142, 459143, 459144, 459145, 459146, 459147, 459148, 459149, 459150, 459151, 459152, 459153, 459154, 459155, 459156, 459157, 459158, 459159, 459160, 459161, 459162, 459163, 459164, 459165, 459166, 459167, 459168, 459169, 459170, 459171, 459172, 459173, 459174, 459175, 459176, 459177, 459178, 459179, 459180, 459181, 459182, 459183, 459184, 459185, 459186, 459187, 459188, 459189);
DELETE FROM `item_template` WHERE `entry` IN (459190, 459191, 459192, 459193, 459194, 459195, 459196, 459197, 459198, 459199, 459200, 459201, 459202, 459203, 459204, 459205, 459206, 459207, 459208, 459209, 459210, 459211, 459212, 459213, 459214, 459215, 459216, 459217, 459218, 459219, 459220, 459221, 459222, 459223, 459224, 459225, 459226, 459227, 459228, 459229, 459230, 459231, 459232, 459233, 459234, 459235, 459236, 459237, 459238, 459239, 459240, 459241, 459242, 459243, 459244, 459245, 459246, 459247, 459248, 459249, 459250, 459251, 459252, 459253, 459254, 459255, 459256, 459257, 459258, 459259, 459260, 459261, 459262, 459263, 459264, 459265, 459266, 459267, 459268, 459269, 459270, 459271, 459272, 459273, 459274, 459275, 459276, 459277, 459278, 459279, 459280, 459281, 459282, 459283, 459284, 459285, 459286, 459287, 459288, 459289, 459290, 459291, 459292, 459293, 459294, 459295, 459296, 459297, 459298, 459299, 459300, 459301, 459302, 459303, 459304, 459305, 459306, 459307, 459308, 459309, 459310, 459311, 459312, 459313, 459314, 459315, 459316, 459317, 459318, 459319, 459320, 459321, 459322, 459323, 459324, 459325, 459326, 459327, 459328, 459329, 459330, 459331, 459332, 459333, 459334, 459335, 459336, 459337, 459338, 459339, 459340, 459341, 459342, 459343, 459344, 459345, 459346, 459347, 459348, 459349, 459350, 459351, 459352, 459353, 459354, 459355, 459356, 459357, 459358, 459359, 459360, 459361, 459362, 459363, 459364, 459365, 459366, 459367, 459368, 459369, 459370, 459371, 459372, 459373, 459374, 459375, 459376, 459377, 459378, 459379, 459380, 459381, 459382, 459383, 459384, 459385, 459386, 459387, 459388, 459389);
DELETE FROM `item_template` WHERE `entry` IN (459390, 459391, 459392, 459393, 459394, 459395, 459396, 459397, 459398, 459399, 459400, 459401, 459402, 459403, 459404, 459405, 459406, 459407, 459408, 459409, 459410, 459411, 459412, 459413, 459414, 459415, 459416, 459417, 459418, 459419, 459420, 459421, 459422, 459423, 459424, 459425, 459426, 459427, 459428, 459429, 459430, 459431, 459432, 459433, 459434, 459435, 459436, 459437, 459438, 459439, 459440, 459441, 459442, 459443, 459444, 459445, 459446, 459447, 459449, 459450, 459451, 459452, 459453, 459454, 459455, 459456, 459457, 459458, 459459, 459460, 459461, 459462, 459463, 459464, 459465, 459466, 459467, 459468, 459469, 459470, 459471, 459472, 459473, 459474, 459475, 459476, 459477, 459478, 459479, 459480, 459481, 459482, 459483, 459484, 459485, 459486, 459487, 459488, 459489, 459490, 459491, 459492, 459493);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(151937, 4, 1, -1, 'Cloak of the Burning Vanguard', 164811, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151938, 4, 1, -1, 'Drape of the Spirited Hunt', 164813, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151939, 4, 1, -1, 'Whisperstep Runners', 162009, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151940, 4, 1, -1, 'Sandals of the Reborn Colossus', 162725, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151941, 4, 1, -1, 'Aranasi Shadow-Weaver''s Gloves', 162010, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151942, 4, 1, -1, 'Cord of Surging Hysteria', 708918, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151943, 4, 1, -1, 'Crown of Relentless Annihilation', 162752, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151944, 4, 1, -1, 'Soulhunter''s Cowl', 162598, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151945, 4, 1, -1, 'Lady Dacidion''s Silk Slippers', 162685, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151946, 4, 1, -1, 'Fervent Twilight Legwraps', 162753, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151947, 4, 1, -1, 'Vestments of Enflamed Blight', 162730, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151948, 4, 1, -1, 'Magma-Spattered Smock', 162602, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151949, 4, 1, -1, 'Soul-Siphon Mantle', 162600, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151950, 4, 1, -1, 'Fallen Avenger''s Amice', 162729, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151951, 4, 1, -1, 'Enhanced Worldscorcher Cinch', 162008, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151952, 4, 1, -1, 'Cord of Blossoming Petals', 162724, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151953, 4, 1, -1, 'Man''ari Pyromancer Cuffs', 162015, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151954, 4, 1, -1, 'Blood-Drenched Bindings', 162601, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151955, 4, 0, -1, 'Acrid Catalyst Injector', 9362636, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151956, 4, 0, -1, 'Garothi Feedback Conduit', 8133864, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151957, 4, 0, -1, 'Ishkar''s Felshield Emitter', 9769069, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151958, 4, 0, -1, 'Tarratus Keystone', 8132780, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151960, 4, 0, -1, 'Carafe of Searing Light', 9769067, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151962, 4, 0, -1, 'Prototype Personnel Decimator', 9373903, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151963, 4, 0, -1, 'Forgefiend''s Fabricator', 9769065, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151964, 4, 0, -1, 'Seeping Scourgewing', 8132105, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151965, 4, 0, -1, 'Vulcanarcore Pendant', 9360044, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151966, 4, 0, -1, 'Riveted Choker of Delirium', 9360004, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151969, 4, 0, -1, 'Terminus Signaling Beacon', 9362633, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151970, 4, 0, -1, 'Vitality Resonator', 9362665, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151971, 4, 0, -1, 'Sheath of Asara', 8136189, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151972, 4, 0, -1, 'Sullied Seal of the Pantheon', 9391743, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151973, 4, 0, -1, 'Collar of Null-Flame', 9360016, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151975, 4, 0, -1, 'Apocalypse Drive', 8133869, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151976, 4, 0, -1, 'Riftworld Codex', 8329513, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151977, 4, 0, -1, 'Diima''s Glacial Aegis', 8537514, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151978, 4, 0, -1, 'Smoldering Titanguard', 8132360, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151979, 4, 2, -1, 'Vest of Unfathomable Anguish', 163493, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151980, 4, 2, -1, 'Harness of Oppressing Dark', 162977, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151981, 4, 2, -1, 'Life-Bearing Footpads', 162846, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151982, 4, 2, -1, 'Vest of Waning Life', 167453, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151983, 4, 2, -1, 'Vicious Flamepaws', 162976, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151984, 4, 2, -1, 'Lurid Grips of the Obscene', 162848, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151985, 4, 2, -1, 'General Erodus'' Tricorne', 164445, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151986, 4, 2, -1, 'Death-Enveloping Cincture', 163491, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151987, 4, 2, -1, 'Breach-Blocker Legguards', 162980, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151988, 4, 2, -1, 'Shoulderpads of the Demonic Blitz', 163212, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151989, 4, 2, -1, 'Spaulders of the Relentless Tracker', 162981, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151990, 4, 2, -1, 'Portal Keeper''s Cincture', 686012, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151991, 4, 2, -1, 'Belt of Fractured Sanity', 162845, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151992, 4, 2, -1, 'Fiendish Logistician''s Wristwraps', 163498, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151993, 4, 2, -1, 'Leggings of the Sable Stalkers', 164450, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151994, 4, 3, -1, 'Fleet Commander''s Hauberk', 167431, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151995, 4, 3, -1, 'Robes of the Forsaken Dreadlord', 164989, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151996, 4, 3, -1, 'Deft Soulhunter''s Sabatons', 162115, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151997, 4, 3, -1, 'Nathrezim Shade-Walkers', 163046, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151998, 4, 3, -1, 'Heedless Eradication Gauntlets', 163048, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(151999, 4, 3, -1, 'Preysnare Vicegrips', 162117, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152000, 4, 3, -1, 'Shadowfused Chain Coif', 162118, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152001, 4, 3, -1, 'Nexus Conductor''s Headgear', 162118, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152002, 4, 3, -1, 'Battalion-Shattering Leggings', 164984, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152003, 4, 3, -1, 'Legguards of Numbing Gloom', 162119, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152004, 4, 3, -1, 'Pauldrons of the Soulburner', 164748, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152005, 4, 3, -1, 'Pauldrons of Colossal Burden', 163051, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152006, 4, 3, -1, 'Depraved Tactician''s Waistguard', 163045, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152007, 4, 3, -1, 'Sash of the Gilded Rose', 162114, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152008, 4, 3, -1, 'Reality-Splitting Wristguards', 163052, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152009, 4, 4, -1, 'Doomwalker Warboots', 163416, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152010, 4, 4, -1, 'Burning Coven Sabatons', 164261, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152011, 4, 4, -1, 'Eredar Warcouncil Sabatons', 162286, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152012, 4, 4, -1, 'Molten Bite Handguards', 162288, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152013, 4, 4, -1, 'Helmet of the Hidden Sanctuary', 162186, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152014, 4, 4, -1, 'Titan-Subjugator''s Visage', 163419, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152015, 4, 4, -1, 'Greaves of Mercurial Allegiance', 163420, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152016, 4, 4, -1, 'Cosmos-Culling Legplates', 162290, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152017, 4, 4, -1, 'Soul-Tempered Chestplate', 167426, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152018, 4, 4, -1, 'Breastplate of Molten Rebirth', 167437, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152019, 4, 4, -1, 'Pauldrons of the Eternal Offensive', 162291, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152020, 4, 4, -1, 'Nathrezim Battle Girdle', 162285, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152021, 4, 4, -1, 'Flamelicked Girdle', 163797, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152022, 4, 4, -1, 'Grond-Father Girdle', 165000, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152023, 4, 4, -1, 'Vambraces of Life''s Assurance', 162292, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152062, 4, 1, -1, 'Greatcloak of the Dark Pantheon', 164817, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152063, 4, 0, -1, 'Seal of the Portalmaster', 9391741, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152064, 4, 0, -1, 'Band of the Sargerite Smith', 9391747, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152084, 4, 1, -1, 'Gloves of Abhorrent Strategies', 164177, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152085, 4, 1, -1, 'Cuffs of the Viridian Flameweavers', 162015, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152086, 4, 2, -1, 'Grips of Hungering Shadows', 163209, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152087, 4, 2, -1, 'Sinuous Kerapteron Bindings', 162982, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152088, 4, 3, -1, 'Horror Fiend-Scale Breastplate', 167431, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152089, 4, 3, -1, 'Wristguards of Ominous Forging', 163052, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152090, 4, 4, -1, 'Impenetrable Garothi Breastplate', 167444, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152091, 4, 4, -1, 'Wristguards of the Dark Keepers', 163422, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152093, 4, 0, -1, 'Gorshalach''s Legacy', 8511516, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152112, 4, 4, -1, 'Dreadwake Bonecage', 167426, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152113, 4, 1, -1, 'Dreadwake Greatcloak', 162644, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152114, 4, 4, -1, 'Dreadwake Gauntlets', 163418, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152115, 4, 4, -1, 'Dreadwake Helm', 163419, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152116, 4, 4, -1, 'Dreadwake Legplates', 163420, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152117, 4, 4, -1, 'Dreadwake Pauldrons', 163421, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152124, 4, 2, -1, 'Bearmantle Harness', 162977, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152125, 4, 1, -1, 'Bearmantle Cloak', 164099, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152126, 4, 2, -1, 'Bearmantle Paws', 162978, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152127, 4, 2, -1, 'Bearmantle Headdress', 164635, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152128, 4, 2, -1, 'Bearmantle Legguards', 162980, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152129, 4, 2, -1, 'Bearmantle Shoulders', 162981, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152130, 4, 3, -1, 'Serpentstalker Tunic', 167431, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152131, 4, 1, -1, 'Serpentstalker Drape', 164207, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152132, 4, 3, -1, 'Serpentstalker Grips', 162117, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152133, 4, 3, -1, 'Serpentstalker Helmet', 162118, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152134, 4, 3, -1, 'Serpentstalker Legguards', 162119, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152135, 4, 3, -1, 'Serpentstalker Mantle', 164748, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152136, 4, 1, -1, 'Runebound Cape', 163566, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152137, 4, 1, -1, 'Runebound Gloves', 162010, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152138, 4, 1, -1, 'Runebound Collar', 164966, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152139, 4, 1, -1, 'Runebound Leggings', 162013, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152140, 4, 1, -1, 'Runebound Tunic', 162012, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152141, 4, 1, -1, 'Runebound Mantle', 162014, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152148, 4, 4, -1, 'Light''s Vanguard Breastplate', 167444, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152149, 4, 1, -1, 'Light''s Vanguard Greatcloak', 164428, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152150, 4, 4, -1, 'Light''s Vanguard Gauntlets', 162288, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152151, 4, 4, -1, 'Light''s Vanguard Helm', 162289, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152152, 4, 4, -1, 'Light''s Vanguard Legplates', 162290, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152153, 4, 4, -1, 'Light''s Vanguard Shoulderplates', 162291, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152154, 4, 1, -1, 'Gilded Seraph''s Drape', 163595, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152155, 4, 1, -1, 'Gilded Seraph''s Handwraps', 164177, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152156, 4, 1, -1, 'Gilded Seraph''s Crown', 162752, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152157, 4, 1, -1, 'Gilded Seraph''s Leggings', 162753, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152158, 4, 1, -1, 'Gilded Seraph''s Robes', 162730, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152159, 4, 1, -1, 'Gilded Seraph''s Amice', 162729, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152160, 4, 2, -1, 'Vest of the Dashing Scoundrel', 167459, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152161, 4, 1, -1, 'Cloak of the Dashing Scoundrel', 164383, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152162, 4, 2, -1, 'Gloves of the Dashing Scoundrel', 163209, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152163, 4, 2, -1, 'Cavalier Hat of the Dashing Scoundrel', 164445, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152164, 4, 2, -1, 'Pants of the Dashing Scoundrel', 164450, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152165, 4, 2, -1, 'Shoulderpads of the Dashing Scoundrel', 163212, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152166, 4, 3, -1, 'Robes of Venerated Spirits', 164989, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152167, 4, 1, -1, 'Drape of Venerated Spirits', 164246, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152168, 4, 3, -1, 'Gloves of Venerated Spirits', 163048, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152169, 4, 3, -1, 'Headdress of Venerated Spirits', 178415, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152170, 4, 3, -1, 'Leggings of Venerated Spirits', 164984, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152171, 4, 3, -1, 'Pauldrons of Venerated Spirits', 163051, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152172, 4, 1, -1, 'Grim Inquisitor''s Cloak', 163644, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152173, 4, 1, -1, 'Grim Inquisitor''s Gloves', 162597, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152174, 4, 1, -1, 'Grim Inquisitor''s Death Mask', 162598, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152175, 4, 1, -1, 'Grim Inquisitor''s Leggings', 162599, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152176, 4, 1, -1, 'Grim Inquisitor''s Robes', 162602, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152177, 4, 1, -1, 'Grim Inquisitor''s Shoulderguards', 162600, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152178, 4, 4, -1, 'Juggernaut Breastplate', 167437, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152179, 4, 1, -1, 'Juggernaut Cloak', 164340, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152180, 4, 4, -1, 'Juggernaut Gauntlets', 162185, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152181, 4, 4, -1, 'Juggernaut Helm', 162186, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152182, 4, 4, -1, 'Juggernaut Legplates', 162187, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152183, 4, 4, -1, 'Juggernaut Pauldrons', 164655, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152280, 4, 3, -1, 'Scalding Shatterguards', 162121, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152281, 4, 4, -1, 'Varimathras'' Shattered Manacles', 162189, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152282, 4, 2, -1, 'Caustic Titanspite Legguards', 163496, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152283, 4, 0, -1, 'Chain of the Unmaker', 9360059, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152284, 4, 0, -1, 'Zealous Tormentor''s Ring', 9391723, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152289, 4, 0, -1, 'Highfather''s Machination', 8136011, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152412, 4, 2, -1, 'Depraved Machinist''s Footpads', 163492, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152413, 4, 2, -1, 'Felflame Inferno Shoulderpads', 162938, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152414, 4, 2, -1, 'Bracers of Wanton Morality', 163213, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152416, 4, 4, -1, 'Shoulderguards of Indomitable Purpose', 164655, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152423, 4, 3, -1, 'Helm of the Awakened Soul', 178415, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152424, 4, 1, -1, 'Legwraps of the Seasoned Exterminator', 162599, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152645, 4, 0, -1, 'Eye of Shatug', 8463857, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152679, 4, 1, -1, 'Gambeson of Sargeras'' Corruption', 162012, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152680, 4, 1, -1, 'Handwraps of Inevitable Doom', 162597, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152681, 4, 2, -1, 'Headdress of Living Brambles', 164635, 4, 0, 0, 1, 0, 0, 1, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152682, 4, 3, -1, 'Greaves of the Felblade Defenders', 162119, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152683, 4, 3, -1, 'World-Ravager Waistguard', 163045, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152684, 4, 3, -1, 'Greatboots of the Searing Tempest', 163046, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152686, 4, 4, -1, 'Nascent Deathbringer''s Clutches', 163418, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152687, 4, 4, -1, 'Imonar''s Demi-Gauntlets', 162185, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(152688, 4, 0, -1, 'Loop of the Life-Binder', 9391762, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(153018, 4, 1, -1, 'Corrupted Mantle of the Felseekers', 162014, 4, 0, 0, 1, 0, 0, 3, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(153019, 4, 4, -1, 'Hulking Demolisher Legplates', 162187, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(153544, 4, 0, -1, 'Eye of F''harg', 8463855, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(154173, 4, 0, -1, 'Aggramar''s Conviction', 9729935, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(154174, 4, 0, -1, 'Golganneth''s Vitality', 9729934, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(154175, 4, 0, -1, 'Eonar''s Compassion', 9729933, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(154176, 4, 0, -1, 'Khaz''goroth''s Courage', 9729936, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(154177, 4, 0, -1, 'Norgannon''s Prowess', 9729932, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1640, 1641);

-- npc_text: 5 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (32550, 32868, 33019, 33356, 33359);

-- reference_loot_template: 655 rows out, 0 rows back
DELETE FROM `reference_loot_template` WHERE `Entry` = 470400 AND `Item` IN (151937, 151943, 151951, 151956, 151962, 151987, 151988, 151998, 152002, 152009, 152017, 459000, 459001, 459009, 459012, 459015, 459018, 459021, 459024, 459027, 459029);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470401 AND `Item` IN (151947, 151949, 151973, 151980, 151983, 152000, 152004, 152012, 152021, 152645, 153544, 459035, 459038, 459041, 459044, 459047, 459050, 459054, 459057, 459059);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470402 AND `Item` IN (151953, 151957, 151969, 151985, 151992, 151994, 152006, 152011, 152019, 152113, 152125, 152131, 152136, 152149, 152154, 152161, 152167, 152172, 152179, 152424, 459064, 459067, 459070, 459073, 459076, 459079, 459082, 459083, 459087, 459088, 459092, 459093, 459097, 459098, 459102, 459103, 459107, 459108, 459112, 459113, 459117, 459118, 459122, 459123, 459127, 459128, 459133, 459135);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470403 AND `Item` IN (151941, 151945, 151958, 151965, 151976, 151990, 152001, 152008, 152020, 152063, 152086, 459142, 459145, 459148, 459151, 459155, 459158, 459160);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470404 AND `Item` IN (151952, 151970, 151981, 152007, 152013, 152023, 152112, 152124, 152130, 152140, 152148, 152158, 152160, 152166, 152176, 152178, 152681, 152688, 459164, 459167, 459170, 459173, 459176, 459179, 459182, 459186, 459190, 459193, 459197, 459200, 459204, 459206);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470405 AND `Item` IN (151938, 151939, 151944, 151989, 151996, 151999, 152116, 152128, 152134, 152139, 152152, 152157, 152164, 152170, 152175, 152182, 152416, 152687, 459208, 459209, 459215, 459218, 459221, 459224, 459227, 459230, 459234, 459238, 459241, 459245, 459248, 459251, 459254, 459256);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470406 AND `Item` IN (151948, 151955, 151963, 151975, 152014, 152064, 152114, 152126, 152132, 152137, 152150, 152155, 152162, 152168, 152173, 152180, 152280, 152412, 459262, 459266, 459269, 459272, 459276, 459280, 459283, 459287, 459290, 459293, 459296, 459298);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470407 AND `Item` IN (151942, 151954, 151960, 151964, 151966, 151979, 151991, 151995, 151997, 152015, 152281, 459305, 459308, 459311, 459314, 459317, 459320, 459323, 459325);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470408 AND `Item` IN (151946, 151971, 151977, 151984, 152003, 152010, 152117, 152129, 152135, 152141, 152153, 152159, 152165, 152171, 152177, 152183, 152284, 152289, 152414, 459329, 459332, 459335, 459338, 459341, 459344, 459347, 459351, 459355, 459358, 459362, 459367, 459370, 459372);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470409 AND `Item` IN (151940, 151950, 151978, 152018, 152022, 152062, 152093, 152115, 152127, 152133, 152138, 152151, 152156, 152163, 152169, 152174, 152181, 152282, 152683, 152684, 459377, 459380, 459383, 459384, 459389, 459392, 459395, 459399, 459403, 459406, 459410, 459413, 459416, 459419, 459422, 459424);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470410 AND `Item` IN (151972, 151982, 151986, 152005, 152016, 152283, 152423, 152679, 152680, 152686, 154173, 154174, 154175, 154176, 154177, 459427, 459430, 459433, 459436, 459440, 459445, 459449, 459456, 459458, 459460, 459462);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470449 AND `Item` IN (151993, 152084, 152085, 152087, 152088, 152089, 152090, 152091, 152413, 152682, 153018, 153019, 459464, 459469, 459472, 459475, 459478, 459481, 459484, 459487, 459491);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470450 AND `Item` IN (459002, 459003, 459004, 459005, 459006, 459007, 459008, 459010, 459011, 459013, 459014, 459016, 459017, 459019, 459020, 459022, 459023, 459025, 459026, 459028, 459030);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470451 AND `Item` IN (459031, 459032, 459034, 459036, 459037, 459039, 459040, 459042, 459043, 459045, 459046, 459048, 459049, 459051, 459052, 459053, 459055, 459056, 459058, 459060);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470452 AND `Item` IN (459061, 459062, 459063, 459065, 459066, 459068, 459069, 459071, 459072, 459074, 459075, 459077, 459078, 459080, 459081, 459084, 459085, 459086, 459089, 459090, 459091, 459094, 459095, 459096, 459099, 459100, 459101, 459104, 459105, 459106, 459109, 459110, 459111, 459114, 459115, 459116, 459119, 459120, 459121, 459124, 459125, 459126, 459129, 459130, 459131, 459132, 459134, 459136);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470453 AND `Item` IN (459137, 459138, 459139, 459140, 459141, 459143, 459144, 459146, 459147, 459149, 459150, 459152, 459153, 459154, 459156, 459157, 459159, 459161);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470454 AND `Item` IN (459162, 459163, 459165, 459166, 459168, 459169, 459171, 459172, 459174, 459175, 459177, 459178, 459180, 459181, 459183, 459184, 459185, 459187, 459188, 459189, 459191, 459192, 459194, 459195, 459196, 459198, 459199, 459201, 459202, 459203, 459205, 459207);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470455 AND `Item` IN (459210, 459211, 459212, 459213, 459214, 459216, 459217, 459219, 459220, 459222, 459223, 459225, 459226, 459228, 459229, 459231, 459232, 459233, 459235, 459236, 459237, 459239, 459240, 459242, 459243, 459244, 459246, 459247, 459249, 459250, 459252, 459253, 459255, 459257);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470456 AND `Item` IN (459258, 459259, 459260, 459261, 459263, 459264, 459265, 459267, 459268, 459270, 459271, 459273, 459274, 459275, 459277, 459278, 459279, 459281, 459282, 459284, 459285, 459286, 459288, 459289, 459291, 459292, 459294, 459295, 459297, 459299);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470457 AND `Item` IN (459300, 459301, 459302, 459303, 459304, 459306, 459307, 459309, 459310, 459312, 459313, 459315, 459316, 459318, 459319, 459321, 459322, 459324, 459326);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470458 AND `Item` IN (459327, 459328, 459330, 459331, 459333, 459334, 459336, 459337, 459339, 459340, 459342, 459343, 459345, 459346, 459348, 459349, 459350, 459352, 459353, 459354, 459356, 459357, 459359, 459360, 459361, 459363, 459364, 459365, 459366, 459368, 459369, 459371, 459373);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470459 AND `Item` IN (459374, 459375, 459376, 459378, 459379, 459381, 459382, 459385, 459386, 459387, 459388, 459390, 459391, 459393, 459394, 459396, 459397, 459398, 459400, 459401, 459402, 459404, 459405, 459407, 459408, 459409, 459411, 459412, 459414, 459415, 459417, 459418, 459420, 459421, 459423, 459425);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470460 AND `Item` IN (459426, 459428, 459429, 459431, 459432, 459434, 459435, 459437, 459438, 459439, 459441, 459442, 459443, 459444, 459446, 459447, 459450, 459451, 459452, 459453, 459454, 459455, 459457, 459459, 459461, 459463);

-- smart_scripts: 48 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123476 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123477 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123478 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123480 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123532 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123532 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123533 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123680 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123680 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 123680 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124778 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 124778 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125476 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125476 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125478 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125535 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125535 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125545 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125547 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125549 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125569 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125569 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125570 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 125570 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126333 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126558 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126764 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126767 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126767 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126776 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126776 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126776 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 126982 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127230 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127231 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127235 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127723 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127723 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127724 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127725 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127725 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127732 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127732 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 127732 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 128060 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 128095 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 129050 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 130192 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);

-- spell_dbc: 600 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (232302, 240277, 240796, 243651, 243960, 243961, 243963, 243968, 243973, 243977, 243980, 243983, 243984, 243999, 244000, 244001, 244003, 244005, 244006, 244016, 244021, 244033, 244042, 244056, 244057, 244068, 244070, 244071, 244072, 244091, 244093, 244094, 244097, 244106, 244107, 244122, 244152, 244162, 244163, 244172, 244291, 244313, 244318, 244320, 244321, 244326, 244328, 244388, 244400, 244410, 244448, 244449, 244471, 244473, 244522, 244532, 244533, 244578, 244583, 244601, 244607, 244613, 244627, 244664, 244677, 244679, 244686, 244687, 244688, 244689, 244693, 244696, 244706, 244709, 244713, 244718, 244736, 244742, 244758, 244761, 244762, 244767, 244768, 244799, 244825, 244833, 244849, 244892, 244894, 244899, 244902, 244909, 244912, 244923, 244926, 244944, 244946, 244947, 244948, 244949, 244952, 244969, 245040, 245050, 245056, 245057, 245085, 245088, 245098, 245103, 245121, 245159, 245161, 245227, 245237, 245301, 245303, 245391, 245392, 245458, 245463, 245486, 245504, 245515, 245518, 245527, 245583, 245586, 245627, 245629, 245630, 245632, 245634, 245671, 245674, 245767, 245769, 245777, 245793, 245807, 245809, 245810, 245857, 245866, 245868, 245888, 245889, 245905, 245910, 245916, 245920, 245921, 245990, 245994, 245995, 246014, 246057, 246075, 246082, 246084, 246157, 246159, 246194, 246195, 246208, 246209, 246220, 246256, 246305, 246315, 246316, 246329, 246330, 246374, 246444, 246504, 246505, 246511, 246516, 246593, 246601, 246629, 246634, 246645, 246646, 246657, 246661, 246663, 246664, 246666, 246667, 246687, 246690, 246692, 246698, 246706, 246739, 246746, 246748, 246753);
DELETE FROM `spell_dbc` WHERE `ID` IN (246754, 246770, 246779, 246833, 246839, 246840, 246888, 246896, 246903, 246951, 246959, 247189, 247367, 247376, 247381, 247388, 247397, 247542, 247565, 247637, 247641, 247687, 247716, 247727, 247802, 247805, 247923, 247932, 247939, 247944, 247955, 247962, 248048, 248068, 248070, 248077, 248094, 248167, 248208, 248222, 248233, 248252, 248254, 248290, 248321, 248329, 248332, 248365, 248375, 248376, 248396, 248424, 248499, 248757, 248789, 248791, 248795, 248815, 248819, 248995, 249224, 249252, 249253, 249254, 249297, 249303, 249793, 249970, 250006, 250007, 250043, 250048, 250073, 250095, 250097, 250224, 250255, 250257, 250333, 250334, 250335, 250361, 250555, 250669, 250701, 250703, 250823, 250825, 251445, 251446, 251447, 251448, 251532, 251570, 251571, 251572, 251611, 251612, 251626, 251636, 251779, 251800, 251801, 251815, 252136, 252280, 252516, 252606, 252614, 252616, 252621, 252623, 252634, 252637, 252641, 252707, 252729, 252740, 252742, 252743, 252760, 252797, 252861, 253020, 253021, 253037, 253038, 253039, 253040, 253061, 253088, 253290, 253300, 253438, 253520, 253538, 253569, 253588, 253599, 253650, 253690, 253697, 253729, 253901, 253903, 254022, 254122, 254176, 254244, 254269, 254363, 254383, 254384, 254403, 254429, 254509, 254512, 254574, 254747, 254760, 254769, 254771, 254900, 254919, 254926, 255029, 255199, 255200, 255232, 255472, 255478, 255496, 255594, 255618, 255641, 255646, 255648, 255805, 255935, 256338, 256356, 256389, 256396, 256457, 256542, 256544, 256891, 256894, 256899, 257197, 257214, 257215, 257262, 257296, 257298, 257299, 257306, 257313, 257484, 257485);
DELETE FROM `spell_dbc` WHERE `ID` IN (257619, 257645, 257802, 257920, 257921, 257939, 257941, 257942, 257955, 257973, 257974, 258018, 258021, 258039, 258043, 258408, 258646, 258647, 258826, 258932, 540277, 543960, 543963, 543968, 543973, 543977, 543980, 543984, 544000, 544001, 544005, 544006, 544016, 544021, 544033, 544070, 544094, 544122, 544162, 544163, 544172, 544291, 544318, 544320, 544328, 544400, 544449, 544473, 544532, 544533, 544583, 544601, 544607, 544613, 544627, 544686, 544688, 544709, 544713, 544736, 544761, 544762, 544849, 544892, 544899, 544912, 544926, 544952, 544969, 545040, 545098, 545103, 545121, 545303, 545391, 545392, 545458, 545463, 545504, 545518, 545586, 545629, 545632, 545634, 545769, 545810, 545857, 545866, 545916, 545921, 545995, 546014, 546075, 546082, 546084, 546157, 546159, 546208, 546209, 546315, 546374, 546444, 546505, 546593, 546629, 546634, 546646, 546663, 546664, 546666, 546690, 546692, 546706, 546770, 546779, 546840, 546903, 547367, 547388, 547397, 547542, 547565, 547641, 547687, 547716, 547932, 547962, 548077, 548094, 548167, 548233, 548252, 548321, 548329, 548376, 548396, 548424, 548499, 548795, 549224, 549303, 550006, 550007, 550097, 550224, 550255, 550257, 550669, 550701, 550703, 551445, 551570, 551571, 551572, 551612, 551626, 552136, 552606, 552616, 552623, 552634, 552637, 552641, 552707, 552743, 553020, 553039, 553061, 553290, 553300, 553538, 553588, 553690, 553901, 553903, 554022, 554244, 554269, 554403, 554512, 554747, 554760, 554900, 554919, 554926, 555478, 555496, 555641, 555646, 555805, 556899, 557296, 557298, 557299, 557484, 557485, 557802, 557974, 558018, 558021);

-- spell_script_names: 106 rows out, 0 rows back
DELETE FROM `spell_script_names` WHERE `spell_id` = 243960 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 243984 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244001 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244006 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244016 AND `ScriptName` IN ('spell_antorus_reality_tear');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244033 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244068 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244091 AND `ScriptName` IN ('spell_antorus_felhound_burn');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244172 AND `ScriptName` IN ('spell_antorus_psychic_assault');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244328 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244449 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244532 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244601 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244686 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244761 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244899 AND `ScriptName` IN ('spell_antorus_blow');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244912 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 244969 AND `ScriptName` IN ('spell_antorus_eradication');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245098 AND `ScriptName` IN ('spell_antorus_felhound_burn');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245121 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245586 AND `ScriptName` IN ('spell_antorus_chilled_blood');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245769 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245810 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 245994 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246075 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246316 AND `ScriptName` IN ('spell_antorus_poison_essence');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246634 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246664 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246690 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 246779 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 247388 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 247641 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 247932 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 247962 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 248094 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 248321 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 248329 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 248499 AND `ScriptName` IN ('spell_antorus_blow');
DELETE FROM `spell_script_names` WHERE `spell_id` = 251445 AND `ScriptName` IN ('spell_antorus_felhound_burn');
DELETE FROM `spell_script_names` WHERE `spell_id` = 251571 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 251572 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 252621 AND `ScriptName` IN ('spell_antorus_bound_by_fel');
DELETE FROM `spell_script_names` WHERE `spell_id` = 252707 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 252740 AND `ScriptName` IN ('spell_antorus_annihilation');
DELETE FROM `spell_script_names` WHERE `spell_id` = 252743 AND `ScriptName` IN ('spell_antorus_spare_12');
DELETE FROM `spell_script_names` WHERE `spell_id` = 253061 AND `ScriptName` IN ('spell_antorus_spare_12');
DELETE FROM `spell_script_names` WHERE `spell_id` = 253538 AND `ScriptName` IN ('spell_antorus_spare_8');
DELETE FROM `spell_script_names` WHERE `spell_id` = 253588 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 254747 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 254760 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 254919 AND `ScriptName` IN ('spell_antorus_forging_strike');
DELETE FROM `spell_script_names` WHERE `spell_id` = 255029 AND `ScriptName` IN ('spell_antorus_sleep_canister');
DELETE FROM `spell_script_names` WHERE `spell_id` = 255200 AND `ScriptName` IN ('spell_antorus_aggramars_boon');
DELETE FROM `spell_script_names` WHERE `spell_id` = 255472 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 255805 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 256396 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 257296 AND `ScriptName` IN ('spell_antorus_spare_20');
DELETE FROM `spell_script_names` WHERE `spell_id` = 257619 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 258039 AND `ScriptName` IN ('spell_antorus_blow');
DELETE FROM `spell_script_names` WHERE `spell_id` = 543960 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 543984 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544001 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544006 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544016 AND `ScriptName` IN ('spell_antorus_reality_tear');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544033 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544172 AND `ScriptName` IN ('spell_antorus_psychic_assault');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544328 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544449 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544532 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544601 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544686 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544761 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544899 AND `ScriptName` IN ('spell_antorus_blow');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544912 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 544969 AND `ScriptName` IN ('spell_antorus_eradication');
DELETE FROM `spell_script_names` WHERE `spell_id` = 545098 AND `ScriptName` IN ('spell_antorus_felhound_burn');
DELETE FROM `spell_script_names` WHERE `spell_id` = 545121 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 545586 AND `ScriptName` IN ('spell_antorus_chilled_blood');
DELETE FROM `spell_script_names` WHERE `spell_id` = 545769 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 545810 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 546075 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 546634 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 546664 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 546690 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 546779 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 547388 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 547641 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 547932 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 547962 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 548094 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 548321 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 548329 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 548499 AND `ScriptName` IN ('spell_antorus_blow');
DELETE FROM `spell_script_names` WHERE `spell_id` = 551445 AND `ScriptName` IN ('spell_antorus_felhound_burn');
DELETE FROM `spell_script_names` WHERE `spell_id` = 551571 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 551572 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 552707 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 552743 AND `ScriptName` IN ('spell_antorus_spare_12');
DELETE FROM `spell_script_names` WHERE `spell_id` = 553061 AND `ScriptName` IN ('spell_antorus_spare_12');
DELETE FROM `spell_script_names` WHERE `spell_id` = 553538 AND `ScriptName` IN ('spell_antorus_spare_8');
DELETE FROM `spell_script_names` WHERE `spell_id` = 553588 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 554747 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 554760 AND `ScriptName` IN ('spell_antorus_spare_30');
DELETE FROM `spell_script_names` WHERE `spell_id` = 554919 AND `ScriptName` IN ('spell_antorus_forging_strike');
DELETE FROM `spell_script_names` WHERE `spell_id` = 555805 AND `ScriptName` IN ('spell_antorus_look');
DELETE FROM `spell_script_names` WHERE `spell_id` = 557296 AND `ScriptName` IN ('spell_antorus_spare_20');

-- spell_target_position: 1 rows out, 0 rows back
DELETE FROM `spell_target_position` WHERE `ID` = 240796 AND `EffectIndex` IN (0);

-- spelldifficulty_dbc: 180 rows out, 0 rows back
DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (240277, 243960, 243963, 243968, 243973, 243977, 243980, 243984, 244000, 244001, 244005, 244006, 244016, 244021, 244033, 244070, 244094, 244122, 244162, 244163, 244172, 244291, 244318, 244320, 244328, 244400, 244449, 244473, 244532, 244533, 244583, 244601, 244607, 244613, 244627, 244686, 244688, 244709, 244713, 244736, 244761, 244762, 244849, 244892, 244899, 244912, 244926, 244952, 244969, 245040, 245098, 245103, 245121, 245303, 245391, 245392, 245458, 245463, 245504, 245518, 245586, 245629, 245632, 245634, 245769, 245810, 245857, 245866, 245916, 245921, 245995, 246014, 246075, 246082, 246084, 246157, 246159, 246208, 246209, 246315, 246374, 246444, 246505, 246593, 246629, 246634, 246646, 246663, 246664, 246666, 246690, 246692, 246706, 246770, 246779, 246840, 246903, 247367, 247388, 247397, 247542, 247565, 247641, 247687, 247716, 247932, 247962, 248077, 248094, 248167, 248233, 248252, 248321, 248329, 248376, 248396, 248424, 248499, 248795, 249224, 249303, 250006, 250007, 250097, 250224, 250255, 250257, 250669, 250701, 250703, 251445, 251570, 251571, 251572, 251612, 251626, 252136, 252606, 252616, 252623, 252634, 252637, 252641, 252707, 252743, 253020, 253039, 253061, 253290, 253300, 253538, 253588, 253690, 253901, 253903, 254022, 254244, 254269, 254403, 254512, 254747, 254760, 254900, 254919, 254926, 255478, 255496, 255641, 255646, 255805, 256899, 257296, 257298, 257299, 257484, 257485, 257802, 257974, 258018, 258021);

-- waypoint_data: 8 rows out, 0 rows back
DELETE FROM `waypoint_data` WHERE `id` = 60714760 AND `point` IN (1, 2, 3, 4);
DELETE FROM `waypoint_data` WHERE `id` = 60715160 AND `point` IN (1, 2, 3, 4);
