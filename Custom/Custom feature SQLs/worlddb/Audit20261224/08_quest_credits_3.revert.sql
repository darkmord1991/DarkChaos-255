-- Undo of 08_quest_credits_3.sql (database: acore_world). Works after a restart.

START TRANSACTION;

-- 1. Darkshore, Ashenvale and Azshara (map 750)
-- 13885 In Defense of Darkshore: Orseus gives the sapling, the animals count when it is used on them (flight spells 65372 and 65373 do not exist)
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0, `ActionMenuID` = 0 WHERE `MenuID` = 10509 AND `OptionID` = 0;
DELETE FROM `npc_text` WHERE `ID` = 8008200;
DELETE FROM `gossip_menu` WHERE (`MenuID` = 8008200 AND `TextID` = 8008200);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3734392, 3734301);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734392 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3734301 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3702165 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3702237 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3702071 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3734318 AND `source_type` = 0 AND `id` IN (30));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10509 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3734301 AND `SourceId` = 0);

-- 13886 Vortex: Lord Magmathar comes down to the crater floor, the Vortex carries the player there and back, his death counts
UPDATE `creature` SET `position_x` = 3165.53, `position_y` = -1076.07, `position_z` = 629.246, `orientation` = 3.31613, `wander_distance` = 10, `MovementType` = 1 WHERE `id` = 3634295 AND `guid` = 16467181;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3634295;
DELETE FROM `creature` WHERE `id` = 3634289 AND `guid` IN (3889110);
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 10494 AND `OptionID` = 0;
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 10494 AND `OptionID` = 1);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3634289);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3634289 AND `source_type` = 0 AND `id` IN (30, 31, 32, 33));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10494 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10494 AND `SourceEntry` = 1 AND `SourceId` = 0);

-- 13890 Keep the Fires Burning: Grimfang hands out the oil (no hydra drops it), the click on the fire counts
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3734122, 3634329);
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` IN (3795024, 3795683);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734122 AND `source_type` = 0 AND `id` IN (30)) OR (`entryorguid` = 3634329 AND `source_type` = 0 AND `id` IN (30, 31));
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3795024 AND `source_type` = 1 AND `id` IN (30, 31)) OR (`entryorguid` = 3795683 AND `source_type` = 1 AND `id` IN (30));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3634329 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3795024 AND `SourceId` = 1) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3795683 AND `SourceId` = 1);

-- 13891 The Devourer of Darkshore: Yoth'al stands at the lake (his summoning event has no script)
UPDATE `creature_template` SET `minlevel` = 20, `maxlevel` = 20, `exp` = 0, `HealthModifier` = 2, `DamageModifier` = 1, `AIName` = '' WHERE `entry` = 3734331;
DELETE FROM `creature` WHERE `id` = 3734331 AND `guid` IN (3889111);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734331 AND `source_type` = 0 AND `id` IN (30, 31, 32, 33, 34));
DELETE FROM `creature_text` WHERE (`CreatureID` = 3734331 AND `GroupID` = 0 AND `ID` = 0);

-- 13892 Leave No Tracks and 13948 Stepping Up Surveillance: standing near the speakers counts, also while hidden; they say their lines
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3734406);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734406 AND `source_type` = 0 AND `id` IN (30, 31)) OR (`entryorguid` = 3734326 AND `source_type` = 0 AND `id` IN (30, 31));
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 373440600 AND `source_type` = 9 AND `id` IN (0, 1, 2)) OR (`entryorguid` = 373432600 AND `source_type` = 9 AND `id` IN (0, 1, 2));
DELETE FROM `creature_text` WHERE (`CreatureID` = 3734405 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3734406 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3734406 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3734326 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3734326 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3734427 AND `GroupID` = 0 AND `ID` = 0);

-- 13910 A New Home: a hovel appears at the flag when the player gets there with the quest
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3734346);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3734346 AND `source_type` = 0 AND `id` IN (30));
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 373434600 AND `source_type` = 9 AND `id` IN (0, 1));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3734346 AND `SourceId` = 0);

-- 14226 Trouble Under Foot: killing a Legash demon counts like turning it into an insect
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` IN (3606200, 3606201, 3606202);

-- 14377 Befriending Giants and 14388 Azsharite Experiment Number Two: Gormungan talks, Greely shrinks
UPDATE `creature_template` SET `npcflag` = 0, `gossip_menu_id` = 0 WHERE `entry` = 3636297;
DELETE FROM `gossip_menu` WHERE (`MenuID` = 8008201 AND `TextID` = 14945) OR (`MenuID` = 8008201 AND `TextID` = 14971) OR (`MenuID` = 8008202 AND `TextID` = 14946) OR (`MenuID` = 8008203 AND `TextID` = 14947) OR (`MenuID` = 8008204 AND `TextID` = 14948) OR (`MenuID` = 8008205 AND `TextID` = 14949) OR (`MenuID` = 8008206 AND `TextID` = 14950) OR (`MenuID` = 8008207 AND `TextID` = 14951) OR (`MenuID` = 8008208 AND `TextID` = 14952);
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 10797 AND `OptionID` = 0;
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 8008201 AND `OptionID` = 0) OR (`MenuID` = 8008201 AND `OptionID` = 1) OR (`MenuID` = 8008202 AND `OptionID` = 0) OR (`MenuID` = 8008203 AND `OptionID` = 0) OR (`MenuID` = 8008204 AND `OptionID` = 0) OR (`MenuID` = 8008205 AND `OptionID` = 0) OR (`MenuID` = 8008206 AND `OptionID` = 0) OR (`MenuID` = 8008207 AND `OptionID` = 0);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3636077);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3636297 AND `source_type` = 0 AND `id` IN (31, 32, 33, 34)) OR (`entryorguid` = 3636077 AND `source_type` = 0 AND `id` IN (30, 31, 32));
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 363629700 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3));
DELETE FROM `creature_text` WHERE (`CreatureID` = 3636297 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3636297 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3636077 AND `GroupID` = 0 AND `ID` = 0);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 14 AND `SourceGroup` = 10797 AND `SourceEntry` = 14970 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 14 AND `SourceGroup` = 8008201 AND `SourceEntry` = 14971 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 10797 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008201 AND `SourceEntry` = 0 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008201 AND `SourceEntry` = 1 AND `SourceId` = 0);

-- 14383 The Terrible Tinkers of the Ruined Reaches: Bingham stands in the ruins, more gnomes (2 and 3 stood there, 4 and 6 are asked)
UPDATE `creature_template` SET `minlevel` = 14, `maxlevel` = 14, `exp` = 0, `HealthModifier` = 2, `DamageModifier` = 0.75 WHERE `entry` = 3636407;
DELETE FROM `creature` WHERE `id` = 3636407 AND `guid` IN (3889100);
DELETE FROM `creature` WHERE `id` = 3636385 AND `guid` IN (3889101, 3889102, 3889103, 3889104);
DELETE FROM `creature` WHERE `id` = 3636384 AND `guid` IN (3889105, 3889106, 3889107, 3889108);

-- 14485 Ticker Required: Ticker blows up the runestone the player stands at; every one of the ten stones now has its helper
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3636843);
DELETE FROM `creature` WHERE `id` = 3636843 AND `guid` IN (3889120, 3889121, 3889122, 3889123, 3889124, 3889125, 3889126, 3889127);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3636843 AND `source_type` = 0 AND `id` IN (30));
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 363684300 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3, 4, 5));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3636843 AND `SourceId` = 0);

-- 24430 Blacken the Skies: the glaive throwers can be destroyed, the command center burns when the player gets there
UPDATE `creature_template` SET `flags_extra` = 8192, `HealthModifier` = 7.88961, `DamageModifier` = 4.64214 WHERE `entry` = 3636890;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3636887);
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 3636887 AND `source_type` = 0 AND `id` IN (30, 31));
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 363688700 AND `source_type` = 9 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 31 AND `SourceEntry` = 3636887 AND `SourceId` = 0);
UPDATE `creature_template` SET `HealthModifier` = 10, `DamageModifier` = 3.77905 WHERE `entry` = 3634295;

-- 2. Mount Hyjal (map 750), and 26294 in Azshara
UPDATE `creature_template` SET `minlevel` = 80, `maxlevel` = 80, `exp` = 0, `HealthModifier` = 1, `DamageModifier` = 1 WHERE `entry` = 40561;
UPDATE `creature_template` SET `minlevel` = 82, `maxlevel` = 82, `exp` = 0, `HealthModifier` = 3, `DamageModifier` = 1, `AIName` = '' WHERE `entry` = 40974;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 0, `npcflag` = 2, `unit_flags` = 0, `HealthModifier` = 5, `DamageModifier` = 1, `AIName` = '' WHERE `entry` = 52383;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 0, `npcflag` = 2, `unit_flags` = 0, `HealthModifier` = 6, `DamageModifier` = 1, `AIName` = '' WHERE `entry` = 52649;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 0, `npcflag` = 2, `unit_flags` = 0, `HealthModifier` = 3, `DamageModifier` = 1, `AIName` = '' WHERE `entry` = 52749;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 0, `npcflag` = 2, `unit_flags` = 0, `HealthModifier` = 4, `DamageModifier` = 1, `AIName` = '' WHERE `entry` = 52766;
UPDATE `creature_template` SET `minlevel` = 85, `maxlevel` = 85, `exp` = 0, `unit_flags` = 0, `AIName` = '' WHERE `entry` = 53014;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3640841;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 3639453;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 3652853;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3652845;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3652903;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3652906;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3652907;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 3654313;
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` IN (3802954, 3802955, 3803187, 3803208);
DELETE FROM `creature_template_addon` WHERE `entry` = 40561;
DELETE FROM `creature_template` WHERE `entry` IN (3641112, 3641114, 3642671, 3642673);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3641112, 3641114, 3642671, 3642673);
DELETE FROM `creature` WHERE `guid` BETWEEN 3889200 AND 3889252 AND `id` IN (40561, 40974, 52383, 52649, 52749, 52766, 53014, 3654312, 3642671, 3642673);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (3639453, 3642671, 3642673);
DELETE FROM `gossip_menu` WHERE (`MenuID` = 11461 AND `TextID` = 15982) OR (`MenuID` = 11462 AND `TextID` = 15987) OR (`MenuID` = 11463 AND `TextID` = 15988) OR (`MenuID` = 11464 AND `TextID` = 15989) OR (`MenuID` = 12826 AND `TextID` = 18029) OR (`MenuID` = 12827 AND `TextID` = 18030) OR (`MenuID` = 12828 AND `TextID` = 18031);
DELETE FROM `gossip_menu_option` WHERE (`MenuID` = 11461 AND `OptionID` = 1) OR (`MenuID` = 11462 AND `OptionID` = 0) OR (`MenuID` = 11463 AND `OptionID` = 0) OR (`MenuID` = 11464 AND `OptionID` = 0) OR (`MenuID` = 11464 AND `OptionID` = 1) OR (`MenuID` = 12826 AND `OptionID` = 0) OR (`MenuID` = 12827 AND `OptionID` = 0) OR (`MenuID` = 12828 AND `OptionID` = 0);
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12991 AND `OptionID` = 0;
DELETE FROM `creature_text` WHERE (`CreatureID` = 3639453 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3641112 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 2 AND `ID` = 0) OR (`CreatureID` = 3641114 AND `GroupID` = 3 AND `ID` = 0) OR (`CreatureID` = 3641223 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3642671 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3642671 AND `GroupID` = 1 AND `ID` = 0) OR (`CreatureID` = 3652845 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3652903 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3652906 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3652907 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 3654313 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 40974 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 52383 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 52649 AND `GroupID` = 0 AND `ID` = 0) OR (`CreatureID` = 53014 AND `GroupID` = 0 AND `ID` = 0);
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (40974, 52749, 52766) AND `id` BETWEEN 0 AND 0) OR (`source_type` = 0 AND `entryorguid` IN (52383, 52649, 3641114, 3642673) AND `id` BETWEEN 0 AND 1) OR (`source_type` = 0 AND `entryorguid` IN (-9843764, 53014, 3654313) AND `id` BETWEEN 0 AND 2) OR (`source_type` = 0 AND `entryorguid` IN (3642671) AND `id` BETWEEN 0 AND 4) OR (`source_type` = 0 AND `entryorguid` IN (3639453) AND `id` BETWEEN 0 AND 6) OR (`source_type` = 0 AND `entryorguid` IN (-9843743, -9843731, -9843687) AND `id` BETWEEN 0 AND 7) OR (`source_type` = 0 AND `entryorguid` IN (3641112) AND `id` BETWEEN 0 AND 18) OR (`source_type` = 1 AND `entryorguid` IN (3802954, 3802955, 3803187) AND `id` BETWEEN 0 AND 0) OR (`source_type` = 1 AND `entryorguid` IN (3803208) AND `id` BETWEEN 0 AND 2) OR (`source_type` = 9 AND `entryorguid` IN (8008300) AND `id` BETWEEN 0 AND 1);
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (3639453, 3642671, 3642673) AND `SourceEntry` = 56685) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (11462, 11463, 12826, 12827, 12828, 12991) AND `SourceEntry` = 0) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11461 AND `SourceEntry` = 1) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11464 AND `SourceEntry` IN (0, 1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` IN (1, 2) AND `SourceId` = 0 AND `SourceEntry` IN (-9843764, -9843743, -9843731, -9843687)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceId` = 1 AND `SourceEntry` IN (3802954, 3802955, 3803187, 3803208));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 3639453 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 3642671 AND `SourceId` = 0) OR (`SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 3642673 AND `SourceId` = 0);
DELETE FROM `creature_questender` WHERE `id` = 3642672 AND `quest` = 26294;
UPDATE `quest_template_addon` SET `PrevQuestID` = 26293 WHERE `ID` = 26294;

-- 3. Deepholm, Eastern Kingdoms, Un'Goro and Tanaris, Twilight Highlands (maps 646, 751, 752, 753)
UPDATE `creature_template` SET `exp` = 0, `HealthModifier` = 0.35, `DamageModifier` = 1, `KillCredit1` = 0 WHERE `entry` = 38213;
UPDATE `creature_template` SET `minlevel` = 35, `maxlevel` = 35, `exp` = 0, `HealthModifier` = 3, `DamageModifier` = 1 WHERE `entry` = 43007;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 45400;
UPDATE `creature_template` SET `faction` = 14, `unit_flags` = 0, `AIName` = '' WHERE `entry` = 45940;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 43370;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 46707;
UPDATE `creature_template` SET `npcflag` = 0, `AIName` = '' WHERE `entry` = 53590;
UPDATE `creature_template` SET `name` = '[DND] Broomstick Bombing Run - Clean Up - Quest Credit', `npcflag` = 0, `AIName` = '' WHERE `entry` = 52553;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 4138925;
UPDATE `creature_template` SET `gossip_menu_id` = 12202, `AIName` = '' WHERE `entry` = 4302920;
UPDATE `creature_template` SET `gossip_menu_id` = 0, `npcflag` = 2, `AIName` = '' WHERE `entry` = 4153763;
UPDATE `creature_template` SET `gossip_menu_id` = 12590 WHERE `entry` = 4149687;
UPDATE `creature_template` SET `gossip_menu_id` = 5967 WHERE `entry` = 4302941;
UPDATE `creature_template` SET `gossip_menu_id` = 5968 WHERE `entry` = 4303305;
UPDATE `creature_template_addon` SET `auras` = '81095' WHERE `entry` = 43370;
UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` = 52553;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (46707, 53590, 52553);
DELETE FROM `creature` WHERE `guid` BETWEEN 3889400 AND 3889487 AND `id` IN (38213, 43007, 45400, 45940, 52553, 53590, 3645417, 3645729);
DELETE FROM `game_event_creature` WHERE `eventEntry` = 12 AND `guid` BETWEEN 3889415 AND 3889430;
DELETE FROM `npc_text` WHERE `ID` IN (8008411, 8008412, 8008413, 8008450);
DELETE FROM `gossip_menu` WHERE `MenuID` IN (12035, 8008400, 8008410, 8008411, 8008412, 8008413, 8008420, 8008421, 8008450);
DELETE FROM `gossip_menu_option` WHERE `MenuID` IN (12035, 8008400, 8008410, 8008411, 8008412, 8008420, 8008421, 8008450);
DELETE FROM `creature_text` WHERE `GroupID` = 0 AND `CreatureID` IN (4211811, 4149687, 46707, 4138925, 3616226, 4153763);
UPDATE `smart_scripts` SET `event_param3` = 2 WHERE `entryorguid` = 38923 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 43370 AND `id` IN (0)) OR (`source_type` = 0 AND `entryorguid` = 45400 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7, 8)) OR (`source_type` = 0 AND `entryorguid` = 45940 AND `id` IN (0)) OR (`source_type` = 0 AND `entryorguid` = 46707 AND `id` IN (0, 1, 2, 3, 4)) OR (`source_type` = 0 AND `entryorguid` = 48051 AND `id` IN (30)) OR (`source_type` = 0 AND `entryorguid` = 52553 AND `id` IN (0, 1)) OR (`source_type` = 0 AND `entryorguid` = 53590 AND `id` IN (0, 1)) OR (`source_type` = 0 AND `entryorguid` = 3616226 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4101543 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4101544 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4138925 AND `id` IN (0, 1)) OR (`source_type` = 0 AND `entryorguid` = 4149687 AND `id` IN (30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50)) OR (`source_type` = 0 AND `entryorguid` = 4153763 AND `id` IN (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26)) OR (`source_type` = 0 AND `entryorguid` = 4211811 AND `id` IN (30, 31)) OR (`source_type` = 0 AND `entryorguid` = 4302920 AND `id` IN (0, 1, 2, 3, 4, 5, 6)) OR (`source_type` = 0 AND `entryorguid` = 4302941 AND `id` IN (30, 31, 32)) OR (`source_type` = 0 AND `entryorguid` = 4303305 AND `id` IN (30, 31, 32)) OR (`source_type` = 9 AND `entryorguid` = 3892300 AND `id` IN (0, 1)) OR (`source_type` = 9 AND `entryorguid` = 3892301 AND `id` IN (0));
DELETE FROM `conditions` WHERE (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12035 AND `SourceEntry` IN (0, 1, 2)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008400 AND `SourceEntry` IN (0, 1, 2, 3, 4, 5)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008410 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008411 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008412 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008420 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008421 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8008450 AND `SourceEntry` IN (0)) OR (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 46707 AND `SourceEntry` IN (56685)) OR (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 52553 AND `SourceEntry` IN (56685)) OR (`SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 53590 AND `SourceEntry` IN (56685)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 43370 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 45940 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 46707 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 52553 AND `SourceGroup` IN (1)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 53590 AND `SourceGroup` IN (1, 2)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 4101543 AND `SourceGroup` IN (31)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 4101544 AND `SourceGroup` IN (31)) OR (`SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 4138925 AND `SourceGroup` IN (1));

-- 4. Three quests with a neutral person as target, and 16 greetings
DELETE FROM `gossip_menu_option` WHERE `MenuID` = 11690 AND `OptionID` = 0;
UPDATE `smart_scripts` SET `action_param1` = 2 WHERE `entryorguid` = 4247100 AND `source_type` = 9 AND `id` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11942 AND `OptionID` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` IN (11690, 11942) AND `SourceEntry` = 0;
DELETE FROM `creature_text` WHERE (`CreatureID` = 42471 AND `GroupID` = 3 AND `ID` = 0) OR (`CreatureID` = 3645152 AND `GroupID` = 0 AND `ID` = 0);
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` = 42471 AND `id` IN (30, 31)) OR (`source_type` = 9 AND `entryorguid` = 4247100 AND `id` = 8) OR (`source_type` = 0 AND `entryorguid` = 3645152 AND `id` IN (30, 31, 32)) OR (`source_type` = 9 AND `entryorguid` = 4649601 AND `id` = 1);
UPDATE `npc_text` SET `text0_0` = 'Missing npc_text', `BroadcastTextID0` = 0, `Probability0` = 0 WHERE `ID` IN (14475, 14570, 15064, 15113, 16367, 16447, 17340, 17341, 17343, 17458, 17501, 17625, 17817, 18241, 18678, 18819);

COMMIT;
