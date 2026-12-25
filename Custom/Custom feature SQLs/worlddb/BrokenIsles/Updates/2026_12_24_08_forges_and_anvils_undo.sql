-- Undo of 2026_12_24_08_forges_and_anvils.sql
-- For the database acore_world. Can be run again.

UPDATE `gameobject_template` SET `Data0` = 1869 WHERE `entry` = 241437 AND `Data0` = 3; -- Greenhoof's Forge, Thunder Totem
UPDATE `gameobject_template` SET `Data0` = 1870 WHERE `entry` = 241438 AND `Data0` = 1; -- Greenhoof's Anvil, Thunder Totem
UPDATE `gameobject_template` SET `Data0` = 1872 WHERE `entry` = 241694 AND `Data0` = 3; -- Felsmith Forge, Suramar
UPDATE `gameobject_template` SET `Data0` = 1871 WHERE `entry` = 241695 AND `Data0` = 1; -- Felsmith Anvil, Suramar
