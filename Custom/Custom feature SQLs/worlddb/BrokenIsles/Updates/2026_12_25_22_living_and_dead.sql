-- Broken Isles: living creatures that were marked as dead or untouchable, and helpers that attacked everybody.
-- The source had recorded these creatures from dead bodies, so all of their kind got the marks of a body: stunned, feigning
-- death, not selectable. Their spawn data and other databases (TrinityCore, Reforged, ArgusCore) show them alive.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Alive again: among them 31 Smolderhide Warriors, the enemies of the quest Frenzied Furbolgs, 33 Restless Ancestors of
-- Lay Them to Rest, the bat and gryphon riders over Stormheim, and the enemies of three world quests.
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` IN (8454300);
UPDATE `creature_template` SET `unit_flags` = 16384 WHERE `entry` IN (101870);
UPDATE `creature_template` SET `unit_flags` = 32768 WHERE `entry` IN (90899, 91244, 91288, 91414, 93094, 95073, 96146, 96229, 99481, 102960, 103827, 108029, 109807, 112796, 8459301, 8459801, 8460104);
UPDATE `creature_template` SET `unit_flags` = 32832 WHERE `entry` IN (90901, 92763);
UPDATE `creature_template` SET `unit_flags` = 98368 WHERE `entry` IN (91579);
UPDATE `creature_template` SET `unit_flags2` = `unit_flags2` & ~1 WHERE `entry` IN (90899, 91288, 91414, 95073, 102960, 108029, 112796, 8454300, 8459801);
UPDATE `creature_template_addon` SET `bytes1` = 0, `auras` = NULL WHERE `entry` IN (90899, 91288, 112796);
UPDATE `creature_template_addon` SET `bytes1` = 0, `auras` = '192445' WHERE `entry` = 8454300;

-- Nine of them are really bodies on the ground. They stay dead, and they no longer pull anybody into a fight.
UPDATE `creature` SET `unit_flags` = 537166592 WHERE `id` = 90899 AND `guid` IN (5732831);
UPDATE `creature` SET `unit_flags` = 570721024 WHERE `id` = 91288 AND `guid` IN (5737693, 5737781, 5737784, 5737785, 5737787);
UPDATE `creature` SET `unit_flags` = 537166592 WHERE `id` = 91414 AND `guid` IN (5741763, 5741778);
UPDATE `creature` SET `unit_flags` = 536904448 WHERE `id` = 95073 AND `guid` IN (5736678);
UPDATE `creature_addon` SET `bytes1` = (`bytes1` & ~255) | 7 WHERE `guid` IN (5732831, 5736678, 5737693, 5737781, 5737784, 5737785, 5737787, 5741763, 5741778);

-- The Restless Ancestors in the Trial of Valor are only scenery and stay as they were.
UPDATE `creature` SET `unit_flags` = 33587968 WHERE `id` = 93094 AND `guid` IN (6041052, 6041056, 6041059, 6041061);

-- Enemies that nobody can select or hit, for example portals, invisible helpers and flying scenery: they no longer start a
-- fight. Players and bots stayed in combat with them for as long as they were near.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (92792, 92877, 96080, 96264, 106751, 111524, 113861);

-- An invisible helper that stands 33 times in Stormheim carried rows of other places: each one hit the nearest player
-- within 100 yards with lightning, set fire to its surroundings and removed its own light effect.
DELETE FROM `smart_scripts` WHERE `entryorguid` = 35845 AND `source_type` = 0 AND `id` IN (3, 4, 5, 8, 9);
