-- =============================================================================
-- Undo of 2026_12_25_04_three_rares_one_hour.sql: five and ten minutes again
-- =============================================================================

UPDATE `creature` SET `spawntimesecs` = 300 WHERE `id` IN (49822, 3654322) AND `guid` IN (9744216, 15301101)
  AND `spawntimesecs` = 3600;

UPDATE `creature` SET `spawntimesecs` = 600 WHERE `id` = 45401 AND `guid` = 14220185 AND `spawntimesecs` = 3600;
