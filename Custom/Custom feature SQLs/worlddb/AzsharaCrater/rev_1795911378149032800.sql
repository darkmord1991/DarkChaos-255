-- DarkChaos: teleporter "Level Areas" menu follows the real leveling route, two Teleporter NPCs in Hyjal Frontier,
-- and the "Ashzara" typo in player-facing text (2026-11-29).
--
-- Why:
--   * Level Areas > The Sundered Wilds 80 - 130 held only "Jaina's Encampment (Alliance)", which lands at the
--     Sanctuary of Malorne in Hyjal Frontier (113-130). Horde had no entry, and nothing sent a level-80 character to
--     the towns the breadcrumb chain starts in. Cata Hyjal 80-130/40_faction_starts.sql designed 411/412/414/415,
--     but it never went live (its "Nordrassil" point at 5135,-1731 is really the Grove of Aessina).
--   * Level Areas > The Fallen Kingdom 130 - 160 held only "Strathholme Start" on the retired map 850. The map-751
--     arrivals existed only under Custom Locations (508-510, left unchanged).
--   * Players reach 130 in Hyjal Frontier, which had no Teleporter NPC.
--   * "Ashzara" instead of "Azshara" in Hervikus' subname, the menu, two guard lines and Hervikus' gossip.
--
-- What:
--   1. dc_teleporter: 401 renamed; 411 -> Lor'danel (Alliance); new 412 Bilgewater Harbor (Horde); 413 Molten Front
--      label gets its level; new 414 Sanctuary of Malorne; new 415 Nordrassil; 421 -> 7th Legion Base Camp
--      (Alliance); new 422 Undercity (Horde); new 423 Eastern Plaguelands. Arrivals reuse points that are live or
--      designed elsewhere: 40_ anchors (Teldira's plaza, Mixi's inn), the old 411, Custom Locations 508/509/510.
--      415 lands on the Nordrassil inn floor beside Sebelia (taxi node 424 sits on the same floor, z 1570).
--   2. Teleporter NPC 800002 at the Nordrassil inn (guid 9039000) and at the Firelands camp (guid 9039001).
--      Heights come from the NPCs standing around each spot (inn floor 1570.05-1570.14; camp plane through
--      Seraleth, Valtorin and Mirelle), not from an in-game .gps: check both once.
--   3. Text: creature_template 800009 subname, npc_text 62000/62001/800009, creature_text 800003 (0/0, 0/1).
--
-- Live: `.dc teleporter reload` (in game, GM) for the menu; `.reload npc_text` and `.reload creature_text` for the
-- texts; the two spawns and the subname need a worldserver restart. Re-runnable.

-- 1. Teleporter menu: Level Areas
UPDATE `dc_teleporter` SET `name` = 'Azshara Crater 1 - 80' WHERE `id` = 401;
UPDATE `dc_teleporter` SET `name` = 'The Molten Front (124+)' WHERE `id` = 413;
DELETE FROM `dc_teleporter` WHERE `id` IN (411, 412, 414, 415, 421, 422, 423);
INSERT INTO `dc_teleporter` (`id`, `parent`, `type`, `faction`, `security_level`, `comment`, `icon`, `name`, `map`,
`x`, `y`, `z`, `o`) VALUES
(411, 410, 2, 0, 0, 'Teldira plaza', 2, 'Lor''danel, Darkshore (Alliance, 80+)', 750, 7462.24, -326.55, 8.21, 3.194),
(412, 410, 2, 1, 0, 'Mixi''s inn', 2, 'Bilgewater Harbor, Azshara (Horde, 80+)', 750, 3527.24, -6518.98, 43.59, 0.122),
(414, 410, 2, -1, 0, 'Old 411', 2, 'Sanctuary of Malorne, Hyjal (113+)', 750, 4443.50, -2077.47, 1206.25, 4.712),
(415, 410, 2, -1, 0, 'Sebelia''s inn', 2, 'Nordrassil, Hyjal (113+)', 750, 5511.00, -3608.50, 1570.13, 1.117),
(421, 420, 2, 0, 0, 'As 510', 2, '7th Legion Base Camp (Alliance, 130+)', 751, -652.00, 1700.00, 31.37, 0.925),
(422, 420, 2, 1, 0, 'As 509', 2, 'Undercity (Horde, 130+)', 751, 1611.22, 244.50, -62.08, 4.634),
(423, 420, 2, -1, 0, 'As 508', 2, 'Eastern Plaguelands (152+)', 751, 2245.789, -5235.96, 75.365, 0.000);

-- 2. Teleporter NPCs in Hyjal Frontier
DELETE FROM `creature` WHERE `guid` IN (9039000, 9039001) AND `id` = 800002;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `position_x`, `position_y`,
`position_z`, `orientation`, `spawntimesecs`, `curhealth`, `Comment`) VALUES
(9039000, 800002, 750, 4923, 4923, 1, 1, 5507.50, -3602.00, 1570.12, 5.500, 300, 111864, 'Teleporter - Nordrassil'),
(9039001, 800002, 750, 4923, 4923, 1, 1, 4204.00, -2825.00, 1008.45, 3.900, 300, 111864, 'Teleporter - Firelands');

-- 3. "Ashzara" -> "Azshara"
UPDATE `creature_template` SET `subname` = 'Welcome to Azshara Crater' WHERE `entry` = 800009;
UPDATE `npc_text` SET `text0_0` = 'We''re here to protect all interests in Azshara Crater, '
    'and that''s none of your business.' WHERE `ID` = 62000;
UPDATE `npc_text` SET `text0_0` = 'Good morning! We''re here to protect all interests in Azshara Crater, '
    'and that''s a lot of work.' WHERE `ID` = 62001;
UPDATE `npc_text` SET `text0_0` = 'Greetings, $N! I am Hervikus, watcher of Azshara Crater.$B$B'
    'This ancient land pulses with chaotic energy. Strange creatures roam the depths, forgotten ruins hold dark '
    'secrets, and the crater itself defies all known magic.$B$BSpeak with me if you wish to begin your journey '
    'through these untamed lands. I shall be your guide.' WHERE `ID` = 800009;
UPDATE `npc_text` SET `text0_1` = `text0_0` WHERE `ID` = 800009;
UPDATE `creature_text` SET `Text` = 'We''re here to protect all interests in Azshara Crater, '
    'and that''s none of your business.' WHERE `CreatureID` = 800003 AND `GroupID` = 0 AND `ID` = 0;
UPDATE `creature_text` SET `Text` = 'Good morning! We''re here to protect all interests in Azshara Crater, '
    'and that''s a lot of work.' WHERE `CreatureID` = 800003 AND `GroupID` = 0 AND `ID` = 1;
