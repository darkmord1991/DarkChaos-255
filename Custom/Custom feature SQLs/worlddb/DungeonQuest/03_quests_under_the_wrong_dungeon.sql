-- =====================================================================
-- Universal Quest Master (700100): quests that stood under the wrong dungeon
-- ---------------------------------------------------------------------
-- 1. 45 rows go: the same quest already stands under its right dungeon as well.
-- 2. 37 quests move to their right dungeon (38 rows go, 38 new rows).
-- 3. 150 rows go: the quest belongs to no dungeon. 135 of them are quests of the Argent Tournament that stood
--    under Naxxramas, Icecrown Citadel and the Eye of Eternity.
--
-- Checked by the zone of the quest and by the maps where its enemies, objects and items are found.
-- Only the list of the quest master changes. The quests themselves and their other givers stay as they are.
--
-- Naxxramas (533), Icecrown Citadel (631) and Blackwing Lair (469) have no dungeon quests left after this. The
-- server then logs "has no quest mappings" for each of them: expected. Daily and weekly quests stay.
--
-- Takes effect after a restart, or with `.reload dc_dungeon_quests`. Can be run again.
-- Undo: 03_quests_under_the_wrong_dungeon_undo.sql
-- =====================================================================

-- 1. The right row is there already
-- Zul'Farrak: belongs to Gnomeregan (90)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 209 AND `quest_id` = 2841;
-- Blackrock Depths: belongs to Scholomance (289)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 230 AND `quest_id` = 4771;
-- Stratholme: belongs to Dire Maul (429)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 329 AND `quest_id` = 8990;
-- Dire Maul: belongs to Scholomance (289)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 429 AND `quest_id` = 5529;
-- Naxxramas: belongs to Temple of Ahn'Qiraj (531)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 533 AND `quest_id` = 8801;
-- The Black Morass: belongs to Old Hillsbrad Foothills (560)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 269 AND `quest_id` IN (10282, 10283, 10284, 11378);
-- The Black Morass: belongs to Hyjal Summit (534)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 269 AND `quest_id` IN (10445, 10468, 10469, 10470, 10471);
-- The Arcatraz: belongs to Hyjal Summit (534)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 552 AND `quest_id` = 10445;
-- Hellfire Ramparts: belongs to The Shattered Halls (540)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 543 AND `quest_id` IN (
    9492, 9493, 9494, 9495, 9496, 9497, 9524, 9525, 11363, 11364);
-- Hellfire Ramparts: belongs to The Blood Furnace (542)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 543 AND `quest_id` IN (9607, 9608, 11362);
-- Tempest Keep: belongs to The Botanica (553)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 550 AND `quest_id` IN (11384, 11385);
-- The Mechanar: belongs to The Botanica (553)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 554 AND `quest_id` = 10257;
-- The Mechanar: belongs to Black Temple (564)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 554 AND `quest_id` IN (10946, 10947, 10959);
-- Sethekk Halls: belongs to Mana-Tombs (557)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 556 AND `quest_id` IN (10165, 10216, 10218, 10977, 10981);
-- Sunwell Plateau: belongs to Magisters' Terrace (585)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 580 AND `quest_id` IN (11488, 11490, 11492);
-- The Forge of Souls: belongs to Pit of Saron (658)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 632 AND `quest_id` = 24507;
-- The Forge of Souls: belongs to Halls of Reflection (668)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 632 AND `quest_id` = 24500;
-- Pit of Saron: belongs to Halls of Reflection (668)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 658 AND `quest_id` = 24480;

-- 2. Moved
-- The Black Morass -> Old Hillsbrad Foothills: Return to Andormu, Nice Hat...
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (269, 560) AND `quest_id` IN (10285, 12513, 12515);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10285, 560, 1), (12513, 560, 1), (12515, 560, 1);
-- The Black Morass -> Hyjal Summit: the rings of the Scale of the Sands; the way into Hyjal, like 10445
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (269, 534) AND `quest_id` IN (
    10460, 10461, 10462, 10463, 10464, 10465, 10466, 10467, 10472, 10473, 10474, 10475, 11103, 11104, 11105, 11106,
    13432);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10460, 534, 1), (10461, 534, 1), (10462, 534, 1), (10463, 534, 1), (10464, 534, 1), (10465, 534, 1),
    (10466, 534, 1), (10467, 534, 1), (10472, 534, 1), (10473, 534, 1), (10474, 534, 1), (10475, 534, 1),
    (11103, 534, 1), (11104, 534, 1), (11105, 534, 1), (11106, 534, 1), (13432, 534, 1);
-- Naxxramas -> Ulduar: the way to Algalon
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (533, 603) AND `quest_id` IN (
    13604, 13606, 13607, 13611, 13631);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (13604, 603, 1), (13606, 603, 1), (13607, 603, 1), (13611, 603, 1), (13631, 603, 1);
-- Serpentshrine Cavern -> The Steamvault: Wanted: The Warlord's Treatise, Coilfang Myrmidons
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (545, 548) AND `quest_id` IN (11370, 11371);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (11370, 545, 1), (11371, 545, 1);
-- Serpentshrine Cavern -> The Underbog: Wanted: A Black Stalker Egg
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (546, 548) AND `quest_id` = 11369;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (11369, 546, 1);
-- Serpentshrine Cavern -> The Slave Pens: Wanted: The Heart of Quagmirran
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (547, 548) AND `quest_id` = 11368;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (11368, 547, 1);
-- Serpentshrine Cavern -> The Underbog and The Slave Pens: Lost in Action (its people are in both)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (546, 547, 548) AND `quest_id` = 9738;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (9738, 546, 1), (9738, 547, 1);
-- Tempest Keep -> The Arcatraz: Seer Udalo, two Wanted quests
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (550, 552) AND `quest_id` IN (10705, 11388, 11389);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10705, 552, 1), (11388, 552, 1), (11389, 552, 1);
-- Tempest Keep and The Mechanar -> The Arcatraz: Harbinger of Doom
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (550, 552, 554) AND `quest_id` = 10882;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10882, 552, 1);
-- Tempest Keep -> The Mechanar: two Wanted quests; half of the Arcatraz key (10704 stays under 553 too)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` IN (550, 554) AND `quest_id` IN (10704, 11386, 11387);
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
    (10704, 554, 1), (11386, 554, 1), (11387, 554, 1);

-- 3. No dungeon at all
-- Naxxramas: Argent Tournament
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 533 AND `quest_id` IN (
    13600, 13603, 13625, 13627, 13654, 13669, 13670, 13673, 13674, 13675, 13676, 13677, 13678, 13679, 13680, 13681,
    13682, 13684, 13685, 13686, 13687, 13688, 13689, 13690, 13691, 13693, 13694, 13695, 13696, 13697, 13699, 13700,
    13701, 13702, 13703, 13704, 13705, 13706, 13707, 13708, 13709, 13710, 13711, 13713, 13714, 13715, 13716, 13717,
    13718, 13719, 13720, 13721, 13722, 13723, 13724, 13725, 13726, 13727, 13728, 13729, 13731, 13732, 13733, 13734,
    13735, 13736, 13737, 13738, 13739, 13740, 13741, 13742, 13743, 13744, 13745, 13746, 13747, 13748, 13749, 13750,
    13752, 13753, 13754, 13755, 13756, 13757, 13758, 13759, 13760, 13761, 13762, 13763, 13764, 13765, 13767, 13768,
    13769, 13770, 13771, 13772, 13773, 13774, 13775, 13776, 13777, 13778, 13779, 13780, 13781, 13782, 13783, 13784,
    13785, 13786, 13787, 13788, 13789, 13790, 13791, 13793, 13794, 13795);
-- The Eye of Eternity: Argent Tournament
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 616 AND `quest_id` = 13616;
-- Icecrown Citadel: Argent Tournament
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 631 AND `quest_id` IN (
    13633, 13634, 13641, 13643, 13663, 13664, 13665, 13666, 13667, 13668, 13671, 13672);
-- Icecrown Citadel: a test quest; Gaining Acceptance (Searing Gorge)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 631 AND `quest_id` IN (13649, 13662);
-- Naxxramas: Cenarion Battlegear (Silithus); The Sword and the Sea (Crystalsong Forest)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 533 AND `quest_id` IN (8800, 13692);
-- Blackwing Lair: Separation Anxiety (The Hinterlands)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 469 AND `quest_id` = 7849;
-- Hyjal Summit: A Strange Vision (Area 52)
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 534 AND `quest_id` = 11037;
-- The Arcatraz: Shadowmoon Valley
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 552 AND `quest_id` IN (10662, 10663, 10664);
-- Black Temple: Shadowmoon Valley, Blade's Edge Mountains
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 564 AND `quest_id` IN (10804, 10844, 10845, 11099);
-- Sunwell Plateau: Borean Tundra
DELETE FROM `dc_dungeon_quest_mapping` WHERE `dungeon_id` = 580 AND `quest_id` IN (11677, 11679);
