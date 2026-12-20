-- Reverts 12_scripted_flight_flags.sql (none of these templates carried 0x200 before it).
UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~512 WHERE `entry` IN (39294,39388,40320,48801,48832);
