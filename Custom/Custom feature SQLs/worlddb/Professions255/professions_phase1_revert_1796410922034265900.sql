-- DarkChaos professions: revert Phase 1 (ranks 7-10, hub Tailoring, fishing skill per zone)
--
-- Undoes rev_1796410922034265600 (ranks), rev_1796410922034265700 (hub) and rev_1796410922034265800 (fishing).
-- The DBC rows stay in Spell.dbc / SkillLineAbility.dbc / SkillTiers.dbc and do nothing without these rows.
-- Characters that trained rank 7+ keep their skill value; their rank spells (360007-360550) are unknown after
-- the revert and the server drops them at login. Apply to acore_world, then restart the worldserver.

-- Ranks
DELETE FROM `trainer_spell` WHERE `SpellId` BETWEEN 360000 AND 360559;
DELETE FROM `spell_ranks` WHERE `spell_id` BETWEEN 360000 AND 360559;
DELETE FROM `spell_dbc` WHERE `ID` BETWEEN 360000 AND 360559;
DELETE FROM `skilllineability_dbc` WHERE `ID` BETWEEN 60000 AND 60149;
DELETE FROM `skilltiers_dbc` WHERE `ID` IN (2, 23, 41, 61, 62, 63, 161);

-- Hub: the second Blacksmithing pair comes back, the Cloth vendor goes
UPDATE `creature` SET `id` = 95002 WHERE `guid` = 9001576 AND `id` = 95011;
UPDATE `creature` SET `id` = 500013 WHERE `guid` = 9001577 AND `id` = 500102;
DELETE FROM `creature` WHERE `guid` = 9001573 AND `id` = 500018;

-- Fishing
DELETE FROM `skill_fishing_base_level` WHERE `entry` IN (4923, 4924, 4925, 4926, 4927, 4928, 4929, 4930, 4931, 4932, 4933, 4935, 4936, 4937, 4938, 4939, 4940, 16819, 16833, 16841, 16849, 16858, 16859);
