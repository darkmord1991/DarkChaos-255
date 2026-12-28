-- Broken Isles, Stormheim: the Juvenile Squallhunters fight back (world database). Takes effect at the next server start.
-- They count as something to ride and got the behaviour of a mount from the server: they stood still while they were killed.
UPDATE `creature_template` SET `AIName` = 'AggressorAI' WHERE `entry` = 107258 AND `AIName` = '' AND `ScriptName` = '';
