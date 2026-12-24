-- Pandaria, Kun-Lai Summit: Lorewalker Cho himself also gives and takes the quests in the tombs of the emperors
--
-- Staying Connected (30795) and the eight quests after it (30796 to 30802, 30935) hang on the image of Cho (61297),
-- which stands for 60 seconds after the Tongue of Ba-Shon was used. Abandoning one of them takes the Tongue away, and
-- then nobody gives the quest or the Tongue again: the chain, and the quests behind 30935, were lost for that player.
-- Now the Cho who gives 30795 (60795) offers and takes them too. The image works as before.
-- Read at the server start. Can be run twice. Undo: 40_tomb_quests_revert.sql

DELETE FROM `creature_queststarter` WHERE `id` = 60795 AND `quest` IN (30796, 30797, 30798, 30799, 30800, 30801, 30802, 30935);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(60795, 30796), -- An End to Everything
(60795, 30797), -- It Was Almost Alive
(60795, 30798), -- Breaking the Emperor's Shield
(60795, 30799), -- The Tomb of Shadows
(60795, 30800), -- Stealing Their Thunder King
(60795, 30801), -- Lessons from History
(60795, 30802), -- Chasing the Storm
(60795, 30935); -- Fisherman's Tale

DELETE FROM `creature_questender` WHERE `id` = 60795 AND `quest` IN (30795, 30796, 30797, 30798, 30799, 30800, 30801, 30802);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(60795, 30795), -- Staying Connected
(60795, 30796), -- An End to Everything
(60795, 30797), -- It Was Almost Alive
(60795, 30798), -- Breaking the Emperor's Shield
(60795, 30799), -- The Tomb of Shadows
(60795, 30800), -- Stealing Their Thunder King
(60795, 30801), -- Lessons from History
(60795, 30802); -- Chasing the Storm
