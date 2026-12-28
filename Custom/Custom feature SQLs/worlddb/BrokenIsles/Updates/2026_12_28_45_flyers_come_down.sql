-- Broken Isles: three kinds of flying enemies come down to whoever fights them (world database). Takes effect at the next server start.
-- Their main spell told them to stay where they were as long as it reached. In the air that meant: they went on casting
-- from up to 40 yards above the ground, and nobody could reach them with a sword. Now they cast on the way down.
-- Crawliac Hagfeather (Highmountain), Savage Felbat (Azsuna), Sinister Shrieker (Suramar): 40 of them.
UPDATE `smart_scripts` SET `action_param2` = 0
WHERE `source_type` = 0 AND `event_type` = 0 AND `action_type` = 11 AND `action_param2` = 64
  AND ((`entryorguid` = 95266 AND `id` = 1 AND `action_param1` = 194242)
    OR (`entryorguid` = 93556 AND `id` = 2 AND `action_param1` = 182739)
    OR (`entryorguid` = 101900 AND `id` = 2 AND `action_param1` = 182739));
