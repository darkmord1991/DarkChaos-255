-- Reverts 13_trash_spells_cata.sql: 12_trash_smartai.sql's rows for the 9 entries, no Spike / Flamestrike
-- SmartAI, no 50297 template, no conditions / script binding. boss_halfus_wyrmbreaker.cpp's Storm Rider casts
-- 84092 through the conditions row removed here: revert that C++ change (Fast Cast 50336 stand-in) with it.
DELETE FROM `spell_script_names` WHERE `spell_id` = 84567 AND `ScriptName` = 'spell_bot_blade_barrier';
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (84092,84737,83487);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (45261,45264,45265,45266,45267,49817,49821,49825,49826,44765,50297);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(45261, 0, 0, 0, 0, 0, 100, 0, 5000, 5000, 11000, 13000, 0, 0, 11, 78660, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Knight - In Combat - Cast ''Devastate'''),
(45261, 0, 1, 0, 0, 0, 100, 0, 9000, 9000, 22000, 22000, 0, 0, 11, 31955, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Knight - In Combat - Cast ''Disarm'' (stand-in for Dismantle 84832)'),
(45261, 0, 2, 0, 2, 0, 100, 1, 0, 20, 0, 0, 0, 0, 11, 84827, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Shadow Knight - Between 0-20% Health - Cast ''Shield Mastery'' (No Repeat)'),
(45264, 0, 0, 0, 0, 0, 100, 0, 0, 800, 2300, 3900, 0, 0, 11, 84837, 64, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - In Combat - Cast ''Shoot'' (ranged: combat move)'),
(45264, 0, 1, 0, 0, 0, 100, 0, 8000, 8000, 18900, 19900, 0, 0, 11, 31942, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - In Combat - Cast ''Multi-Shot'' (stand-in for Multi-Shot 84836)'),
(45264, 0, 2, 0, 0, 0, 100, 0, 5000, 5000, 22000, 23000, 0, 0, 11, 90488, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - In Combat - Cast ''Wyvern Sting'''),
(45264, 0, 3, 0, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 11, 36828, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - Between 0-50% Health - Cast ''Rapid Fire'' (No Repeat)'),
(45264, 0, 4, 0, 2, 0, 100, 1, 0, 15, 0, 0, 0, 0, 25, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Crossfire - Between 0-15% Health - Flee For Assist (No Repeat)'),
(45265, 0, 0, 0, 0, 0, 100, 0, 3500, 5500, 14600, 17800, 0, 0, 11, 84849, 32, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Soul Blade - In Combat - Cast ''Soul Blade'' (aura not present)'),
(45265, 0, 1, 0, 0, 0, 100, 0, 8000, 8000, 42000, 48000, 0, 0, 218, 55847, 0, 0, 10000, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Soul Blade - In Combat - Cast ''Shadow Void'' 10000 per tick (stand-in for Dark Pool 84853)'),
(45266, 0, 0, 0, 0, 0, 100, 0, 8000, 8000, 17800, 19200, 0, 0, 218, 45270, 0, 25000, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Dark Mender - In Combat - Cast ''Shadowfury'' 25000 (stand-in for Hungering Shadows 84856)'),
(45266, 0, 1, 0, 74, 0, 100, 0, 2000, 4000, 15000, 20000, 60, 40, 218, 19775, 0, 80000, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Dark Mender - On Friendly Below 60% Health - Cast ''Dark Mending'' 80000 (stand-in for 84855)'),
(45267, 0, 0, 1, 0, 0, 100, 0, 5000, 6000, 14500, 15600, 0, 0, 64, 1, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Twilight Phase-Twister - In Combat - Store Random Target'),
(45267, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 58526, 2, 0, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Phase-Twister - On Link - Cast ''Azure Bindings'' (Twist Phase 84838 pacify + silence)'),
(45267, 0, 2, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 218, 15254, 0, 45000, 0, 0, 0, 12, 1, 0, 0, 0, 0, 0, 0, 0, 'Twilight Phase-Twister - On Link - Cast ''Arcane Bolt'' 45000 (Twist Phase 84838 damage)'),
(49817, 0, 0, 0, 4, 0, 100, 1, 0, 0, 0, 0, 0, 0, 11, 93336, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Inferno - On Aggro - Cast ''Ward of Combustion'' (No Repeat)'),
(49817, 0, 1, 0, 0, 0, 100, 10, 8000, 8000, 16900, 19800, 0, 0, 218, 16102, 0, 32374, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Inferno - In Combat - Cast ''Flamestrike'' 32374 (10-player; stand-in for 93362)'),
(49817, 0, 2, 0, 0, 0, 100, 20, 8000, 8000, 16900, 19800, 0, 0, 218, 16102, 0, 43936, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Inferno - In Combat - Cast ''Flamestrike'' 43936 (25-player; stand-in for 93383)'),
(49821, 0, 0, 0, 0, 0, 100, 10, 3500, 4100, 11300, 13800, 0, 0, 218, 11084, 0, 14174, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Shock'' 14174 (10-player; stand-in for Lightning Shock 93278)'),
(49821, 0, 1, 0, 0, 0, 100, 20, 3500, 4100, 11300, 13800, 0, 0, 218, 11084, 0, 28349, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Shock'' 28349 (25-player; stand-in for Lightning Shock 93387)'),
(49821, 0, 2, 0, 0, 0, 100, 0, 10500, 10500, 41200, 43500, 0, 0, 11, 93277, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Rending Gale'' (25-player 93388 via spelldifficulty_dbc)'),
(49821, 0, 3, 4, 0, 0, 100, 10, 8900, 8900, 15600, 16800, 0, 0, 11, 40935, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Dematerialize Armor'' (10-player; Vaporize 93306 armor part)'),
(49821, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 218, 11084, 2, 18499, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - On Link - Cast ''Shock'' 18499 (10-player; Vaporize 93306 damage part)'),
(49821, 0, 5, 6, 0, 0, 100, 20, 8900, 8900, 15600, 16800, 0, 0, 11, 40935, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - In Combat - Cast ''Dematerialize Armor'' (25-player; Vaporize 93389 armor part)'),
(49821, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 218, 11084, 2, 36999, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Zephyr - On Link - Cast ''Shock'' 36999 (25-player; Vaporize 93389 damage part)'),
(49825, 0, 0, 0, 0, 0, 100, 0, 8100, 8200, 19900, 21200, 0, 0, 218, 29923, 0, 11874, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Deluge - In Combat - Cast ''Frostbolt Volley'' 11874 (stand-in for Frost Whirl 93340)'),
(49825, 0, 1, 0, 0, 0, 100, 0, 1000, 1000, 54200, 55600, 0, 0, 11, 93335, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Deluge - In Combat - Cast ''Icy Shroud'''),
(49826, 0, 0, 0, 0, 0, 100, 0, 11300, 12600, 38900, 41200, 0, 0, 11, 93327, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Rumbler - In Combat - Cast ''Entomb'' (25-player 93385 via spelldifficulty_dbc)'),
(49826, 0, 1, 0, 0, 0, 100, 10, 5500, 5500, 15600, 17900, 0, 0, 218, 75417, 0, 0, 44999, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Rumbler - In Combat - Cast ''Shockwave'' 44999 (10-player; stand-in for 93325)'),
(49826, 0, 2, 0, 0, 0, 100, 20, 5500, 5500, 15600, 17900, 0, 0, 218, 75417, 0, 0, 58499, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bound Rumbler - In Combat - Cast ''Shockwave'' 58499 (25-player; stand-in for 93386)');
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (44765) AND `AIName` = 'SmartAI';
DELETE FROM `creature_template_model` WHERE `CreatureID` = 50297;
DELETE FROM `creature_template` WHERE `entry` = 50297;
