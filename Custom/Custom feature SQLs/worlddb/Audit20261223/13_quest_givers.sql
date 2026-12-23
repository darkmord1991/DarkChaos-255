-- Quest givers players cannot talk to, quests nobody takes back, and quests that paid without being done (2026-12-23)
--
-- 1. Eighteen quests hang on creatures that are hostile to every player: Black Tooth Hovel in the Burning Steppes, Bixy Buzzsaw, Eekle Eekle.
-- 2. Ten quests had no one to hand them in to; three more had no giver (27894 for the Horde, 27930, 25412).
-- 3. 34 quests carry Cataclysm's auto-complete flag (65536). There it opens the reward window in the field, here it pays the reward without the work,
--    and the six arena quests of the Crucible of Carnage could not even be accepted. The flag goes, our quest popup (dc_quest_auto_complete) keeps the window in the field.
-- 4. Three walk-up credits waited for a hostile player although the creature is friendly: Gormungan (14385, my mistake in 11_quest_drops.sql), the hatchlings and roaches of the Isle of Thunder (32227, 32541, 32489, 32547).
-- Made simple: no disguise needed at Black Tooth Hovel; the cutlets for Thorg'izog count when you get within 30 yards of him, or kill him, and the giver pays; the Sentinel's Game counts on accepting, like the Warden's Game;
-- the nectar for Aviana counts at the burial circle; two Steaming Furies are killed instead of prayed at.
-- Works after a restart. Undo: 13_quest_givers.revert.sql

-- 1. friendly quest givers (48316, the other Thorg'izog, stays hostile: 28321 and 28455 want him dead)
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` IN (48085, 48133); -- Quartermaster Kaoshin, General Thorg'izog of the trial quests
UPDATE `creature_template` SET `faction` = 83 WHERE `entry` = 67554; -- Bixy Buzzsaw, 32236 to 32238: as the other goblins there
UPDATE `creature_template` SET `faction` = 1801 WHERE `entry` = 56358; -- Eekle Eekle, 29942: as Chief Kah Kah

-- the cutlets for the hostile Thorg'izog
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 48316;
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 48316 WHERE `ID` IN (28317, 28450);
UPDATE `quest_template` SET `RequiredNpcOrGoCount1` = 1 WHERE `ID` IN (28317, 28450);
UPDATE `quest_template` SET `ObjectiveText1` = 'Cutlets brought to General Thorg''izog' WHERE `ID` IN (28317, 28450);
UPDATE `quest_template` SET `LogDescription` = 'Bring the Slider Cider-Marinated Cutlets close to General Thorg''izog at Firegut Furnace in Burning Steppes, then return to Colonel Troteman.' WHERE `ID` = 28317;
UPDATE `quest_template` SET `LogDescription` = 'Bring the Slider Cider-Marinated Cutlets close to General Thorg''izog at Firegut Furnace in Burning Steppes, then return to Eitrigg.' WHERE `ID` = 28450;
DELETE FROM `creature_questender` WHERE `id` = 48316 AND `quest` IN (28317, 28450);
DELETE FROM `creature_questender` WHERE (`id` = 48307 AND `quest` = 28317) OR (`id` = 48569 AND `quest` = 28450);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(48307, 28317),
(48569, 28450); -- Troteman, Eitrigg

-- 2. takers and givers
DELETE FROM `creature_questender` WHERE (`id` = 48085 AND `quest` = 28435) OR (`id` = 4308436 AND `quest` = 27985) OR (`id` = 4314625 AND `quest` = 28061) OR (`id` = 4314625 AND `quest` = 28062) OR (`id` = 46654 AND `quest` = 27858) OR (`id` = 46654 AND `quest` = 27898) OR (`id` = 3639933 AND `quest` = 25411) OR (`id` = 3641005 AND `quest` = 25663);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(48085, 28435),
(4308436, 27985),
(4314625, 28061),
(4314625, 28062),
(46654, 27858),
(46654, 27898),
(3639933, 25411),
(3641005, 25663); -- Kaoshin, Zamael Lunthistle, Overseer Oilfist, Rhea, Tyrus Blackhorn, Choluna
DELETE FROM `creature_queststarter` WHERE (`id` = 46654 AND `quest` = 27894) OR (`id` = 46654 AND `quest` = 27930) OR (`id` = 3639933 AND `quest` = 25412);
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(46654, 27894),
(46654, 27930),
(3639933, 25412); -- Rhea, Tyrus Blackhorn
DELETE FROM `gameobject_questender` WHERE (`id` = 206336 AND `quest` = 27709) OR (`id` = 206336 AND `quest` = 27886);
INSERT INTO `gameobject_questender` (`id`, `quest`) VALUES
(206336, 27709),
(206336, 27886); -- Marble Slab
UPDATE `gameobject_template` SET `AIName` = 'SmartGameObjectAI' WHERE `entry` = 206336;
UPDATE `quest_template_addon` SET `NextQuestID` = 27895 WHERE `ID` = 27894; -- the Horde's own next quest
UPDATE `quest_template_addon` SET `NextQuestID` = 27896 WHERE `ID` = 27895;
UPDATE `quest_template_addon` SET `NextQuestID` = 27897 WHERE `ID` = 27896;

-- the nectar at Aviana's Burial Circle: an invisible marker
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 41079;
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 41079;
DELETE FROM `creature` WHERE `guid` = 3886311 AND `id` = 41079;
INSERT INTO `creature` (`guid`, `id`, `map`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `MovementType`, `Comment`) VALUES
(3886311, 41079, 750, 1, 1, 0, 4940.89, -2642.27, 1429.74, 0, 120, 0, 0, 'quest 25663');
UPDATE `creature_template` SET `KillCredit1` = 38253 WHERE `entry` = 38254; -- Steaming Fury, 24706
UPDATE `quest_template` SET `LogDescription` = 'Weaken 2 Steaming Furies at the Golakka Hot Springs, so that Maximillian of Northshire can speak to them.' WHERE `ID` = 24706;

-- 3. no reward without the work
UPDATE `quest_template` SET `Flags` = `Flags` & ~65536 WHERE `ID` IN (24704, 24705, 24706, 24707, 27588, 27590, 27793, 27829, 27830, 27831, 27858, 27863, 27864, 27865, 27866, 27867, 27868, 27887, 27894, 27895, 27896, 27898, 27985, 28061, 28062, 28246, 28252, 28279, 28434, 28435, 28440, 28637, 28838, 28839);
DELETE FROM `dc_quest_auto_complete` WHERE `quest_id` IN (24704, 24705, 24706, 24707, 27588, 27590, 27793, 27829, 27830, 27831, 27858, 27863, 27864, 27865, 27866, 27867, 27868, 27887, 27894, 27895, 27896, 27898, 27985, 28061, 28062, 28246, 28252, 28279, 28434, 28435, 28440, 28637, 28838, 28839);
INSERT INTO `dc_quest_auto_complete` (`quest_id`, `enabled`, `comment`) VALUES
(24704, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(24705, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(24706, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(24707, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27588, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27590, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27793, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27829, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27830, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27831, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27858, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27863, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27864, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27865, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27866, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27867, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27868, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27887, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27894, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27895, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27896, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27898, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(27985, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28061, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28062, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28246, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28252, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28279, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28434, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28435, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28440, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28637, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28838, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23'),
(28839, 1, 'Cata import: AUTOCOMPLETE flag removed 2026-12-23');

-- the arena: the champion has to die (27866 already gives its credit by script)
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 46944 WHERE `ID` = 27863; -- Hurp'derp
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 46945 WHERE `ID` = 27864; -- Torg Drakeflayer
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 46946 WHERE `ID` = 27865; -- Sully Kneecapper
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 46947 WHERE `ID` = 27866; -- Cadaver Collage
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 46948 WHERE `ID` = 27867; -- Lord Geoffery Tulvan
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 46949 WHERE `ID` = 27868; -- Emberscar the Devourer
UPDATE `quest_template` SET `RequiredNpcOrGoCount1` = 1 WHERE `ID` IN (27863, 27864, 27865, 27866, 27867, 27868);

-- scripts
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (41079, 46654, 48316) AND `id` IN (30, 31);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `comment`) VALUES
(46654, 0, 30, 0, 19, 0, 100, 0, 27858, 0, 0, 0, 0, 33, 46654, 0, 7, 0, 'DC quest giver: Rhea fetches the egg: credit'),
(46654, 0, 31, 0, 19, 0, 100, 0, 27898, 0, 0, 0, 0, 33, 46654, 0, 7, 0, 'DC quest giver: Rhea fetches the egg: credit'),
(48316, 0, 30, 0, 10, 0, 100, 0, 2, 30, 3000, 3000, 1, 33, 48316, 0, 7, 0, 'DC quest giver: cutlets brought to Thorg''izog'),
(41079, 0, 30, 0, 10, 0, 100, 0, 1, 12, 3000, 3000, 1, 33, 41079, 0, 7, 0, 'DC quest giver: nectar at the burial circle');
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND `entryorguid` IN (206336) AND `id` IN (30, 31);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `comment`) VALUES
(206336, 1, 30, 0, 19, 0, 100, 0, 27709, 0, 0, 0, 0, 33, 46398, 0, 7, 0, 'DC quest giver: the Sentinel''s Game: credit'),
(206336, 1, 31, 0, 19, 0, 100, 0, 27886, 0, 0, 0, 0, 33, 46398, 0, 7, 0, 'DC quest giver: the Sentinel''s Game: credit');
DELETE FROM `smart_scripts` WHERE `source_type` = 9 AND `entryorguid` IN (4694800) AND `id` IN (30, 31);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `action_type`, `action_param1`, `action_param2`, `target_type`, `target_param1`, `comment`) VALUES
(4694800, 9, 30, 0, 0, 0, 100, 0, 1000, 1000, 0, 0, 0, 19, 832, 0, 1, 0, 'DC quest giver: Lord Geoffery Tulvan can be fought');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` IN (41079, 48316);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 31, 48316, 0, 0, 9, 0, 28317, 0, 0, 0, 0, 0, '', 'DC: cutlets only on quest 28317'),
(22, 31, 48316, 0, 1, 9, 0, 28450, 0, 0, 0, 0, 0, '', 'DC: cutlets only on quest 28450'),
(22, 31, 41079, 0, 0, 9, 0, 25663, 0, 0, 0, 0, 0, '', 'DC: nectar only on quest 25663');

-- 4. walk-up credits for players the creature is not hostile to
UPDATE `smart_scripts` SET `event_param1` = 1 WHERE `entryorguid` = 3636297 AND `source_type` = 0 AND `id` = 30 AND `event_type` = 10;
UPDATE `smart_scripts` SET `event_param1` = 1 WHERE `entryorguid` = 69128 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 10;
UPDATE `smart_scripts` SET `event_param1` = 1 WHERE `entryorguid` = 69234 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 10;
