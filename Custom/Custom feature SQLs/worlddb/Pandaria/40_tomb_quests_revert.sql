-- Undo of 40_tomb_quests.sql: only the image of Lorewalker Cho gives and takes these quests again.

DELETE FROM `creature_queststarter` WHERE `id` = 60795 AND `quest` IN (30796, 30797, 30798, 30799, 30800, 30801, 30802, 30935);
DELETE FROM `creature_questender` WHERE `id` = 60795 AND `quest` IN (30795, 30796, 30797, 30798, 30799, 30800, 30801, 30802);
