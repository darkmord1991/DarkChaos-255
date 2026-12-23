-- Pandaria: show the entrance and exit portals of the Temple of the Jade Serpent and Stormstout Brewery.
-- Both are type 31 objects with MoP's data (instance type 1, difficulty id 214). The 3.3.5 client reads these two fields as
-- map and difficulty and shows the portal only when the difficulty is the player's (0 to 2): 214 never is. As plain objects
-- (type 5) they are always shown. Same look, same places; the way in and out stays with the area triggers.
-- Run it after RELEASE2_APPLY_20261222.sql. Needs a restart and an empty client cache (Cache/WDB).
UPDATE `gameobject_template` SET `type` = 5, `Data0` = 0, `Data1` = 0
  WHERE `entry` IN (211640, 212899) AND `type` = 31 AND `Data0` = 1 AND `Data1` = 214;
