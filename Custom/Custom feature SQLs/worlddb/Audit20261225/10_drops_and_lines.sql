-- Quest items that only one kind of enemy dropped on the copied classic zones (maps 751 and 753) (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 10_drops_and_lines_revert.sql
--
-- The copies of these enemies lost the quest item they drop in the source database. Example: Righteous Indignation asks for
-- 30 Mossflayer Eyes, and of 81 trolls in Zul'Mashar only one carried them. 9 creatures, 6 quests:
--
--   24995   Off the Scales              now also Vile Fin Murloc (16 places)
--   27479   Righteous Indignation       now also Mossflayer Scout, Shadowhunter, Cannibal, Warlord Thresh'jin (80 places)
--   27977   Recon Essentials            now also Dark Iron Steamsmith (28 places, the spyglass)
--   28312   Latent Demons of the Land   now also Flamekin Spitter, Flamekin Rager (49 places)
--   28444   Latent Demons of the Land   the same two
--   28484   The Heart of the Matter     now also Cave Yeti (18 places)
--   751012  Vile Fin Scales             now also Vile Fin Murloc (16 places)
--
-- Part 2: Yi-Mo Longbrow (rescued in Krasarang) and the kite Mishi were silent where they should speak. Both lines are
-- the original ones; three more lines of Yi-Mo are in no source, so he says the last one 4 s after the rescue and leaves.
--
-- Chances and amounts are those of the source; the Vile Fin Murloc gets the 40 % of the other murlocs of that shore.

DELETE FROM `creature_loot_template` WHERE `Entry` = 3608560 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3608560, 61313, 0, 69.607, 1, 1, 0, 2, 2, 'Mossflayer Scout - Mossflayer Eye');

DELETE FROM `creature_loot_template` WHERE `Entry` = 3608561 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3608561, 61313, 0, 65.037, 1, 1, 0, 2, 2, 'Mossflayer Shadowhunter - Mossflayer Eye');

DELETE FROM `creature_loot_template` WHERE `Entry` = 3608562 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3608562, 61313, 0, 69.269, 1, 1, 0, 2, 2, 'Mossflayer Cannibal - Mossflayer Eye');

DELETE FROM `creature_loot_template` WHERE `Entry` = 3610822 AND `Item` = 61313 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(3610822, 61313, 0, 32.835, 1, 1, 0, 2, 2, 'Warlord Thresh''jin - Mossflayer Eye');

DELETE FROM `creature_loot_template` WHERE `Entry` = 4101541 AND `Item` = 2859 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4101541, 2859, 0, 40, 1, 1, 0, 1, 1, 'Vile Fin Murloc - Vile Fin Scale');

DELETE FROM `creature_loot_template` WHERE `Entry` = 4102248 AND `Item` = 64380 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4102248, 64380, 0, 59.99, 1, 1, 0, 1, 1, 'Cave Yeti - Beating Yeti Heart');

DELETE FROM `creature_loot_template` WHERE `Entry` = 4305840 AND `Item` = 18960 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4305840, 18960, 0, 12.773, 1, 1, 0, 1, 1, 'Dark Iron Steamsmith - Lookout''s Spyglass');

DELETE FROM `creature_loot_template` WHERE `Entry` = 4309776 AND `Item` = 63423 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4309776, 63423, 0, 100, 1, 1, 0, 1, 3, 'Flamekin Spitter - Fallen Flamekin');

DELETE FROM `creature_loot_template` WHERE `Entry` = 4309779 AND `Item` = 63423 AND `Reference` = 0 AND `GroupId` = 0;
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4309779, 63423, 0, 100, 1, 1, 0, 1, 3, 'Flamekin Rager - Fallen Flamekin');

-- The two lines

DELETE FROM `creature_text` WHERE `CreatureID` = 58410 AND `GroupID` = 0 AND `ID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(58410, 0, 0, 'I''m going to my room. Feel free to tell my aunt about how you "heroically" saved me from myself or whatever.', 12, 0, 100, 0, 0, 0, 57080, 0, 'Yi-Mo Longbrow');

DELETE FROM `creature_text` WHERE `CreatureID` = 64244 AND `GroupID` = 0 AND `ID` = 0;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(64244, 0, 0, 'Caw!', 12, 0, 100, 0, 0, 0, 67749, 0, 'Mishi');

DELETE FROM `smart_scripts` WHERE `entryorguid` = 5841000 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5841000, 9, 0, 0, 0, 0, 100, 0, 4000, 4000, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Yi-Mo Longbrow - Script - Say Text 0');
