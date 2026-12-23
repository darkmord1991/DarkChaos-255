-- Undo of 11_instance_portals.sql
UPDATE `gameobject_template` SET `type` = 31, `Data0` = 1, `Data1` = 214
  WHERE `entry` IN (211640, 212899) AND `type` = 5 AND `Data0` = 0 AND `Data1` = 0;
