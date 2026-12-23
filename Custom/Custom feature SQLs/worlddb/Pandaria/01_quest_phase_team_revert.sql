-- ===========================================================================
-- Revert of 01_quest_phase_team.sql: drops dc_quest_phase.team again.
--
-- Delete the rules that use a team first: without the column they would
-- apply to both factions, and two rules that differ only in team would
-- collide in the primary key (the ALTER then fails and changes nothing).
-- Guarded: re-runnable.
-- ===========================================================================
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_quest_phase' AND `COLUMN_NAME` = 'team'), 'ALTER TABLE `dc_quest_phase` DROP PRIMARY KEY, DROP COLUMN `team`, ADD PRIMARY KEY (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`)', 'DO 0') INTO @dc_qp_team_stmt;
PREPARE `dc_qp_team_alter` FROM @dc_qp_team_stmt;
EXECUTE `dc_qp_team_alter`;
DEALLOCATE PREPARE `dc_qp_team_alter`;
