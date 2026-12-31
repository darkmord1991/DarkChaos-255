-- =====================================================================
-- Undo of 03_quests_under_the_wrong_dungeon.sql: every quest stands where it stood before
-- 233 rows come back, 38 go. Takes effect after a restart, or with `.reload dc_dungeon_quests`.
-- =====================================================================

-- The new rows of the moved quests
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 534 AND `quest_id` IN (
    10460, 10461, 10462, 10463, 10464, 10465, 10466, 10467, 10472, 10473, 10474, 10475, 11103, 11104, 11105, 11106,
    13432);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 545 AND `quest_id` IN (11370, 11371);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 546 AND `quest_id` IN (9738, 11369);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 547 AND `quest_id` IN (9738, 11368);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 552 AND `quest_id` IN (10705, 10882, 11388, 11389);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 554 AND `quest_id` IN (10704, 11386, 11387);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 560 AND `quest_id` IN (10285, 12513, 12515);
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 603 AND `quest_id` IN (13604, 13606, 13607, 13611, 13631);

-- The old rows
-- Zul'Farrak
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 209 AND `quest_id` = 2841;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (2841, 209, 1);
-- Blackrock Depths
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 230 AND `quest_id` = 4771;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (4771, 230, 1);
-- The Black Morass
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 269 AND `quest_id` IN (
    10282, 10283, 10284, 10285, 10445, 10460, 10461, 10462, 10463, 10464, 10465, 10466, 10467, 10468, 10469, 10470,
    10471, 10472, 10473, 10474, 10475, 11103, 11104, 11105, 11106, 11378, 12513, 12515, 13432);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10282, 269, 1), (10283, 269, 1), (10284, 269, 1), (10285, 269, 1), (10445, 269, 1), (10460, 269, 1),
    (10461, 269, 1), (10462, 269, 1), (10463, 269, 1), (10464, 269, 1), (10465, 269, 1), (10466, 269, 1),
    (10467, 269, 1), (10468, 269, 1), (10469, 269, 1), (10470, 269, 1), (10471, 269, 1), (10472, 269, 1),
    (10473, 269, 1), (10474, 269, 1), (10475, 269, 1), (11103, 269, 1), (11104, 269, 1), (11105, 269, 1),
    (11106, 269, 1), (11378, 269, 1), (12513, 269, 1), (12515, 269, 1), (13432, 269, 1);
-- Stratholme
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 329 AND `quest_id` = 8990;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (8990, 329, 1);
-- Dire Maul
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 429 AND `quest_id` = 5529;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (5529, 429, 1);
-- Blackwing Lair
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 469 AND `quest_id` = 7849;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (7849, 469, 1);
-- Naxxramas
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 533 AND `quest_id` IN (
    8800, 8801, 13600, 13603, 13604, 13606, 13607, 13611, 13625, 13627, 13631, 13654, 13669, 13670, 13673, 13674,
    13675, 13676, 13677, 13678, 13679, 13680, 13681, 13682, 13684, 13685, 13686, 13687, 13688, 13689, 13690, 13691,
    13692, 13693, 13694, 13695, 13696, 13697, 13699, 13700, 13701, 13702, 13703, 13704, 13705, 13706, 13707, 13708,
    13709, 13710, 13711, 13713, 13714, 13715, 13716, 13717, 13718, 13719, 13720, 13721, 13722, 13723, 13724, 13725,
    13726, 13727, 13728, 13729, 13731, 13732, 13733, 13734, 13735, 13736, 13737, 13738, 13739, 13740, 13741, 13742,
    13743, 13744, 13745, 13746, 13747, 13748, 13749, 13750, 13752, 13753, 13754, 13755, 13756, 13757, 13758, 13759,
    13760, 13761, 13762, 13763, 13764, 13765, 13767, 13768, 13769, 13770, 13771, 13772, 13773, 13774, 13775, 13776,
    13777, 13778, 13779, 13780, 13781, 13782, 13783, 13784, 13785, 13786, 13787, 13788, 13789, 13790, 13791, 13793,
    13794, 13795);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (8800, 533, 1), (8801, 533, 1), (13600, 533, 1), (13603, 533, 1), (13604, 533, 1), (13606, 533, 1),
    (13607, 533, 1), (13611, 533, 1), (13625, 533, 1), (13627, 533, 1), (13631, 533, 1), (13654, 533, 1),
    (13669, 533, 1), (13670, 533, 1), (13673, 533, 1), (13674, 533, 1), (13675, 533, 1), (13676, 533, 1),
    (13677, 533, 1), (13678, 533, 1), (13679, 533, 1), (13680, 533, 1), (13681, 533, 1), (13682, 533, 1),
    (13684, 533, 1), (13685, 533, 1), (13686, 533, 1), (13687, 533, 1), (13688, 533, 1), (13689, 533, 1),
    (13690, 533, 1), (13691, 533, 1), (13692, 533, 1), (13693, 533, 1), (13694, 533, 1), (13695, 533, 1),
    (13696, 533, 1), (13697, 533, 1), (13699, 533, 1), (13700, 533, 1), (13701, 533, 1), (13702, 533, 1),
    (13703, 533, 1), (13704, 533, 1), (13705, 533, 1), (13706, 533, 1), (13707, 533, 1), (13708, 533, 1),
    (13709, 533, 1), (13710, 533, 1), (13711, 533, 1), (13713, 533, 1), (13714, 533, 1), (13715, 533, 1),
    (13716, 533, 1), (13717, 533, 1), (13718, 533, 1), (13719, 533, 1), (13720, 533, 1), (13721, 533, 1),
    (13722, 533, 1), (13723, 533, 1), (13724, 533, 1), (13725, 533, 1), (13726, 533, 1), (13727, 533, 1),
    (13728, 533, 1), (13729, 533, 1), (13731, 533, 1), (13732, 533, 1), (13733, 533, 1), (13734, 533, 1),
    (13735, 533, 1), (13736, 533, 1), (13737, 533, 1), (13738, 533, 1), (13739, 533, 1), (13740, 533, 1),
    (13741, 533, 1), (13742, 533, 1), (13743, 533, 1), (13744, 533, 1), (13745, 533, 1), (13746, 533, 1),
    (13747, 533, 1), (13748, 533, 1), (13749, 533, 1), (13750, 533, 1), (13752, 533, 1), (13753, 533, 1),
    (13754, 533, 1), (13755, 533, 1), (13756, 533, 1), (13757, 533, 1), (13758, 533, 1), (13759, 533, 1),
    (13760, 533, 1), (13761, 533, 1), (13762, 533, 1), (13763, 533, 1), (13764, 533, 1), (13765, 533, 1),
    (13767, 533, 1), (13768, 533, 1), (13769, 533, 1), (13770, 533, 1), (13771, 533, 1), (13772, 533, 1),
    (13773, 533, 1), (13774, 533, 1), (13775, 533, 1), (13776, 533, 1), (13777, 533, 1), (13778, 533, 1),
    (13779, 533, 1), (13780, 533, 1), (13781, 533, 1), (13782, 533, 1), (13783, 533, 1), (13784, 533, 1),
    (13785, 533, 1), (13786, 533, 1), (13787, 533, 1), (13788, 533, 1), (13789, 533, 1), (13790, 533, 1),
    (13791, 533, 1), (13793, 533, 1), (13794, 533, 1), (13795, 533, 1);
-- Hyjal Summit
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 534 AND `quest_id` = 11037;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (11037, 534, 1);
-- Hellfire Ramparts
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 543 AND `quest_id` IN (
    9492, 9493, 9494, 9495, 9496, 9497, 9524, 9525, 9607, 9608, 11362, 11363, 11364);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (9492, 543, 1), (9493, 543, 1), (9494, 543, 1), (9495, 543, 1), (9496, 543, 1), (9497, 543, 1), (9524, 543, 1),
    (9525, 543, 1), (9607, 543, 1), (9608, 543, 1), (11362, 543, 1), (11363, 543, 1), (11364, 543, 1);
-- Serpentshrine Cavern
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 548 AND `quest_id` IN (9738, 11368, 11369, 11370, 11371);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (9738, 548, 1), (11368, 548, 1), (11369, 548, 1), (11370, 548, 1), (11371, 548, 1);
-- Tempest Keep
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 550 AND `quest_id` IN (
    10704, 10705, 10882, 11384, 11385, 11386, 11387, 11388, 11389);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10704, 550, 1), (10705, 550, 1), (10882, 550, 1), (11384, 550, 1), (11385, 550, 1), (11386, 550, 1),
    (11387, 550, 1), (11388, 550, 1), (11389, 550, 1);
-- The Arcatraz
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 552 AND `quest_id` IN (10445, 10662, 10663, 10664);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10445, 552, 1), (10662, 552, 1), (10663, 552, 1), (10664, 552, 1);
-- The Mechanar
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 554 AND `quest_id` IN (10257, 10882, 10946, 10947, 10959);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10257, 554, 1), (10882, 554, 1), (10946, 554, 1), (10947, 554, 1), (10959, 554, 1);
-- Sethekk Halls
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 556 AND `quest_id` IN (10165, 10216, 10218, 10977, 10981);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10165, 556, 1), (10216, 556, 1), (10218, 556, 1), (10977, 556, 1), (10981, 556, 1);
-- Black Temple
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 564 AND `quest_id` IN (10804, 10844, 10845, 11099);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10804, 564, 1), (10844, 564, 1), (10845, 564, 1), (11099, 564, 1);
-- Sunwell Plateau
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 580 AND `quest_id` IN (11488, 11490, 11492, 11677, 11679);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (11488, 580, 1), (11490, 580, 1), (11492, 580, 1), (11677, 580, 1), (11679, 580, 1);
-- The Eye of Eternity
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 616 AND `quest_id` = 13616;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (13616, 616, 1);
-- Icecrown Citadel
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 631 AND `quest_id` IN (
    13633, 13634, 13641, 13643, 13649, 13662, 13663, 13664, 13665, 13666, 13667, 13668, 13671, 13672);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (13633, 631, 1), (13634, 631, 1), (13641, 631, 1), (13643, 631, 1), (13649, 631, 1), (13662, 631, 1),
    (13663, 631, 1), (13664, 631, 1), (13665, 631, 1), (13666, 631, 1), (13667, 631, 1), (13668, 631, 1),
    (13671, 631, 1), (13672, 631, 1);
-- The Forge of Souls
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 632 AND `quest_id` IN (24500, 24507);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (24500, 632, 0), (24507, 632, 1);
-- Pit of Saron
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 658 AND `quest_id` = 24480;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (24480, 658, 1);
