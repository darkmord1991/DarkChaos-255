-- Violet Hold (map 1544): rows that belong to the scripts and that no importer writes. Hand-written.
-- Needs 02_templates.sql (Sinclari, 102278) and 05_quests.sql (44400). Undo: 14_script_rows_revert.sql.

-- Tail Sweep of Shivermaw (201354): the cone lies behind the caster; 3.3.5 has no target type for that, only this mark.
DELETE FROM `spell_custom_attr` WHERE `spell_id` = 201354;
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(201354,2);

-- Essence of the Blood Princess (202781): no end of its own and 30 % more damage; 0x01000000 keeps it from being saved at a logout.
DELETE FROM `spell_custom_attr` WHERE `spell_id` = 202781;
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(202781,16777216);

-- Shield of Eyes (204140): five charges, one lost per hit, at most one hit in a second counts (Legion's own cooldown of the proc).
DELETE FROM `spell_proc` WHERE `SpellId` = 204140;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`, `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`, `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(204140,0,0,0,0,0,0,0,0,0,0,0,0,0,1000,0);

-- Violet Hold (44400): Legion's quest giver stands in Dalaran in a phase of her own and is not imported; Sinclari inside gives it.
DELETE FROM `creature_queststarter` WHERE `id` = 102278 AND `quest` = 44400;
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(102278,44400);
