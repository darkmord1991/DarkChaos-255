-- Warlock pets above level 80: weapon damage of the melee pets.
-- pet_levelstats raised it in a straight line: x11.4 from 80 to 230, while the
-- white hit of every class follows dc_balance_reference.melee_growth (x53).
-- The pet's swing was worth 22% of the band's middle damage for Demonology at
-- 61-80 and 8% at 220-230.
-- Voidwalker 1860, Succubus 1863, Felhunter 417, Felguard 17252. Not the Imp
-- (416, does not swing) and not the Infernal (89, guardian with its own rule).
-- Levels 1-80 are not touched. Can be run again: it starts from the level-80 row.
-- Active after a restart. Revert: 01_warlock_pet_damage_revert.sql
UPDATE `pet_levelstats` p
JOIN `pet_levelstats` b ON b.`creature_entry` = p.`creature_entry` AND b.`level` = 80
JOIN `dc_balance_reference` r ON r.`level` = p.`level`
SET p.`min_dmg` = ROUND(b.`min_dmg` * r.`melee_growth`),
    p.`max_dmg` = ROUND(b.`max_dmg` * r.`melee_growth`)
WHERE p.`creature_entry` IN (417, 1860, 1863, 17252) AND p.`level` > 80;
