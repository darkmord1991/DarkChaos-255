-- DarkChaos: Uldum (map 752) rider vehicles, 2026-12-13. These templates carry a vehicle_template_accessory
-- rider and the npc_spellclick_spells 46598 row, but their VehicleId was 0, so the riders never spawned.
-- VehicleId is nelt_world's.
--
-- APPLY ONLY AFTER Vehicle.dbc + VehicleSeat.dbc from K:\Dark-Chaos\retailextracts\_stage_vehicles_20261213
-- (vehicles 1135, 1163, 1252, 1265, 1297, 1298, 1344, 1345, 1398)
-- are in that server's data/dbc, then restart: riders attach at spawn.
-- Without the DBC rows the core logs the id and resets VehicleId to 0 (no harm). Re-runnable: every
-- statement is guarded by the old value, so it also runs on top of the earlier version of this file.
-- Revert: 24_vehicles_revert.sql.
--
-- AI: with an empty AIName the core gives a vehicle VehicleAI (permit 800), which never attacks
-- (CombatAI.h: AttackStart/MoveInLineOfSight are empty). Pygmy Oaf/Scout 48040/48041, Supply Chopper 47221:
-- hostile and attackable, SmartAI in the source, AIName empty here, so AggressorAI is set by name.
-- (Before any vehicle SQL the import's click flag gave them NullCreatureAI: they never fought back.)
-- The other vehicles keep their SmartAI, or are faction 35 / immune / click-flagged and fought nothing.
-- Click flag: the core sets UNIT_NPC_FLAG_SPELLCLICK at spawn when a seat can be entered and clears it
-- once riders fill those seats (Vehicle.cpp), whatever the DB says.
--
-- Left out: 50470 Caravan Harness. Vehicle 1527 has six seats that can be entered and the rider fills
-- one; the other five would carry the click flag and let any player board a harness that never moves.

-- 1. VehicleId
-- 45716 Orsis Survivor Vehicle (28 spawns) -> vehicle 1135; rider 45715 seat 0
UPDATE `creature_template` SET `VehicleId` = 1135 WHERE `entry` = 45716 AND `VehicleId` = 0;
-- 46024 Orsis Colossus Vehicle (1 spawn) -> vehicle 1163; rider 46041 seat 0
UPDATE `creature_template` SET `VehicleId` = 1163 WHERE `entry` = 46024 AND `VehicleId` = 0;
-- 46087 Orsis Colossus Vehicle (1 spawn) -> vehicle 1163; rider 46042 seat 0
UPDATE `creature_template` SET `VehicleId` = 1163 WHERE `entry` = 46087 AND `VehicleId` = 0;
-- 47221 Schnottz Supply Chopper (13 spawns) -> vehicle 1252; rider 47222 seat 1
UPDATE `creature_template` SET `VehicleId` = 1252 WHERE `entry` = 47221 AND `VehicleId` = 0;
-- 47452 Schnottz's Siege Tank (3 spawns) -> vehicle 1265; rider 47455 seat 0
UPDATE `creature_template` SET `VehicleId` = 1265 WHERE `entry` = 47452 AND `VehicleId` = 0;
-- 48040 Pygmy Oaf (20 spawns) -> vehicle 1297; rider 48041 seat 0
UPDATE `creature_template` SET `VehicleId` = 1297 WHERE `entry` = 48040 AND `VehicleId` = 0;
-- 48041 Pygmy Scout (6 spawns) -> vehicle 1298; rider 48043 seat 0
UPDATE `creature_template` SET `VehicleId` = 1298 WHERE `entry` = 48041 AND `VehicleId` = 0;
-- 48644 Confiscated Artillery (1 spawn) -> vehicle 1344; rider 48698 seat 0
UPDATE `creature_template` SET `VehicleId` = 1344 WHERE `entry` = 48644 AND `VehicleId` = 0;
-- 48699 Confiscated Artillery (3 spawns) -> vehicle 1345; rider 48694 seat 0
UPDATE `creature_template` SET `VehicleId` = 1345 WHERE `entry` = 48699 AND `VehicleId` = 0;
-- 49499 Confiscated Artillery (1 spawn) -> vehicle 1398; rider 49523 seat 0
UPDATE `creature_template` SET `VehicleId` = 1398 WHERE `entry` = 49499 AND `VehicleId` = 0;

-- 50470 Caravan Harness: left out (see above); undoes the earlier version of this file
UPDATE `creature_template` SET `VehicleId` = 0 WHERE `entry` = 50470 AND `VehicleId` = 1527;

-- 2. Click flag off where the import set it (the 46598 row made it flag them). Cosmetic on a vehicle (the
--    core redoes it from the seats); on 50470, now no vehicle, it only offered a click that did nothing.
UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216
    WHERE `entry` IN (47221, 47452, 48040, 48041, 48644, 48699, 49499, 50470) AND `npcflag` & 16777216;

-- 3. AI kept by name (only while AIName is still empty)
UPDATE `creature_template` SET `AIName` = 'AggressorAI' WHERE `entry` IN (47221, 48040, 48041) AND `AIName` = '';

-- Check: every vehicle should list its VehicleId, its rider and a 46598 spellclick row.
SELECT `creature_template`.`entry`, `VehicleId`, `AIName`, `accessory_entry`, `seat_id`, `spell_id`
FROM `creature_template`
LEFT JOIN `vehicle_template_accessory` ON `vehicle_template_accessory`.`entry` = `creature_template`.`entry`
LEFT JOIN `npc_spellclick_spells` ON `npc_entry` = `creature_template`.`entry`
WHERE `creature_template`.`entry` IN (45716, 46024, 46087, 47221, 47452, 48040, 48041, 48644, 48699, 49499);
