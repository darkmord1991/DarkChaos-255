-- DarkChaos: the dungeon quest follower (Universal Quest Master 700100) offers and takes the crater dungeon
-- contracts 301000-301049 inside their dungeons (2026-11-29).
--
-- APPLY TOGETHER WITH the worldserver build that contains the pool check in
-- src/server/scripts/DC/DungeonQuests/npc_universal_quest_master.cpp (IsQuestOfferedToday). Without it the
-- follower lists every mapped contract, also the ones not active today, and their accept window closes silently.
--
-- What:
--   1. 700100 becomes a second starter and ender of the 50 contracts. PoolMgr moves the starter rows of BOTH
--      NPCs in and out with the daily rotation (mQuestCreatureRelation holds every starter of a pooled quest), so
--      the follower offers exactly the contracts Rizzlo Ledgerwick offers today. Turn-in is not pooled.
--   2. dc_dungeon_quest_mapping: each contract mapped to its dungeon map, so the follower lists it there. Six
--      bosses are summoned by script and have no spawn row; their maps come from the dungeon:
--      Mutanus 43, Vazruden 543, Epoch Hunter 560, Aeonus 269, Harbinger Skyriss 552, Cyanigosa 608.
--      The DungeonQuest reward/statistics hooks only act on 700101-708999, so these get no tokens.
-- Live: worldserver restart (pooled starters and the follower cache load at startup). Re-runnable.

DELETE FROM `creature_queststarter` WHERE `id` = 700100 AND `quest` BETWEEN 301000 AND 301049;
INSERT INTO `creature_queststarter` (`id`, `quest`)
SELECT 700100, `ID` FROM `quest_template` WHERE `ID` BETWEEN 301000 AND 301049;
DELETE FROM `creature_questender` WHERE `id` = 700100 AND `quest` BETWEEN 301000 AND 301049;
INSERT INTO `creature_questender` (`id`, `quest`)
SELECT 700100, `ID` FROM `quest_template` WHERE `ID` BETWEEN 301000 AND 301049;

DELETE FROM `dc_dungeon_quest_mapping` WHERE `quest_id` BETWEEN 301000 AND 301049;
INSERT INTO `dc_dungeon_quest_mapping` (`quest_id`, `dungeon_id`, `enabled`) VALUES
(301000, 389, 1), (301001, 43, 1), (301002, 36, 1), (301003, 33, 1), (301004, 48, 1),
(301005, 47, 1), (301006, 90, 1), (301007, 189, 1), (301008, 189, 1), (301009, 129, 1),
(301010, 189, 1), (301011, 70, 1), (301012, 189, 1), (301013, 209, 1), (301014, 349, 1),
(301015, 109, 1), (301016, 230, 1), (301017, 230, 1), (301018, 429, 1), (301019, 429, 1),
(301020, 429, 1), (301021, 229, 1), (301022, 289, 1), (301023, 329, 1), (301024, 543, 1),
(301025, 542, 1), (301026, 547, 1), (301027, 546, 1), (301028, 558, 1), (301029, 560, 1),
(301030, 556, 1), (301031, 540, 1), (301032, 545, 1), (301033, 555, 1), (301034, 554, 1),
(301035, 553, 1), (301036, 269, 1), (301037, 552, 1), (301038, 585, 1), (301039, 574, 1),
(301040, 576, 1), (301041, 601, 1), (301042, 619, 1), (301043, 600, 1), (301044, 608, 1),
(301045, 604, 1), (301046, 599, 1), (301047, 575, 1), (301048, 578, 1), (301049, 602, 1);
