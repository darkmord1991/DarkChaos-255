-- DarkChaos: Cata quest and item spells, round 4 (2026-12-20): world side
--
-- Goes with the round-4 Spell.dbc / SpellItemEnchantment.dbc / SkillLineAbility.dbc (17 spells from 4.3.4, the
-- Arcanum's enchant 4209 and a companion row for the Tiny Flamefly). Apply it only once those DBCs are on the
-- server, then restart the worldserver (templates, SmartAI and conditions load at startup).
-- Mechanics follow Project Neltharion (4.3.4) unless a comment says otherwise.
-- Re-runnable. Revert: 02_cata_spell_ports.revert.sql (run it alone).

-- 26657 Hard Falls (map 646): the Opal Stonethrowers (43586) throw boulders (81632) at Stone Drakes (42522).
--    A hit drake hides for 60 s and a grounded copy (142522) falls, lies stunned for 15-60 s and can be
--    killed for credit (KillCredit1 42522). Stone Drakes no longer carry the Fallen Drake stun (84160) from
--    spawn: cata_world gave it to every drake, which froze the 32 patrolling ones in the air.
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 42522 AND `auras` = '84160';

-- Stone Drake: Stone Breath, and the boulder hit that grounds it (Neltharion cooldown 40 s; 65 s here so a drake
--    cannot be hit again while its grounded copy is still alive).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 42522 AND `source_type` = 0 AND `id` IN (0, 2);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(42522, 0, 0, 0, 0, 0, 100, 0, 3000, 7000, 14000, 17000, 0, 0,
    11, 96134, 0, 0, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake - In Combat - Cast ''Stone Breath'''),
(42522, 0, 2, 0, 8, 0, 100, 0, 81632, 0, 65000, 65000, 0, 0,
    80, 4252200, 2, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake - On Spellhit ''Throw Boulder'' - Run Script (fall)');

-- Its script 4252200 (hide 60 s) lacked the summon, and switched the drake to active instead of back.
UPDATE `smart_scripts` SET `action_param1` = 0
    WHERE `entryorguid` = 4252200 AND `source_type` = 9 AND `id` = 4 AND `action_type` = 48 AND `action_param1` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4252200 AND `source_type` = 9 AND `id` IN (1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4252200, 9, 1, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    12, 142522, 4, 65000, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake - Script - Summon Stone Drake (grounded)');

-- Opal Stonethrower: throws a boulder every 15-20 s while out of combat (SmartAI with no rows until now).
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43586 AND `source_type` = 0 AND `id` IN (0);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43586, 0, 0, 0, 1, 0, 100, 0, 15000, 20000, 15000, 20000, 0, 0,
    11, 81632, 0, 0, 0, 0, 0, 19, 42522, 150,
    0, 0, 0, 0, 0, 0, 'Opal Stonethrower - Out of Combat - Cast ''Throw Boulder'' at the closest Stone Drake');

-- 142522 Stone Drake (grounded): Neltharion custom entry, a copy of the live 42522 row (same loot, skinning, gold)
--    that walks, starts immune and gives kill credit for 42522. Its script: fall, stun 15-60 s, then fight.
DELETE FROM `creature_template` WHERE `entry` = 142522;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`,
    `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`,
    `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`,
    `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`,
    `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`,
    `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`,
    `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`,
    `VerifiedBuild`) VALUES
(142522, 0, 0, 0, 42522, 0, 'Stone Drake', '',
    '', 0, 127, 127, 2, 14, 0, 1.2,
    1.71429, 1.0, 1.0, 0.0, 1, 0, 1.39764, 2000,
    2000, 0.819375, 1.0, 1, 768, 2048, 0, 0,
    2, 0, 42522, 0, 360003, 0, 0, 31750,
    57150, 'SmartAI', 0, 1, 3.10828, 1.0, 1.0, 1.0,
    0, 165, 1, 0, 0, '', 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 142522;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(142522, 0, 33560, 1, 1, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 142522 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(142522, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    80, 4252201, 2, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - On Just Summoned - Run Script'),
(142522, 0, 1, 0, 0, 0, 100, 0, 3000, 7000, 14000, 17000, 0, 0,
    11, 96134, 0, 0, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - In Combat - Cast ''Stone Breath'''),
(142522, 0, 2, 0, 0, 0, 100, 0, 8000, 9000, 18000, 19000, 0, 0,
    11, 32914, 0, 0, 0, 0, 0, 2, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - In Combat - Cast ''Wing Buffet'''),
(142522, 0, 3, 0, 7, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    41, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - On Evade - Despawn');
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4252201 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(4252201, 9, 0, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    210, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Fall to the ground'),
(4252201, 9, 1, 0, 0, 0, 100, 0, 4500, 4500, 0, 0, 0, 0,
    102, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Stop Health Regen'),
(4252201, 9, 2, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    101, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Set Home Position'),
(4252201, 9, 3, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    11, 84160, 2, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Cast ''Fallen Drake'''),
(4252201, 9, 4, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    19, 256, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Remove Immune To Players'),
(4252201, 9, 5, 0, 0, 0, 100, 0, 15000, 60000, 0, 0, 0, 0,
    28, 84160, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Remove ''Fallen Drake'''),
(4252201, 9, 6, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    102, 1, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Health Regen'),
(4252201, 9, 7, 0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    19, 768, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Stone Drake (grounded) - Script - Remove Immune Flags');

-- Throw Boulder picks its target by entry (TARGET_UNIT_NEARBY_ENTRY): drakes that are not down. Neltharion also
--    excludes aura 82436, a spell this server does not have.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
    AND `SourceEntry` = 81632 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 81632, 0, 0, 31, 0, 3, 42522, 0, 0,
    0, 0, '', 'Throw Boulder - hits Stone Drakes only'),
(13, 1, 81632, 0, 0, 1, 0, 84160, 0, 0, 1,
    0, 0, '', 'Throw Boulder - not a drake that is already down');

-- 28213 Hazzard Disposal (map 750): Kitty's Eartag (63284) casts Show Eartag (89297) on Winna Hazzard, who drops
--    her immunity and fights. Until now the item had no spell and Winna could not be attacked.
UPDATE `item_template` SET `spellid_1` = 89297 WHERE `entry` = 63284 AND `spellid_1` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 3747679 AND `source_type` = 0 AND `id` IN (3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(3747679, 0, 3, 0, 8, 0, 100, 1, 89297, 0, 0, 0, 0, 0,
    19, 256, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Winna Hazzard - On Spellhit ''Show Eartag'' - Remove Immune To Players');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
    AND `SourceEntry` = 89297 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 89297, 0, 0, 31, 0, 3, 3747679, 0, 0,
    0, 0, '', 'Show Eartag - targets Winna Hazzard');

-- 26411 Apply and Flash Dry (map 646): the Explosive Bonding Compound (58502) casts 80413 on Flint Oremantle;
--    he gets the flash-dry visual, the caster the credit, and Initiate Goldmine says "Eureka!".
UPDATE `item_template` SET `spellid_1` = 80413, `spellcooldown_1` = 1000
    WHERE `entry` = 58502 AND `spellid_1` = 0 AND `spellcooldown_1` = -1;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` = 43036 AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43036 AND `source_type` = 0 AND `id` IN (0, 1, 2, 3);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(43036, 0, 0, 1, 8, 0, 100, 0, 80413, 0, 0, 0, 0, 0,
    4, 470, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flint Oremantle - On Spellhit ''Explosive Bonding Compound'' - Play Sound'),
(43036, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    11, 80417, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flint Oremantle - Linked - Cast ''Flash Dry Visual'''),
(43036, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    33, 43036, 0, 0, 0, 0, 0, 7, 0, 0,
    0, 0, 0, 0, 0, 0, 'Flint Oremantle - Linked - Quest Credit'),
(43036, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    1, 0, 0, 0, 0, 0, 0, 19, 42574, 20,
    0, 0, 0, 0, 0, 0, 'Flint Oremantle - Linked - Initiate Goldmine Say Line 0');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0
    AND `SourceEntry` = 80413 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 80413, 0, 0, 31, 1, 3, 43036, 0, 0,
    12, 0, '', 'Explosive Bonding Compound - only on Flint Oremantle');

-- Riding camels (63044/63045) taught Cata spells 88748/88749. The server already has the same mounts as DC
--    spells 350203 Brown Riding Camel and 350202 Tan Riding Camel (dc_mount_definitions, mount skill rows), so
--    the reins teach those instead of a second copy of each camel.
UPDATE `item_template` SET `spellid_2` = 350203 WHERE `entry` = 63044 AND `spellid_2` = 88748;
UPDATE `item_template` SET `spellid_2` = 350202 WHERE `entry` = 63045 AND `spellid_2` = 88749;

-- Creatures the ported summon spells need (none existed). Copies of the live Ghostly Skull (29147) companion row
--    with the 4.3.4 name, type and look:
--    50162 Windmill Lance: Toy Windmill 53597, spell 93225 'Tilt at Windmills'.
--    42330 Goblin Nurse: Gus' First Aid Kit 56849, spell 78922 'Summon Goblin Nurse'.
--    51632 Tiny Flamefly: Tiny Flamefly 66080, companion spell 93813.
DELETE FROM `creature_template` WHERE `entry` IN (50162, 42330, 51632);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`,
    `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`,
    `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`,
    `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`,
    `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`,
    `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`,
    `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`,
    `VerifiedBuild`) VALUES
(50162, 0, 0, 0, 0, 0, 'Windmill Lance', '',
    '', 0, 1, 1, 0, 35, 0, 1.0,
    0.99206, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000,
    2000, 1.0, 1.0, 1, 0, 2048, 0, 0,
    10, 8, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0,
    0, 0, 1, 0, 0, '', 0),
(42330, 0, 0, 0, 0, 0, 'Goblin Nurse', '',
    '', 0, 1, 1, 0, 35, 0, 1.0,
    0.99206, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000,
    2000, 1.0, 1.0, 1, 0, 2048, 0, 0,
    7, 1024, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0,
    0, 0, 1, 0, 0, '', 0),
(51632, 0, 0, 0, 0, 0, 'Tiny Flamefly', '',
    '', 0, 1, 1, 0, 35, 0, 1.0,
    0.99206, 1.0, 1.0, 20.0, 0, 0, 1.0, 2000,
    2000, 1.0, 1.0, 1, 0, 2048, 0, 0,
    12, 0, 0, 0, 0, 0, 0, 0,
    0, '', 0, 1.0, 1.0, 1.0, 1.0, 1.0,
    0, 0, 1, 0, 0, '', 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (50162, 42330, 51632);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(50162, 0, 28290, 1, 1, 0),
(42330, 0, 32767, 1, 1, 0),
(51632, 0, 28435, 1, 1, 0);

-- 48434 Obsidian-Cloaked Dragon for 28320/28454 (map 753): the Horn of the Callers (63681) casts 90079, which
--    summons the dragon and seats the caster (vehicle spell 52196). Cata vehicle 1327 has the same fields as
--    stock vehicle 156, so the row copies the stock Frostbrood Vanquisher (28670): same vehicle, speed and
--    immunities, with the 4.3.4 name, look (22173), Flight aura (61307) and breath (90067 -> 90068, which only
--    hits Blackrock Invaders). It despawns when the rider leaves or outside Burning Steppes (Neltharion killed
--    it outside three Cata areas instead).
DELETE FROM `creature_template` WHERE `entry` = 48434;
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`,
    `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`,
    `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`,
    `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`,
    `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`,
    `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`,
    `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`,
    `VerifiedBuild`) VALUES
(48434, 0, 0, 0, 0, 0, 'Obsidian-Cloaked Dragon', '',
    '', 0, 188, 188, 2, 35, 0, 2.0,
    2.0, 1.0, 1.0, 20.0, 1, 0, 7.5, 2000,
    2000, 1.0, 1.0, 2, 0, 2048, 0, 0,
    2, 0, 0, 0, 0, 0, 156, 0,
    0, 'SmartAI', 0, 1.0, 25.0, 20.0, 1.0, 1.0,
    0, 199, 1, -93, 0, '', 0);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 48434;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(48434, 0, 22173, 1, 1, 0);
DELETE FROM `creature_template_addon` WHERE `entry` = 48434;
INSERT INTO `creature_template_addon` (`entry`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`,
    `visibilityDistanceType`, `auras`) VALUES
(48434, 0, 0, 33554432, 1, 0, 3, '61307');
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 48434;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(48434, 0, 90067, 0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48434 AND `source_type` = 0 AND `id` IN (0, 1);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`,
    `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`,
    `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`,
    `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(48434, 0, 0, 0, 28, 0, 100, 0, 0, 0, 0, 0, 0, 0,
    41, 1000, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Obsidian-Cloaked Dragon - On Passenger Removed - Despawn'),
(48434, 0, 1, 0, 1, 0, 100, 0, 1000, 1000, 1000, 1000, 0, 0,
    41, 0, 0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 0, 0, 'Obsidian-Cloaked Dragon - Out of Combat - Despawn outside Burning Steppes');
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2
    AND `SourceEntry` = 48434 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0
    AND `SourceEntry` = 90079 AND `SourceId` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1
    AND `SourceEntry` = 90068 AND `SourceId` = 0;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22, 2, 48434, 0, 0, 4, 1, 16925, 0, 0, 1,
    0, 0, '', 'Obsidian-Cloaked Dragon - despawn when not in Burning Steppes'),
(17, 0, 90079, 0, 0, 4, 0, 16925, 0, 0, 0,
    39, 0, '', 'Call of the Red Dragonflight - only in Burning Steppes (map 753)'),
(13, 1, 90068, 0, 0, 31, 0, 3, 48432, 0, 0,
    0, 0, '', 'Fiery Breath - hits Blackrock Invaders only');
