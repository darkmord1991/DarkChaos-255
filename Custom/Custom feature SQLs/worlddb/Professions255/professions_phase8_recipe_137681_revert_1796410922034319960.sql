-- Undo of rev_1796410922034319300.sql: gives the 15 Broken Isles creatures their Recipe: Bloodtotem
-- Saddle Blanket (137681) drop back, with the values the live rows had on 2026-12-24.

DELETE FROM `creature_loot_template` WHERE `Entry` = 95290 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 96307 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 96410 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 96423 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 97093 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101700 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101793 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101794 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101808 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101832 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101833 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 102729 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 102736 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 104323 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 104328 AND `Item` = 137681;
INSERT INTO `creature_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
VALUES
(95290, 137681, 0, 1.15609, 0, 1, 0, 1, 1, NULL),
(96307, 137681, 0, 1, 0, 1, 0, 1, 1, NULL),
(96410, 137681, 0, 0.0025531, 0, 1, 0, 1, 1, NULL),
(96423, 137681, 0, 1.7747, 0, 1, 0, 1, 1, NULL),
(97093, 137681, 0, 0.445236, 0, 1, 0, 1, 1, NULL),
(101700, 137681, 0, 0.311287, 0, 1, 0, 1, 1, NULL),
(101793, 137681, 0, 2.20653, 0, 1, 0, 1, 1, NULL),
(101794, 137681, 0, 1, 0, 1, 0, 1, 1, NULL),
(101808, 137681, 0, 0.10225, 0, 1, 0, 1, 1, NULL),
(101832, 137681, 0, 0.0087198, 0, 1, 0, 1, 1, NULL),
(101833, 137681, 0, 0.0191516, 0, 1, 0, 1, 1, NULL),
(102729, 137681, 0, 0.007091, 0, 1, 0, 1, 1, NULL),
(102736, 137681, 0, 0.0119879, 0, 1, 0, 1, 1, NULL),
(104323, 137681, 0, 2.52048, 0, 1, 0, 1, 1, NULL),
(104328, 137681, 0, 1.50773, 0, 1, 0, 1, 1, NULL);
