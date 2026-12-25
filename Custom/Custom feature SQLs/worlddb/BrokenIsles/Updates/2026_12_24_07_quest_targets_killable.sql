-- Quest targets of the Broken Isles that nobody could kill: a shield against all damage that nothing ever takes off.
-- For the database acore_world. Can be run again. Takes effect at the next restart.
-- Undo: 2026_12_24_07_quest_targets_killable_undo.sql

-- Oublion (quest 37657 "Making the World Safe for Profit") and his copy for the world quest 42021
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (89350, 8451100) AND `auras` = '178902';
UPDATE `creature_addon` SET `auras` = '' WHERE `guid` = 5722682 AND `auras` = '178902';
DELETE FROM `smart_scripts` WHERE `entryorguid` = 89350 AND `source_type` = 0 AND `id` = 3 AND `action_type` = 11 AND `action_param1` = 178902;

-- Mischief-Maker Ix'blat (Legion Assault quest 45804): he came with the shield and the flag of Daglop, who is only talked to
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` = 8652222 AND `auras` = '180986';
UPDATE `creature_template` SET `unit_flags` = 32768 WHERE `entry` = 8652222;

-- Nightglaive the Traitor (quest 37449): her shield falls with the scene of Cordana. It started only 3 yards from Cordana, now it starts for everybody who comes to Nightglaive
UPDATE `smart_scripts` SET `event_param2` = 25 WHERE `entryorguid` = 90622 AND `source_type` = 0 AND `id` = 0 AND `event_type` = 10;
UPDATE `smart_scripts` SET `target_param2` = 30 WHERE `entryorguid` = 9062200 AND `source_type` = 9 AND `id` = 3 AND `target_type` = 11 AND `target_param1` = 90621;
