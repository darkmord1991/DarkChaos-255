-- Undo of rev_1796410922034319500.sql: Wildheart Amber (380031) drops from the Ashenvale herbs at 2% again,
-- with the values the live rows had on 2026-12-25.

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (360010, 360011) AND `Item` = 380031;
INSERT INTO `gameobject_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
VALUES
(360010, 380031, 0, 2, 0, 1, 0, 1, 1, 'Wildheart Amber'),
(360011, 380031, 0, 2, 0, 1, 0, 1, 1, 'Wildheart Amber');
