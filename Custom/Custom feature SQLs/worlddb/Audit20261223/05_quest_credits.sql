-- 33 quests of the maps 750 to 753 can be finished: nothing gave the credit for their target (2026-12-23)
--
-- Givers, targets and quest items are there; only the script that counts was never copied. The ways come from the 5.4.8, Neltharion and BfA databases,
-- made simple: hit by the quest item's spell, clicked, talked to, killed. Not rebuilt: bears are not thrown, fawns not escorted, the elemental crucibles work in any order,
-- and accepting Twilight Skies (26388) counts as the flight. Needs 04_spell_targets.sql (the quest items find their targets only with it).
-- Quests: 13925, 13944, 14308, 24695, 25032, 25050, 25298, 25303, 25392, 25404, 25462, 25881, 26240, 26337, 26357, 26374, 26388, 26521, 26531, 26546, 26558, 26937, 26938, 26953, 26978, 27381, 27522, 28138, 28146, 28495, 28538, 28556, 29161.
-- Works after a restart. Undo: 05_quest_credits.revert.sql

-- clicks
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3639737, 3639736, 3639730, 3639738, 3640240, 3639999, 38571, 3642646, 3645085);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3639737, 56685, 1, 0),
(3639736, 56685, 1, 0),
(3639730, 56685, 1, 0),
(3639738, 56685, 1, 0),
(3640240, 56685, 1, 0),
(3639999, 56685, 1, 0),
(38571, 56685, 1, 0),
(3642646, 56685, 1, 0),
(3645085, 56685, 1, 0);
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216 WHERE `entry` IN (3639737, 3639736, 3639730, 3639738, 3640240, 3639999, 38571, 3642646, 3645085);

-- who may click or use
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceEntry` = 56685 AND `SourceGroup` IN (3639737, 3639736, 3639730, 3639738, 3640240, 3639999, 38571, 3642646, 3645085)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 11 AND `SourceEntry` IN (3639644, 202187, 202195, 202196, 202197));
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3639737, 56685, 0, 0, 9, 0, 25303, 0, 0, 0, 0, 0, '', 'Crucible of Earth - click only with quest 25303'),
(18, 3639736, 56685, 0, 0, 9, 0, 25303, 0, 0, 0, 0, 0, '', 'Crucible of Air - click only with quest 25303'),
(18, 3639730, 56685, 0, 0, 9, 0, 25303, 0, 0, 0, 0, 0, '', 'Crucible of Fire - click only with quest 25303'),
(18, 3639738, 56685, 0, 0, 9, 0, 25303, 0, 0, 0, 0, 0, '', 'Crucible of Water - click only with quest 25303'),
(18, 3640240, 56685, 0, 0, 9, 0, 25462, 0, 0, 0, 0, 0, '', 'Hyjal Bear Cub - click only with quest 25462'),
(18, 3640240, 56685, 0, 1, 9, 0, 29161, 0, 0, 0, 0, 0, '', 'Hyjal Bear Cub - click only with quest 29161'),
(18, 3639999, 56685, 0, 0, 9, 0, 25392, 0, 0, 0, 0, 0, '', 'Injured Fawn - click only with quest 25392'),
(18, 38571, 56685, 0, 0, 9, 0, 25050, 0, 0, 0, 0, 0, '', 'Steamwheedle Survivor - click only with quest 25050'),
(18, 3642646, 56685, 0, 0, 9, 0, 26374, 0, 0, 0, 0, 0, '', 'AWOL Grunt - click only with quest 26374'),
(18, 3645085, 56685, 0, 0, 9, 0, 26938, 0, 0, 0, 0, 0, '', 'Forsaken Trooper - click only with quest 26938'),
(22, 11, 3639644, 0, 0, 9, 0, 25298, 0, 0, 0, 0, 0, '', 'Twilight Servitor - freed only with quest 25298'),
(22, 11, 202187, 1, 0, 9, 0, 24695, 0, 0, 0, 0, 0, '', 'Bloodpetal Observation Lever - only with quest 24695'),
(22, 11, 202195, 1, 0, 9, 0, 24695, 0, 0, 0, 0, 0, '', 'Pterrordax Observation Lever - only with quest 24695'),
(22, 11, 202196, 1, 0, 9, 0, 24695, 0, 0, 0, 0, 0, '', 'Gorilla Observation Lever - only with quest 24695'),
(22, 11, 202197, 1, 0, 9, 0, 24695, 0, 0, 0, 0, 0, '', 'Diemetradon Observation Lever - only with quest 24695');

-- two talks whose option was hidden
UPDATE `gossip_menu_option` SET `OptionType` = 1, `OptionNpcFlag` = 1 WHERE `MenuID` IN (11659, 12034) AND `OptionID` = 0;

-- the levers of Nablya and the plague drum
UPDATE `gameobject_template` SET `type` = 10, `Data3` = 3000, `AIName` = 'SmartGameObjectAI' WHERE `entry` IN (202187, 202195, 202196, 202197);
DELETE FROM `gameobject_template` WHERE `entry` = 205069;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`, `size`, `Data0`, `Data1`, `Data2`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(205069, 0, 7470, 'Dithers\' Plague Drum', '', '', '', 1, 1, 0, 3000, '', '', 0);

-- kills
UPDATE `creature_template` SET `KillCredit1` = 39159 WHERE `entry` = 38968; -- quest 25032
UPDATE `creature_template` SET `KillCredit1` = 45089 WHERE `entry` = 3644433; -- quest 26937
UPDATE `creature_template` SET `KillCredit1` = 47752 WHERE `entry` = 4102374; -- quest 28146
UPDATE `creature_template` SET `KillCredit1` = 47752 WHERE `entry` = 4102375; -- quest 28146
UPDATE `creature_template` SET `KillCredit1` = 44777 WHERE `entry` = 3644482; -- quest 26953
UPDATE `creature_template` SET `KillCredit1` = 44777 WHERE `entry` = 3601822; -- quest 26953
UPDATE `creature_template` SET `KillCredit1` = 44777 WHERE `entry` = 3601824; -- quest 26953
UPDATE `creature_template` SET `KillCredit2` = 44777 WHERE `entry` = 3601817; -- quest 26953

-- scripts
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (
    3634424, 3636025, 3636061, 4142704, 4143067, 4143068, 4143069, 4148862, 4148864, 4148865, 4148867, 3639737, 3639736, 3639730, 3639738, 3640240, 3639999, 38571, 3642646, 3639933,
    3641499, 3645451, 3639644, 3650367, 3644622, 3644623, 3644624, 3644625);
DELETE FROM `smart_scripts` WHERE `id` IN (10, 11, 12) AND ((`source_type` = 0 AND `entryorguid` IN (38571, 3617878, 3634424, 3636025, 3636061, 3639644, 3639730, 3639736, 3639737, 3639738, 3639933, 3639999, 3640240, 3641499, 3642646, 3642777, 3644622, 3644623, 3644624, 3644625, 3645085, 3645451, 3650367, 3702071, 3702165, 3702237, 3734318, 4102269, 4102270, 4102503, 4102657, 4142536, 4142555, 4142704, 4143067, 4143068, 4143069, 4148187, 4148741, 4148742, 4148862, 4148864, 4148865, 4148867)) OR (`source_type` = 1 AND `entryorguid` IN (202187, 202195, 202196, 202197)));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3634424, 0, 10, 0, 8, 0, 100, 0, 65433, 0, 5000, 5000, 0, 0, 33, 3634424, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Broken-down Wagon Bunny - On Spellhit - Credit (quest 13944)'),
(3636025, 0, 10, 11, 8, 0, 100, 0, 68283, 0, 2000, 2000, 0, 0, 33, 3636025, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Secret Lab Fires - On Spellhit - Credit (quest 14308)'),
(3636025, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Secret Lab Fires - Linked - Despawn'),
(3636061, 0, 10, 11, 8, 0, 100, 0, 68283, 0, 2000, 2000, 0, 0, 33, 3636061, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Research Intern - On Spellhit - Credit (quest 14308)'),
(3636061, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Research Intern - Linked - Despawn'),
(4142536, 0, 10, 0, 8, 0, 100, 0, 79402, 0, 30000, 30000, 0, 0, 33, 42597, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Revantusk Stalker - On Spellhit - Credit (quest 26240)'),
(4142555, 0, 10, 0, 8, 0, 100, 0, 79402, 0, 30000, 30000, 0, 0, 33, 42597, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Revantusk Hexxer - On Spellhit - Credit (quest 26240)'),
(4142704, 0, 10, 11, 8, 0, 100, 0, 79513, 0, 2000, 2000, 0, 0, 33, 4142704, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Tiki Mask Fire Bunny - On Spellhit - Credit (quest 26357, 26521)'),
(4142704, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Tiki Mask Fire Bunny - Linked - Despawn'),
(4143067, 0, 10, 0, 8, 0, 100, 0, 80469, 0, 5000, 5000, 0, 0, 33, 4143067, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadra\'Alor Northwest Altar Bunny - On Spellhit - Credit (quest 26531, 26558)'),
(4143068, 0, 10, 0, 8, 0, 100, 0, 80469, 0, 5000, 5000, 0, 0, 33, 4143068, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadra\'Alor Southwest Altar Bunny - On Spellhit - Credit (quest 26531, 26558)'),
(4143069, 0, 10, 0, 8, 0, 100, 0, 80469, 0, 5000, 5000, 0, 0, 33, 4143069, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Shadra\'Alor East Altar Bunny - On Spellhit - Credit (quest 26531, 26558)'),
(4102657, 0, 10, 11, 8, 0, 100, 0, 80782, 0, 2000, 2000, 0, 0, 33, 43236, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Trained Razorbeak - On Spellhit - Credit (quest 26546)'),
(4102657, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Trained Razorbeak - Linked - Despawn'),
(4102269, 0, 10, 11, 8, 0, 100, 0, 88797, 0, 2000, 2000, 0, 0, 33, 47697, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Hillsbrad Miner - On Spellhit - Credit (quest 28138)'),
(4102269, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hillsbrad Miner - Linked - Despawn'),
(4102270, 0, 10, 11, 8, 0, 100, 0, 88797, 0, 2000, 2000, 0, 0, 33, 47697, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Hillsbrad Sentry - On Spellhit - Credit (quest 28138)'),
(4102270, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hillsbrad Sentry - Linked - Despawn'),
(4102503, 0, 10, 11, 8, 0, 100, 0, 88797, 0, 2000, 2000, 0, 0, 33, 47697, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Hillsbrad Foreman - On Spellhit - Credit (quest 28138)'),
(4102503, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hillsbrad Foreman - Linked - Despawn'),
(4148187, 0, 10, 11, 8, 0, 100, 0, 90679, 0, 2000, 2000, 0, 0, 33, 48684, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Hill Fawn - On Spellhit - Credit (quest 28495)'),
(4148187, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hill Fawn - Linked - Despawn'),
(4148741, 0, 10, 11, 8, 0, 100, 0, 90976, 0, 2000, 2000, 0, 0, 33, 48752, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SI:7 Operative - On Spellhit - Credit (quest 28538)'),
(4148741, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'SI:7 Operative - Linked - Despawn'),
(4148742, 0, 10, 11, 8, 0, 100, 0, 90976, 0, 2000, 2000, 0, 0, 33, 48752, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SI:7 Assassin - On Spellhit - Credit (quest 28538)'),
(4148742, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'SI:7 Assassin - Linked - Despawn'),
(4148862, 0, 10, 0, 8, 0, 100, 0, 91085, 0, 5000, 5000, 0, 0, 33, 4148862, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Sofera\'s Naze Credit - On Spellhit - Credit (quest 28556)'),
(4148864, 0, 10, 0, 8, 0, 100, 0, 91085, 0, 5000, 5000, 0, 0, 33, 4148864, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Corrahn\'s Dagger Credit - On Spellhit - Credit (quest 28556)'),
(4148865, 0, 10, 0, 8, 0, 100, 0, 91085, 0, 5000, 5000, 0, 0, 33, 4148865, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'The Headland Credit - On Spellhit - Credit (quest 28556)'),
(4148867, 0, 10, 0, 8, 0, 100, 0, 91085, 0, 5000, 5000, 0, 0, 33, 4148867, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gavin\'s Naze Credit - On Spellhit - Credit (quest 28556)'),
(3702071, 0, 10, 11, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734373, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonstalker Matriarch - On Spellhit - Credit (quest 13925)'),
(3702071, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonstalker Matriarch - Linked - Despawn'),
(3702165, 0, 10, 11, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734373, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Grizzled Thistle Bear - On Spellhit - Credit (quest 13925)'),
(3702165, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Grizzled Thistle Bear - Linked - Despawn'),
(3702237, 0, 10, 11, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734373, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonstalker Sire - On Spellhit - Credit (quest 13925)'),
(3702237, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Moonstalker Sire - Linked - Despawn'),
(3734318, 0, 10, 11, 8, 0, 100, 0, 65188, 0, 2000, 2000, 0, 0, 33, 3734373, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Whitetail Stag - On Spellhit - Credit (quest 13925)'),
(3734318, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 8000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Whitetail Stag - Linked - Despawn'),
(3639737, 0, 10, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 39741, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Crucible of Earth - On Spellclick - Credit'),
(3639736, 0, 10, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 39739, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Crucible of Air - On Spellclick - Credit'),
(3639730, 0, 10, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 39727, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Crucible of Fire - On Spellclick - Credit'),
(3639738, 0, 10, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 39740, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Crucible of Water - On Spellclick - Credit'),
(3640240, 0, 10, 11, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 40284, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Hyjal Bear Cub - On Spellclick - Credit'),
(3640240, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Hyjal Bear Cub - Linked - Despawn'),
(3639999, 0, 10, 11, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3640031, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Injured Fawn - On Spellclick - Credit'),
(3639999, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Injured Fawn - Linked - Despawn'),
(38571, 0, 10, 11, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 38576, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Steamwheedle Survivor - On Spellclick - Credit'),
(38571, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Steamwheedle Survivor - Linked - Despawn'),
(3642646, 0, 10, 11, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 3642893, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'AWOL Grunt - On Spellclick - Credit'),
(3642646, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'AWOL Grunt - Linked - Despawn'),
(3645085, 0, 10, 11, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 45090, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Forsaken Trooper - On Spellclick - Credit'),
(3645085, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 2500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Forsaken Trooper - Linked - Despawn'),
(3639933, 0, 10, 11, 62, 0, 100, 0, 11316, 0, 0, 0, 0, 0, 33, 40056, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Tyrus Blackhorn - On Gossip Select - Credit (quest 25404)'),
(3639933, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Tyrus Blackhorn - Linked - Close Gossip'),
(3641499, 0, 10, 11, 62, 0, 100, 0, 11524, 0, 0, 0, 0, 0, 33, 41510, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Warden - On Gossip Select - Credit (quest 25881)'),
(3641499, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Warden - Linked - Close Gossip'),
(3641499, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Lost Warden - Linked - Despawn'),
(3645451, 0, 10, 11, 62, 0, 100, 0, 12034, 0, 0, 0, 0, 0, 33, 45501, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Argus Highbeacon - On Gossip Select - Credit (quest 27381)'),
(3645451, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Argus Highbeacon - Linked - Close Gossip'),
(3642777, 0, 10, 11, 62, 0, 100, 0, 11659, 0, 0, 0, 0, 0, 33, 3642798, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bilgewater Foreman - On Gossip Select - Credit (quest 26337)'),
(3642777, 0, 11, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bilgewater Foreman - Linked - Close Gossip'),
(3639644, 0, 10, 11, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 39719, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Servitor - On Gossip Hello - Credit (quest 25298)'),
(3639644, 0, 11, 12, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Servitor - Linked - Close Gossip'),
(3639644, 0, 12, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 1500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Servitor - Linked - Despawn'),
(3650367, 0, 10, 0, 19, 0, 100, 0, 26388, 0, 0, 0, 0, 0, 33, 42977, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Friz Groundspin - On Quest Accepted - Credit (quest 26388)'),
(3617878, 0, 10, 0, 6, 0, 40, 0, 0, 0, 0, 0, 0, 0, 33, 45845, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Scourge Siege Engineer - On Death - Credit 45845 (quest 27522)'),
(3617878, 0, 11, 0, 6, 0, 40, 0, 0, 0, 0, 0, 0, 0, 33, 45846, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Scourge Siege Engineer - On Death - Credit 45846 (quest 27522)'),
(3644622, 0, 10, 0, 76, 0, 100, 0, 0, 205069, 12, 5000, 0, 0, 33, 44622, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, 0, 'Who Needs Cauldrons: Windmill - Drum near - Credit (quest 26978)'),
(3644623, 0, 10, 0, 76, 0, 100, 0, 0, 205069, 12, 5000, 0, 0, 33, 44623, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, 0, 'Who Needs Cauldrons: Silo - Drum near - Credit (quest 26978)'),
(3644624, 0, 10, 0, 76, 0, 100, 0, 0, 205069, 12, 5000, 0, 0, 33, 44624, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, 0, 'Who Needs Cauldrons: Ranch House - Drum near - Credit (quest 26978)'),
(3644625, 0, 10, 0, 76, 0, 100, 0, 0, 205069, 12, 5000, 0, 0, 33, 44625, 0, 0, 0, 0, 0, 18, 20, 0, 0, 0, 0, 0, 0, 0, 'Who Needs Cauldrons: Barn - Drum near - Credit (quest 26978)'),
(202187, 1, 10, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 38358, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Bloodpetal Observation Lever - On Use - Credit (quest 24695)'),
(202195, 1, 10, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 38520, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Pterrordax Observation Lever - On Use - Credit (quest 24695)'),
(202196, 1, 10, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 38519, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Gorilla Observation Lever - On Use - Credit (quest 24695)'),
(202197, 1, 10, 0, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 38521, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Diemetradon Observation Lever - On Use - Credit (quest 24695)');
