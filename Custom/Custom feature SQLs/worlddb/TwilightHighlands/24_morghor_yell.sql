-- DarkChaos: Twilight Highlands (map 753) fix 24 - Warchief Mor'ghor's aggro yell, 2026-12-14
--
-- Mor'ghor (43189) calls actionlist 4318900 on aggro; its only row is a TALK of his group 0 ("This pathetic
-- revolution ends here!") aimed at the invoker (target type 7, as imported from cata_world in 08_smartai.sql). When
-- a creature starts the fight, SMART_ACTION_TALK makes that creature the speaker; it has no group 0, so the line is
-- lost and Errors.log gets a missing-text error each time (51 in the night of 2026-12-13/14). The line has no $n,
-- so it needs no addressee: target self (1).
--
-- Takes effect after `.reload smart_scripts` or a worldserver restart. Re-runnable. Re-apply after a regenerated
-- 08_smartai.sql. Revert: 24_morghor_yell_revert.sql.

UPDATE `smart_scripts` SET `target_type` = 1
WHERE `entryorguid` = 4318900 AND `source_type` = 9 AND `id` = 0 AND `action_type` = 1;
