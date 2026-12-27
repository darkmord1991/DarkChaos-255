-- Way back for 04_quest_targets_2.sql

-- 1. Strongarm soldiers
UPDATE `creature_template` SET `minlevel` = 200, `maxlevel` = 200, `HealthModifier` = 0.9152, `DamageModifier` = 0.8289 WHERE `entry` IN (65905, 66000);
UPDATE `creature_template` SET `minlevel` = 200, `maxlevel` = 200, `HealthModifier` = 1.32551, `DamageModifier` = 0.8106 WHERE `entry` = 65842;

-- 2. Chief Gukgut
UPDATE `creature_template` SET `minlevel` = 200, `maxlevel` = 200, `HealthModifier` = 4.24156, `DamageModifier` = 1.3814 WHERE `entry` = 61546;

-- 3. Thundergill
UPDATE `creature` SET `position_z` = 133.146 WHERE `id` = 67125 AND `guid` = 4414245;
UPDATE `waypoint_data` SET `position_z` = 133.146 WHERE `id` = 44142450;

-- 4. Vorlus
UPDATE `quest_poi_points` SET `X` = 4248, `Y` = -675 WHERE `QuestID` = 28044 AND `Idx1` = 0 AND `Idx2` = 0;

-- 5. Dark Soil in Farmer Yoon's yard
DELETE FROM `gameobject` WHERE `id` = 210565 AND `guid` = 4449747;

-- 6. Respawn
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (40974, 3634295, 3640814, 3640845, 3641614) AND `guid` IN (3889240, 16467181, 12192904, 12195874, 12193335, 15501001);
UPDATE `creature` SET `spawntimesecs` = 90 WHERE `id` IN (3707158) AND `guid` IN (15800941);
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (3634591) AND `guid` IN (16462957);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (3617304, 3709517, 3709860, 3709861, 3710648) AND `guid` IN (16463757, 15801080, 15801086, 15801077, 15801104);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (3645098, 4102714, 4137685, 4137686, 4144367) AND `guid` IN (13218334, 16712060, 9025167, 9025166, 16715051, 16715220);
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (3645707, 4104480, 4145405) AND `guid` IN (13222453, 16714114, 3886302);
UPDATE `creature` SET `spawntimesecs` = 180 WHERE `id` IN (43007) AND `guid` IN (3889410);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (3644447, 3645235, 4102612, 4102714, 4104479, 4104481, 4142609, 4142610, 4145734, 4148880, 4148922, 4148923, 4148924) AND `guid` IN (13215519, 13219023, 16713967, 16714137, 16714119, 16714062, 16712367, 16712424, 16718344, 16717056, 16717292, 16717536, 16717286);
UPDATE `creature` SET `spawntimesecs` = 400 WHERE `id` IN (4102612) AND `guid` IN (16712057);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (3644318, 3644323) AND `guid` IN (13214914, 13214917);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (49148) AND `guid` IN (7741326);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (40593) AND `guid` IN (10196108);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (46009, 46341, 46342, 46343, 46839, 46859, 46860, 46938, 47669) AND `guid` IN (8223874, 8225624, 8225625, 8225626, 8227720, 14228005, 14228006, 14228382, 8231152);
UPDATE `creature` SET `spawntimesecs` = 120 WHERE `id` IN (48312) AND `guid` IN (14235030);
UPDATE `creature` SET `spawntimesecs` = 240 WHERE `id` IN (4308391, 4308400) AND `guid` IN (14061723, 14061730);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (48314) AND `guid` IN (14235031);
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (58435, 58857, 62073, 62074, 62075, 62076, 62270, 62324, 62686, 65478) AND `guid` IN (4415959, 4417647, 4430234, 4430232, 4430233, 4430235, 4423390, 4423028, 3873005, 3874012);
UPDATE `creature` SET `spawntimesecs` = 240 WHERE `id` IN (58165) AND `guid` IN (4417595);
UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (56310, 61546, 65882, 65883) AND `guid` IN (4403619, 4401848, 4401656, 4401665);
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `id` IN (3919022) AND `guid` IN (15800418);
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `id` IN (177747, 3805153, 3805154, 4805890, 4805892) AND `guid` IN (3886307, 13617338, 13617339, 9027000, 9027002);
UPDATE `gameobject` SET `spawntimesecs` = 90 WHERE `id` IN (4805891) AND `guid` IN (9027001);
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `id` IN (206674, 206675) AND `guid` IN (8120007, 8120008);
UPDATE `gameobject` SET `spawntimesecs` = 90 WHERE `id` IN (206881, 206882) AND `guid` IN (14120349, 14120350);
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (205590, 206839) AND `guid` IN (8118295, 8120229);
UPDATE `gameobject` SET `spawntimesecs` = 60 WHERE `id` IN (209955) AND `guid` IN (4410836);
UPDATE `gameobject` SET `spawntimesecs` = 120 WHERE `id` IN (213250, 215319) AND `guid` IN (4428901, 4411492);
UPDATE `gameobject` SET `spawntimesecs` = 300 WHERE `id` IN (209615) AND `guid` IN (4448082);
