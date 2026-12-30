-- Hyjal (map 750): three quest bosses lose health until their helpers work
--
-- Garnoth (quest 25310), Sethria (25776) and King Moltron (25550) keep the Cataclysm health that counts on help: the talisman, rocket or
-- drums of the quest should call it, but these items have no spell here yet. Ordinary quest elites of this level have a modifier of 3.9.
-- Of the bots that took the three quests, 42 of 171, 75 of 565 and 19 of 38 finished them. The new values are my estimate, no source.
-- Keep the values when the items work: bots never use such quest items.
-- Can be run again. Works from the next server start. Undo: 344_quest_bosses_health_revert.sql.

UPDATE `creature_template` SET `HealthModifier` = 8 WHERE `entry` = 3639726; -- Garnoth, Fist of the Legion (30)
UPDATE `creature_template` SET `HealthModifier` = 5 WHERE `entry` = 3641255; -- Sethria (10)
UPDATE `creature_template` SET `HealthModifier` = 6 WHERE `entry` = 3640998; -- King Moltron (15)
