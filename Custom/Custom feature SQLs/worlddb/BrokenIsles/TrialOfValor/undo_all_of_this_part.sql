-- Undo of step 1 of the Broken Isles port (TrialOfValor).
-- Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the apply: make it again right before applying.
-- Rows the files add go, rows they change or remove come back.

-- areatrigger: 2 rows out, 0 rows back
DELETE FROM `areatrigger` WHERE `entry` IN (10980, 10981);

-- areatrigger_teleport: 2 rows out, 0 rows back
DELETE FROM `areatrigger_teleport` WHERE `ID` IN (10980, 10981);

-- conditions: 2 rows out, 0 rows back
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 114901 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 1 AND `ConditionTarget` = 0 AND `ConditionValue1` = 45472 AND `ConditionValue2` = 0 AND `ConditionValue3` IN (0);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 114905 AND `SourceId` = 0 AND `ElseGroup` = 0 AND `ConditionTypeOrReference` = 1 AND `ConditionTarget` = 0 AND `ConditionValue1` = 45472 AND `ConditionValue2` = 0 AND `ConditionValue3` IN (0);

-- creature: 287 rows out, 0 rows back
DELETE FROM `creature` WHERE `guid` IN (6040901, 6040902, 6040903, 6040904, 6040905, 6040906, 6040907, 6040908, 6040909, 6040910, 6040911, 6040912, 6040913, 6040914, 6040915, 6040916, 6040917, 6040918, 6040919, 6040920, 6040921, 6040922, 6040923, 6040924, 6040925, 6040926, 6040927, 6040928, 6040929, 6040930, 6040931, 6040932, 6040933, 6040934, 6040935, 6040936, 6040937, 6040938, 6040939, 6040940, 6040941, 6040942, 6040943, 6040944, 6040945, 6040946, 6040947, 6040948, 6040949, 6040950, 6040951, 6040952, 6040953, 6040954, 6040955, 6040956, 6040957, 6040958, 6040959, 6040960, 6040961, 6040962, 6041042, 6041043, 6041045, 6041050, 6041051, 6041052, 6041054, 6041056, 6041058, 6041059, 6041060, 6041061, 6041062, 6041063, 6041064, 6041065, 6041067, 6041068, 6041069, 6041070, 6041071, 6041072, 6041074, 6041076, 6041077, 6041078, 6041079, 6041080, 6041081, 6041082, 6041083, 6041084, 6041085, 6041086, 6041087, 6041088, 6041089, 6041091, 6041092, 6041093, 6041095, 6041097, 6041099, 6041100, 6041101, 6041102, 6041103, 6041104, 6041105, 6041106, 6041107, 6041108, 6041109, 6041111, 6041112, 6041113, 6041114, 6041115, 6041116, 6041117, 6041118, 6041119, 6041120, 6041121, 6041122, 6041123, 6041124, 6041125, 6041126, 6041127, 6041129, 6041130, 6041131, 6041132, 6041134, 6041135, 6041137, 6041138, 6041139, 6041140, 6041142, 6041144, 6041146, 6041147, 6041148, 6041149, 6041150, 6041152, 6041155, 6041156, 6041158, 6046363, 6046364, 6046365, 6046366, 6046367, 6046368, 6046369, 6046370, 6046371, 6046372, 6046373, 6046374, 6046375, 6046376, 6046377, 6046378, 6046379, 6046380, 6046381, 6046382, 6046383, 6046384, 6046385, 6046386, 6046387, 6046388, 6046389, 6046390, 6046391, 6046392, 6046393, 6046394, 6046395, 6046396, 6046397, 6046398, 6046399, 6046400, 6046401, 6046402, 6046403, 6046404, 6046405, 6046406, 6046407, 6046408, 6046409)
    AND `id` IN (93094, 95834, 95842, 96574, 97087, 109795, 114263, 114323, 114532, 114534, 114537, 114538, 114546, 114614, 114672, 114784, 114785, 114786, 114787, 114788, 114789, 114791, 117783, 117784);
DELETE FROM `creature` WHERE `guid` IN (6046410, 6046411, 6046412, 6046413, 6046414, 6046415, 6046416, 6046417, 6046418, 6046419, 6046420, 6046421, 6046422, 6046423, 6046424, 6046425, 6046426, 6046427, 6046428, 6046429, 6046430, 6046431, 6046432, 6046433, 6046434, 6046435, 6046436, 6046437, 6046438, 6046439, 6046440, 6046441, 6046446, 6046447, 6046449, 6046450, 6046453, 6046455, 6046457, 6046458, 6046463, 6046465, 6046471, 6046475, 6046480, 6046489, 6046490, 6046494, 6046496, 6046510, 6046524, 6046526, 6046528, 6046535, 6046539, 6046541, 6046542, 6046543, 6046544, 6046546, 6046547, 6046549, 6046550, 6046551, 6046552, 6046554, 6046555, 6046556, 6046557, 6046559, 6046561, 6046562, 6046563, 6046564, 6046565, 6046567, 6046568, 6046569, 6046570, 6046571, 6046572, 6046573, 6046574, 6046575, 6046576, 6046577, 6046578)
    AND `id` IN (95834, 95842, 96574, 97087, 114360, 114361, 114539, 114547, 114548, 114811, 114813, 114922, 114932, 116404);

-- creature_equip_template: 92 rows out, 0 rows back
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114263 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114360 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114361 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114532 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114538 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114539 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114547 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114568 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114614 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114784 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114785 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114788 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114809 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114811 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114813 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114922 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 114996 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116760 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116761 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116762 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 116830 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514263 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514360 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514361 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514532 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514538 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514539 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514547 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514568 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514614 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514784 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514785 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514788 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514809 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514811 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514813 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514922 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1514996 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516760 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516761 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516762 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1516830 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614263 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614360 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614361 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614532 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614538 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614539 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614547 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614568 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614614 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614784 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614785 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614788 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614809 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614811 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614813 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614922 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1614996 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616760 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616761 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616762 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1616830 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714263 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714360 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714361 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714532 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714538 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714539 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714547 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714568 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714614 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714709 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714784 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714785 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714788 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714791 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714809 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714811 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714813 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714922 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1714996 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716760 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716761 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716762 AND `ID` IN (1);
DELETE FROM `creature_equip_template` WHERE `CreatureID` = 1716830 AND `ID` IN (1);

-- creature_loot_template: 100 rows out, 0 rows back
DELETE FROM `creature_loot_template` WHERE `Entry` = 114323 AND `Item` = 470101 AND `Reference` = 470101 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 138000 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114532 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 124438 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 124439 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 138001 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114534 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114537 AND `Item` = 470102 AND `Reference` = 470102 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 132229 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 132231 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 138000 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114538 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132183 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132235 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132238 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 138000 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114539 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114546 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114546 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114546 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 132235 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 132238 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 141050 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114547 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 132235 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114548 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114614 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114614 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114614 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114811 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114811 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114811 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 138000 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114813 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132235 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132238 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 138000 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114922 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 132212 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 132218 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 132223 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 132235 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 132237 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 132239 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 141918 AND `Reference` = 0 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 470149 AND `Reference` = 470149 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 880250 AND `Reference` = 880250 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 114932 AND `Item` = 880750 AND `Reference` = 880750 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1514323 AND `Item` = 470101 AND `Reference` = 470101 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1514537 AND `Item` = 470102 AND `Reference` = 470102 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1614323 AND `Item` = 470151 AND `Reference` = 470151 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1614537 AND `Item` = 470152 AND `Reference` = 470152 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1714323 AND `Item` = 470151 AND `Reference` = 470151 AND `GroupId` IN (0);
DELETE FROM `creature_loot_template` WHERE `Entry` = 1714537 AND `Item` = 470152 AND `Reference` = 470152 AND `GroupId` IN (0);

-- creature_model_info: 59 rows out, 0 rows back
DELETE FROM `creature_model_info` WHERE `DisplayID` IN (58380, 60327, 63112, 63122, 63417, 64200, 64207, 64208, 64729, 65076, 66090, 66121, 66184, 66238, 66680, 67155, 67230, 67274, 67275, 67276, 67277, 67278, 67279, 67429, 67773, 70104, 70110, 71163, 71164, 71165, 73303, 73304, 73305, 73306, 73307, 73310, 73311, 73312, 73314, 73393, 73462, 73469, 73471, 73533, 73534, 73549, 73591, 73956, 74121, 74122, 74123, 74124, 74192, 74323, 74354, 74463, 74600, 889201, 889202);

-- creature_questender: 2 rows out, 0 rows back
DELETE FROM `creature_questender` WHERE `id` = 114263 AND `quest` IN (44729);
DELETE FROM `creature_questender` WHERE `id` = 116760 AND `quest` IN (44868);

-- creature_questitem: 6 rows out, 0 rows back
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114784 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114785 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114786 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114787 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114788 AND `Idx` IN (0);
DELETE FROM `creature_questitem` WHERE `CreatureEntry` = 114789 AND `Idx` IN (0);

-- creature_queststarter: 1 rows out, 0 rows back
DELETE FROM `creature_queststarter` WHERE `id` = 114263 AND `quest` IN (44868);

-- creature_template: 182 rows out, 0 rows back
DELETE FROM `creature_template` WHERE `entry` IN (114263, 114323, 114360, 114361, 114467, 114485, 114523, 114532, 114534, 114537, 114538, 114539, 114546, 114547, 114548, 114553, 114560, 114566, 114568, 114614, 114672, 114709, 114784, 114785, 114786, 114787, 114788, 114789, 114791, 114809, 114811, 114813, 114881, 114900, 114901, 114905, 114922, 114932, 114996, 115941, 116268, 116269, 116270, 116271, 116404, 116760, 116761, 116762, 116763, 116818, 116830, 117783, 117784, 1514263, 1514323, 1514360, 1514361, 1514532, 1514534, 1514537, 1514538, 1514539, 1514546, 1514547, 1514548, 1514553, 1514568, 1514614, 1514709, 1514784, 1514785, 1514786, 1514787, 1514788, 1514789, 1514791, 1514809, 1514811, 1514813, 1514900, 1514901, 1514905, 1514922, 1514932, 1514996, 1515941, 1516268, 1516269, 1516270, 1516271, 1516760, 1516761, 1516762, 1516763, 1516818, 1516830, 1614263, 1614323, 1614360, 1614361, 1614532, 1614534, 1614537, 1614538, 1614539, 1614546, 1614547, 1614548, 1614553, 1614568, 1614614, 1614709, 1614784, 1614785, 1614786, 1614787, 1614788, 1614789, 1614791, 1614809, 1614811, 1614813, 1614900, 1614901, 1614905, 1614922, 1614932, 1614996, 1615941, 1616268, 1616269, 1616270, 1616271, 1616760, 1616761, 1616762, 1616763, 1616818, 1616830, 1714263, 1714323, 1714360, 1714361, 1714532, 1714534, 1714537, 1714538, 1714539, 1714546, 1714547, 1714548, 1714553, 1714568, 1714614, 1714709, 1714784, 1714785, 1714786, 1714787, 1714788, 1714789, 1714791, 1714809, 1714811, 1714813, 1714900, 1714901, 1714905, 1714922, 1714932, 1714996, 1715941, 1716268, 1716269, 1716270, 1716271, 1716760, 1716761, 1716762, 1716763, 1716818, 1716830);

-- creature_template_addon: 133 rows out, 0 rows back
DELETE FROM `creature_template_addon` WHERE `entry` IN (114263, 114323, 114360, 114361, 114523, 114532, 114534, 114537, 114538, 114539, 114546, 114547, 114548, 114566, 114568, 114614, 114672, 114709, 114784, 114785, 114786, 114787, 114788, 114789, 114791, 114809, 114811, 114813, 114900, 114901, 114905, 114922, 114932, 115941, 116760, 117783, 117784, 1514263, 1514323, 1514360, 1514361, 1514532, 1514534, 1514537, 1514538, 1514539, 1514546, 1514547, 1514548, 1514568, 1514614, 1514709, 1514784, 1514785, 1514786, 1514787, 1514788, 1514789, 1514791, 1514809, 1514811, 1514813, 1514900, 1514901, 1514905, 1514922, 1514932, 1515941, 1516760, 1614263, 1614323, 1614360, 1614361, 1614532, 1614534, 1614537, 1614538, 1614539, 1614546, 1614547, 1614548, 1614568, 1614614, 1614709, 1614784, 1614785, 1614786, 1614787, 1614788, 1614789, 1614791, 1614809, 1614811, 1614813, 1614900, 1614901, 1614905, 1614922, 1614932, 1615941, 1616760, 1714263, 1714323, 1714360, 1714361, 1714532, 1714534, 1714537, 1714538, 1714539, 1714546, 1714547, 1714548, 1714568, 1714614, 1714709, 1714784, 1714785, 1714786, 1714787, 1714788, 1714789, 1714791, 1714809, 1714811, 1714813, 1714900, 1714901, 1714905, 1714922, 1714932, 1715941, 1716760);

-- creature_template_model: 250 rows out, 0 rows back
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114323 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114467 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114485 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114523 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114538 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114539 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114546 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114547 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114548 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114553 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114560 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114566 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114568 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114614 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114672 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114709 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114784 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114786 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114787 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114788 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114811 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114813 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114881 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114900 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114901 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114905 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114922 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114932 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 114996 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 115941 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116271 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116404 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116761 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116762 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116763 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116818 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 116830 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117783 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 117784 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514323 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514538 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514539 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514546 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514547 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514548 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514553 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514568 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514614 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514709 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514784 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514786 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514787 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514788 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514811 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514813 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514900 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514901 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514905 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514922 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514932 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1514996 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1515941 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516271 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516761 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516762 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516763 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516818 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1516830 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614323 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614538 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614539 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614546 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614547 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614548 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614553 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614568 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614614 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614709 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614784 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614786 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614787 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614788 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614811 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614813 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614900 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614901 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614905 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614922 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614932 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1614996 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1615941 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616271 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616761 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616762 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616763 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616818 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1616830 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714263 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714323 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714360 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714361 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714532 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714534 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714537 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714538 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714539 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714546 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714547 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714548 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714553 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714568 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714614 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714709 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714784 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714785 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714786 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714787 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714788 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714789 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714791 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714809 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714811 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714813 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714900 AND `Idx` IN (0, 1);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714901 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714905 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714922 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714932 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1714996 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1715941 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716268 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716269 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716270 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716271 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716760 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716761 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716762 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716763 AND `Idx` IN (0, 1, 2);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716818 AND `Idx` IN (0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 1716830 AND `Idx` IN (0);

-- creature_text: 46 rows out, 0 rows back
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 14 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 15 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 16 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 17 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 18 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 19 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 20 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 21 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 22 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114263 AND `GroupID` = 9 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114323 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114323 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114360 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114360 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114360 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114360 AND `GroupID` = 8 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114360 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114361 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114361 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114361 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114361 AND `GroupID` = 8 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114361 AND `GroupID` = 9 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 10 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 11 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 12 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 13 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 14 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 15 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 6 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 7 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 8 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114537 AND `GroupID` = 9 AND `ID` IN (0, 1);
DELETE FROM `creature_text` WHERE `CreatureID` = 114881 AND `GroupID` = 5 AND `ID` IN (0);
DELETE FROM `creature_text` WHERE `CreatureID` = 114881 AND `GroupID` = 6 AND `ID` IN (0);

-- dc_vault_raid_item_level: 4 rows out, 0 rows back
DELETE FROM `dc_vault_raid_item_level` WHERE `map_id` = 1648 AND `difficulty` IN (0, 1, 2, 3);

-- dungeon_access_template: 4 rows out, 0 rows back
DELETE FROM `dungeon_access_template` WHERE `id` IN (298, 299, 300, 301);

-- game_graveyard: 1 rows out, 0 rows back
DELETE FROM `game_graveyard` WHERE `ID` IN (5779);

-- game_tele: 2 rows out, 0 rows back
DELETE FROM `game_tele` WHERE `id` IN (10993, 10994);

-- gameobject: 31 rows out, 0 rows back
DELETE FROM `gameobject` WHERE `guid` IN (6040001, 6040002, 6040003, 6040004, 6040901, 6040903, 6040904, 6040905, 6040906, 6040907, 6040908, 6040909, 6040910, 6040911, 6040912, 6040913, 6040921, 6040922, 6040925, 6040926, 6040927, 6040930, 6040931, 6040932, 6040933, 6040934, 6040935, 6040936, 6040938, 6040939, 6040940)
    AND `id` IN (241755, 243404, 244664, 245695, 245696, 245697, 245698, 245699, 245700, 245701, 245702, 245884, 246144, 246145, 260526, 266530, 266531, 266532, 266533, 266845, 266889, 266890, 266914, 266915, 266916, 266917, 1660526, 1760526, 1860526);

-- gameobject_loot_template: 4 rows out, 0 rows back
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1660526 AND `Item` IN (470100);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1760526 AND `Item` IN (470150);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 1860526 AND `Item` IN (470150);
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 260526 AND `Item` IN (470100);

-- gameobject_template: 17 rows out, 0 rows back
DELETE FROM `gameobject_template` WHERE `entry` IN (241755, 243404, 260526, 266530, 266531, 266532, 266533, 266845, 266889, 266890, 266914, 266915, 266916, 266917, 1660526, 1760526, 1860526);

-- gameobject_template_addon: 10 rows out, 0 rows back
DELETE FROM `gameobject_template_addon` WHERE `entry` IN (241755, 266532, 266533, 266845, 266889, 266890, 266914, 266915, 266916, 266917);

-- gossip_menu: 2 rows out, 0 rows back
DELETE FROM `gossip_menu` WHERE `MenuID` = 20502 AND `TextID` IN (30698);
DELETE FROM `gossip_menu` WHERE `MenuID` = 20849 AND `TextID` IN (29996);

-- gossip_menu_option: 2 rows out, 0 rows back
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20502 AND `OptionID` IN (0);
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 20849 AND `OptionID` IN (1);

-- graveyard_zone: 1 rows out, 0 rows back
DELETE FROM `graveyard_zone` WHERE `ID` = 5779 AND `GhostZone` IN (8440);

-- instance_encounters: 12 rows out, 0 rows back
DELETE FROM `instance_encounters` WHERE `entry` IN (3560, 3561, 3562, 3563, 3564, 3565, 3566, 3567, 3568, 3569, 3570, 3571);

-- instance_template: 1 rows out, 0 rows back
DELETE FROM `instance_template` WHERE `map` IN (1648);

-- item_template: 105 rows out, 33 rows back
DELETE FROM `item_template` WHERE `entry` IN (142410, 142411, 142412, 142413, 142414, 142415, 142416, 142417, 142418, 142419, 142420, 142421, 142422, 142423, 142424, 142425, 142426, 142427, 142428, 142429, 142430, 142431, 142432, 142433, 142434, 142435, 142506, 142507, 142508, 142520, 142521, 142533, 142534, 142540, 142541, 456000, 456001, 456002, 456003, 456004, 456005, 456006, 456007, 456008, 456009, 456010, 456011, 456012, 456013, 456014, 456015, 456016, 456017, 456018, 456019, 456020, 456021, 456022, 456023, 456024, 456025, 456026, 456027, 456028, 456029, 456030, 456031, 456032, 456033, 456034, 456035, 456036, 456037, 456038, 456039, 456040, 456041, 456042, 456043, 456044, 456045, 456046, 456047, 456048, 456049, 456050, 456051, 456052, 456053, 456054, 456055, 456056, 456057, 456058, 456059, 456060, 456061, 456062, 456063, 456064, 456065, 456066, 456067, 456068, 456069, 456070, 456071, 456072, 456073, 456074, 456075, 456076, 456077, 456078, 456079, 456080, 456081, 456082, 456083, 456084, 456085, 456086, 456087, 456088, 456089, 456090, 456091, 456092, 456093, 456094, 456095, 456096, 456097, 456098, 456099, 456100, 456101, 456102);
INSERT INTO `item_template` (`entry`, `class`, `subclass`, `SoundOverrideSubclass`, `name`, `displayid`, `Quality`, `Flags`, `FlagsExtra`, `BuyCount`, `BuyPrice`, `SellPrice`, `InventoryType`, `AllowableClass`, `AllowableRace`, `ItemLevel`, `RequiredLevel`, `RequiredSkill`, `RequiredSkillRank`, `requiredspell`, `requiredhonorrank`, `RequiredCityRank`, `RequiredReputationFaction`, `RequiredReputationRank`, `maxcount`, `stackable`, `ContainerSlots`, `stat_type1`, `stat_value1`, `stat_type2`, `stat_value2`, `stat_type3`, `stat_value3`, `stat_type4`, `stat_value4`, `stat_type5`, `stat_value5`, `stat_type6`, `stat_value6`, `stat_type7`, `stat_value7`, `stat_type8`, `stat_value8`, `stat_type9`, `stat_value9`, `stat_type10`, `stat_value10`, `ScalingStatDistribution`, `ScalingStatValue`, `dmg_min1`, `dmg_max1`, `dmg_type1`, `dmg_min2`, `dmg_max2`, `dmg_type2`, `armor`, `holy_res`, `fire_res`, `nature_res`, `frost_res`, `shadow_res`, `arcane_res`, `delay`, `ammo_type`, `RangedModRange`, `spellid_1`, `spelltrigger_1`, `spellcharges_1`, `spellppmRate_1`, `spellcooldown_1`, `spellcategory_1`, `spellcategorycooldown_1`, `spellid_2`, `spelltrigger_2`, `spellcharges_2`, `spellppmRate_2`, `spellcooldown_2`, `spellcategory_2`, `spellcategorycooldown_2`, `spellid_3`, `spelltrigger_3`, `spellcharges_3`, `spellppmRate_3`, `spellcooldown_3`, `spellcategory_3`, `spellcategorycooldown_3`, `spellid_4`, `spelltrigger_4`, `spellcharges_4`, `spellppmRate_4`, `spellcooldown_4`, `spellcategory_4`, `spellcategorycooldown_4`, `spellid_5`, `spelltrigger_5`, `spellcharges_5`, `spellppmRate_5`, `spellcooldown_5`, `spellcategory_5`, `spellcategorycooldown_5`, `bonding`, `description`, `PageText`, `LanguageID`, `PageMaterial`, `startquest`, `lockid`, `Material`, `sheath`, `RandomProperty`, `RandomSuffix`, `block`, `itemset`, `MaxDurability`, `area`, `Map`, `BagFamily`, `TotemCategory`, `socketColor_1`, `socketContent_1`, `socketColor_2`, `socketContent_2`, `socketColor_3`, `socketContent_3`, `socketBonus`, `GemProperties`, `RequiredDisenchantSkill`, `ArmorDamageModifier`, `duration`, `ItemLimitCategory`, `HolidayId`, `ScriptName`, `DisenchantID`, `FoodType`, `minMoneyLoot`, `maxMoneyLoot`, `flagsCustom`, `VerifiedBuild`) VALUES
(142410, 4, 1, -1, 'Robes of Celestial Adornment', 180733, 4, 0, 0, 1, 0, 0, 20, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142411, 4, 1, -1, 'Cinch of Light', 685818, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142412, 4, 1, -1, 'Windwhipped Sailcloth', 158349, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142413, 4, 1, -1, 'Leggings of the Lower Planes', 158398, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142414, 4, 1, -1, 'Treads of the Drowned', 158390, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142415, 4, 1, -1, 'Helhound Hair Bracers', 158400, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142416, 4, 2, -1, 'Strand of Whelk Shells', 158478, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142417, 4, 2, -1, 'Moccasins of Silent Passage', 159001, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142418, 4, 2, -1, 'Sucker-Scarred Leggings', 159000, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142419, 4, 2, -1, 'Sky-Valiant''s Wristguards', 158485, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142420, 4, 3, -1, 'Anchor Chain Waistguard', 158201, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142421, 4, 3, -1, 'Leggings of the Undaunted', 158206, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142422, 4, 3, -1, 'Radiant Soul Sabatons', 161021, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142423, 4, 3, -1, 'Bite-Resistant Wristclamps', 158208, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142424, 4, 4, -1, 'Krakenbone Waistplate', 182720, 4, 0, 0, 1, 0, 0, 6, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142425, 4, 4, -1, 'Goldrune Legplates', 158313, 4, 0, 0, 1, 0, 0, 7, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142426, 4, 4, -1, 'Lead-Soled Seabed Striders', 158309, 4, 0, 0, 1, 0, 0, 8, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142427, 4, 4, -1, 'Calcareous Wristclamps', 158315, 4, 0, 0, 1, 0, 0, 9, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142428, 4, 0, -1, 'Sea Fan Pendant', 9360040, 4, 0, 0, 1, 0, 0, 2, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142429, 4, 1, -1, 'Oiled Rigger''s Handwraps', 158395, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142430, 4, 2, -1, 'Gloves of Issued Challenge', 159002, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142431, 4, 4, -1, 'Gleaming Val''kyr Cuirass', 159006, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142432, 4, 2, -1, 'Helbeast Skin Tunic', 158480, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142433, 4, 3, -1, 'Corroded Val''kyr Chainmail', 158203, 4, 0, 0, 1, 0, 0, 5, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142434, 4, 3, -1, 'Kvaldir Exult''s Grips', 158204, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142435, 4, 4, -1, 'Reinforced Hound-Handler''s Gauntlets', 158311, 4, 0, 0, 1, 0, 0, 10, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142506, 4, 0, -1, 'Eye of Guarm', 8237298, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142507, 4, 0, -1, 'Brinewater Slime in a Bottle', 8236877, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142508, 4, 0, -1, 'Chains of the Valorous', 8132508, 4, 0, 0, 1, 0, 0, 12, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142520, 4, 0, -1, 'Ring of Ascended Glory', 9408460, 4, 0, 0, 1, 0, 0, 11, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142521, 4, 1, -1, 'Drape of the Unworthy', 158442, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142540, 4, 1, -1, 'Mantle of the Victorious Dead', 158939, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL),
(142541, 4, 1, -1, 'Drape of the Forgotten Souls', 158269, 4, 0, 0, 1, 0, 0, 16, -1, -1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL, NULL, NULL, 1000, 0, 0, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, 0, 0, 0, -1, 0, -1, 0, '', 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0, 0, 0, '', 0, 0, 0, 0, 0, NULL);

-- lfg_dungeon_template: 2 rows out, 0 rows back
DELETE FROM `lfg_dungeon_template` WHERE `dungeonId` IN (1437, 1439);

-- npc_text: 2 rows out, 0 rows back
DELETE FROM `npc_text` WHERE `ID` IN (29996, 30698);

-- pickpocketing_loot_template: 39 rows out, 0 rows back
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114532 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114538 AND `Item` IN (136544, 136551, 136564, 136569, 136574, 139781, 151146, 151147, 151148, 151149, 151150, 151151, 151152, 151153, 151154, 151155, 151156, 151157, 151158, 151161);
DELETE FROM `pickpocketing_loot_template` WHERE `Entry` = 114614 AND `Item` IN (151151);

-- quest_offer_reward: 2 rows out, 0 rows back
DELETE FROM `quest_offer_reward` WHERE `ID` IN (44729, 44868);

-- quest_template: 2 rows out, 0 rows back
DELETE FROM `quest_template` WHERE `ID` IN (44729, 44868);

-- quest_template_addon: 2 rows out, 0 rows back
DELETE FROM `quest_template_addon` WHERE `ID` IN (44729, 44868);

-- reference_loot_template: 133 rows out, 0 rows back
DELETE FROM `reference_loot_template` WHERE `Entry` = 470100 AND `Item` IN (142410, 142411, 142419, 142421, 142422, 142425, 142430, 142431, 142508, 142520, 142540, 456002, 456005, 456008, 456011, 456014, 456017, 456022, 456023, 456027, 456029, 456031);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470101 AND `Item` IN (142412, 142413, 142415, 142417, 142423, 142426, 142432, 142434, 142435, 142506, 456033, 456034, 456040, 456043, 456046, 456049, 456052, 456055, 456059, 456061);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470102 AND `Item` IN (142414, 142416, 142418, 142420, 142424, 142427, 142428, 142429, 142433, 142507, 142521, 456064, 456067, 456070, 456073, 456076, 456081, 456085, 456086, 456090, 456092, 456094, 456096);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470149 AND `Item` IN (142541, 456098, 456099);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470150 AND `Item` IN (456000, 456001, 456003, 456004, 456006, 456007, 456009, 456010, 456012, 456013, 456015, 456016, 456018, 456019, 456020, 456021, 456024, 456025, 456026, 456028, 456030, 456032);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470151 AND `Item` IN (456035, 456036, 456037, 456038, 456039, 456041, 456042, 456044, 456045, 456047, 456048, 456050, 456051, 456053, 456054, 456056, 456057, 456058, 456060, 456062);
DELETE FROM `reference_loot_template` WHERE `Entry` = 470152 AND `Item` IN (456063, 456065, 456066, 456068, 456069, 456071, 456072, 456074, 456075, 456077, 456078, 456079, 456080, 456082, 456083, 456084, 456087, 456088, 456089, 456091, 456093, 456095, 456097);

-- smart_scripts: 39 rows out, 0 rows back
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114532 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114534 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114534 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114534 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114534 AND `source_type` = 0 AND `id` = 5 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114538 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114538 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114538 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114539 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114539 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114546 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114547 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114547 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114548 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114560 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114614 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114789 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114791 AND `source_type` = 0 AND `id` = 0 AND `link` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114791 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114813 AND `source_type` = 0 AND `id` = 0 AND `link` IN (2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114813 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114813 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114901 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114901 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114901 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114901 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114901 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114905 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114905 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114905 AND `source_type` = 0 AND `id` = 2 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114905 AND `source_type` = 0 AND `id` = 3 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114905 AND `source_type` = 0 AND `id` = 4 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114922 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114922 AND `source_type` = 0 AND `id` = 1 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 114932 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116268 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116269 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116270 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 116271 AND `source_type` = 0 AND `id` = 0 AND `link` IN (0);

-- spell_dbc: 227 rows out, 0 rows back
DELETE FROM `spell_dbc` WHERE `ID` IN (193367, 197227, 201119, 205807, 217128, 227448, 227455, 227456, 227490, 227491, 227498, 227499, 227500, 227503, 227512, 227514, 227594, 227595, 227596, 227597, 227598, 227626, 227629, 227658, 227660, 227666, 227667, 227669, 227673, 227712, 227720, 227781, 227782, 227802, 227804, 227807, 227808, 227811, 227843, 227883, 227902, 227903, 227906, 227920, 227921, 227930, 227939, 227967, 227970, 227972, 227982, 227990, 227992, 227998, 228003, 228004, 228006, 228007, 228012, 228016, 228018, 228027, 228029, 228030, 228032, 228051, 228052, 228053, 228054, 228055, 228056, 228057, 228058, 228059, 228060, 228063, 228121, 228127, 228162, 228171, 228174, 228201, 228227, 228228, 228247, 228248, 228251, 228253, 228270, 228300, 228305, 228344, 228363, 228368, 228370, 228371, 228373, 228374, 228388, 228390, 228391, 228397, 228514, 228519, 228565, 228566, 228609, 228611, 228619, 228621, 228631, 228632, 228633, 228683, 228686, 228730, 228731, 228734, 228740, 228758, 228768, 228769, 228772, 228778, 228847, 228853, 228868, 228870, 228872, 228874, 228875, 228883, 228889, 228890, 228891, 228914, 228915, 228918, 228932, 228984, 229119, 229168, 229169, 229254, 229255, 229529, 230197, 230216, 230229, 230267, 230415, 230464, 230989, 230990, 231337, 231521, 232197, 232229, 232346, 232408, 232418, 232450, 232488, 232580, 232581, 232777, 232798, 232800, 234204, 234205, 493367, 527514, 527712, 527781, 527808, 527811, 527843, 527902, 527930, 527972, 527990, 527992, 527998, 528004, 528007, 528012, 528030, 528051, 528053, 528054, 528055, 528063, 528127, 528162, 528171, 528228, 528248, 528305, 528344, 528371);
DELETE FROM `spell_dbc` WHERE `ID` IN (528373, 528388, 528390, 528391, 528397, 528514, 528519, 528566, 528609, 528621, 528631, 528632, 528683, 528730, 528731, 528868, 528872, 528874, 528875, 528890, 528891, 528915, 528932, 529255, 530229, 530990, 532408);

-- spelldifficulty_dbc: 57 rows out, 0 rows back
DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (193367, 227514, 227712, 227781, 227808, 227811, 227843, 227902, 227930, 227972, 227990, 227992, 227998, 228004, 228007, 228012, 228030, 228051, 228053, 228054, 228055, 228063, 228127, 228162, 228171, 228228, 228248, 228305, 228344, 228371, 228373, 228388, 228390, 228391, 228397, 228514, 228519, 228566, 228609, 228621, 228631, 228632, 228683, 228730, 228731, 228868, 228872, 228874, 228875, 228890, 228891, 228915, 228932, 229255, 230229, 230990, 232408);
