-- Zul'Aman (map 826): names of the C++ scripts and SmartAI of the trash
--
-- Run it again after 03_templates.sql. The core reads name and SmartAI of the normal entry in both modes, so the heroic
-- templates have neither.
--   * SmartAI: the rows of our level 70 raid (map 568), those of the three Zandalari from cata_world. A spell whose amount is
--     made for level 70 is cast with our amount (action 218), one row for normal (flag 2) and one for heroic (flags 4 + 8).
--   * Event types 9, 67, 105 and 106 read: first delay, repeat, distance (two numbers each).
--   * No conditions here: none of these spells has any; those of the boss spells are in 01_spells.sql.
-- Written by tools/world_make_sql.py: change the tools, not this file.

-- The bonfire has the script of all bonfires (go_heat).
UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` BETWEEN 7400000 AND 7599999;
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (7423542, 7423580, 7423581, 7423582, 7423584, 7423587, 7423596, 7423757, 7423774, 7423822, 7423834, 7424043, 7424047, 7424059, 7424064, 7424065, 7424138, 7424159, 7424179, 7424180, 7424217, 7424225, 7424374, 7424530, 7452956, 7452958, 7452962);
UPDATE `creature_template` SET `ScriptName` = 'boss_akilzon_za826' WHERE `entry` IN (7423574);
UPDATE `creature_template` SET `ScriptName` = 'boss_daakara_za826' WHERE `entry` IN (7423863);
UPDATE `creature_template` SET `ScriptName` = 'boss_halazzi_za826' WHERE `entry` IN (7423577);
UPDATE `creature_template` SET `ScriptName` = 'boss_hexlord_za826' WHERE `entry` IN (7424239);
UPDATE `creature_template` SET `ScriptName` = 'boss_janalai_za826' WHERE `entry` IN (7423578);
UPDATE `creature_template` SET `ScriptName` = 'boss_nalorakk_za826' WHERE `entry` IN (7423576);
UPDATE `creature_template` SET `ScriptName` = 'npc_akilzon_eagle_za826' WHERE `entry` IN (7424858);
UPDATE `creature_template` SET `ScriptName` = 'npc_akilzon_kidnapper_za826' WHERE `entry` IN (7452638);
UPDATE `creature_template` SET `ScriptName` = 'npc_daakara_fire_column_za826' WHERE `entry` IN (7424187);
UPDATE `creature_template` SET `ScriptName` = 'npc_daakara_lynx_za826' WHERE `entry` IN (7452839);
UPDATE `creature_template` SET `ScriptName` = 'npc_daakara_vortex_za826' WHERE `entry` IN (7424136);
UPDATE `creature_template` SET `ScriptName` = 'npc_halazzi_lynx_za826' WHERE `entry` IN (7424143);
UPDATE `creature_template` SET `ScriptName` = 'npc_halazzi_water_totem_za826' WHERE `entry` IN (7452755);
UPDATE `creature_template` SET `ScriptName` = 'npc_hexlord_blood_worm_za826' WHERE `entry` IN (7452827);
UPDATE `creature_template` SET `ScriptName` = 'npc_hexlord_companion_za826' WHERE `entry` IN (7424240, 7424241, 7424242, 7424243, 7424244, 7424245, 7424246, 7424247);
UPDATE `creature_template` SET `ScriptName` = 'npc_hexlord_fire_nova_totem_za826' WHERE `entry` IN (7424320);
UPDATE `creature_template` SET `ScriptName` = 'npc_janalai_fire_bomb_za826' WHERE `entry` IN (7423920);
UPDATE `creature_template` SET `ScriptName` = 'npc_janalai_hatcher_za826' WHERE `entry` IN (7423818, 7424504);
UPDATE `creature_template` SET `ScriptName` = 'npc_janalai_hatchling_za826' WHERE `entry` IN (7423598);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_eagle_trigger_za826' WHERE `entry` IN (7424223);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_guardian_za826' WHERE `entry` IN (7423597);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_hostage_za826' WHERE `entry` IN (7452939, 7452941, 7452943, 7452945);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_lightning_totem_za826' WHERE `entry` IN (7424224);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_lookout_za826' WHERE `entry` IN (7424175);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_savage_za826' WHERE `entry` IN (7423889);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_scout_za826' WHERE `entry` IN (7423586);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_tempest_za826' WHERE `entry` IN (7424549);
UPDATE `creature_template` SET `ScriptName` = 'npc_zulaman_voljin_za826' WHERE `entry` IN (7452924);
UPDATE `gameobject_template` SET `ScriptName` = 'go_heat' WHERE `entry` = 7591460;

DELETE FROM `spell_script_names` WHERE `ScriptName` LIKE 'spell\_%\_za826';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(97300, 'spell_akilzon_storm_damage_za826'),
(97639, 'spell_daakara_grievous_throw_za826'),
(97855, 'spell_janalai_flame_breath_za826'),
(97978, 'spell_zulaman_ancient_guardian_za826'),
(483093, 'spell_daakara_grievous_throw_za826'),
(483140, 'spell_janalai_flame_breath_za826'),
(483421, 'spell_hexlord_lifebloom_za826'),
(483522, 'spell_hexlord_unstable_affliction_za826'),
(483648, 'spell_akilzon_storm_za826'),
(483657, 'spell_akilzon_storm_damage_za826'),
(483658, 'spell_akilzon_storm_pulse_za826'),
(483983, 'spell_daakara_energy_storm_za826'),
(983522, 'spell_hexlord_unstable_affliction_za826');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` BETWEEN 7400000 AND 7499999;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `target_type`, `target_param1`, `target_param2`, `target_param4`, `comment`) VALUES
(7423542, 0, 0, 0, 0, 0, 100, 0, 0, 0, 12000, 12000, 0, 11, 31566, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Axe Thrower - Raptor Strike'),
(7423542, 0, 1, 0, 0, 0, 100, 2, 0, 0, 7400, 7400, 0, 218, 35011, 0, 0, 5000, 0, 2, 0, 0, 0, 'Amani''shi Axe Thrower - Knockdown (normal)'),
(7423542, 0, 2, 0, 0, 0, 100, 12, 0, 0, 7400, 7400, 0, 218, 35011, 0, 0, 6500, 0, 2, 0, 0, 0, 'Amani''shi Axe Thrower - Knockdown (heroic)'),
(7423542, 0, 3, 0, 0, 0, 100, 2, 5000, 9000, 27000, 27000, 0, 218, 42357, 0, 3500, 0, 0, 1, 0, 0, 0, 'Amani''shi Axe Thrower - Axe Volley (normal)'),
(7423542, 0, 4, 0, 0, 0, 100, 12, 5000, 9000, 27000, 27000, 0, 218, 42357, 0, 4500, 0, 0, 1, 0, 0, 0, 'Amani''shi Axe Thrower - Axe Volley (heroic)'),
(7423542, 0, 5, 0, 0, 0, 100, 0, 0, 0, 18000, 18000, 0, 11, 42332, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Axe Thrower - Throw Axe'),
(7423580, 0, 0, 1, 2, 0, 100, 1, 0, 30, 0, 0, 0, 206, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Warbringer - Dismount'),
(7423580, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 12, 7424217, 4, 30000, 0, 0, 1, 0, 0, 0, 'Amani''shi Warbringer - Summon Amani Bear Mount'),
(7423580, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 40743, 2, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Warbringer - Frenzy'),
(7423580, 0, 3, 0, 0, 0, 100, 0, 0, 0, 12000, 12000, 0, 11, 43273, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Warbringer - Cleave'),
(7423580, 0, 4, 0, 0, 0, 100, 0, 5000, 5000, 20000, 20000, 0, 11, 42496, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Warbringer - Furious Roar'),
(7423581, 0, 0, 0, 2, 0, 100, 2, 0, 30, 30000, 30000, 0, 218, 42477, 0, 50000, 0, 0, 1, 0, 0, 0, 'Amani''shi Medicine Man - Chain Heal (normal)'),
(7423581, 0, 1, 0, 2, 0, 100, 12, 0, 30, 30000, 30000, 0, 218, 42477, 0, 70000, 0, 0, 1, 0, 0, 0, 'Amani''shi Medicine Man - Chain Heal (heroic)'),
(7423581, 0, 2, 0, 2, 0, 100, 0, 0, 40, 50000, 50000, 0, 12, 7423822, 1, 10000, 0, 0, 1, 0, 0, 0, 'Amani''shi Medicine Man - Protective Ward'),
(7423581, 0, 3, 0, 0, 0, 100, 0, 7000, 7000, 25000, 25000, 0, 12, 7423757, 1, 15000, 0, 0, 1, 0, 0, 0, 'Amani''shi Medicine Man - Healing Ward'),
(7423581, 0, 4, 0, 0, 0, 100, 0, 1000, 1000, 16000, 16000, 0, 11, 45075, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Medicine Man - Lightning Bolt'),
(7423582, 0, 0, 0, 0, 0, 70, 0, 0, 0, 13000, 13000, 0, 11, 42495, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Tribesman - Cyclone Strike'),
(7423582, 0, 1, 0, 105, 0, 100, 0, 4000, 4000, 9000, 12000, 5, 11, 36033, 0, 0, 0, 0, 7, 0, 0, 0, 'Amani''shi Tribesman - Kick'),
(7423584, 0, 0, 0, 0, 0, 100, 0, 1000, 1000, 28000, 28000, 0, 11, 42745, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Bear - Enrage'),
(7423584, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 20000, 20000, 0, 11, 42747, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani Bear - Crunch Armor'),
(7423587, 0, 0, 0, 0, 0, 75, 0, 2000, 2000, 8000, 8000, 0, 11, 43298, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Reinforcement - Strike'),
(7423587, 0, 1, 0, 4, 0, 75, 1, 0, 0, 0, 0, 0, 11, 32323, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Reinforcement - Charge'),
(7423587, 0, 2, 0, 1, 0, 100, 1, 10000, 10000, 0, 0, 0, 41, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Reinforcement - Despawn'),
(7423596, 0, 0, 0, 0, 0, 100, 0, 2000, 2000, 30000, 30000, 0, 11, 43242, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Flame Caster - Haste'),
(7423596, 0, 1, 0, 0, 0, 100, 2, 0, 0, 18000, 18000, 0, 218, 43240, 0, 4500, 0, 0, 2, 0, 0, 0, 'Amani''shi Flame Caster - Fireball Volley (normal)'),
(7423596, 0, 2, 0, 0, 0, 100, 12, 0, 0, 18000, 18000, 0, 218, 43240, 0, 5800, 0, 0, 2, 0, 0, 0, 'Amani''shi Flame Caster - Fireball Volley (heroic)'),
(7423596, 0, 3, 0, 0, 0, 100, 2, 0, 0, 9700, 9700, 0, 218, 43245, 0, 6500, 0, 0, 2, 0, 0, 0, 'Amani''shi Flame Caster - Fire Blast (normal)'),
(7423596, 0, 4, 0, 0, 0, 100, 12, 0, 0, 9700, 9700, 0, 218, 43245, 0, 8500, 0, 0, 2, 0, 0, 0, 'Amani''shi Flame Caster - Fire Blast (heroic)'),
(7423757, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Healing Ward - Passive'),
(7423757, 0, 1, 0, 60, 0, 100, 2, 1000, 1000, 3000, 3000, 0, 218, 42374, 0, 15000, 0, 0, 1, 0, 0, 0, 'Amani Healing Ward - Healing Aura (normal)'),
(7423757, 0, 2, 0, 60, 0, 100, 12, 1000, 1000, 3000, 3000, 0, 218, 42374, 0, 20000, 0, 0, 1, 0, 0, 0, 'Amani Healing Ward - Healing Aura (heroic)'),
(7423774, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 11, 43292, 0, 0, 0, 0, 19, 7423834, 30, 0, 'Amani''shi Trainer - Incite Rage'),
(7423774, 0, 1, 0, 0, 0, 100, 0, 10000, 12000, 20000, 25000, 0, 11, 20989, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Trainer - Sleep'),
(7423822, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Protective Ward - Passive'),
(7423822, 0, 1, 0, 60, 0, 100, 0, 500, 500, 5000, 5000, 0, 11, 42479, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Protective Ward - Protective Ward'),
(7423834, 0, 0, 0, 0, 0, 100, 2, 9000, 9000, 27500, 27500, 0, 218, 43294, 0, 5000, 0, 0, 2, 0, 0, 0, 'Amani Dragonhawk - Flame Breath (normal)'),
(7423834, 0, 1, 0, 0, 0, 100, 12, 9000, 9000, 27500, 27500, 0, 218, 43294, 0, 6500, 0, 0, 2, 0, 0, 0, 'Amani Dragonhawk - Flame Breath (heroic)'),
(7424043, 0, 0, 0, 1, 0, 100, 1, 0, 0, 1000, 1000, 0, 11, 42943, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Lynx - Stealth'),
(7424043, 0, 1, 2, 4, 0, 100, 0, 0, 0, 0, 0, 0, 28, 42943, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Lynx - Remove Stealth'),
(7424043, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Lynx - Say Line 0'),
(7424043, 0, 3, 0, 0, 0, 100, 2, 5000, 5000, 35000, 35000, 0, 218, 43357, 0, 0, 6500, 0, 2, 0, 0, 0, 'Amani Lynx - Feral Swipe (normal)'),
(7424043, 0, 4, 0, 0, 0, 100, 12, 5000, 5000, 35000, 35000, 0, 218, 43357, 0, 0, 8500, 0, 2, 0, 0, 0, 'Amani Lynx - Feral Swipe (heroic)'),
(7424047, 0, 0, 0, 0, 0, 100, 2, 5000, 5000, 13000, 13000, 0, 218, 43352, 0, 5500, 0, 0, 2, 0, 0, 0, 'Amani Crocolisk - Tail Swipe (normal)'),
(7424047, 0, 1, 0, 0, 0, 100, 12, 5000, 5000, 13000, 13000, 0, 218, 43352, 0, 7000, 0, 0, 2, 0, 0, 0, 'Amani Crocolisk - Tail Swipe (heroic)'),
(7424047, 0, 2, 0, 0, 0, 100, 2, 1000, 1000, 24000, 24000, 0, 218, 43353, 0, 1700, 0, 0, 2, 0, 0, 0, 'Amani Crocolisk - Infected Bite (normal)'),
(7424047, 0, 3, 0, 0, 0, 100, 12, 1000, 1000, 24000, 24000, 0, 218, 43353, 0, 2200, 0, 0, 2, 0, 0, 0, 'Amani Crocolisk - Infected Bite (heroic)'),
(7424059, 0, 0, 0, 0, 0, 100, 0, 8000, 12000, 10000, 15000, 0, 11, 43359, 0, 0, 0, 0, 5, 100, 1, 43359, 'Amani''shi Beast Tamer - Call of the Beast'),
(7424059, 0, 1, 0, 0, 0, 100, 0, 6000, 12000, 9000, 18000, 0, 218, 43361, 0, 255, 0, 0, 5, 100, 1, 0, 'Amani''shi Beast Tamer - Domesticate'),
(7424064, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 11, 43317, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Lynx Cub - Dash'),
(7424064, 0, 1, 0, 0, 0, 100, 0, 5000, 5000, 35000, 35000, 0, 11, 43358, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani Lynx Cub - Gut Rip'),
(7424065, 0, 0, 0, 0, 0, 100, 2, 3000, 3000, 23200, 23200, 0, 218, 43364, 0, 0, 0, 1700, 5, 100, 1, 0, 'Amani''shi Handler - Tranquilizing Poison (normal)'),
(7424065, 0, 1, 0, 0, 0, 100, 12, 3000, 3000, 23200, 23200, 0, 218, 43364, 0, 0, 0, 2200, 5, 100, 1, 0, 'Amani''shi Handler - Tranquilizing Poison (heroic)'),
(7424065, 0, 2, 0, 0, 0, 100, 0, 0, 0, 9000, 9000, 0, 11, 43362, 0, 0, 0, 0, 5, 100, 1, 0, 'Amani''shi Handler - Electrified Net'),
(7424138, 0, 0, 0, 0, 0, 100, 2, 4000, 8000, 8000, 16000, 0, 218, 43353, 0, 1700, 0, 0, 2, 0, 0, 0, 'Tamed Amani Crocolisk - Infected Bite (normal)'),
(7424138, 0, 1, 0, 0, 0, 100, 12, 4000, 8000, 8000, 16000, 0, 218, 43353, 0, 2200, 0, 0, 2, 0, 0, 0, 'Tamed Amani Crocolisk - Infected Bite (heroic)'),
(7424138, 0, 2, 0, 0, 0, 100, 2, 5000, 10000, 15000, 30000, 0, 218, 43352, 0, 5500, 0, 0, 2, 0, 0, 0, 'Tamed Amani Crocolisk - Tail Swipe (normal)'),
(7424138, 0, 3, 0, 0, 0, 100, 12, 5000, 10000, 15000, 30000, 0, 218, 43352, 0, 7000, 0, 0, 2, 0, 0, 0, 'Tamed Amani Crocolisk - Tail Swipe (heroic)'),
(7424159, 0, 0, 0, 0, 0, 100, 0, 4000, 7000, 4000, 7000, 0, 11, 43517, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani Eagle - Talon'),
(7424179, 0, 0, 0, 2, 0, 100, 0, 0, 30, 30000, 30000, 0, 11, 43527, 1, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Wind Walker - Chain Heal'),
(7424179, 0, 1, 0, 0, 0, 100, 2, 0, 0, 9000, 9000, 0, 218, 43524, 0, 0, 5500, 0, 2, 0, 0, 0, 'Amani''shi Wind Walker - Frost Shock (normal)'),
(7424179, 0, 2, 0, 0, 0, 100, 12, 0, 0, 9000, 9000, 0, 218, 43524, 0, 0, 7000, 0, 2, 0, 0, 0, 'Amani''shi Wind Walker - Frost Shock (heroic)'),
(7424179, 0, 3, 0, 0, 0, 100, 2, 5000, 5000, 17500, 17500, 0, 218, 43526, 0, 6000, 0, 0, 2, 0, 0, 0, 'Amani''shi Wind Walker - Lightning Bolt (normal)'),
(7424179, 0, 4, 0, 0, 0, 100, 12, 5000, 5000, 17500, 17500, 0, 218, 43526, 0, 8000, 0, 0, 2, 0, 0, 0, 'Amani''shi Wind Walker - Lightning Bolt (heroic)'),
(7424180, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 8000, 15000, 0, 11, 43529, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Protector - Mortal Strike'),
(7424180, 0, 1, 0, 0, 0, 100, 0, 9000, 15000, 15000, 18000, 0, 11, 43530, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Protector - Piercing Howl'),
(7424180, 0, 2, 0, 0, 0, 100, 0, 3000, 6000, 7000, 12000, 0, 11, 15496, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Protector - Cleave'),
(7424217, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 0, 49, 0, 0, 0, 0, 0, 21, 40, 0, 0, 'Amani Bear Mount - Attack Start'),
(7424217, 0, 1, 0, 7, 0, 100, 1, 0, 0, 0, 0, 0, 41, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Bear Mount - Despawn'),
(7424225, 0, 0, 0, 0, 0, 100, 0, 5000, 15000, 20000, 30000, 0, 11, 43519, 0, 0, 0, 0, 5, 100, 1, 0, 'Amani''shi Warrior - Charge'),
(7424374, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 12000, 24000, 0, 11, 43673, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani''shi Berserker - Mighty Blow'),
(7424374, 0, 1, 0, 0, 0, 100, 0, 8000, 12000, 18000, 24000, 0, 11, 97557, 0, 0, 0, 0, 28, 60, 1, 0, 'Amani''shi Berserker - Charge'),
(7424374, 0, 2, 3, 2, 0, 100, 1, 0, 20, 0, 0, 0, 11, 28747, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Berserker - Frenzy'),
(7424374, 0, 3, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani''shi Berserker - Say Line 0'),
(7424530, 0, 0, 1, 2, 0, 100, 0, 0, 30, 90000, 90000, 0, 11, 34970, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Elder Lynx - Frenzy'),
(7424530, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Amani Elder Lynx - Say Line 0'),
(7424530, 0, 2, 0, 0, 0, 100, 2, 12000, 12000, 20000, 25000, 0, 218, 43357, 0, 0, 6500, 0, 2, 0, 0, 0, 'Amani Elder Lynx - Feral Swipe (normal)'),
(7424530, 0, 3, 0, 0, 0, 100, 12, 12000, 12000, 20000, 25000, 0, 218, 43357, 0, 0, 8500, 0, 2, 0, 0, 0, 'Amani Elder Lynx - Feral Swipe (heroic)'),
(7424530, 0, 4, 0, 0, 0, 100, 0, 1500, 1500, 9000, 13000, 0, 11, 43356, 0, 0, 0, 0, 2, 0, 0, 0, 'Amani Elder Lynx - Pounce'),
(7452956, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97987, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Juggernaut - Tectonic Plating'),
(7452956, 0, 1, 2, 2, 0, 100, 1, 0, 50, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Juggernaut - Say Line 0'),
(7452956, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97977, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Juggernaut - Blessing of Zandalar'),
(7452956, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97970, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Juggernaut - Glory of the Zandalari'),
(7452956, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Juggernaut - Set Event Phase 2'),
(7452956, 0, 5, 0, 0, 2, 100, 0, 3500, 3500, 6000, 6000, 0, 11, 98000, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Juggernaut - Ancestral Call'),
(7452958, 0, 0, 0, 0, 0, 100, 2, 3000, 4000, 5000, 6000, 0, 218, 97962, 0, 8000, 0, 0, 5, 100, 1, 0, 'Zandalari Hierophant - Ancient Power (normal)'),
(7452958, 0, 1, 0, 0, 0, 100, 12, 3000, 4000, 5000, 6000, 0, 218, 97962, 0, 10500, 0, 0, 5, 100, 1, 0, 'Zandalari Hierophant - Ancient Power (heroic)'),
(7452958, 0, 2, 0, 0, 0, 100, 0, 12000, 13000, 22000, 23000, 0, 11, 97973, 0, 0, 0, 0, 26, 20, 0, 0, 'Zandalari Hierophant - Sanctify'),
(7452958, 0, 3, 4, 2, 0, 100, 1, 0, 50, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Hierophant - Say Line 0'),
(7452958, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97977, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Hierophant - Blessing of Zandalar'),
(7452958, 0, 5, 6, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97969, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Hierophant - Glory of the Zandalari'),
(7452958, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Hierophant - Set Event Phase 2'),
(7452958, 0, 7, 0, 0, 2, 100, 0, 3500, 3500, 30000, 31000, 0, 11, 97978, 0, 0, 0, 0, 26, 20, 0, 0, 'Zandalari Hierophant - Ancient Guardian'),
(7452962, 0, 0, 0, 0, 0, 100, 2, 3000, 3000, 8000, 8000, 0, 218, 98006, 0, 3000, 0, 0, 5, 100, 1, 0, 'Zandalari Archon - Sigil of Flame (normal)'),
(7452962, 0, 1, 0, 0, 0, 100, 12, 3000, 3000, 8000, 8000, 0, 218, 98006, 0, 4000, 0, 0, 5, 100, 1, 0, 'Zandalari Archon - Sigil of Flame (heroic)'),
(7452962, 0, 2, 0, 0, 0, 100, 2, 6000, 7000, 8000, 8000, 0, 218, 98015, 0, 3000, 0, 0, 5, 100, 1, 0, 'Zandalari Archon - Sigil of Frost (normal)'),
(7452962, 0, 3, 0, 0, 0, 100, 12, 6000, 7000, 8000, 8000, 0, 218, 98015, 0, 4000, 0, 0, 5, 100, 1, 0, 'Zandalari Archon - Sigil of Frost (heroic)'),
(7452962, 0, 4, 0, 0, 0, 100, 0, 15000, 15000, 16000, 16000, 0, 11, 98024, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Sigil Shatter'),
(7452962, 0, 5, 6, 2, 0, 100, 1, 0, 50, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Say Line 0'),
(7452962, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97977, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Blessing of Zandalar'),
(7452962, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 11, 97972, 2, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Glory of the Zandalari'),
(7452962, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Set Event Phase 2'),
(7452962, 0, 9, 0, 0, 2, 100, 2, 3500, 3500, 30000, 30000, 0, 218, 98018, 0, 3000, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Sigil of Death (normal)'),
(7452962, 0, 10, 0, 0, 2, 100, 12, 3500, 3500, 30000, 30000, 0, 218, 98018, 0, 4000, 0, 0, 1, 0, 0, 0, 'Zandalari Archon - Sigil of Death (heroic)');
