-- Naxxramas (map 2921): trash casts the raid's own level 160 spells.
-- For acore_world. Safe to run twice. Way back: 11_level_160_trash_spells_undo.sql
-- NOT YET: runs together with the new spells (Spell.dbc, ids 947001 to 947140) and the build that knows them.

UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947100, `action_param3` = 0 WHERE `entryorguid` = 351011 AND `source_type` = 0 AND `id` = 0; -- Carrion Spinner - Within 0-15 Range - Cast Poison Spray
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947057, `action_param3` = 0 WHERE `entryorguid` = 351012 AND `source_type` = 0 AND `id` = 0; -- Venom Stalker - In Combat - Cast Poison Charge
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947008, `action_param3` = 0 WHERE `entryorguid` = 351014 AND `source_type` = 0 AND `id` = 0; -- Crypt Reaver - Within 0-5 Range - Cast Cleave
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947003, `action_param3` = 0 WHERE `entryorguid` = 351014 AND `source_type` = 0 AND `id` = 1; -- Crypt Reaver - Between 0-50% Health - Cast Frenzy
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947074, `action_param3` = 0 WHERE `entryorguid` = 351015 AND `source_type` = 0 AND `id` = 0; -- Tomb Horror - Within 0-45 Range - Cast Pointy Spike
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947075, `action_param3` = 0 WHERE `entryorguid` = 351015 AND `source_type` = 0 AND `id` = 1; -- Tomb Horror - In Combat - Cast Spike Volley
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947059, `action_param3` = 0 WHERE `entryorguid` = 351016 AND `source_type` = 0 AND `id` = 0; -- Naxxramas Cultist - Within 0-5 Range - Cast Shadow Burst
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947061, `action_param3` = 0 WHERE `entryorguid` = 351017 AND `source_type` = 0 AND `id` = 0; -- Naxxramas Acolyte - Within 0-20 Range - Cast Arcane Explosion
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947060, `action_param3` = 0 WHERE `entryorguid` = 351017 AND `source_type` = 0 AND `id` = 1; -- Naxxramas Acolyte - Within 0-30 Range - Cast Shadow Bolt Volley
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947117, `action_param3` = 0 WHERE `entryorguid` = 351021 AND `source_type` = 0 AND `id` = 0; -- Patchwork Golem - Within 0-15 Range - Cast War Stomp
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947002, `action_param3` = 0 WHERE `entryorguid` = 351021 AND `source_type` = 0 AND `id` = 2; -- Patchwork Golem - On target HP 0-20% - Cast Execute
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947022, `action_param3` = 0 WHERE `entryorguid` = 351022 AND `source_type` = 0 AND `id` = 0; -- Bile Retcher  - In Combat - Custom Cast Bile Vomit
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947043, `action_param3` = 0 WHERE `entryorguid` = 351023 AND `source_type` = 0 AND `id` = 0; -- Mad Scientist - In Combat - Custom Cast Mana Burn
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947040, `action_param3` = 0 WHERE `entryorguid` = 351024 AND `source_type` = 0 AND `id` = 0; -- Living Monstrosity - In Combat - Custom Cast Chain Lightning
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947044, `action_param3` = 0 WHERE `entryorguid` = 351025 AND `source_type` = 0 AND `id` = 0; -- Surgical Assistant - In Combat - Custom Cast Mind Flay
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947045, `action_param3` = 0 WHERE `entryorguid` = 351026 AND `source_type` = 0 AND `id` = 0; -- Embalming Slime - Cast Embalming Cloud
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947025, `action_param3` = 0 WHERE `entryorguid` = 351029 AND `source_type` = 0 AND `id` = 0; -- Sludge Belcher - Within 0-20 Range - Cast Acidic Sludge
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947049, `action_param3` = 0 WHERE `entryorguid` = 351029 AND `source_type` = 0 AND `id` = 2; -- Sludge Belcher - On Reset - Cast Disease Cloud
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947001, `action_param3` = 0 WHERE `entryorguid` = 351030 AND `source_type` = 0 AND `id` = 0; -- Plague Beast - Within 0-10 Range - Cast Trample
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947107, `action_param3` = 0 WHERE `entryorguid` = 351031 AND `source_type` = 0 AND `id` = 0; -- Frenzied Bat - Within 8-25 Range - Cast Frenzied Dive
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947020, `action_param3` = 0 WHERE `entryorguid` = 351041 AND `source_type` = 0 AND `id` = 0; -- Skeletal Steed - Within 8-25 Range - Cast Intercept
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947001, `action_param3` = 0 WHERE `entryorguid` = 351041 AND `source_type` = 0 AND `id` = 1; -- Skeletal Steed - Within 0-10 Range - Cast Trample
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947046, `action_param3` = 0 WHERE `entryorguid` = 351048 AND `source_type` = 0 AND `id` = 0; -- Death Knight Captain - Within 0-8 Range - Cast Whirlwind
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947054, `action_param3` = 0 WHERE `entryorguid` = 351055 AND `source_type` = 0 AND `id` = 0; -- Deathknight Cavalier - Within 0-30 Range - Cast Aura of Agony
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947008, `action_param3` = 0 WHERE `entryorguid` = 351055 AND `source_type` = 0 AND `id` = 1; -- Deathknight Cavalier - Within 0-5 Range - Cast Cleave
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947053, `action_param3` = 0 WHERE `entryorguid` = 351055 AND `source_type` = 0 AND `id` = 2; -- Deathknight Cavalier - Within 0-30 Range - Cast Death Coil
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947052, `action_param3` = 0 WHERE `entryorguid` = 351056 AND `source_type` = 0 AND `id` = 0; -- Shade of Naxxramas - In Combat - Custom Cast Shadow Bolt Volley
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947005, `action_param3` = 0 WHERE `entryorguid` = 351057 AND `source_type` = 0 AND `id` = 1; -- Necro Knight - Within 0-30 Range - Cast Arcane Explosion
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947103, `action_param3` = 0 WHERE `entryorguid` = 351057 AND `source_type` = 0 AND `id` = 3; -- Necro Knight - Within 0-20 Range - Cast Blast Wave
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947102, `action_param3` = 0 WHERE `entryorguid` = 351057 AND `source_type` = 0 AND `id` = 4; -- Necro Knight - Within 0-30 Range - Cast Flamestrike
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947104, `action_param3` = 0 WHERE `entryorguid` = 351057 AND `source_type` = 0 AND `id` = 5; -- Necro Knight - Within 0-10 Range - Cast Frost Nova
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947105, `action_param3` = 0 WHERE `entryorguid` = 351057 AND `source_type` = 0 AND `id` = 6; -- Necro Knight - Within 0-10 Range - Cast Cone of Cold
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947008, `action_param3` = 0 WHERE `entryorguid` = 351058 AND `source_type` = 0 AND `id` = 0; -- Bony Construct - Within 0-5 Range - Cast Cleave
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947018, `action_param3` = 0 WHERE `entryorguid` = 351058 AND `source_type` = 0 AND `id` = 1; -- Bony Construct - Within 0-15 - Cast Sweeping Slam
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947092, `action_param3` = 0 WHERE `entryorguid` = 351059 AND `source_type` = 0 AND `id` = 0; -- Stoneskin Gargoyle - In Combat - Cast Acid Volley
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947086, `action_param3` = 0 WHERE `entryorguid` = 351059 AND `source_type` = 0 AND `id` = 1; -- Stoneskin Gargoyle - At 30% HP - Cast Stoneskin
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947017, `action_param3` = 0 WHERE `entryorguid` = 351060 AND `source_type` = 0 AND `id` = 1; -- Skeletal Smith - Within 0-5 Range - Cast Sunder Armor
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947015, `action_param3` = 0 WHERE `entryorguid` = 351060 AND `source_type` = 0 AND `id` = 2; -- Skeletal Smith - Within 0-10 Range - Cast Thunderclap
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947016, `action_param3` = 0 WHERE `entryorguid` = 351061 AND `source_type` = 0 AND `id` = 0; -- Unholy Axe - Within 0-8 - Cast Whirlwind
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947061, `action_param3` = 0 WHERE `entryorguid` = 351062 AND `source_type` = 0 AND `id` = 0; -- Unholy Staff - Within 0-20 - Cast Arcane Explosion
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947097, `action_param3` = 0 WHERE `entryorguid` = 351062 AND `source_type` = 0 AND `id` = 1; -- Unholy Staff - Within 0-10 Range - Cast Frost Nova
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947008, `action_param3` = 0 WHERE `entryorguid` = 351063 AND `source_type` = 0 AND `id` = 0; -- Unholy Swords - Within 0-5 Range - Cast Cleave
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947098, `action_param3` = 0 WHERE `entryorguid` = 351065 AND `source_type` = 0 AND `id` = 0; -- Infectious Ghoul - Within 0-5 Range - Cast Flesh Rot
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947004, `action_param3` = 0 WHERE `entryorguid` = 351065 AND `source_type` = 0 AND `id` = 1; -- Infectious Ghoul - Within 0-5 Range - Cast Rend
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947106, `action_param3` = 0 WHERE `entryorguid` = 351068 AND `source_type` = 0 AND `id` = 0; -- Mutated Grub - In Combat - Custom Cast Slime Burst
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947090, `action_param3` = 0 WHERE `entryorguid` = 351069 AND `source_type` = 0 AND `id` = 0; -- Zombie Chow - On Spawn - Cast Infected Wound
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947011, `action_param3` = 0 WHERE `entryorguid` = 351070 AND `source_type` = 0 AND `id` = 0; -- Necropolis Acolyte - Within 0-10 Range - Cast Arcane Explosion
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947060, `action_param3` = 0 WHERE `entryorguid` = 351070 AND `source_type` = 0 AND `id` = 1; -- Necropolis Acolyte - Within 0-30 Range - Cast Shadow Bolt Volley
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947035, `action_param3` = 0 WHERE `entryorguid` = 351071 AND `source_type` = 0 AND `id` = 0; -- Sewage Slime - Out of Combat - Cast Disease Cloud
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947092, `action_param3` = 0 WHERE `entryorguid` = 351077 AND `source_type` = 0 AND `id` = 0; -- Plagued Gargoyle - In Combat - Custom Cast Acid Volley
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947086, `action_param3` = 0 WHERE `entryorguid` = 351077 AND `source_type` = 0 AND `id` = 1; -- Plagued Gargoyle - Between 0-50% Health - Cast Stoneskin
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947098, `action_param3` = 0 WHERE `entryorguid` = 351078 AND `source_type` = 0 AND `id` = 1; -- Plagued Ghoul - Within 0-5 Range - Cast Flesh Rot
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947004, `action_param3` = 0 WHERE `entryorguid` = 351078 AND `source_type` = 0 AND `id` = 2; -- Plagued Ghoul - Within 0-5 Range - Cast Rend
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947008, `action_param3` = 0 WHERE `entryorguid` = 351082 AND `source_type` = 0 AND `id` = 0; -- Crypt Guard - Cast Cleave
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947085, `action_param3` = 0 WHERE `entryorguid` = 351082 AND `source_type` = 0 AND `id` = 1; -- Crypt Guard - Cast Acid Spit
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947003, `action_param3` = 0 WHERE `entryorguid` = 351082 AND `source_type` = 0 AND `id` = 2; -- Crypt Guard - Between 0-30% Health - Cast Frenzy
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947005, `action_param3` = 0 WHERE `entryorguid` = 351085 AND `source_type` = 0 AND `id` = 0; -- Plagued Guardian - Within 0-30 - Cast Arcane Explosion
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947109, `action_param3` = 0 WHERE `entryorguid` = 351086 AND `source_type` = 0 AND `id` = 1; -- Plagued Champion - In Combat - Custom Cast Shadow Shock
UPDATE `smart_scripts` SET `action_type` = 11, `action_param1` = 947041, `action_param3` = 0 WHERE `entryorguid` = 351091 AND `source_type` = 0 AND `id` = 0; -- Lightning Totem - Cast Shock
UPDATE `creature_template_addon` SET `auras` = '947056' WHERE `entry` = 351010;
UPDATE `creature_template_addon` SET `auras` = '947013' WHERE `entry` = 351014;
UPDATE `creature_template_addon` SET `auras` = '947101' WHERE `entry` = 351033;
UPDATE `creature_template_addon` SET `auras` = '947051' WHERE `entry` = 351072;
UPDATE `creature_template_addon` SET `auras` = '947063' WHERE `entry` = 351073;
UPDATE `creature_template_addon` SET `auras` = '947065' WHERE `entry` = 351075;
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid` SET a.`auras` = '947021' WHERE c.`map` = 2921 AND c.`id` = 351021 AND a.`auras` = '27793';
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid` SET a.`auras` = '947049' WHERE c.`map` = 2921 AND c.`id` = 351029 AND a.`auras` = '28362';
UPDATE `creature_addon` a JOIN `creature` c ON c.`guid` = a.`guid` SET a.`auras` = '947051' WHERE c.`map` = 2921 AND c.`id` = 351072 AND a.`auras` = '28370';
UPDATE `creature_template_spell` SET `Spell` = 947064 WHERE `CreatureID` = 351075 AND `Spell` = 28459;
