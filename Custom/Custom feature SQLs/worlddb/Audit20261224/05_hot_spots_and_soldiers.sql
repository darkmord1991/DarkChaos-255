-- Un'Goro and Uldum (map 752): invisible markers that killed players, and soldiers too strong for their quest
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- Hot Spot (41216, Un'Goro, quest 24742 "Finding the Source"): 28 invisible markers on the volcano. They were
-- hostile and hit like normal enemies, five of them on the very places where the quest wants the thermometer used. In
-- three days of fight records they killed bots 181 times, and nobody finished the quest. They get the flags of the
-- stock marker beside them (10541): not selectable, never attack.
-- Schnottz Infantryman (48713, Uldum, quests 28497 and 28736 "Fire From the Sky"): in the original one calls bombs on
-- them, here one has to kill 20. Up to 17 stand within 12 yards. Bots lost 164 of 241 fights. Health and damage go down
-- to about a third and a quarter.
-- Schnottz Elite Infantryman (48631): among the same soldiers, bots lost 100 of 140 fights. Health of a normal enemy,
-- damage a little lower. The other twelve (48720) cannot be selected but attacked all the same: they stay out now.
-- Way back: 05_hot_spots_and_soldiers.revert.sql. Safe to run twice.

UPDATE `creature_template` SET `unit_flags` = 33555200, `flags_extra` = 130 WHERE `entry` = 41216;
UPDATE `creature_template` SET `HealthModifier` = 0.3, `DamageModifier` = 0.25 WHERE `entry` = 48713;
UPDATE `creature_template` SET `HealthModifier` = 0.912, `DamageModifier` = 0.5 WHERE `entry` = 48631;
UPDATE `creature_template` SET `flags_extra` = 2 WHERE `entry` = 48720;
