-- Crescent Grove (map 823): immunities for the five bosses (world database). Takes effect at the next server start. Safe to run twice.
-- Every stun, root, slow, silence and fear worked on them. They get the sets of the other imported bosses: none of these any more,
-- no knock back and no pull. Way back: 23_boss_immunities_undo.sql

-- Keeper Ranathos and Grovetender Engryss
UPDATE `creature_template` SET `CreatureImmunitiesId` = -361 WHERE `entry` IN (4020001, 4020002) AND `CreatureImmunitiesId` = 0;

-- High Priestess A'lathea, Fenektis the Deceiver and Master Raxxieth: their casts (Healing Touch, Fear) can still be interrupted
UPDATE `creature_template` SET `CreatureImmunitiesId` = -286 WHERE `entry` IN (4020005, 4020006, 4020007) AND `CreatureImmunitiesId` = 0;
