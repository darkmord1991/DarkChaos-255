-- ===========================================================================
-- Pandaria (map 870) step 1 -- `team` condition on quest phase rules.
--
-- dc_quest_phase.team: 0 = both factions, 1 = Alliance, 2 = Horde (the
-- character's own faction). Needed for the two gunship arrivals and the
-- Kun-Lai faction hubs. Existing rules get 0, so nothing changes for them.
--
-- !! Needs the worldserver build whose QuestPhaseLayer.cpp reads `team`. !!
-- That build also reads the table without the column, and an older build
-- never selects it, so either order works; deploy the build first anyway.
--
-- Guarded: re-runnable. Revert: 01_quest_phase_team_revert.sql.
-- ===========================================================================
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_quest_phase' AND `COLUMN_NAME` = 'team'), 'DO 0', 'ALTER TABLE `dc_quest_phase` ADD COLUMN `team` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT ''0 both, 1 Alliance, 2 Horde'' AFTER `quest2_status_mask`, DROP PRIMARY KEY, ADD PRIMARY KEY (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`, `team`)') INTO @dc_qp_team_stmt;
PREPARE `dc_qp_team_alter` FROM @dc_qp_team_stmt;
EXECUTE `dc_qp_team_alter`;
DEALLOCATE PREPARE `dc_qp_team_alter`;
