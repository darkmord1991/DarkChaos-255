-- Creatures that start a fight nobody can fight (2026-12-27).
--
-- 1. Eighteen creatures of the imported zones cannot be selected: scenery like the Dust Devils of Uldum, statues, invisible targets
--    of bombs, and riders whose mount was shot down (Talrendis Skychaser in Azshara). They are hostile, though, and attacked everybody
--    who came near, so that the player was in combat with something they could not hit. The bodies of the Riverblade Bloodletters in
--    their nets (Krasarang) did the same when a comrade called for help. Now none of them begins a fight ("civilian", 2).
-- 2. Ik'thik Tendon-Slicer (Valley of the Four Winds) vanished for 12 seconds, again and again, with two spells in turn. Nothing ends
--    this Vanish early, so the mantid could hardly ever be seen or hit. Now it vanishes once in a fight.

UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (44842, 45316, 46644, 47810, 48334, 48477, 48839, 50066, 58931, 61653, 65580, 3633407, 3636673, 3636850, 3636932, 3642786, 3656894, 3733407);
UPDATE `smart_scripts` SET `event_flags` = 1, `event_param3` = 0, `event_param4` = 0, `comment` = 'Ik''thik Tendon-Slicer - In Combat - Cast ''Vanish'' (No Repeat) (DC)' WHERE `entryorguid` = 59888 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 59888 AND `source_type` = 0 AND `id` = 3;
