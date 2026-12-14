-- DarkChaos: Uldum (map 752) quest-item spells, 2026-12-13. These quest items' use spells were not in our Spell.dbc
-- (the server zeroes an item spell it cannot resolve), so the items did nothing. Their Cata 4.3.4 rows are appended
-- to the staged Spell.dbc (_stage_questspells_20261213; effects with no 3.3.5 meaning dropped, visuals this client
-- lacks zeroed). This file adds the world side: target and cast conditions, the SmartAI answering each hit (from
-- Project-Neltharion where it had one), the Horn of Ramkahen's laborers, and the hay fire object.
--
-- APPLY ONLY AFTER that Spell.dbc is in this server's data/dbc, then restart (conditions, SmartAI, templates, event
-- scripts and spell script names load at startup). Earlier, the conditions name unknown spells and are skipped.
-- 89314 Orb of the Stars also needs the C++ AuraScript spell_uldum_orb_of_the_stars
-- (src/server/scripts/DC/Uldum/zone_uldum_quest_items.cpp, not yet built): until then the startup log names the
-- missing script once and the orb only glows; the 20_ walk-up still credits.
-- Re-runnable. Re-apply after a regenerated 08_smartai.sql / 09_conditions.sql (they rewrite these creatures' rows).
-- Revert: 25_quest_item_spells_revert.sql.
--
-- Item -> spell -> effect here. The 20_ workarounds stay until the items are tested in game; marked [20_] where
-- the item now gives a second way to the same credit.
--   60859 Elaborate Disc        84446 combines with the Sultan's Staff into the Shaft of the Stars (27176) [20_ drop]
--   62610 Titan Device Comp.    87585 combines 5 into the Titan Activation Device (27901) [20_ drop]
--   62608 Uldum Chest Key Code  91261 opens the Obelisk of the Sun Coffers (27901)
--   62542 Mech Control Scrambl. 87368 stuns Twizzleflux the Insane for 10 s, he shouts (27777)
--   62794 L.P.A.C.              87996 channel on a Furious Specter at <= 50% health: Siphon Essence 87976 gives a
--                               Furious Spectral Essence and the specter vanishes (27943) [20_ drop]
--   63086 Antidote Vial         88882 on a Venomblood Scorpid corpse: credit 47748, corpse gone (28145) [20_ kill]
--   63699 Shroud of the Makers  90139 stealth + 20% slower (28367)
--   64668 Harrison's Flares     91957 credits the nearest Signal Flare Position (28622) [20_ walk-up]
--   67232 Sullah's Pygmy Pen    93753 on a Cavorting Pygmy at <= 35%: credit 51188, it is caged (28351) [20_ kill]
--   67241 Sullah's Camel Harn.  94428 on a Wild Camel at <= 40%: credit 51199 (28352) [20_ kill]
--   62534 Horn of Ramkahen      87298 at its banner calls two Ramkahen Laborers (new template 46886, a copy of
--                               46333) who attack the Neferset Smugglers for 45 s (27839)
--   62611 Titan Activation Dev. 87623 wakes the Titanic Guardian, which attacks you (27903) [20_ made it attackable]
--   63027 Brazier Torch         88646 next to a bale: sets it on fire (object 206683, new) and uses the Bale of Hay
--                               206684, the quest's credit object (27923) [clicking the bale still works]
--   62054 Orbs of the Stars     89314 + C++: after 1 s, Siphon Stars 89317 runs 46283's list 4628300 (27669)
--                               [20_ walk-up]
--   63351 Tahret Dynasty Mallet 89431 -> 89442 smashes the pygmies in a cone: credit 48105 each, they die (28250)
--                               [20_ KillCredit1]
--   61376 Suspended Starlight   92028 (on pick-up) removes aura 85688; no-op here, its protectors have no spawns
--   Left out: 81882 Maintenance Axe (Cata phase refresh, no effect), 87020 Holographic Projector (its three
--   hologram NPCs, their spells and the engineers' reactions are not in our data), 88236 Trooper Uniform (a Cata
--   visual-kit disguise; the laborers already answer gossip).

-- 1. SmartAI: the creatures that answer the spells (AIName first where they had none).
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (47032, 48040, 48041, 48043) AND `AIName` = '';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45859 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46283 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46587 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46886 AND `source_type` = 0 AND `id` IN (0);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47032 AND `source_type` = 0 AND `id` IN (2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47220 AND `source_type` = 0 AND `id` IN (2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48040 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48041 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48043 AND `source_type` = 0 AND `id` IN (0, 1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49211 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49215 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49216 AND `source_type` = 0 AND `id` IN (1);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 51193 AND `source_type` = 0 AND `id` IN (0, 2);
DELETE FROM `smart_scripts` WHERE `entryorguid` = 51217 AND `source_type` = 0 AND `id` IN (2, 3, 4);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(46587, 0, 1, 0, 8, 0, 100, 0, 87368, 0, 0, 0, 0, 0, 80, 4658701, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Twizzleflux the Insane - hit by Mech Control Scrambler 87368 - list 4658701 (says ''Gah!'') (Uldum fix 25)'),
(47220, 0, 2, 0, 8, 0, 100, 1, 87976, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Furious Specter - essence siphoned (Siphon Essence 87976, from the L.P.A.C.) - despawn (Uldum fix 25)'),
(45859, 0, 1, 0, 8, 0, 100, 0, 88882, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Venomblood Scorpid - corpse drained by Draining Venom 88882 - despawn the corpse (Uldum fix 25)'),
(49211, 0, 1, 0, 8, 0, 100, 0, 91957, 0, 0, 0, 0, 0, 33, 49221, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Signal Flare Position (north) - hit by Ping Signal Flare 91957 - kill credit 49221 (Uldum fix 25)'),
(49215, 0, 1, 0, 8, 0, 100, 0, 91957, 0, 0, 0, 0, 0, 33, 49222, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Signal Flare Position (west) - hit by Ping Signal Flare 91957 - kill credit 49222 (Uldum fix 25)'),
(49216, 0, 1, 0, 8, 0, 100, 0, 91957, 0, 0, 0, 0, 0, 33, 49223, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Signal Flare Position (south) - hit by Ping Signal Flare 91957 - kill credit 49223 (Uldum fix 25)'),
(51217, 0, 2, 3, 8, 0, 100, 1, 93753, 0, 0, 0, 0, 0, 33, 51188, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cavorting Pygmy - caged by Sullah''s Pygmy Pen 93753 - kill credit 51188 (Uldum fix 25)'),
(51217, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 35856, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cavorting Pygmy - linked - stun self (35856) (Uldum fix 25)'),
(51217, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 2000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cavorting Pygmy - linked - despawn in 2 s (Uldum fix 25)'),
(51193, 0, 0, 2, 8, 0, 100, 1, 94428, 0, 0, 0, 0, 0, 33, 51199, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Wild Camel - harnessed by Shackle Camel 94428 - kill credit 51199 (Uldum fix 25)'),
(51193, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 500, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Wild Camel - linked - despawn in 0.5 s (Uldum fix 25)'),
(47032, 0, 2, 0, 8, 0, 100, 0, 87623, 0, 0, 0, 0, 0, 80, 4703200, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Titanic Guardian - hit by Activate Guardian 87623 - list 4703200 (wakes, attacks the invoker) (Uldum fix 25)'),
(46283, 0, 1, 0, 8, 0, 100, 0, 89317, 0, 0, 0, 0, 0, 80, 4628300, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Chamber of Stars Kill Credit - hit by Siphon Stars 89317 - list 4628300 (credit, back up) (Uldum fix 25)'),
(48040, 0, 0, 1, 8, 0, 100, 1, 89442, 0, 0, 0, 0, 0, 33, 48105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Pygmy Oaf - smashed by Mallet! 89442 - kill credit 48105 (Uldum fix 25)'),
(48040, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Pygmy Oaf - linked - die (Uldum fix 25)'),
(48041, 0, 0, 1, 8, 0, 100, 1, 89442, 0, 0, 0, 0, 0, 33, 48105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Pygmy Scout - smashed by Mallet! 89442 - kill credit 48105 (Uldum fix 25)'),
(48041, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Pygmy Scout - linked - die (Uldum fix 25)'),
(48043, 0, 0, 1, 8, 0, 100, 1, 89442, 0, 0, 0, 0, 0, 33, 48105, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0,
    'Pygmy Thief - smashed by Mallet! 89442 - kill credit 48105 (Uldum fix 25)'),
(48043, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 37, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    'Pygmy Thief - linked - die (Uldum fix 25)'),
(46886, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 0, 19, 46884, 40, 0, 0, 0, 0, 0, 0,
    'Ramkahen Laborer (Horn of Ramkahen) - summoned - attack the nearest Neferset Smuggler in 40 yd (Uldum fix 25)');

-- 2. Target and cast conditions (13 = implicit target, group = effect mask; 17 = cast, target 1 = the spell target).
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87298;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87368;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87623;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 87996;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88646;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 88882;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 89317;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 89442;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 91957;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 93753;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` IN (13, 17) AND `SourceEntry` = 94428;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(17, 0, 87368, 0, 0, 29, 0, 46587, 20, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Mech Control Scrambler: Twizzleflux within 20 yd'),
(13, 1, 87368, 0, 0, 31, 0, 3, 46587, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Mech Control Scrambler: hits Twizzleflux the Insane'),
(17, 0, 87996, 0, 0, 31, 1, 3, 47220, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Fire LPAC: target is a Furious Specter'),
(17, 0, 87996, 0, 0, 38, 1, 50, 4, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Fire LPAC: target at or below 50% health'),
(17, 0, 88882, 0, 0, 31, 1, 3, 45859, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Draining Venom: target is a Venomblood Scorpid'),
(17, 0, 88882, 0, 0, 36, 1, 0, 0, 0, 1, 0, 0, '', 'DC Uldum quest item spells: Draining Venom: target is dead'),
(13, 1, 91957, 0, 0, 31, 0, 3, 49216, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Ping Signal Flare: south flare position'),
(13, 1, 91957, 0, 1, 31, 0, 3, 49215, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Ping Signal Flare: west flare position'),
(13, 1, 91957, 0, 2, 31, 0, 3, 49211, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Ping Signal Flare: north flare position'),
(17, 0, 93753, 0, 0, 31, 1, 3, 51217, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Sullah''s Pygmy Pen: target is a Cavorting Pygmy'),
(17, 0, 93753, 0, 0, 38, 1, 35, 4, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Sullah''s Pygmy Pen: target at or below 35% health'),
(17, 0, 94428, 0, 0, 31, 1, 3, 51193, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Shackle Camel: target is a Wild Camel'),
(17, 0, 94428, 0, 0, 38, 1, 40, 4, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Shackle Camel: target at or below 40% health'),
(13, 1, 87623, 0, 0, 31, 0, 3, 47032, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Activate Guardian: hits the Titanic Guardian'),
(13, 1, 88646, 0, 0, 31, 0, 3, 75043, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Burn Hay: fire object at the hay bunny 75043'),
(13, 2, 88646, 0, 0, 31, 0, 5, 206684, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Burn Hay: opens (uses) the nearest Bale of Hay 206684'),
(17, 0, 88646, 0, 0, 29, 0, 75043, 6, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Burn Hay: within 6 yd of a hay bunny'),
(17, 0, 88646, 0, 0, 30, 0, 206683, 8, 0, 1, 0, 0, '',
    'DC Uldum quest item spells: Burn Hay: that bale is not already burning'),
(13, 1, 89317, 0, 0, 31, 0, 3, 46283, 0, 0, 0, 0, '',
    'DC Uldum quest item spells: Siphon Stars: hits the Chamber of Stars Kill Credit'),
(13, 7, 89442, 0, 0, 31, 0, 3, 48040, 0, 0, 0, 0, '', 'DC Uldum quest item spells: Mallet!: Pygmy Oaf'),
(13, 7, 89442, 0, 1, 31, 0, 3, 48041, 0, 0, 0, 0, '', 'DC Uldum quest item spells: Mallet!: Pygmy Scout'),
(13, 7, 89442, 0, 2, 31, 0, 3, 48043, 0, 0, 0, 0, '', 'DC Uldum quest item spells: Mallet!: Pygmy Thief'),
(17, 0, 87298, 0, 0, 29, 0, 46886, 30, 0, 1, 0, 0, '',
    'DC Uldum quest item spells: Horn of Ramkahen: no laborers already called (30 yd)');

-- 3. Horn of Ramkahen: event 26734 (Neltharion's rows) summons two laborers for 45 s; 46886 is a copy of the
--    Ramkahen Laborer 46333 without its gossip, loot or kill credit.
REPLACE INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`,
    `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`,
    `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`,
    `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`,
    `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`,
    `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`,
    `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`,
    `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(46886, 0, 0, 0, 0, 0, 'Ramkahen Laborer', '', '', 0, 168, 168, 2, 2333, 0, 0.666668, 1.14286, 1, 1, 20, 0, 0,
    0.8073, 2000, 2000, 1, 1, 1, 0, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'SmartAI', 0, 1, 0.9125, 1, 1, 1, 0, 0,
    1, 0, 0, '', 15595);
DELETE FROM `creature_template_model` WHERE `CreatureID` = 46886;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(46886, 0, 35111, 1, 1, 15595),
(46886, 1, 35117, 1, 1, 15595);
DELETE FROM `event_scripts` WHERE `id` = 26734;
INSERT INTO `event_scripts` (`id`, `delay`, `command`, `datalong`, `datalong2`, `dataint`, `x`, `y`, `z`, `o`)
    VALUES
(26734, 0, 10, 46886, 45000, 0, -10450.6, -1317.94, 45.7085, 5.43226),
(26734, 0, 10, 46886, 45000, 0, -10444.1, -1305.13, 44.1889, 4.13135);

-- 4. Burn Hay: the fire it puts on a bale (Neltharion's template; display 5751 is a stock fire).
REPLACE INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `IconName`, `castBarCaption`, `unk1`,
    `size`, `Data0`, `Data1`, `Data2`, `Data3`, `Data4`, `Data5`, `Data6`, `Data7`, `Data8`, `Data9`, `Data10`,
    `Data11`, `Data12`, `Data13`, `Data14`, `Data15`, `Data16`, `Data17`, `Data18`, `Data19`, `Data20`, `Data21`,
    `Data22`, `Data23`, `AIName`, `ScriptName`, `VerifiedBuild`) VALUES
(206683, 5, 5751, 'Cosmetic Object - Fire Med', '', '', '', 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, '', '', 15595);

-- 5. Orb of the Stars: the C++ AuraScript (see the header).
DELETE FROM `spell_script_names` WHERE `spell_id` = 89314;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(89314, 'spell_uldum_orb_of_the_stars');
