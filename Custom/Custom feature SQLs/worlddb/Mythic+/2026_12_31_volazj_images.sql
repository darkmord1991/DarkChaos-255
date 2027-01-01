-- Ahn'kahet (map 619), Herald Volazj: gives the Twisted Visages (30625) their own script.
-- When a player dies in the Insanity phase, the images of that player go home and wait. One that nobody comes close to
-- kept the Herald out of reach for good, and the run was lost. With the script they look for the next living player.
-- The script is in the first server build after 2026-12-31 14:00. Before that build the file changes nothing.
UPDATE `creature_template` SET `ScriptName` = 'npc_dc_volazj_image' WHERE `entry` = 30625;
