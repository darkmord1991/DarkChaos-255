-- Takes 01c_bite_new_families.sql out again. Database: acore_world, works from the next server start.
-- Pets that have learned higher ranks of Bite already keep them.

DELETE FROM `skilllineability_dbc` WHERE `ID` BETWEEN 77900 AND 77955;
UPDATE `skilllineability_dbc` SET `SupercededBySpell` = 0 WHERE `SkillLine` IN (808, 811, 817, 1305, 2361, 2189, 986, 2719) AND `Spell` = 52474;
