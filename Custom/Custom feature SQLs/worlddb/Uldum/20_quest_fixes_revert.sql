-- DarkChaos: Uldum - revert of 20_quest_fixes.sql (the values before Uldum quest fix 20, read from acore_world on
-- 2026-12-12). Needs a worldserver restart, like the fixes.

DELETE FROM `dc_quest_phase` WHERE `map` = 752 AND `phase_mask` = 128 AND `quest` IN (28002, 27990);
INSERT INTO `dc_quest_phase` (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`,
    `comment`) VALUES
(752, 128, 28002, 192, 27990, 43,
    'Schnottz''s Landing guests: Crisis Management rewarded, Battlezone not (Neltharion spell_area 151050)');

UPDATE `smart_scripts` SET `action_param1` = 1
WHERE `source_type` = 9 AND `action_type` = 62 AND `action_param1` = 752 AND `entryorguid` IN (4628300, 4697800,
    4797200, 4820300, 4855801, 4915100, 5040100);

UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 46041;
UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 46042;
UPDATE `creature_template` SET `unit_flags` = 33554688 WHERE `entry` = 47032;
UPDATE `creature_template` SET `faction` = 35, `npcflag` = 16777216, `lootid` = 0 WHERE `entry` = 47201;
UPDATE `creature_template` SET `unit_flags` = 33554432, `KillCredit1` = 0 WHERE `entry` = 48713;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 48629;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 46384;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 47385;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 45859;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 48040;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 48041;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 48043;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 51217;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 51193;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 45353;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 48199;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46333;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46283;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 48431;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49211;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49215;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49216;
UPDATE `creature_template` SET `faction` = 2331, `flags_extra` = 0, `AIName` = '' WHERE `entry` = 47466;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 47898;

DELETE FROM `creature` WHERE `guid` BETWEEN 7850001 AND 7850004 AND `id` IN (46041, 46042, 47466, 47898);
DELETE FROM `creature_loot_template` WHERE `Entry` = 45205 AND `Item` = 60868;
DELETE FROM `creature_loot_template` WHERE `Entry` = 46993 AND `Item` = 62607;
DELETE FROM `creature_loot_template` WHERE `Entry` = 47201 AND `Item` = 62777;
DELETE FROM `creature_loot_template` WHERE `Entry` = 47220 AND `Item` = 62793;
DELETE FROM `creature_loot_template` WHERE `Entry` = 47220 AND `Item` = 62789;

UPDATE `quest_template` SET `Flags` = 134807680 WHERE `ID` = 27187;
UPDATE `quest_template` SET `Flags` = 1114248 WHERE `ID` = 27511;
UPDATE `quest_template` SET `Flags` = 2162816 WHERE `ID` = 27627;
UPDATE `quest_template` SET `Flags` = 134283400 WHERE `ID` = 27632;
UPDATE `quest_template` SET `Flags` = 852096 WHERE `ID` = 27707;
UPDATE `quest_template` SET `Flags` = 134807680 WHERE `ID` = 27940;
UPDATE `quest_template` SET `StartItem` = 0 WHERE `ID` = 27541;
UPDATE `quest_template` SET
    `RequiredNpcOrGoCount1` = 1000,
    `LogDescription` = 'Obliterate 1000 Crazed Gnomes.'
WHERE `ID` = 27779;
UPDATE `quest_template` SET
    `RequiredNpcOrGoCount1` = 7,
    `LogDescription` = CONCAT('Commander Schnottz wants you to man one of the siege tank turrets and use it to ',
        'defeat 7 Decrepit Watchers, then report back to him.')
WHERE `ID` = 27990;
UPDATE `quest_template` SET
    `RequiredNpcOrGoCount1` = 100,
    `LogDescription` = 'Kill 100 Schnottz Troopers while mounted on the Confiscated Artillery.'
WHERE `ID` = 28497;
UPDATE `quest_template` SET
    `RequiredNpcOrGoCount1` = 100,
    `LogDescription` = 'Board the Confiscated Artillery and use it to kill 100 Schnottz Infantrymen.'
WHERE `ID` = 28736;
UPDATE `quest_template` SET
    `RequiredNpcOrGoCount1` = 30,
    `LogDescription` = 'Speak to Salhet and slay 30 Bloodsnarl Scavengers'
WHERE `ID` = 28277;
UPDATE `quest_template` SET
    `RequiredNpcOrGoCount1` = 30,
    `LogDescription` = 'Smash 30 Sand Pygmies with the Tahret Dynasty Mallet.'
WHERE `ID` = 28250;
UPDATE `quest_template` SET
    `LogDescription` = 'Fill the Antidote Vial with the the poison of 8 Venomblood Scorpid corpses.'
WHERE `ID` = 28145;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Reinforced Cage to capture 5 Cavorting Pygmies.'
WHERE `ID` = 28351;
UPDATE `quest_template` SET `LogDescription` = 'Use Sullah''s Harness to tame 3 Camels.' WHERE `ID` = 28352;
UPDATE `quest_template` SET
    `LogDescription` = 'Obtain the Sultan''s Staff, then use the Elaborate Disc to create the Shaft of the Stars.'
WHERE `ID` = 27176;
UPDATE `quest_template` SET `LogDescription` = 'Create the Titan Activation Device.' WHERE `ID` = 27901;
UPDATE `quest_template` SET
    `LogDescription` = 'Commander Schnottz wants you to use the L.P.A.C. to collect 5 Furious Spectral Essences.'
WHERE `ID` = 27943;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Orbs of the Stars near the mechanism in the Chamber of the Stars.'
WHERE `ID` = 27669;
UPDATE `quest_template` SET `LogDescription` = 'Accompany Sullah to Sullah''s Sideshow.' WHERE `ID` = 28274;
UPDATE `quest_template` SET `LogDescription` = 'Use the Signal Flares at the Temple of Uldum.' WHERE `ID` = 28622;
UPDATE `quest_template_addon` SET `ProvidedItemCount` = 0 WHERE `ID` = 27541;
DELETE FROM `creature_questender` WHERE `quest` IN (27627, 27940, 27950);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 45716;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46333;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46283;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 4 AND `SourceEntry` = 46715;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47466;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47898;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 48431;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49211;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49215;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49216;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45716 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46333 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46283 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46715 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47466 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47898 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48431 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49211 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49215 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49216 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47385 AND `source_type` = 0 AND `id` = 3;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`,
    `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`,
    `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`,
    `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`,
    `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(47385, 0, 3, 0, 11, 0, 100, 0, 0, 0, 0, 0, 0, 0, 44, 87753, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0,
    'Cast Blazing Eruption');
