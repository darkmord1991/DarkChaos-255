-- Boot log round 38 (2026-12-07, minipc run of 15:18 UTC, Errors.log compared with the 8 runs before it).
-- World DB only. Every statement is safe to re-run.
--
-- Fixed here:
-- 1. Kurenai Captive escort (Nagrand, quest 9879): npc_kurenai_captive (zone_nagrand.cpp) talks with the
--    TrinityCore layout (0 start, 2 more, 4 chain lightning, 5 frost shock, 6 complete) and makes its summons
--    talk (Murkblood Brute group 1, Murkblood Putrifier group 3). The stock rows had five groups in another
--    order: at waypoint 3 she said "Ride the lightning", on Chain Lightning she said the Telaar line, groups
--    5 and 6 were missing ("Could not find TextGroup 5 for Creature Kurenai Captive"). Texts and broadcast
--    ids from TrinityCore; group 0 keeps the WotLK ambush line. Brute group 0 and Putrifier group 0 stay:
--    the Mag'har captive escort uses them.
-- 2. Lor'danel Sentinel 3732969 / 3733115 (Darkshore, quest 13518): CALL_TIMED_ACTIONLIST had the timer type
--    2 (always) in param3, which this core reads as the allowOverride boolean, so all eight rows were
--    skipped at load and the sentinels never ran to or greeted Volcor, Gershala, Cerellean and Shaldyn.
--    Source file rev_1795156677750596000.sql is corrected the same way.
-- 3. Bouldergut 44151 (Deepholm) id 8, on death quest credit: target 18 here is PLAYER_DISTANCE (one
--    parameter, max distance); the import had 35 / 40, so the row was skipped. Now 40 / 0.
-- 4. Earthmender Norsala 4273100 (Deepholm action list) id 7, CALL_SCRIPT_RESET: takes no parameter; the
--    import had 1, so the row was skipped and she was never reset at the end of her script.
-- 5. Tameable rares Shadowclaw 2175 (Cat), Deadmire 4841, Spiteflayer 8299 (Carrion Bird), Dart 14232:
--    template MovementType 2 (waypoint). A spawn takes its movement type from its own `creature` row, but a
--    tamed pet takes the template's, and has no path: "WaypointMovementGenerator::DoInitialize: creature
--    Cat ... Pet ... doesn't have waypoint path id: 0" (bot hunters tame these). The spawns keep theirs.
--    Revert: 2175, 4841, 8299, 14232 had MovementType 2.
-- 6. `command` 'checkachievements': security 1 is below the script's SEC_ADMINISTRATOR (3), so the core
--    ignored the row with an error. Set to 3 (dc_command_table_fix.sql corrected too).
-- 7. Forsaken Warhorse 45041 "No model data exist for CreatureDisplayID = 29252": the display row exists in
--    CreatureDisplayInfo.dbc (model 1511 RidingUndeadWarHorse, texture MountedDeathKnightWhite_01, the same
--    as MoP Classic's row); only the world table `creature_model_info` lacked it. Values from TrinityCore
--    master (sniffed bounding radius). 45041 is still unused (no spawn, summon, script or quest).
-- 8. gameobject_loot_template 28522 / 28523 "isn't gameobject entry and not referenced from loot": the loot of
--    the Cata Stormvine / Azshara's Veil nodes (Volatile Life, the herb, Lifegiving Seed) removed on
--    2026-11-14; no gameobject uses them, the 80-160 nodes have their own loot ids. Deleted.
-- 9. Nekrum Gutchewer 7796 (Zul'Farrak) id 3, on death SET_COUNTER on Sergeant Bly 7604: stock data from the
--    time Bly ran SmartAI. Bly and the pyramid run C++ now (zulfarrak.cpp, instance_zulfarrak.cpp: waves
--    advance when all adds are dead) and nothing reads the counter, so the row only logged "Action target for
--    SMART_ACTION_SET_COUNTER is not using SmartAI". Deleted.
-- Revert: 341_boot_log_round38_revert.sql (the original rows and values).
--
-- Not changed here (each line comes back every start, harmless or decided earlier):
-- * Portals 831300, 831301, 3808900, 4100472 "have data0=0 but Spell (Entry 0) not exist": deliberate
--   click-teleport pattern (type 22 with spell 0 plus SmartAI teleport; spell 0 is what keeps them reusable).
-- * Unassigned scripts naxx_northrend_entrance (Naxx40 skips the stock 533 entrance), npc_darkshore_wisp_circling
--   (269_), npc_group_finder, go_ancient_primal_altar, GOMove_spell_place (292_).
-- * spell_dc_flight_license 300610 / 300611 "does not have area aura effect": the validator was wrong for
--   this case (Aura::CanBeAppliedOn calls the CheckAreaTarget hooks for every aura on each target update).
--   Fixed in SpellScript.cpp AuraScript::_Validate (needs a build).
-- * 'whispers' security 1 vs "core (36)": the core registers .whispers with RBAC_PERM_CAN_FILTER_WHISPERS
--   (36), which the no-lowering rule read as a security level. Fixed in ChatCommand.cpp (needs a build); the
--   row stays at 1.

-- 1. Kurenai Captive escort texts
DELETE FROM `creature_text` WHERE `CreatureID` = 18209;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(18209, 0, 0, 'It''s an ambush! Defend yourself!', 12, 0, 100, 0, 0, 0, 15044, 0, 'Kurenai Captive SAY_KUR_START'),
(18209, 2, 0, 'More of them coming! Watch out!', 12, 0, 100, 0, 0, 0, 15000, 0, 'Kurenai Captive SAY_KUR_MORE'),
(18209, 4, 0, 'Ride the lightning, filth!', 12, 1, 100, 0, 0, 0, 15006, 0, 'Kurenai Captive SAY_KUR_LIGHTNING'),
(18209, 5, 0, 'FROST SHOCK!', 14, 0, 100, 0, 0, 0, 15009, 0, 'Kurenai Captive SAY_KUR_SHOCK'),
(18209, 6, 0, 'Up ahead is the road to Telaar. We will split up when we reach the fork as they will surely send more Murkblood after us. Hopefully one of us makes it back to Telaar alive.', 14, 7, 100, 0, 0, 0, 15048, 0, 'Kurenai Captive SAY_KUR_COMPLETE');

DELETE FROM `creature_text` WHERE (`CreatureID` = 18211 AND `GroupID` = 1) OR (`CreatureID` = 18202 AND `GroupID` = 3);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(18211, 1, 0, 'Don''t let them escape! Kill the strong one first!', 12, 0, 100, 0, 0, 0, 15002, 0, 'Murkblood Brute - Kurenai Captive SAY_KUR_NO_ESCAPE'),
(18202, 3, 0, 'Where do you think you''re going? Kill them all!', 12, 0, 100, 0, 0, 0, 15003, 0, 'Murkblood Putrifier - Kurenai Captive SAY_KUR_MORE_TWO');

-- 2. Lor'danel Sentinel: timer type into param2, allowOverride 0
UPDATE `smart_scripts` SET `action_param2` = 2, `action_param3` = 0
WHERE `entryorguid` IN (3732969, 3733115) AND `source_type` = 0 AND `action_type` = 80 AND `action_param2` = 0
    AND `action_param3` = 2;

-- 3. Bouldergut: PLAYER_DISTANCE takes only the max distance
UPDATE `smart_scripts` SET `target_param1` = 40, `target_param2` = 0
WHERE `entryorguid` = 44151 AND `source_type` = 0 AND `id` = 8 AND `action_type` = 33 AND `target_type` = 18;

-- 4. Earthmender Norsala: CALL_SCRIPT_RESET takes no parameter
UPDATE `smart_scripts` SET `action_param1` = 0
WHERE `entryorguid` = 4273100 AND `source_type` = 9 AND `id` = 7 AND `action_type` = 78;

-- 5. Tameable rares: a tamed pet must not inherit a waypoint movement type
UPDATE `creature_template` SET `MovementType` = 0 WHERE `entry` IN (2175, 4841, 8299, 14232) AND `MovementType` = 2;

-- 6. .checkachievements: the row may not lower the script's SEC_ADMINISTRATOR
UPDATE `command` SET `security` = 3 WHERE `name` = 'checkachievements' AND `security` < 3;

-- 7. Forsaken Warhorse display 29252: model data
DELETE FROM `creature_model_info` WHERE `DisplayID` = 29252;
INSERT INTO `creature_model_info` (`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`,
    `VerifiedBuild`) VALUES
(29252, 0.92314, 1.5, 2, 0, 0);

-- 8. Unused loot of the removed Cata herb nodes
DELETE FROM `gameobject_loot_template` WHERE `Entry` IN (28522, 28523)
    AND NOT EXISTS (SELECT 1 FROM `gameobject_template` WHERE `type` IN (3, 25) AND `Data1` IN (28522, 28523));

-- 9. Nekrum Gutchewer: the counter on Sergeant Bly nobody reads
DELETE FROM `smart_scripts` WHERE `entryorguid` = 7796 AND `source_type` = 0 AND `id` = 3 AND `action_type` = 63;
