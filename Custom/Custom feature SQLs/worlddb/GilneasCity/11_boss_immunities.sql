-- Gilneas City (map 815): immunities for the five side bosses. For acore_world. No build.
-- Every stun, root, slow, silence and fear worked on them. They get the set of the Scarlet Citadel bosses (-286): none of these any more,
-- no knock back and no pull, but their casts can still be interrupted. Greymane and the Harlows have a set already.
-- Works from the next server start. Safe to run twice. Way back: 11_boss_immunities_undo.sql
UPDATE `creature_template` SET `CreatureImmunitiesId` = -286 WHERE `entry` IN (5840003, 5840004, 5840005, 5840006, 5840007);
