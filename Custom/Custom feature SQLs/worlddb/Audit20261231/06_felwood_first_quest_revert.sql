-- Undo of 06_felwood_first_quest.sql: Nature and Nurture without a quest giver again.
DELETE FROM `creature_queststarter` WHERE `id` = 3748126 AND `quest` = 28229;
