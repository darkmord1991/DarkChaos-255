-- DC quests whose only objective is an event: 226930, 820041, 820044.
--
-- Each lists one event objective from AreaDescription ("Scarlet Crusade camp scouted", "Escort
-- Cryo-Engineer Sha'heen", "Mana-Tombs Stasis Chamber Investigated"), but none had
-- quest_template_addon.SpecialFlags 2 (EXPLORATION_OR_EVENT) and nothing credited the DC id. A quest
-- with no objective and no event flag completes the moment it is accepted
-- (Player::AddQuestAndCheckCompletion -> CanCompleteQuest), so each was a free turn-in: 226930 was
-- handed in by 199 characters without going near the camp. SmartAI action 15 is only accepted for
-- a quest that has the flag (SmartAIMgr skips the row otherwise), so the flag comes first.

-- ---------------------------------------------------------------------------
-- A) 226930 "After the Crusade", map 751 copy of Cata 26930. 26930 came over from the Cata import
--    without the flag or an area trigger (the Cata reference DB has no completion for it either), and
--    the copy inherited that. Its POI (objective index 16) is the Scarlet Crusade camp east of
--    Felstone Field, centred at (1876, -1332); map 751 has no area trigger there. The camp scouts
--    itself, wired like 13564 (Grimclaw): an out-of-combat line-of-sight event, player within 30 yd,
--    calls AreaExploredOrEventHappens for that player. OOC_LOS runs before the aggro check, and 30 yd
--    is beyond the camp's aggro range, so it fires as the player arrives. Three spawns carry it, one
--    of each entry, so the camp still scouts while some lie dead. A spawn's own script replaces its
--    entry script, so each repeats its entry's three rows as they are live.
-- ---------------------------------------------------------------------------
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` | 2 WHERE `ID` = 226930;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (-13069768, -13013915, -13013912) AND `source_type` = 0;
INSERT INTO `smart_scripts`
    (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,
     `event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param6`,
     `action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,
     `target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,
     `target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES
(-13069768, 0, 0, 0, 1, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 17175, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Medic - Out of Combat - Cast 17175'),
(-13069768, 0, 1, 0, 2, 0, 100, 1, 5, 95, 0, 0, 0, 0, 11, 11640, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Medic - Between 5-95% Health - Cast 11640 (No Repeat)'),
(-13069768, 0, 2, 0, 2, 0, 100, 1, 5, 20, 0, 0, 0, 0, 11, 17137, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Medic - Between 5-20% Health - Cast 17137 (No Repeat)'),
(-13069768, 0, 3, 0, 10, 0, 100, 0, 2, 30, 0, 0, 1, 0, 15, 226930, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Medic - OOC LoS player within 30 yd - Area Explored Or Event Happens (226930)'),
(-13013915, 0, 0, 0, 0, 0, 100, 0, 2000, 6000, 12000, 16000, 0, 0, 11, 15736, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Invoker - In Combat - Cast Arcane Missiles'),
(-13013915, 0, 1, 0, 0, 0, 100, 0, 8000, 11000, 12000, 20000, 0, 0, 11, 11975, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Invoker - In Combat - Cast Arcane Explosion'),
(-13013915, 0, 2, 0, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Invoker - Between 0-15% Health - Flee For Assist (No Repeat)'),
(-13013915, 0, 3, 0, 10, 0, 100, 0, 2, 30, 0, 0, 1, 0, 15, 226930, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Invoker - OOC LoS player within 30 yd - Area Explored Or Event Happens (226930)'),
(-13013912, 0, 0, 0, 0, 0, 100, 0, 0, 0, 2300, 3900, 0, 0, 11, 6660, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Hunter - In Combat CMC - Cast Shoot'),
(-13013912, 0, 1, 0, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Hunter - Between 0-15% Health - Flee For Assist (No Repeat)'),
(-13013912, 0, 2, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 17164, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Hunter - On Reset - Cast to summon Scarlet Hound'),
(-13013912, 0, 3, 0, 10, 0, 100, 0, 2, 30, 0, 0, 1, 0, 15, 226930, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
 'Scarlet Hunter - OOC LoS player within 30 yd - Area Explored Or Event Happens (226930)');

-- ---------------------------------------------------------------------------
-- B) 820041 "Someone Else's Hard Work Pays Off", copy of 10218, had no quest_template_addon row at
--    all. Sha'heen's escort credits its stored party (target 12, list 1 = the party of whoever
--    accepted 10218 from him) in action list 1967111; the copy is credited to the same list.
--    Appended as id 6 so the stock rows keep their order and timing.
--    NOT ENOUGH ON ITS OWN: the escort still only starts when someone accepts 10218 from Sha'heen,
--    and the questgiver for 820040-820044, Nexus-Prince Haramad 820004, has no spawn.
-- ---------------------------------------------------------------------------
DELETE FROM `quest_template_addon` WHERE `ID` = 820041;
INSERT INTO `quest_template_addon` (`ID`, `SpecialFlags`) VALUES (820041, 2);

DELETE FROM `smart_scripts` WHERE `entryorguid` = 1967111 AND `source_type` = 9 AND `id` = 6;
INSERT INTO `smart_scripts`
    (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,
     `event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param6`,
     `action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,
     `target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,
     `target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES
(1967111, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 15, 820041, 0, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0,
 'Cryo-Engineer Sha''heen - On Script - Quest Credit ''Someone Else''s Hard Work Pays Off'' (DC 820041)');

-- ---------------------------------------------------------------------------
-- C) 820044 "Stasis Chambers of the Mana-Tombs", copy of 10977, lost the flag (its addon row has
--    SpecialFlags 0). The Stasis Chamber 185519 credits the opener's party for 10977 when its state
--    changes; the copy gets the same row. Same questgiver caveat as 820041.
-- ---------------------------------------------------------------------------
UPDATE `quest_template_addon` SET `SpecialFlags` = `SpecialFlags` | 2 WHERE `ID` = 820044;

DELETE FROM `smart_scripts` WHERE `entryorguid` = 185519 AND `source_type` = 1 AND `id` = 2;
INSERT INTO `smart_scripts`
    (`entryorguid`,`source_type`,`id`,`link`,`event_type`,`event_phase_mask`,`event_chance`,`event_flags`,
     `event_param1`,`event_param2`,`event_param3`,`event_param4`,`event_param5`,`event_param6`,
     `action_type`,`action_param1`,`action_param2`,`action_param3`,`action_param4`,`action_param5`,`action_param6`,
     `target_type`,`target_param1`,`target_param2`,`target_param3`,`target_param4`,
     `target_x`,`target_y`,`target_z`,`target_o`,`comment`)
VALUES
(185519, 1, 2, 0, 70, 0, 100, 0, 2, 0, 0, 0, 0, 0, 15, 820044, 0, 0, 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0,
 'Mana Tombs Stasis Chamber - On Gameobject State Changed - Complete quest (DC 820044)');
