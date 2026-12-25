-- The forges and anvils beside two trainers (Ronos Ironhorn in Thunder Totem, Felsmith Nal'ryssa in Suramar) work for our recipes.
-- They had numbers that only Legion's own spells ask for; now 1 = anvil and 3 = forge, as everywhere else. No spell of ours asks for the old numbers.
-- For the database acore_world. Can be run again. Undo: 2026_12_24_08_forges_and_anvils_undo.sql

UPDATE `gameobject_template` SET `Data0` = 3 WHERE `entry` = 241437 AND `Data0` = 1869; -- Greenhoof's Forge, Thunder Totem
UPDATE `gameobject_template` SET `Data0` = 1 WHERE `entry` = 241438 AND `Data0` = 1870; -- Greenhoof's Anvil, Thunder Totem
UPDATE `gameobject_template` SET `Data0` = 3 WHERE `entry` = 241694 AND `Data0` = 1872; -- Felsmith Forge, Suramar
UPDATE `gameobject_template` SET `Data0` = 1 WHERE `entry` = 241695 AND `Data0` = 1871; -- Felsmith Anvil, Suramar
