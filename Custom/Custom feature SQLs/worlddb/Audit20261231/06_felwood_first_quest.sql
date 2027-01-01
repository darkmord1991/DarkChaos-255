-- Felwood (map 750): Nature and Nurture (28229) gets its quest giver (2026-12-31)
--
-- File Audit20261230/09 opened the quest and gave it a turn-in, but no giver. So nobody could take it, and Buzzers for Baby (28219),
-- Seeking Soil (28220) and Singin' in the Sun (28222), which need it, stayed closed as well. Isural Forestsworn already stands
-- at the moonwell in Whisperwind Grove (spawn 15830114), as in Cataclysm; only this row was missing.
-- Takes effect at the next start. Can be run again. Undo: 06_felwood_first_quest_revert.sql.

DELETE FROM `creature_queststarter` WHERE `id` = 3748126 AND `quest` = 28229;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(3748126, 28229);
