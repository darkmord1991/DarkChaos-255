-- Halls of Origination (map 644): two Errors.log lines from the 2026-12-17 09:14 start on the minipc. Re-runnable.
--
-- 1. "Creature (Entry: N) has invalid creature family (53)" for the beetles Venomous Skitterer 39440 / 49286,
--    Blistering Scarab 40310 / 49294 and Jeweled Scarab 40458, 42556 / 49297, 49306 (normal / heroic). Family 53 is
--    Cata's Beetle; this client's CreatureFamily.dbc ends at 46. The loader already zeroes it in memory
--    (ObjectMgr.cpp:1160), so this only makes the table say what the server does. 03_creature_templates.sql copies
--    Cata's value: re-running 03_ needs this file again.
-- 2. "Creature (Entry: 49941) has assigned gossip menu 12518, but npcflag does not include UNIT_NPC_FLAG_GOSSIP".
--    Brann Bronzebeard 49941 waits at the repository after Anraphet; Cata's 49941 is the turn-in of 28753 Doing it the
--    Hard Way. Menu 12518 had no gossip_menu row (Cata: TextID 17606 "Good work with them constructs, ..."; the
--    npc_text row is here already). Gossip flag added next to the questgiver flag, as Cata's gossip-plus-quest NPCs.
--    The quest itself and his creature_questender row come with 15_quests.sql (quest port fork).
--
-- Undo: 16_errors_log_fixes_revert.sql.
UPDATE `creature_template` SET `family` = 0
    WHERE `entry` IN (39440, 49286, 40310, 49294, 40458, 42556, 49297, 49306) AND `family` = 53;

DELETE FROM `gossip_menu` WHERE `MenuID` = 12518 AND `TextID` = 17606;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(12518, 17606);
UPDATE `creature_template` SET `npcflag` = `npcflag` | 1 WHERE `entry` = 49941;

-- Report
SELECT 'family 53 left on the 8 beetles (want 0)' AS `check`, CAST(COUNT(*) AS CHAR) AS `result`
    FROM `creature_template` WHERE `entry` IN (39440, 49286, 40310, 49294, 40458, 42556, 49297, 49306) AND `family` = 53
UNION ALL SELECT 'gossip_menu 12518 rows (want 1)', CAST(COUNT(*) AS CHAR) FROM `gossip_menu` WHERE `MenuID` = 12518
UNION ALL SELECT 'npc_text 17606 (want 1)', CAST(COUNT(*) AS CHAR) FROM `npc_text` WHERE `ID` = 17606
UNION ALL SELECT '49941 npcflag (want 3)', CAST(`npcflag` AS CHAR) FROM `creature_template` WHERE `entry` = 49941;
