-- Shadowfang Keep (map 825): immunities for the bosses, normal and heroic. For acore_world. No build.
-- Every stun, root, slow, silence and fear worked on them. They get set -286: none of these any more, no knock back and no pull,
-- but their casts can still be interrupted (Ashbury and Walden need that).
-- Works from the next server start. Safe to run twice. Way back: 28_boss_immunities_undo.sql

-- Ashbury, Silverlaine, Springvale, Walden, Godfrey and Ironmane
UPDATE `creature_template` SET `CreatureImmunitiesId` = -286 WHERE `entry` IN (5003887, 5004278, 5046962, 5046963, 5046964, 5049708, 5049709, 5049710, 5049711, 5049712, 5061969, 5061971);

-- The three apothecaries of the Valentine event: the set of their originals (36272, 36296, 36565)
UPDATE `creature_template` SET `CreatureImmunitiesId` = -268 WHERE `entry` IN (5036272, 5036296, 5036565);
