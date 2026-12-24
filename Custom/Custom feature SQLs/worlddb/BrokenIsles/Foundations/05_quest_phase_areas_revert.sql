-- ===========================================================================
-- Revert of 05_quest_phase_areas.sql: drops dc_quest_phase.areas again.
--
-- Rules with an area list are deleted with it: without the column they would
-- hold on the whole map. Rules without a list stay as they are.
-- Guarded: re-runnable.
-- ===========================================================================
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_quest_phase' AND `COLUMN_NAME` = 'areas'), 'DELETE FROM `dc_quest_phase` WHERE `areas` <> ''''', 'DO 0') INTO @dc_qp_areas_stmt;
PREPARE `dc_qp_areas_alter` FROM @dc_qp_areas_stmt;
EXECUTE `dc_qp_areas_alter`;
DEALLOCATE PREPARE `dc_qp_areas_alter`;
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_quest_phase' AND `COLUMN_NAME` = 'areas'), 'ALTER TABLE `dc_quest_phase` DROP COLUMN `areas`', 'DO 0') INTO @dc_qp_areas_stmt;
PREPARE `dc_qp_areas_alter` FROM @dc_qp_areas_stmt;
EXECUTE `dc_qp_areas_alter`;
DEALLOCATE PREPARE `dc_qp_areas_alter`;
