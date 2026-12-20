-- One-off cleanup, run by hand against acore_chars (HeidiSQL or the mysql client).
-- NOT a pending update: in pending_db_characters the worldserver updater would run it during startup.
--
-- Keeps the last 3 days of combat-meter rows and deletes the older ones from dc_bench_spell and dc_bench_fight.
-- On 2026-12-14 the tables held 16 days (59.5M spell + 11.5M fight rows, 7.8 GB); this deletes about 38M spell
-- and 7.4M fight rows. The owner chose 3 days (2026-12-14). The live worldserver.conf has
-- DC.Bench.Meter.RetentionDays = 3, so after the next worldserver start the server's own 5-minute prune keeps
-- the tables at 3 days (about 3 GB at 5,000 bots).
--
-- fight_time has no index but grows with id (it is set at insert), so the procedure walks the primary key from
-- the oldest id in batches of 50,000 ids and stops at the first batch whose next row is inside the 3 days.
-- Each batch commits on its own (autocommit), so the live meter keeps inserting meanwhile, and a run that is
-- interrupted resumes where it stopped on the next execution. Re-runnable: a second run deletes nothing.
-- Expect 20-40 minutes. Avoid 01:45-03:00 UTC, when the nightly mysqldump reads acore_chars.
--
-- The .ibd files keep their size: InnoDB reuses the freed pages for new rows, so OPTIMIZE TABLE is not needed.

DROP PROCEDURE IF EXISTS `dc_bench_prune_keep_days`;
DELIMITER //
CREATE PROCEDURE `dc_bench_prune_keep_days`(IN keepDays INT UNSIGNED)
BEGIN
    DECLARE cutoff TIMESTAMP;
    DECLARE lo BIGINT UNSIGNED;
    DECLARE nextTime TIMESTAMP;
    DECLARE batchSize BIGINT UNSIGNED DEFAULT 50000;

    SET cutoff = NOW() - INTERVAL keepDays DAY;

    SELECT MIN(`id`) INTO lo FROM `dc_bench_spell`;
    spell_loop: WHILE lo IS NOT NULL DO
        DELETE FROM `dc_bench_spell` WHERE `id` >= lo AND `id` < lo + batchSize AND `fight_time` < cutoff;
        SET lo = lo + batchSize;
        SET nextTime = NULL;
        SELECT `fight_time` INTO nextTime FROM `dc_bench_spell` WHERE `id` >= lo ORDER BY `id` LIMIT 1;
        IF nextTime IS NULL OR nextTime >= cutoff THEN
            LEAVE spell_loop;
        END IF;
    END WHILE;

    SELECT MIN(`id`) INTO lo FROM `dc_bench_fight`;
    fight_loop: WHILE lo IS NOT NULL DO
        DELETE FROM `dc_bench_fight` WHERE `id` >= lo AND `id` < lo + batchSize AND `fight_time` < cutoff;
        SET lo = lo + batchSize;
        SET nextTime = NULL;
        SELECT `fight_time` INTO nextTime FROM `dc_bench_fight` WHERE `id` >= lo ORDER BY `id` LIMIT 1;
        IF nextTime IS NULL OR nextTime >= cutoff THEN
            LEAVE fight_loop;
        END IF;
    END WHILE;
END//
DELIMITER ;

CALL `dc_bench_prune_keep_days`(3);
DROP PROCEDURE IF EXISTS `dc_bench_prune_keep_days`;

-- Check: both oldest rows should be about 3 days old (rows left at the edge go with the server's own prune).
(SELECT 'dc_bench_spell' AS `table`, `id` AS `oldest_id`, `fight_time` AS `oldest_fight_time`
    FROM `dc_bench_spell` ORDER BY `id` LIMIT 1)
UNION ALL
(SELECT 'dc_bench_fight', `id`, `fight_time` FROM `dc_bench_fight` ORDER BY `id` LIMIT 1);
