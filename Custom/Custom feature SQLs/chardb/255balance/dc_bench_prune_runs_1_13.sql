-- One-off cleanup, run by hand against acore_chars (HeidiSQL or the mysql client).
-- NOT a pending update: in pending_db_characters the worldserver updater would run it during startup.
--
-- Deletes combat-meter runs 1-13 (2026-11-15 .. 11-19): ~9.9M rows from dc_bench_spell and ~2.07M rows
-- from dc_bench_fight. Runs 14 and 15 are not touched (every DELETE also filters on run_id).
--
-- Works in batches of 50,000 ids, each committed on its own (autocommit), so the live meter keeps
-- inserting run-15 rows meanwhile, and a run that is interrupted resumes where it stopped on the next
-- execution. Re-runnable: a second run deletes nothing. Expect a few minutes.
-- Avoid 02:00-02:15 UTC, when the nightly mysqldump reads these tables.
--
-- The .ibd files keep their size: InnoDB reuses the freed pages for new run-15 rows (about 3 days of
-- inserts), so OPTIMIZE TABLE is not needed.

DROP PROCEDURE IF EXISTS `dc_bench_prune_runs`;
DELIMITER //
CREATE PROCEDURE `dc_bench_prune_runs`(IN maxRunId INT UNSIGNED)
BEGIN
    DECLARE lo BIGINT UNSIGNED;
    DECLARE hi BIGINT UNSIGNED;
    DECLARE batchSize BIGINT UNSIGNED DEFAULT 50000;

    SELECT MIN(`id`), MAX(`id`) INTO lo, hi FROM `dc_bench_spell` WHERE `run_id` <= maxRunId;
    WHILE lo IS NOT NULL AND lo <= hi DO
        DELETE FROM `dc_bench_spell` WHERE `id` BETWEEN lo AND lo + batchSize - 1 AND `run_id` <= maxRunId;
        SET lo = lo + batchSize;
    END WHILE;

    SELECT MIN(`id`), MAX(`id`) INTO lo, hi FROM `dc_bench_fight` WHERE `run_id` <= maxRunId;
    WHILE lo IS NOT NULL AND lo <= hi DO
        DELETE FROM `dc_bench_fight` WHERE `id` BETWEEN lo AND lo + batchSize - 1 AND `run_id` <= maxRunId;
        SET lo = lo + batchSize;
    END WHILE;
END//
DELIMITER ;

CALL `dc_bench_prune_runs`(13);
DROP PROCEDURE IF EXISTS `dc_bench_prune_runs`;

-- Check: both counts should be 0.
SELECT 'dc_bench_spell runs <= 13' AS `check`, COUNT(*) AS `rows_left` FROM `dc_bench_spell` WHERE `run_id` <= 13
UNION ALL
SELECT 'dc_bench_fight runs <= 13', COUNT(*) FROM `dc_bench_fight` WHERE `run_id` <= 13;
