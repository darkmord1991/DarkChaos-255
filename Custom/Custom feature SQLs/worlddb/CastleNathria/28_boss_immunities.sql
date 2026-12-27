-- Castle Nathria (map 2296): immunities for the 13 bosses (world database). Takes effect at the next server start. Safe to run twice.
-- They were imported without any: every stun, root and slow worked on them, and one stun ends a charge, a jump or a flight halfway.
-- Set -361 of the other imported raid bosses: no stun, root, slow, silence, fear, interrupt and the like, no knock back and no pull.
-- Sludgefist still stuns himself when he runs into a pillar, his script does that directly. Way back: 28_boss_immunities_undo.sql

-- Hungering Destroyer, Shriekwing, Sludgefist, Altimor, Inerva, Kael'thas, Xy'mox, Stavros, Niklaus, Denathrius, Kaal, Grashaal
UPDATE `creature_template` SET `CreatureImmunitiesId` = -361 WHERE `entry` IN (164261, 164406, 164407, 165066, 165521, 165759, 166644, 166970, 166971, 167406, 168112, 168113) AND `CreatureImmunitiesId` = 0;

-- Baroness Frieda: the same without the immunity to interrupts, her Dreadbolt Volley is meant to be interrupted
UPDATE `creature_template` SET `CreatureImmunitiesId` = -286 WHERE `entry` = 166969 AND `CreatureImmunitiesId` = 0;
