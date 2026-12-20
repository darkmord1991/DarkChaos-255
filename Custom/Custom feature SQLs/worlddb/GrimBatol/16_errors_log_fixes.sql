-- Grim Batol (map 670): "Creature (Entry: 43070) has non-existing faction template (2245)" (Errors.log, minipc
-- start of 2026-12-17 09:14). Re-runnable.
--
-- Lower Kill Trigger Stalker 43070 (5 spawns) carries Cata's faction template 2245, which this client's
-- FactionTemplate.dbc does not have. Unlike a bad family, the loader does not correct a missing faction
-- (ObjectMgr.cpp:1087 only logs), so every faction lookup on these five stalkers fails at run time.
-- No DC script or SmartAI uses 43070; it is an invisible trigger (flags_extra 0x80) that cannot be selected
-- (unit_flags 0x02000000). It gets 35 (friendly to all), like the other passive stalkers of the Cata instances
-- (15214, 32520, 44586, ...), so neither players nor bots ever react to it.
-- 03_creature_templates.sql copies Cata's value: re-running 03_ needs this file again.
--
-- Undo: 16_errors_log_fixes_revert.sql.
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 43070 AND `faction` = 2245;

-- Report
SELECT '43070 faction (want 35)' AS `check`, CAST(`faction` AS CHAR) AS `result`
    FROM `creature_template` WHERE `entry` = 43070;
