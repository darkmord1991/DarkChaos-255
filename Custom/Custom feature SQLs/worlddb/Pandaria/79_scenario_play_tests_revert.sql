-- Takes back 79_scenario_play_tests.sql.
UPDATE `creature_template` SET `HealthModifier` = 1, `DamageModifier` = 1 WHERE `entry` = 62495;
UPDATE `game_tele` SET `position_x` = 6934, `position_y` = 5211, `position_z` = 66.4, `orientation` = 0.83 WHERE `id` = 5842023;
