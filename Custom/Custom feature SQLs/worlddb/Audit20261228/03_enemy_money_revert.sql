-- Undo of 03_enemy_money.sql

UPDATE `creature_template` SET `mingold` = 0, `maxgold` = 0 WHERE `entry` IN (
    39708, 39709, 39978, 39979, 39980, 39981, 39982, 39983, 39985, 39986, 39987, 39988, 39990, 39991, 39994, 39995,
    40017, 40018, 40019, 40020, 40021, 40022, 40023, 40024, 40084, 40085, 42362, 42649, 42695, 42764, 42767, 42768,
    42800, 42802, 43119, 43122, 43125, 43126, 43127, 43128, 43129, 43130, 45001, 45007, 45261, 45264, 45265, 45266,
    45267, 45687, 45699, 45700, 47081, 47086, 47087, 47150, 47151, 47152, 47161, 49489, 49490, 49501, 49504, 49505,
    49507, 49508, 49509, 49510, 49511, 49512, 49813, 49814, 49817, 49821, 49825, 49826, 49827, 49828, 49829, 49830,
    50201, 830331, 3601849, 3601850, 3608519, 3608520, 3608521, 3608522, 3608534, 3608535, 3608537, 3608555, 3608556,
    3608557, 3608558, 3608596, 3608597, 3608598, 3610698, 3610819, 3610825, 3610940, 3611023, 3611078, 3611102,
    3616112, 3616134, 3616135, 3616184, 3616228, 3616229, 3616378, 3628488, 3628489, 3628490, 3628491, 3629202,
    3629212, 3629239, 3632542, 3632543, 3632545, 3632546, 3644315, 3644316, 3644317, 3644318, 3644323, 3644326,
    3644328, 3644329, 3644432, 3644433, 3644435, 3644436, 3644437, 3644438, 3644439, 3644440, 3644442, 3644443,
    3644444, 3644445, 3644447, 3644478, 3644479, 3644484, 3644485, 3644486, 3644487, 3644488, 3644489, 3644562,
    3644944, 3644946, 3644955, 3645048, 3645049, 3645050, 3645058, 3645060, 3645061, 3645085, 3645101, 3645152,
    3645153, 3645154, 3645155, 3645208, 3645239, 3645443, 3645444, 3645579, 3645681, 3645691, 3645692, 3645698,
    3645707, 3645743, 3645744, 3645851, 3645867, 3645868, 3645897, 3646096, 3646167, 3647060, 3647064, 3647289,
    3650089, 3651986, 4101541, 4101735, 4101736, 4101737, 4101739, 4101741, 4101889, 4101913, 4101914, 4102055,
    4102258, 4102309, 4102310, 4102311, 4102314, 4102386, 4102435, 4102592, 4102608, 4102621, 4102712, 4102760,
    4102761, 4102762, 4102778, 4102787, 4102799, 4102802, 4103538, 4104572, 4104612, 4105653, 4105654, 4105655,
    4105656, 4105657, 4105658, 4105659, 4105660, 4105661, 4105662, 4105663, 4105664, 4105665, 4105668, 4105669,
    4105670, 4105679, 4105696, 4105697, 4105699, 4105700, 4105701, 4105702, 4105703, 4105704, 4105705, 4105706,
    4105707, 4105731, 4105732, 4105733, 4105734, 4105744, 4105747, 4107297, 4107324, 4107325, 4107865, 4107980,
    4108309, 4110696, 4111022, 4111194, 4111615, 4112428, 4113776, 4113840, 4114730, 4114734, 4114983, 4115128,
    4115130, 4116096, 4116392, 4117598, 4131144, 4131146, 4132666, 4132667, 4136224, 4136225, 4136226, 4136293,
    4136294, 4136488, 4137685, 4137686, 4137692, 4137701, 4137716, 4137733, 4137735, 4137757, 4137802, 4137884,
    4137885, 4137916, 4138022, 4138898, 4138899, 4138967, 4139097, 4139196, 4142090, 4142518, 4142536, 4142554,
    4142555, 4142609, 4142610, 4142622, 4142624, 4142642, 4142724, 4142815, 4142877, 4142901, 4142919, 4143541,
    4143715, 4143891, 4144367, 4144547, 4144549, 4144632, 4144786, 4144791, 4144792, 4144793, 4144794, 4144795,
    4144911, 4144954, 4144966, 4145195, 4145219, 4145254, 4145255, 4145280, 4145282, 4145292, 4145301, 4145375,
    4145376, 4145405, 4145711, 4145728, 4145734, 4145753, 4145883, 4145997, 4146053, 4146054, 4146058, 4146478,
    4146483, 4146573, 4146574, 4146981, 4146992, 4147003, 4147008, 4147009, 4147010, 4147012, 4147015, 4147023,
    4147214, 4147484, 4147759, 4147786, 4147789, 4147790, 4147791, 4147792, 4147793, 4147859, 4147861, 4148017,
    4148158, 4148269, 4148272, 4148482, 4148483, 4148484, 4148628, 4148741, 4148742, 4148878, 4148880, 4148912,
    4148922, 4148923, 4148924, 4149116, 4149245, 4149263, 4149264, 4149265, 4149266, 4149268, 4149269, 4149348,
    4149349, 4149422, 4149423, 4149424, 4150609, 4151631, 4151633, 4151819, 4151855, 4151899, 4151901, 4153756,
    4153757, 4153760, 4154244, 4155808, 4157802, 4157805, 4157806, 4157810);
UPDATE `creature_template` SET `mingold` = 1, `maxgold` = 3 WHERE `entry` IN (4101501);
UPDATE `creature_template` SET `mingold` = 1, `maxgold` = 4 WHERE `entry` IN (4101502);
UPDATE `creature_template` SET `mingold` = 1, `maxgold` = 5 WHERE `entry` IN (4101890, 4101916, 4101917, 4101918);
UPDATE `creature_template` SET `mingold` = 3, `maxgold` = 9 WHERE `entry` IN (4101919);
UPDATE `creature_template` SET `mingold` = 4, `maxgold` = 10 WHERE `entry` IN (4101525, 4101935);
UPDATE `creature_template` SET `mingold` = 5, `maxgold` = 12 WHERE `entry` IN (4101520, 4101526, 4101531, 4101535, 4101674, 4101934, 4101941);
UPDATE `creature_template` SET `mingold` = 6, `maxgold` = 13 WHERE `entry` IN (4101522, 4101527, 4101543);
UPDATE `creature_template` SET `mingold` = 7, `maxgold` = 13 WHERE `entry` IN (4101536, 4101675);
UPDATE `creature_template` SET `mingold` = 7, `maxgold` = 14 WHERE `entry` IN (4101660, 4101936);
UPDATE `creature_template` SET `mingold` = 7, `maxgold` = 15 WHERE `entry` IN (4101523, 4101544);
UPDATE `creature_template` SET `mingold` = 8, `maxgold` = 15 WHERE `entry` IN (4101528);
UPDATE `creature_template` SET `mingold` = 8, `maxgold` = 16 WHERE `entry` IN (4101533, 4101657, 4101662);
UPDATE `creature_template` SET `mingold` = 9, `maxgold` = 17 WHERE `entry` IN (4101534, 4101537, 4101538, 4101545);
UPDATE `creature_template` SET `mingold` = 10, `maxgold` = 17 WHERE `entry` IN (4101910);
UPDATE `creature_template` SET `mingold` = 10, `maxgold` = 18 WHERE `entry` IN (4101529, 4101530, 4101539, 4101654, 4101655, 4101656, 4101753);
UPDATE `creature_template` SET `mingold` = 11, `maxgold` = 19 WHERE `entry` IN (4101664);
UPDATE `creature_template` SET `mingold` = 11, `maxgold` = 20 WHERE `entry` IN (4101532, 4101540);
UPDATE `creature_template` SET `mingold` = 12, `maxgold` = 21 WHERE `entry` IN (4101911);
UPDATE `creature_template` SET `mingold` = 13, `maxgold` = 21 WHERE `entry` IN (4101665);
UPDATE `creature_template` SET `mingold` = 13, `maxgold` = 22 WHERE `entry` IN (4110358);
UPDATE `creature_template` SET `mingold` = 14, `maxgold` = 23 WHERE `entry` IN (4101658);
UPDATE `creature_template` SET `mingold` = 16, `maxgold` = 26 WHERE `entry` IN (4101768);
UPDATE `creature_template` SET `mingold` = 17, `maxgold` = 28 WHERE `entry` IN (4101870);
UPDATE `creature_template` SET `mingold` = 19, `maxgold` = 30 WHERE `entry` IN (4106497);
UPDATE `creature_template` SET `mingold` = 29, `maxgold` = 43 WHERE `entry` IN (4101908);
UPDATE `creature_template` SET `mingold` = 30, `maxgold` = 44 WHERE `entry` IN (4114281);
UPDATE `creature_template` SET `mingold` = 35, `maxgold` = 50 WHERE `entry` IN (3606547);
UPDATE `creature_template` SET `mingold` = 35, `maxgold` = 51 WHERE `entry` IN (4102373);
UPDATE `creature_template` SET `mingold` = 37, `maxgold` = 53 WHERE `entry` IN (4102269, 4102372);
UPDATE `creature_template` SET `mingold` = 39, `maxgold` = 56 WHERE `entry` IN (4102270);
UPDATE `creature_template` SET `mingold` = 40, `maxgold` = 57 WHERE `entry` IN (4102503);
UPDATE `creature_template` SET `mingold` = 40, `maxgold` = 58 WHERE `entry` IN (4114278);
UPDATE `creature_template` SET `mingold` = 41, `maxgold` = 58 WHERE `entry` IN (4102370);
UPDATE `creature_template` SET `mingold` = 41, `maxgold` = 59 WHERE `entry` IN (4102374);
UPDATE `creature_template` SET `mingold` = 42, `maxgold` = 60 WHERE `entry` IN (4102368, 4102376);
UPDATE `creature_template` SET `mingold` = 43, `maxgold` = 61 WHERE `entry` IN (4102375, 4102553);
UPDATE `creature_template` SET `mingold` = 44, `maxgold` = 62 WHERE `entry` IN (4114276);
UPDATE `creature_template` SET `mingold` = 44, `maxgold` = 63 WHERE `entry` IN (4102377);
UPDATE `creature_template` SET `mingold` = 45, `maxgold` = 63 WHERE `entry` IN (4102371);
UPDATE `creature_template` SET `mingold` = 46, `maxgold` = 65 WHERE `entry` IN (4102248, 4102369, 4102552, 4102582, 4102586);
UPDATE `creature_template` SET `mingold` = 47, `maxgold` = 66 WHERE `entry` IN (4102319);
UPDATE `creature_template` SET `mingold` = 47, `maxgold` = 67 WHERE `entry` IN (4102358);
UPDATE `creature_template` SET `mingold` = 48, `maxgold` = 68 WHERE `entry` IN (4102555);
UPDATE `creature_template` SET `mingold` = 49, `maxgold` = 69 WHERE `entry` IN (4102589, 4102600);
UPDATE `creature_template` SET `mingold` = 50, `maxgold` = 70 WHERE `entry` IN (4102250, 4102318, 4102402, 4102554, 4102562, 4102587);
UPDATE `creature_template` SET `mingold` = 51, `maxgold` = 71 WHERE `entry` IN (4102567, 4102581, 4104479);
UPDATE `creature_template` SET `mingold` = 52, `maxgold` = 73 WHERE `entry` IN (4102400, 4102573);
UPDATE `creature_template` SET `mingold` = 53, `maxgold` = 74 WHERE `entry` IN (4102251, 4102564, 4102618, 4102628);
UPDATE `creature_template` SET `mingold` = 54, `maxgold` = 75 WHERE `entry` IN (4102252, 4102398, 4102556, 4102619, 4104481);
UPDATE `creature_template` SET `mingold` = 54, `maxgold` = 76 WHERE `entry` IN (4102557, 4102721);
UPDATE `creature_template` SET `mingold` = 56, `maxgold` = 78 WHERE `entry` IN (4102453, 4102596);
UPDATE `creature_template` SET `mingold` = 57, `maxgold` = 79 WHERE `entry` IN (4102714);
UPDATE `creature_template` SET `mingold` = 59, `maxgold` = 81 WHERE `entry` IN (4102253, 4102566);
UPDATE `creature_template` SET `mingold` = 59, `maxgold` = 83 WHERE `entry` IN (4102452, 4102603, 4114221);
UPDATE `creature_template` SET `mingold` = 60, `maxgold` = 83 WHERE `entry` IN (4102793);
UPDATE `creature_template` SET `mingold` = 60, `maxgold` = 84 WHERE `entry` IN (4102606);
UPDATE `creature_template` SET `mingold` = 61, `maxgold` = 84 WHERE `entry` IN (4102242, 4102572, 4102605);
UPDATE `creature_template` SET `mingold` = 62, `maxgold` = 85 WHERE `entry` IN (4102574, 4102733);
UPDATE `creature_template` SET `mingold` = 65, `maxgold` = 90 WHERE `entry` IN (4102595);
UPDATE `creature_template` SET `mingold` = 66, `maxgold` = 91 WHERE `entry` IN (4102604);
UPDATE `creature_template` SET `mingold` = 67, `maxgold` = 92 WHERE `entry` IN (4102395);
UPDATE `creature_template` SET `mingold` = 69, `maxgold` = 95 WHERE `entry` IN (4102392, 4102396);
UPDATE `creature_template` SET `mingold` = 74, `maxgold` = 102 WHERE `entry` IN (4104467);
UPDATE `creature_template` SET `mingold` = 77, `maxgold` = 106 WHERE `entry` IN (4102927);
UPDATE `creature_template` SET `mingold` = 78, `maxgold` = 107 WHERE `entry` IN (4108219);
UPDATE `creature_template` SET `mingold` = 79, `maxgold` = 108 WHERE `entry` IN (4102640, 4108210);
UPDATE `creature_template` SET `mingold` = 81, `maxgold` = 111 WHERE `entry` IN (4102928);
UPDATE `creature_template` SET `mingold` = 82, `maxgold` = 112 WHERE `entry` IN (4108218);
UPDATE `creature_template` SET `mingold` = 86, `maxgold` = 118 WHERE `entry` IN (4102639);
UPDATE `creature_template` SET `mingold` = 89, `maxgold` = 121 WHERE `entry` IN (4102929, 4104466);
UPDATE `creature_template` SET `mingold` = 93, `maxgold` = 638 WHERE `entry` IN (3601783);
UPDATE `creature_template` SET `mingold` = 95, `maxgold` = 129 WHERE `entry` IN (4108216);
UPDATE `creature_template` SET `mingold` = 96, `maxgold` = 130 WHERE `entry` IN (4108214);
UPDATE `creature_template` SET `mingold` = 96, `maxgold` = 751 WHERE `entry` IN (3608524);
UPDATE `creature_template` SET `mingold` = 97, `maxgold` = 132 WHERE `entry` IN (3608547);
UPDATE `creature_template` SET `mingold` = 99, `maxgold` = 134 WHERE `entry` IN (3608551);
UPDATE `creature_template` SET `mingold` = 99, `maxgold` = 714 WHERE `entry` IN (3610605);
UPDATE `creature_template` SET `mingold` = 99, `maxgold` = 745 WHERE `entry` IN (3601835);
UPDATE `creature_template` SET `mingold` = 100, `maxgold` = 135 WHERE `entry` IN (3610827);
UPDATE `creature_template` SET `mingold` = 100, `maxgold` = 136 WHERE `entry` IN (3608553);
UPDATE `creature_template` SET `mingold` = 102, `maxgold` = 138 WHERE `entry` IN (3608526);
UPDATE `creature_template` SET `mingold` = 105, `maxgold` = 821 WHERE `entry` IN (3608525);
UPDATE `creature_template` SET `mingold` = 106, `maxgold` = 558 WHERE `entry` IN (3608528);
UPDATE `creature_template` SET `mingold` = 107, `maxgold` = 144 WHERE `entry` IN (3610823);
UPDATE `creature_template` SET `mingold` = 108, `maxgold` = 302 WHERE `entry` IN (3601848);
UPDATE `creature_template` SET `mingold` = 109, `maxgold` = 700 WHERE `entry` IN (3601831);
UPDATE `creature_template` SET `mingold` = 110, `maxgold` = 149 WHERE `entry` IN (3608548);
UPDATE `creature_template` SET `mingold` = 110, `maxgold` = 409 WHERE `entry` IN (3611290);
UPDATE `creature_template` SET `mingold` = 113, `maxgold` = 907 WHERE `entry` IN (3604472);
UPDATE `creature_template` SET `mingold` = 114, `maxgold` = 708 WHERE `entry` IN (3608523);
UPDATE `creature_template` SET `mingold` = 116, `maxgold` = 156 WHERE `entry` IN (3610817, 3617878);
UPDATE `creature_template` SET `mingold` = 116, `maxgold` = 393 WHERE `entry` IN (3608530);
UPDATE `creature_template` SET `mingold` = 116, `maxgold` = 673 WHERE `entry` IN (3608540);
UPDATE `creature_template` SET `mingold` = 116, `maxgold` = 890 WHERE `entry` IN (3608562);
UPDATE `creature_template` SET `mingold` = 117, `maxgold` = 493 WHERE `entry` IN (3611291);
UPDATE `creature_template` SET `mingold` = 118, `maxgold` = 695 WHERE `entry` IN (3612250);
UPDATE `creature_template` SET `mingold` = 120, `maxgold` = 160 WHERE `entry` IN (4104480);
UPDATE `creature_template` SET `mingold` = 122, `maxgold` = 165 WHERE `entry` IN (3608538);
UPDATE `creature_template` SET `mingold` = 122, `maxgold` = 812 WHERE `entry` IN (3608541);
UPDATE `creature_template` SET `mingold` = 124, `maxgold` = 167 WHERE `entry` IN (3610821);
UPDATE `creature_template` SET `mingold` = 125, `maxgold` = 754 WHERE `entry` IN (3608531);
UPDATE `creature_template` SET `mingold` = 125, `maxgold` = 807 WHERE `entry` IN (3601804);
UPDATE `creature_template` SET `mingold` = 126, `maxgold` = 905 WHERE `entry` IN (3608565);
UPDATE `creature_template` SET `mingold` = 127, `maxgold` = 632 WHERE `entry` IN (3601802);
UPDATE `creature_template` SET `mingold` = 127, `maxgold` = 791 WHERE `entry` IN (3601794);
UPDATE `creature_template` SET `mingold` = 128, `maxgold` = 172 WHERE `entry` IN (3608560, 3610826);
UPDATE `creature_template` SET `mingold` = 128, `maxgold` = 441 WHERE `entry` IN (3608527);
UPDATE `creature_template` SET `mingold` = 129, `maxgold` = 959 WHERE `entry` IN (3608563);
UPDATE `creature_template` SET `mingold` = 130, `maxgold` = 175 WHERE `entry` IN (3612261);
UPDATE `creature_template` SET `mingold` = 131, `maxgold` = 176 WHERE `entry` IN (3608544);
UPDATE `creature_template` SET `mingold` = 131, `maxgold` = 840 WHERE `entry` IN (3608542);
UPDATE `creature_template` SET `mingold` = 133, `maxgold` = 179 WHERE `entry` IN (3610822);
UPDATE `creature_template` SET `mingold` = 133, `maxgold` = 835 WHERE `entry` IN (3608532);
UPDATE `creature_template` SET `mingold` = 133, `maxgold` = 927 WHERE `entry` IN (3608561);
UPDATE `creature_template` SET `mingold` = 134, `maxgold` = 751 WHERE `entry` IN (3608564);
UPDATE `creature_template` SET `mingold` = 134, `maxgold` = 998 WHERE `entry` IN (3608529);
UPDATE `creature_template` SET `mingold` = 136, `maxgold` = 567 WHERE `entry` IN (3608545);
UPDATE `creature_template` SET `mingold` = 139, `maxgold` = 187 WHERE `entry` IN (3610824);
UPDATE `creature_template` SET `mingold` = 140, `maxgold` = 160 WHERE `entry` IN (4124477);
UPDATE `creature_template` SET `mingold` = 142, `maxgold` = 191 WHERE `entry` IN (4102344);
UPDATE `creature_template` SET `mingold` = 142, `maxgold` = 959 WHERE `entry` IN (3608546);
UPDATE `creature_template` SET `mingold` = 145, `maxgold` = 195 WHERE `entry` IN (3601851);
UPDATE `creature_template` SET `mingold` = 145, `maxgold` = 1005 WHERE `entry` IN (3608550);
UPDATE `creature_template` SET `mingold` = 148, `maxgold` = 199 WHERE `entry` IN (4104282);
UPDATE `creature_template` SET `mingold` = 149, `maxgold` = 908 WHERE `entry` IN (3608543);
UPDATE `creature_template` SET `mingold` = 152, `maxgold` = 455 WHERE `entry` IN (3612322);
UPDATE `creature_template` SET `mingold` = 153, `maxgold` = 204 WHERE `entry` IN (4102346, 4104280);
UPDATE `creature_template` SET `mingold` = 161, `maxgold` = 161 WHERE `entry` IN (3601784, 3645209);
UPDATE `creature_template` SET `mingold` = 163, `maxgold` = 163 WHERE `entry` IN (3645047);
UPDATE `creature_template` SET `mingold` = 170, `maxgold` = 226 WHERE `entry` IN (4102345);
UPDATE `creature_template` SET `mingold` = 174, `maxgold` = 232 WHERE `entry` IN (3651535, 4104281);
UPDATE `creature_template` SET `mingold` = 180, `maxgold` = 240 WHERE `entry` IN (4102590);
UPDATE `creature_template` SET `mingold` = 192, `maxgold` = 255 WHERE `entry` IN (4102255, 4102591);
UPDATE `creature_template` SET `mingold` = 194, `maxgold` = 476 WHERE `entry` IN (4102646);
UPDATE `creature_template` SET `mingold` = 204, `maxgold` = 271 WHERE `entry` IN (4113816);
UPDATE `creature_template` SET `mingold` = 204, `maxgold` = 272 WHERE `entry` IN (4102583);
UPDATE `creature_template` SET `mingold` = 205, `maxgold` = 205 WHERE `entry` IN (3644448, 3645242);
UPDATE `creature_template` SET `mingold` = 206, `maxgold` = 206 WHERE `entry` IN (3645240);
UPDATE `creature_template` SET `mingold` = 207, `maxgold` = 207 WHERE `entry` IN (3644449, 3644450, 3645241);
UPDATE `creature_template` SET `mingold` = 208, `maxgold` = 208 WHERE `entry` IN (3645243);
UPDATE `creature_template` SET `mingold` = 209, `maxgold` = 277 WHERE `entry` IN (4114275);
UPDATE `creature_template` SET `mingold` = 215, `maxgold` = 285 WHERE `entry` IN (4102570, 4102612);
UPDATE `creature_template` SET `mingold` = 216, `maxgold` = 287 WHERE `entry` IN (4102417);
UPDATE `creature_template` SET `mingold` = 228, `maxgold` = 303 WHERE `entry` IN (4102254, 4102588);
UPDATE `creature_template` SET `mingold` = 232, `maxgold` = 308 WHERE `entry` IN (4102416, 4102738);
UPDATE `creature_template` SET `mingold` = 235, `maxgold` = 235 WHERE `entry` IN (3646094);
UPDATE `creature_template` SET `mingold` = 235, `maxgold` = 312 WHERE `entry` IN (3601885);
UPDATE `creature_template` SET `mingold` = 236, `maxgold` = 236 WHERE `entry` IN (3646095);
UPDATE `creature_template` SET `mingold` = 237, `maxgold` = 237 WHERE `entry` IN (3646092);
UPDATE `creature_template` SET `mingold` = 237, `maxgold` = 314 WHERE `entry` IN (4102558);
UPDATE `creature_template` SET `mingold` = 238, `maxgold` = 238 WHERE `entry` IN (3646093);
UPDATE `creature_template` SET `mingold` = 238, `maxgold` = 316 WHERE `entry` IN (4102569);
UPDATE `creature_template` SET `mingold` = 249, `maxgold` = 330 WHERE `entry` IN (4102256, 4102584, 4113777);
UPDATE `creature_template` SET `mingold` = 250, `maxgold` = 332 WHERE `entry` IN (4102422);
UPDATE `creature_template` SET `mingold` = 253, `maxgold` = 335 WHERE `entry` IN (4102599);
UPDATE `creature_template` SET `mingold` = 259, `maxgold` = 343 WHERE `entry` IN (4102287, 4102571, 4102585);
UPDATE `creature_template` SET `mingold` = 261, `maxgold` = 345 WHERE `entry` IN (4102421, 4102783);
UPDATE `creature_template` SET `mingold` = 266, `maxgold` = 353 WHERE `entry` IN (4102782);
UPDATE `creature_template` SET `mingold` = 268, `maxgold` = 355 WHERE `entry` IN (4102642);
UPDATE `creature_template` SET `mingold` = 275, `maxgold` = 364 WHERE `entry` IN (4102780, 4102781);
UPDATE `creature_template` SET `mingold` = 277, `maxgold` = 366 WHERE `entry` IN (4102611);
UPDATE `creature_template` SET `mingold` = 278, `maxgold` = 367 WHERE `entry` IN (4102773);
UPDATE `creature_template` SET `mingold` = 284, `maxgold` = 476 WHERE `entry` IN (4102647);
UPDATE `creature_template` SET `mingold` = 286, `maxgold` = 378 WHERE `entry` IN (4113839);
UPDATE `creature_template` SET `mingold` = 291, `maxgold` = 385 WHERE `entry` IN (4102257);
UPDATE `creature_template` SET `mingold` = 295, `maxgold` = 391 WHERE `entry` IN (4102645);
UPDATE `creature_template` SET `mingold` = 316, `maxgold` = 417 WHERE `entry` IN (4104465);
UPDATE `creature_template` SET `mingold` = 326, `maxgold` = 431 WHERE `entry` IN (4102602);
UPDATE `creature_template` SET `mingold` = 329, `maxgold` = 435 WHERE `entry` IN (3609452);
UPDATE `creature_template` SET `mingold` = 330, `maxgold` = 436 WHERE `entry` IN (4102641);
UPDATE `creature_template` SET `mingold` = 336, `maxgold` = 533 WHERE `entry` IN (4102643);
UPDATE `creature_template` SET `mingold` = 346, `maxgold` = 456 WHERE `entry` IN (3609451);
UPDATE `creature_template` SET `mingold` = 351, `maxgold` = 463 WHERE `entry` IN (3609447, 4102644);
UPDATE `creature_template` SET `mingold` = 357, `maxgold` = 471 WHERE `entry` IN (3609449);
UPDATE `creature_template` SET `mingold` = 367, `maxgold` = 484 WHERE `entry` IN (3609450);
UPDATE `creature_template` SET `mingold` = 375, `maxgold` = 495 WHERE `entry` IN (4102648);
UPDATE `creature_template` SET `mingold` = 377, `maxgold` = 497 WHERE `entry` IN (3609448, 4114285);
UPDATE `creature_template` SET `mingold` = 402, `maxgold` = 530 WHERE `entry` IN (4102420);
UPDATE `creature_template` SET `mingold` = 414, `maxgold` = 545 WHERE `entry` IN (3611898);
UPDATE `creature_template` SET `mingold` = 432, `maxgold` = 569 WHERE `entry` IN (4114284);
UPDATE `creature_template` SET `mingold` = 453, `maxgold` = 453 WHERE `entry` IN (3601884, 3645098);
UPDATE `creature_template` SET `mingold` = 458, `maxgold` = 603 WHERE `entry` IN (4113841);
UPDATE `creature_template` SET `mingold` = 458, `maxgold` = 1364 WHERE `entry` IN (3601852);
UPDATE `creature_template` SET `mingold` = 472, `maxgold` = 472 WHERE `entry` IN (3610816);
UPDATE `creature_template` SET `mingold` = 493, `maxgold` = 649 WHERE `entry` IN (4108217);
UPDATE `creature_template` SET `mingold` = 510, `maxgold` = 510 WHERE `entry` IN (3611613);
UPDATE `creature_template` SET `mingold` = 533, `maxgold` = 700 WHERE `entry` IN (4102597);
UPDATE `creature_template` SET `mingold` = 545, `maxgold` = 717 WHERE `entry` IN (4108215);
UPDATE `creature_template` SET `mingold` = 611, `maxgold` = 611 WHERE `entry` IN (3645235);
UPDATE `creature_template` SET `mingold` = 668, `maxgold` = 877 WHERE `entry` IN (3601839);
UPDATE `creature_template` SET `mingold` = 683, `maxgold` = 897 WHERE `entry` IN (3610828);
UPDATE `creature_template` SET `mingold` = 758, `maxgold` = 995 WHERE `entry` IN (3601838);
UPDATE `creature_template` SET `mingold` = 780, `maxgold` = 1023 WHERE `entry` IN (3601843);
UPDATE `creature_template` SET `mingold` = 1290, `maxgold` = 1290 WHERE `entry` IN (3601847);
UPDATE `creature_template` SET `mingold` = 1412, `maxgold` = 1412 WHERE `entry` IN (3615162);
UPDATE `creature_template` SET `mingold` = 1754, `maxgold` = 1754 WHERE `entry` IN (3601844);
UPDATE `creature_template` SET `mingold` = 1778, `maxgold` = 1778 WHERE `entry` IN (3610818);
UPDATE `creature_template` SET `mingold` = 1924, `maxgold` = 1924 WHERE `entry` IN (3601837);
UPDATE `creature_template` SET `mingold` = 1970, `maxgold` = 1970 WHERE `entry` IN (3601841);
UPDATE `creature_template` SET `mingold` = 3417, `maxgold` = 4468 WHERE `entry` IN (3611878);
UPDATE `creature_template` SET `mingold` = 3424, `maxgold` = 5706 WHERE `entry` IN (4123776);
