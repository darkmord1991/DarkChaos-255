-- Pandaria: ten mount items teach a mount that works.
-- They came with MoP's mount spells, and those point to creatures this server does not have, so nothing would be mounted.
-- The server already has the same ten mounts under its own spells (the items 300504 to 301370); the items teach those now.
-- Not in here: Grand Gryphon (93385), which has no source in the game and no own version.
-- Run it after RELEASE2_APPLY_20261222.sql. Needs a restart and an empty client cache (Cache/WDB).
UPDATE `item_template` SET `spellid_2` = CASE `entry`
    WHEN 79802 THEN 300866 WHEN 81354 THEN 301700 WHEN 85429 THEN 300864 WHEN 85430 THEN 300861 WHEN 89362 THEN 300899
    WHEN 89390 THEN 300903 WHEN 89391 THEN 300898 WHEN 94229 THEN 300841 WHEN 94230 THEN 300834 WHEN 94231 THEN 300839 END
  WHERE `spellid_1` = 55884 AND (`entry`, `spellid_2`) IN ((79802, 113199), (81354, 118089), (85429, 123993), (85430, 123992),
    (89362, 130086), (89390, 130137), (89391, 130138), (94229, 138425), (94230, 138424), (94231, 138426));
