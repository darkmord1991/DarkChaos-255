-- Aviana's Guardian joust quests (map 750, Farden Talonshrike 3640578):
-- 25523 Flight in the Firelands, 25525 Wave One, 25544 Wave Two, 25560 Egg Wave, 29177 Vigilance on Wings (daily).
-- No character could finish them: the Guardians could not be ridden, and nothing gave credit for flying into a target.
--
-- The scripts are in src/server/scripts/DC/MountHyjal/zone_mount_hyjal.cpp. Both parts are needed, the order does not
-- matter: this file alone only makes the Guardians clickable.
--
-- DarkChaos: the mount flies freely. The original "Flap" button (spell 74183) needs a client patch.

-- The 8 standing Guardians: a click calls the player's own mount (npc_dc_avianas_guardian).
UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216, `ScriptName` = 'npc_dc_avianas_guardian'
WHERE `entry` IN (3640720, 3640723);

-- The core removes the click flag from a creature without a row here. The script stops the spell itself.
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3640720, 3640723);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(3640720, 46598, 1, 0),
(3640723, 46598, 1, 0);

-- Clickable only while the player has one of the quests: 9 = quest in progress, 28 = objectives done, not handed in.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (3640720, 3640723);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 3640720, 46598, 0, 0, 9, 0, 25523, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25523 in progress'),
(18, 3640720, 46598, 0, 1, 28, 0, 25523, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25523 objectives done'),
(18, 3640720, 46598, 0, 2, 9, 0, 25525, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25525 in progress'),
(18, 3640720, 46598, 0, 3, 28, 0, 25525, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25525 objectives done'),
(18, 3640720, 46598, 0, 4, 9, 0, 25544, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25544 in progress'),
(18, 3640720, 46598, 0, 5, 28, 0, 25544, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25544 objectives done'),
(18, 3640720, 46598, 0, 6, 9, 0, 25560, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25560 in progress'),
(18, 3640720, 46598, 0, 7, 28, 0, 25560, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25560 objectives done'),
(18, 3640720, 46598, 0, 8, 9, 0, 29177, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 29177 in progress'),
(18, 3640720, 46598, 0, 9, 28, 0, 29177, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 29177 objectives done'),
(18, 3640723, 46598, 0, 0, 9, 0, 25523, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25523 in progress'),
(18, 3640723, 46598, 0, 1, 28, 0, 25523, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25523 objectives done'),
(18, 3640723, 46598, 0, 2, 9, 0, 25525, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25525 in progress'),
(18, 3640723, 46598, 0, 3, 28, 0, 25525, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25525 objectives done'),
(18, 3640723, 46598, 0, 4, 9, 0, 25544, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25544 in progress'),
(18, 3640723, 46598, 0, 5, 28, 0, 25544, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25544 objectives done'),
(18, 3640723, 46598, 0, 6, 9, 0, 25560, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25560 in progress'),
(18, 3640723, 46598, 0, 7, 28, 0, 25560, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 25560 objectives done'),
(18, 3640723, 46598, 0, 8, 9, 0, 29177, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 29177 in progress'),
(18, 3640723, 46598, 0, 9, 28, 0, 29177, 0, 0, 0, 0, 0, '', 'Aviana''s Guardian - quest 29177 objectives done');

-- The mount the player rides (summoned only, no spawns).
-- VehicleId 70 = the Oculus drakes: a stock vehicle for free flight. The original 701 is made for the Flap button and
--   does not let the rider jump.
-- unit_flags 512 = creatures cannot attack it. The birds cannot fight, but their riders can and pull all who come close.
UPDATE `creature_template` SET `VehicleId` = 70, `minlevel` = 113, `maxlevel` = 113, `unit_flags` = `unit_flags` | 512, `ScriptName` = 'npc_dc_avianas_guardian_mount'
WHERE `entry` = 3640719;

DELETE FROM `creature_template_movement` WHERE `CreatureId` = 3640719;
INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(3640719, 1, 1, 1, 0, 0, 0, NULL);

-- 55971 = Eagle Flight: flight, +200% flight speed, no knock back (as on the Stormcrest Eagle and the war rider).
DELETE FROM `creature_template_addon` WHERE `entry` = 3640719;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(3640719, 0, 0, 0, 0, 0, 0, '55971');

-- Texts (type 42 = large text that only this player sees).
DELETE FROM `creature_text` WHERE `CreatureID` IN (3640719, 3640720, 3640723);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3640719, 0, 0, 'Fly into your targets to strike them with the lance!', 42, 0, 100, 0, 0, 0, 0, 0, 'Aviana''s Guardian - on mount'),
(3640719, 1, 0, 'Aviana''s Guardian will not leave the hatchery. Turn back, or she will let you go!', 42, 0, 100, 0, 0, 0, 0, 0, 'Aviana''s Guardian - too far away'),
(3640720, 0, 0, 'Take a Twilight Firelance from the weapon rack and equip it first!', 42, 0, 100, 0, 0, 0, 0, 0, 'Aviana''s Guardian - click without a lance'),
(3640723, 0, 0, 'Take a Twilight Firelance from the weapon rack and equip it first!', 42, 0, 100, 0, 0, 0, 0, 0, 'Aviana''s Guardian - click without a lance');

-- Wave One and Wave Two asked for the original creatures, which do not exist on this map.
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 3639835 WHERE `ID` = 25525 AND `RequiredNpcOrGo1` = 39835;
UPDATE `quest_template` SET `RequiredNpcOrGo1` = 3640660 WHERE `ID` = 25544 AND `RequiredNpcOrGo1` = 40660;

-- There is no Flap button.
UPDATE `quest_template`
SET `LogDescription` = REPLACE(`LogDescription`, 'Press the flap button to flap your mount''s wings!', 'Steer her up and down freely, like a flying mount.'),
    `QuestCompletionLog` = REPLACE(`QuestCompletionLog`, 'Press the flap button to flap your mount''s wings!', 'Steer her up and down freely, like a flying mount.')
WHERE `ID` IN (25523, 25525, 25544, 25560, 29177);
