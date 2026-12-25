-- Spirit of Malorne (3652176, Mount Hyjal, 6 spawns) attacked players although nobody can select it (flag 0x2000000), so
-- players and playerbots stayed in combat with nothing to fight. The Cataclysm original is immune to players (256).
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 256 WHERE `entry` = 3652176;
