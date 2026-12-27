-- Scholomance (map 822): the rules "only if" that the copy lacked, and the bots know its bosses.
-- For acore_world. No build. Takes effect at the next start. Safe to run twice. Way back: 10_behaviour_and_boss_credits_undo.sql

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceId` = 0 AND `SourceEntry` = 5700000;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND ((`SourceEntry` IN (17179, 17190, 27201) AND `ElseGroup` = 20) OR (`SourceEntry` = 27203 AND `ElseGroup` = 21));
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` IN (5700003, 5700004) AND `id` IN (9, 10)) OR (`entryorguid` = 5700009 AND `id` = 7));
-- 1. Darkmaster Gandling appeared five seconds after his room was loaded, now again only after the six bosses of the lower floor.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 11, 5700000, 0, 0, 13, 1, 1, 6, 0, 0, 0, 0, '', 'Darkmaster Gandling (map 822) - appears when his six bosses are dead');
-- 2. Ras Frostwhisper (Boon of Life) and the trigger of Kormok can be hit by their spells here too. The stock rows stay as they are.
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 17190, 0, 20, 31, 0, 3, 5700031, 0, 0, 0, 0, '', 'Target Ras Frostwhisper (map 822)'),
(13, 3, 17179, 0, 20, 31, 0, 3, 5700031, 0, 0, 0, 0, '', 'Target Ras Frostwhisper (map 822)'),
(13, 2, 27201, 0, 20, 31, 0, 3, 5700043, 0, 0, 0, 0, '', 'Target Kormok Trigger (map 822)'),
(13, 2, 27203, 0, 21, 31, 0, 3, 5700043, 0, 0, 0, 0, '', 'Target Kormok Trigger (map 822)');
-- 3. The gossip mark of the lecture room as in today's stock dungeon: gone in a fight.
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(5700003, 0, 9, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vectus - On Aggro - Remove Gossip Flag'),
(5700003, 0, 10, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Vectus - On Evade - Add Gossip Flag'),
(5700004, 0, 9, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marduk Blackpool - On Aggro - Remove Gossip Flag'),
(5700004, 0, 10, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0, 82, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Marduk Blackpool - On Evade - Add Gossip Flag'),
(5700009, 0, 7, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Scholomance Student - On Aggro - Remove Gossip Flag');
-- 4. The kill credit of the thirteen bosses. Needs the rows 3799 to 3837 of the table file DungeonEncounter.dbc on the server.
DELETE FROM `instance_encounters` WHERE `entry` BETWEEN 3799 AND 3837;
INSERT INTO `instance_encounters` (`entry`, `creditType`, `creditEntry`, `lastEncounterDungeon`, `comment`) VALUES
(3799, 0, 5700029, 0, 'Scholomance 822 (normal) - Kirtonos the Herald'),
(3800, 0, 5700026, 0, 'Scholomance 822 (normal) - Jandice Barov'),
(3801, 0, 5700040, 0, 'Scholomance 822 (normal) - Rattlegore'),
(3802, 0, 5700004, 0, 'Scholomance 822 (normal) - Marduk Blackpool'),
(3803, 0, 5700003, 0, 'Scholomance 822 (normal) - Vectus'),
(3804, 0, 5700031, 0, 'Scholomance 822 (normal) - Ras Frostwhisper'),
(3805, 0, 5700028, 0, 'Scholomance 822 (normal) - Instructor Malicia'),
(3806, 0, 5700035, 0, 'Scholomance 822 (normal) - Doctor Theolen Krastinov'),
(3807, 0, 5700033, 0, 'Scholomance 822 (normal) - Lorekeeper Polkelt'),
(3808, 0, 5700030, 0, 'Scholomance 822 (normal) - The Ravenian'),
(3809, 0, 5700027, 0, 'Scholomance 822 (normal) - Lord Alexei Barov'),
(3810, 0, 5700025, 0, 'Scholomance 822 (normal) - Lady Illucia Barov'),
(3811, 0, 5700000, 0, 'Scholomance 822 (normal) - Darkmaster Gandling'),
(3812, 0, 5700029, 0, 'Scholomance 822 (heroic) - Kirtonos the Herald'),
(3813, 0, 5700026, 0, 'Scholomance 822 (heroic) - Jandice Barov'),
(3814, 0, 5700040, 0, 'Scholomance 822 (heroic) - Rattlegore'),
(3815, 0, 5700004, 0, 'Scholomance 822 (heroic) - Marduk Blackpool'),
(3816, 0, 5700003, 0, 'Scholomance 822 (heroic) - Vectus'),
(3817, 0, 5700031, 0, 'Scholomance 822 (heroic) - Ras Frostwhisper'),
(3818, 0, 5700028, 0, 'Scholomance 822 (heroic) - Instructor Malicia'),
(3819, 0, 5700035, 0, 'Scholomance 822 (heroic) - Doctor Theolen Krastinov'),
(3820, 0, 5700033, 0, 'Scholomance 822 (heroic) - Lorekeeper Polkelt'),
(3821, 0, 5700030, 0, 'Scholomance 822 (heroic) - The Ravenian'),
(3822, 0, 5700027, 0, 'Scholomance 822 (heroic) - Lord Alexei Barov'),
(3823, 0, 5700025, 0, 'Scholomance 822 (heroic) - Lady Illucia Barov'),
(3824, 0, 5700000, 0, 'Scholomance 822 (heroic) - Darkmaster Gandling'),
(3825, 0, 5700029, 0, 'Scholomance 822 (Mythic) - Kirtonos the Herald'),
(3826, 0, 5700026, 0, 'Scholomance 822 (Mythic) - Jandice Barov'),
(3827, 0, 5700040, 0, 'Scholomance 822 (Mythic) - Rattlegore'),
(3828, 0, 5700004, 0, 'Scholomance 822 (Mythic) - Marduk Blackpool'),
(3829, 0, 5700003, 0, 'Scholomance 822 (Mythic) - Vectus'),
(3830, 0, 5700031, 0, 'Scholomance 822 (Mythic) - Ras Frostwhisper'),
(3831, 0, 5700028, 0, 'Scholomance 822 (Mythic) - Instructor Malicia'),
(3832, 0, 5700035, 0, 'Scholomance 822 (Mythic) - Doctor Theolen Krastinov'),
(3833, 0, 5700033, 0, 'Scholomance 822 (Mythic) - Lorekeeper Polkelt'),
(3834, 0, 5700030, 0, 'Scholomance 822 (Mythic) - The Ravenian'),
(3835, 0, 5700027, 0, 'Scholomance 822 (Mythic) - Lord Alexei Barov'),
(3836, 0, 5700025, 0, 'Scholomance 822 (Mythic) - Lady Illucia Barov'),
(3837, 0, 5700000, 0, 'Scholomance 822 (Mythic) - Darkmaster Gandling');
