-- Broken Isles, Suramar: Thalrenus Rivertree speaks his last two lines himself (world database). Takes effect at the next server start.
-- Quest 40972 Last Stand of the Moon Guard: the script gave both lines to whoever started it. That is Syrana Starweaver, who does not
-- have these texts, so nobody said them. The target 1 is Thalrenus himself, as in the first part of the scene (10176600).
UPDATE `smart_scripts` SET `target_type` = 1
WHERE `entryorguid` = 10176601 AND `source_type` = 9 AND `id` IN (0, 1) AND `action_type` = 1 AND `target_type` = 7;
