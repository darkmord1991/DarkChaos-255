-- Emerald Sanctum (map 824): immunities for the five bosses (world database). Takes effect at the next server start. Safe to run twice.
-- Every stun, root, slow, silence and fear worked on them. They get the sets of the other imported bosses: none of these any more,
-- no knock back and no pull. Way back: 24_boss_immunities_undo.sql

-- Ysondre, Lethon, Emeriss and Taerar the Wakeners
UPDATE `creature_template` SET `CreatureImmunitiesId` = -361 WHERE `entry` IN (4030002, 4030003, 4030004, 4030005) AND `CreatureImmunitiesId` = 0;

-- Erennius: his Fear can still be interrupted
UPDATE `creature_template` SET `CreatureImmunitiesId` = -286 WHERE `entry` = 4030001 AND `CreatureImmunitiesId` = 0;
