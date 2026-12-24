-- Pandaria (870): a stomp without end in the Dread Wastes, a swarm at one spot, and turtles that stunned themselves
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- Kyparite Pulverizer (65432, Dread Wastes): its Ground Stomp stuns for three seconds and came again every 3.4 to 4.7
-- seconds, from the first second on. The two weapon hits of the spell (200 % and 400 %) multiply on this server to
-- 800 %. In three days of fight records bots lost 34 of 69 fights, most within five seconds. The stomp now comes after
-- 4 to 6 seconds and then every 14 to 18, and hits for 400 %.
-- Coldbite Spawn (62228, Dread Wastes): 29 of them stand around one spot. Bots lost 68 of 351 fights. Damage goes down
-- to half, health stays (a fifth of a normal creature, as in the original).
-- Shoreshell Snapper (64725) and Elder Shoreshell Snapper (64726), Kun-Lai: "Dizzy" stuns the turtle itself for four
-- seconds and came again every 3.4 to 4.7 seconds. It now comes after 15 to 18 seconds and then every 25 to 30.
-- Way back: 53_stomp_and_spawn_revert.sql. Safe to run twice.

UPDATE `smart_scripts` SET `event_param1` = 4000, `event_param2` = 6000, `event_param3` = 14000, `event_param4` = 18000,
    `comment` = 'Kyparite Pulverizer - In Combat - Cast Ground Stomp'
    WHERE `entryorguid` = 65432 AND `source_type` = 0 AND `id` = 0 AND `action_param1` = 129375;
UPDATE `smart_scripts` SET `event_param1` = 15000, `event_param2` = 18000, `event_param3` = 25000,
    `event_param4` = 30000
    WHERE `entryorguid` IN (64725, 64726) AND `source_type` = 0 AND `id` = 0 AND `action_param1` = 125350;
UPDATE `spell_dbc` SET `EffectBasePoints_2` = 200 WHERE `ID` = 129375;
UPDATE `creature_template` SET `DamageModifier` = 0.28 WHERE `entry` = 62228;
