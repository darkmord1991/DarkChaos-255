-- DarkChaos professions: Wildheart Amber (380031) drops from the Ashenvale herbs at 10% instead of 2%.
-- Quest 303037 "What the Fire Spared" (Herbalism 500, level 113) asks for two. At 2% that is about 100 herbs,
-- and only the 75 Cinderbloom and Stormvine nodes in Ashenvale give amber (conditions: zone 4931).
-- Live on 2026-12-25: 74 characters had the quest open, 2 had finished it. At 10% two amber take about 20 herbs.
-- 360010 = Cinderbloom (3802747), 360011 = Stormvine (3802748). The zone conditions stay as they are, so herbs
-- in other zones still give no amber. The 35% on the seven Ashenvale rares stays too.
-- Re-running gives the same result. professions_amber_drop_revert_1796410922034319980.sql undoes it.
-- Active after the next server start.

DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (360010, 360011) AND `Item` = 380031;
INSERT INTO `gameobject_loot_template`
(`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`)
VALUES
(360010, 380031, 0, 10, 0, 1, 0, 1, 1, 'Wildheart Amber'),
(360011, 380031, 0, 10, 0, 1, 0, 1, 1, 'Wildheart Amber');
