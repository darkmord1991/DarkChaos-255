-- Pandaria: 70 guards help in fights (2026-12-23)
--
-- Golden Lotus, Klaxxi and Anglers guards stood in the friendly stand-in faction 35 and watched. With MoP's own faction templates they attack
-- monsters next to them. Needs the five new rows of FactionTemplate.dbc on server and client FIRST. Quest givers keep the stand-in, so none of them dies in a fight.
-- Undo: 01_guards_revert.sql

UPDATE `creature_template` SET `faction` = 2485 WHERE `entry` IN (58505, 63939); -- Golden Lotus Defender, Golden Lotus Guard
UPDATE `creature_template` SET `faction` = 2486 WHERE `entry` IN (65140); -- Golden Lotus Pathguard
UPDATE `creature_template` SET `faction` = 2487 WHERE `entry` IN (59146, 65136); -- Golden Lotus Archer, Golden Lotus Outrider
UPDATE `creature_template` SET `faction` = 2556 WHERE `entry` IN (67160); -- Klaxxi Vess-Guard
UPDATE `creature_template` SET `faction` = 2612 WHERE `entry` IN (67197); -- Anglers Wharf Defender
