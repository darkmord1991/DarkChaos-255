-- Training dummies of the instances: not to be attacked by players or bots.
--
-- They cannot die (npc_training_dummy), and whoever strikes one stays in combat with it. A group of bots stood in front of
-- the dummy of the Scarlet Monastery for good (run of 2026-12-23). The monks go on practising: 0x100 is for players only.
-- Loaded at the server's start.

-- Scarlet Monastery (60197, 64446), Throne of Thunder (70245)
UPDATE `creature_template` SET `unit_flags` = `unit_flags` | 256 WHERE `entry` IN (60197, 64446, 70245);

-- Siege of Orgrimmar: the entry belongs to the stock dummies in the cities, so the flags go to these ten spawns only
-- (0x20000 of the template | 0x100).
UPDATE `creature` SET `unit_flags` = 131328 WHERE `guid` BETWEEN 4459029 AND 4459038 AND `id` = 32666 AND `map` = 1136;
