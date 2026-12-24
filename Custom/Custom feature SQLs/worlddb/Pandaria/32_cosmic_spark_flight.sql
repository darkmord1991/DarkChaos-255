-- Cosmic Sparks (Elegon, Mogu'shan Vaults) keep their flight: npc_cosmic_spark sets it, and without this flag the core
-- takes it away again at the first step of the fight. 0x200 = no update of the movement flags by the core.
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 512 WHERE `entry` IN (62618, 462618, 562618, 662618);
