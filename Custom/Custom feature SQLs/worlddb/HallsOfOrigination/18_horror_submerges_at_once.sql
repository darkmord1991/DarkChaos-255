-- Halls of Origination: the Dustbone Horrors near Earthrager Ptah really vanish at 20 % health (world database).
-- Takes effect at the next server start.
-- They cannot die: at 20 % health they stop fighting and cast Submerge, which takes 4.7 seconds. Any stun broke that
-- cast, and they only tried again a minute later, so a group could be stuck on one of them for five minutes.
-- Now Submerge works at once and cannot be interrupted.
UPDATE `smart_scripts` SET `action_param2` = 3
WHERE `source_type` = 0 AND `entryorguid` = 40808 AND `id` = 3 AND `action_type` = 11 AND `action_param1` = 76084
  AND `action_param2` = 0;
