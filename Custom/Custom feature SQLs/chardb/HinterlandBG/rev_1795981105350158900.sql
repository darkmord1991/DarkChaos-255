-- dc_mplus_scores feeds every ranked Mythic+ leaderboard, but nothing wrote it after 2025-11-21. Rebuild it
-- from the run log, the way the run manager writes it again: every run counts toward total_runs, only a
-- completed one sets best_level. map_id 0 rows come from the simulate-run debug command and are left out.
DELETE FROM `dc_mplus_scores`;
INSERT INTO `dc_mplus_scores` (`character_guid`, `season_id`, `map_id`, `best_level`, `best_score`, `last_run_ts`, `total_runs`)
SELECT `character_guid`, `season_id`, `map_id`,
    MAX(IF(`success` = 1, `keystone_level`, 0)), MAX(`score`), UNIX_TIMESTAMP(MAX(`completed_at`)), COUNT(*)
FROM `dc_mplus_runs`
WHERE `map_id` <> 0
GROUP BY `character_guid`, `season_id`, `map_id`;
