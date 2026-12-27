-- Quest targets, second round (2026-12-26). Found with the quests that bots gave up most often since midnight; players meet the same faults.
--
-- 1. "Strongarm Tactics" (31776, The Jade Forest): the Strongarm soldiers were level 200, all others in the camp are 191 to 193.
--    Only 7 of 36 bots got through, and 75 quests of the Horde's way through the forest come after it.
-- 2. "Carp Diem" (29906, Valley of the Four Winds): the second Chief Gukgut was level 200, the first one is 195 to 197.
-- 3. "Children of the Water" (32045, Krasarang Wilds): Thundergill swam twelve yards under water. Now just below the surface.
-- 4. "Touch the Untouchable" (28044, Felwood): the marker stood 260 yards away from Vorlus.
-- 5. "Learn and Grow V: Halfhill Market" (30257): the ranch had no Dark Soil with the present for Gina Mudclaw. One added in the yard.
-- 6. 86 single quest targets and quest objects came back only after 1 to 7 minutes. Whoever came second had to stand and wait.
--    Now 30 seconds, Darkmaster Gandling and Rattlegore 60.
--
-- Run any time, works from the next server start. Can be run twice. Way back: 04_quest_targets_2_revert.sql

-- 1. Strongarm soldiers
UPDATE `creature_template` SET `minlevel` = 191, `maxlevel` = 193, `HealthModifier` = 1.25131, `DamageModifier` = 0.8237 WHERE `entry` IN (65905, 66000);
UPDATE `creature_template` SET `minlevel` = 191, `maxlevel` = 193, `HealthModifier` = 1.25131, `DamageModifier` = 0.806 WHERE `entry` = 65842;

-- 2. Chief Gukgut
UPDATE `creature_template` SET `minlevel` = 195, `maxlevel` = 197, `HealthModifier` = 2.9275, `DamageModifier` = 1.3768 WHERE `entry` = 61546;

-- 3. Thundergill
UPDATE `creature` SET `position_z` = 142.4 WHERE `id` = 67125 AND `guid` = 4414245;
UPDATE `waypoint_data` SET `position_z` = 142.4 WHERE `id` = 44142450;

-- 4. Vorlus
UPDATE `quest_poi_points` SET `X` = 4006, `Y` = -764 WHERE `QuestID` = 28044 AND `Idx1` = 0 AND `Idx2` = 0;

-- 5. Dark Soil in Farmer Yoon's yard
DELETE FROM `gameobject` WHERE `id` = 210565 AND `guid` = 4449747;
INSERT INTO `gameobject` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`, `rotation0`, `rotation1`, `rotation2`, `rotation3`, `spawntimesecs`, `animprogress`, `state`, `ScriptName`, `VerifiedBuild`, `Comment`) VALUES
(4449747, 210565, 870, 5805, 5981, 1, 1, -170.5, 625.5, 165.41, 0, 0, 0, 0, 1, 30, 100, 1, '', 0, 'Learn and Grow V (30257): Dark Soil in the yard');

-- 6. Respawn
-- Kalimdor: Desperiona, Overseer Gorthak, Lord Magmathar, Chief Bombgineer Sploder, Azralon the Gatekeeper, Forgemaster Pyrendius, Nemesis, Deadwood Shaman, Shadow Lord Fel'dan, Salia, Moora, Xavaric
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (40974, 3617304, 3634295, 3634591, 3640814, 3640845, 3641614, 3707158, 3709517, 3709860, 3709861, 3710648) AND `guid` IN (3889240, 16463757, 16467181, 16462957, 12192904, 12195874, 12193335, 15501001, 15800941, 15801080, 15801086, 15801077, 15801104);
-- Eastern Kingdoms: Shadra, Andorhal Deathguard, Opengut Behemoth, Aradne, Lord Raymond George, Lieutenant Valorcall, Forsaken Courier, Fardel Dabyrie, Kenata Dabyrie, Marcel Dabyrie, Valnov the Mad, Executor Cornell, Gan'dranda, Thornar Thunderclash, Forest Ettin, Master Sergeant Pietro Zaren, Relios the Relic Keeper, Captain Iceheart, Instructor Rufus, Drill Sergeant Magnus, Captain Crudbeard
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (43007, 3644447, 3645098, 3645235, 3645707, 4102612, 4102714, 4104479, 4104480, 4104481, 4137685, 4137686, 4142609, 4142610, 4144367, 4145405, 4145734, 4148880, 4148922, 4148923, 4148924) AND `guid` IN (3889410, 13215519, 13218334, 13219023, 13222453, 16712057, 16713967, 16712060, 16714137, 16714119, 16714114, 16714062, 9025167, 9025166, 16712367, 16712424, 16715051, 16715220, 3886302, 16718344, 16717056, 16717292, 16717536, 16717286);
-- Eastern Kingdoms: Rattlegore, Darkmaster Gandling
UPDATE `creature` SET `spawntimesecs` = 60 WHERE `id` IN (3644318, 3644323) AND `guid` IN (13214914, 13214917);
-- Tanaris: Southsea Taskmaster, Dark Ritualist Zakahn
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (40593, 49148) AND `guid` IN (10196108, 7741326);
-- Twilight Highlands: Fathom-Lord Heth'Jatar, Dame Alys Finnsson, Master Klem, Mia the Rose, Servias Windterror, Kalaran the Annihilator, General Jirakka, Moldarr, Torth, High Warlock Xi'lun, Dragon-Lord Neeralak, Lathoric the Black, Obsidion
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (46009, 46341, 46342, 46343, 46839, 46859, 46860, 46938, 47669, 48312, 48314, 4308391, 4308400) AND `guid` IN (8223874, 8225624, 8225625, 8225626, 8227720, 14228005, 14228006, 14228382, 8231152, 14235030, 14235031, 14061723, 14061730);
-- Pandaria: Mist Horror, Dojani Dominator, Darkhide, Darnassian Outrider, Chief Gukgut, Adjunct Ek'vem, Adjunct Ikkess, Adjunct Suruz, Adjunct Tzikzi, Voress'thalik, Norvakess, Hulking Kor'thik Fleshrender, Adjunct Zet'uk, Master Engineer Cogswing, Gyro-Mechanic Lavenderp
UPDATE `creature` SET `spawntimesecs` = 30 WHERE `id` IN (56310, 58165, 58435, 58857, 61546, 62073, 62074, 62075, 62076, 62270, 62324, 62686, 65478, 65882, 65883) AND `guid` IN (4403619, 4417595, 4415959, 4417647, 4401848, 4430234, 4430232, 4430233, 4430235, 4423390, 4423028, 3873005, 3874012, 4401656, 4401665);
-- Kalimdor: Worn Chest
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (3919022) AND `guid` IN (15800418);
-- Eastern Kingdoms: Quel'Thalas Registry, Prayer Book, Child's Painting, Highvale Report, Highvale Records, Highvale Notes
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (177747, 3805153, 3805154, 4805890, 4805891, 4805892) AND `guid` IN (3886307, 13617338, 13617339, 9027000, 9027001, 9027002);
-- Twilight Highlands: Hidden Explosives, Twilight Caravan Chest, The Light of Souls, Slumber Sand, Fel Slider Cider
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (205590, 206674, 206675, 206839, 206881, 206882) AND `guid` IN (8118295, 8120007, 8120008, 8120229, 14120349, 14120350);
-- Pandaria: STAY OUT - NO VISITORS, Hornbill Strider Egg, Silent Beacon, Rancher's Lariat
UPDATE `gameobject` SET `spawntimesecs` = 30 WHERE `id` IN (209615, 209955, 213250, 215319) AND `guid` IN (4448082, 4410836, 4428901, 4411492);
