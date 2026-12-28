-- Enemies that never fight back (12-28)
--
-- A creature with a vehicle id and without an AI of its own gets VehicleAI, and that AI has an empty "attack" and an
-- empty "sees somebody". These enemies stood still while they were killed. 26 hostile kinds (268 spawns) get AggressorAI,
-- 3 neutral kinds (64 spawns, the mountain yaks) get ReactorAI and only defend themselves.
-- Among them: Korok the Colossus (quest 751022), Ongo'longo, Malicion, Nemesis, the Twilight Abductors, the Thieving
-- Plainshawks, the Dojani Reclaimers, and two kinds in the Halls of Origination.
-- Also the Twilight Buzzards and Firebirds with their riders over Hyjal.
-- Left out: other mounts with a rider, vehicles for players, siege engines and invisible helpers.
-- Active from the next server start. Undo: 02_passive_enemies_revert.sql

UPDATE `creature_template` SET `AIName` = 'AggressorAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (
    38750, 40170, 40668, 42543, 45642, 45648, 45649, 56034, 58117, 59367, 59680, 59984, 60668, 60748, 63993, 64411,
    66142, 68544, 3636640, 3636649, 3639833, 3640340, 3640650, 4142592, 4142815, 4145301);
UPDATE `creature_template` SET `AIName` = 'ReactorAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (58415, 60860, 2158415);
