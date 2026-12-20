-- Blackrock Caverns (map 645): the two creature templates that only serve as transform looks
--
-- Found in the minipc Server.log of 2026-12-18 (binary ca3f4195, first bot clear of BRC):
--   ERROR Auras: unknown creature id = 40002 (only need its modelid) From Spell Aura Transform in Spell ID = 82301
--       421 lines in 10 minutes. Conflagration 39994 SmartAI (05_, id 10) puts Burning Heat 82301 on every
--       Quicksilver 40004 within 20 yd every 1-2 s out of combat; 82301 is a transform into 40002 Molten Quicksilver.
--   ERROR Auras: unknown creature id = 49930 (only need its modelid) From Spell Aura Transform in Spell ID = 93750
--       Karsh Steelbender's glowing look when Quicksilver Armor turns into Superheated Quicksilver Armor
--       (spell_karsh_quicksilver_armor in boss_karsh_steelbender.cpp casts 93750).
-- Neither entry is spawned, so 03_ (spawned / summoned / scripted entries) left them out. Without them both
-- transforms fail and the creature keeps its old look; nothing else is affected.
--
-- Values from cata_world.creature_template; displays 33011 and 36675 are in CreatureDisplayInfo.dbc and in
-- creature_model_info (02_). Look-only rows: no AI, script, loot or gossip. Level = BRC trash band (185).
-- Revert: 17_transform_templates_revert.sql.

DELETE FROM `creature_template` WHERE `entry` IN (40002, 49930);
INSERT INTO `creature_template` (`entry`, `name`, `subname`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`,
    `speed_run`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `HealthModifier`, `VerifiedBuild`) VALUES
(40002, 'Molten Quicksilver', '', 185, 185, 2, 16, 1, 1.14286, 1, 0, 2048, 4, 8, 4, 15595),
(49930, 'Karsh Steelbender', 'Twilight Armorer', 185, 185, 2, 16, 1, 1.14286, 1, 0, 2048, 2, 104, 1, 15595);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (40002, 49930);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(40002, 0, 33011, 1, 1, 15595),
(49930, 0, 36675, 1, 1, 15595);
