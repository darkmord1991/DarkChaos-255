-- ===========================================================================
-- Broken Isles (map 1220) -- `areas` list on quest phase rules.
--
-- dc_quest_phase.areas: AreaTable ids, separated by spaces. The rule holds
-- only while the player is in one of them or in an area inside it (a zone id
-- means the whole zone). Empty = the whole map, as before: every existing
-- rule gets the empty list, so nothing changes for them.
--
-- Rules in different parts of a map can share one bit that way. The primary
-- key stays: one rule has one list, so the same quests with the same bit in
-- two places are one row with both areas.
--
-- Needs the worldserver build whose QuestPhaseLayer.cpp reads `areas`. That
-- build also reads the table without the column, and an older build never
-- selects it. But an older build would apply a rule WITH areas on the whole
-- map, so such rows come after the build.
--
-- Guarded: re-runnable. Revert: 05_quest_phase_areas_revert.sql.
-- ===========================================================================
SELECT IF(EXISTS (SELECT 1 FROM `information_schema`.`COLUMNS` WHERE `TABLE_SCHEMA` = DATABASE() AND `TABLE_NAME` = 'dc_quest_phase' AND `COLUMN_NAME` = 'areas'), 'DO 0', 'ALTER TABLE `dc_quest_phase` ADD COLUMN `areas` VARCHAR(255) CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '''' COMMENT ''area ids, separated by spaces; empty = the whole map'' AFTER `team`') INTO @dc_qp_areas_stmt;
PREPARE `dc_qp_areas_alter` FROM @dc_qp_areas_stmt;
EXECUTE `dc_qp_areas_alter`;
DEALLOCATE PREPARE `dc_qp_areas_alter`;
