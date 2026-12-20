-- Grim Batol (map 670): undo 13_kill_credit_unit_class.sql (unit_class back to 0, as the old 11_quests.sql left it).

UPDATE `creature_template` SET `unit_class` = 0 WHERE `entry` IN (51182, 51184);
