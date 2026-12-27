-- Giant Isles (map 1405): immunities for the three world bosses (world database). Takes effect at the next server start. Safe to run twice.
-- Every stun, root and slow worked on them. They get the sets of the imported raid bosses: no stun, root, slow, silence, fear and the like,
-- no knock back and no pull. Way back: giant_isles_boss_immunities_undo.sql

-- Oondasta and Thok the Bloodthirsty
UPDATE `creature_template` SET `CreatureImmunitiesId` = -361 WHERE `entry` IN (400100, 400101) AND `CreatureImmunitiesId` = 0;

-- Nalak the Storm Lord: his casts can still be interrupted
UPDATE `creature_template` SET `CreatureImmunitiesId` = -286 WHERE `entry` = 400102 AND `CreatureImmunitiesId` = 0;
