-- Small repairs from the play tests of the scenarios (12-31).

-- Unga Villager (Unga Ingoo, map 1048) hit three times as hard as the Nibstabbers beside him: same health and damage now.
UPDATE `creature_template` SET `HealthModifier` = 1.1002, `DamageModifier` = 0.337 WHERE `entry` = 62495;

-- .tele IsleOfThunderStoryInside led to the place of story 5; a visitor without a story gets story 1.
UPDATE `game_tele` SET `position_x` = 6509, `position_y` = 5494, `position_z` = 9.5, `orientation` = 4.2 WHERE `id` = 5842023;
