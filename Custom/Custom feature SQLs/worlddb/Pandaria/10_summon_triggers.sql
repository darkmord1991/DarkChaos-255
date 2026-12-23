-- Pandaria: trap and marker creatures that live Jade Forest / Four Winds creatures already summon.
-- Without the template the summon fails ("non existing creature entry") and the ability does nothing.
-- Looks and names: 5.4.8 dump; the effect spell sits in creature_template_spell slot 0, which the core's
-- TriggerCreatureAI casts on itself when it is summoned, with the summoner as original caster.
-- Effect spells: 116318 / 117741 from the LoA scripts of the casters, 131693 from npc_kraxik_tornado,
-- 126419 from the dump's spawn aura; 117718 (Incinerate) is inferred from name and neighbouring id.
-- 60797 and 60798 need none: the summon spell launches its own damage aura (115983 / 116193).
-- Run it after 05_spell_dbc.sql of the same release: the five effect spells come with that file.

DELETE FROM `creature_template` WHERE `entry` IN (60286, 60782, 60784, 60797, 60798, 64267, 64687);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `unit_class`, `unit_flags`,
    `type`, `HealthModifier`, `flags_extra`, `VerifiedBuild`) VALUES
(60286, 'Sha''s Corruption', 194, 194, 2, 14, 1, 33554432, 10, 1, 128, 18414),
(60782, 'Incinerate', 198, 198, 2, 14, 1, 33554432, 10, 1, 128, 18414),
(60784, 'Shan''ze Spirit Trap', 198, 198, 2, 14, 1, 33554432, 10, 1, 128, 18414),
(60797, 'Shoot Thorns', 198, 198, 2, 14, 1, 33554432, 10, 1, 128, 18414),
(60798, 'Toxic Mist', 194, 194, 2, 14, 1, 33554432, 10, 1, 128, 18414),
(64267, 'Tornado', 201, 201, 2, 14, 1, 33554432, 10, 1, 128, 18414),
(64687, 'Wind Slash', 195, 195, 2, 14, 1, 33554432, 10, 1, 128, 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (60286, 60782, 60784, 60797, 60798, 64267, 64687);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(60286, 0, 11686, 1, 1, 18414),
(60782, 0, 11686, 1, 1, 18414),
(60784, 0, 11686, 1, 1, 18414),
(60797, 0, 11686, 1, 1, 18414),
(60798, 0, 11686, 1, 1, 18414),
(64267, 0, 11686, 1, 1, 18414),
(64687, 0, 11686, 1, 1, 18414);

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (60286, 60782, 60784, 60797, 60798, 64267, 64687);
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(60286, 0, 116318, 18414),
(60782, 0, 117718, 18414),
(60784, 0, 117741, 18414),
(64267, 0, 131693, 18414),
(64687, 0, 126419, 18414);
