-- DC runs the classic dungeons at Heroic and Mythic (dc_dungeon_setup: LBRS, BRD, Scholomance, Dire Maul), and Mythic
-- borrows Heroic for SmartAI difficulty flags and SpellDifficulty. Two stock rows were written for a normal-only world.
-- Ported from Ascension CoA #16044 (dd6d73c461, rev_20261216_31 and rev_20261216_34).
--
-- Spire Spider (LBRS): the On Death "Summon Spire Spiderling" (id 0, flags 514 = WHILE_CHARMED | DIFFICULTY_0) and
-- "Crystallize" (id 1, flags 2 = DIFFICULTY_0) were normal-only. Keep WHILE_CHARMED, drop the difficulty restriction.
UPDATE `smart_scripts` SET `event_flags` = 512
WHERE `entryorguid` = 10374 AND `source_type` = 0 AND `id` = 0 AND `event_flags` = 514;
UPDATE `smart_scripts` SET `event_flags` = 0
WHERE `entryorguid` = 10374 AND `source_type` = 0 AND `id` = 1 AND `event_flags` = 2;
--
-- Shadow Word: Pain 15654: the SpellDifficulty row 15654 -> 59864 swapped the classic casters' rank (Risen Protector,
-- Tendris Warpwood, Wildspawn Felsworn, Moira Bronzebeard, the Alterac Valley surveyors) for the Halls of Stone
-- heroic rank on every Heroic/Mythic run. The Halls of Stone Dark Rune Stormcaller (27984) casts 59864 itself
-- (heroic-only event), and the row is not in the server's SpellDifficulty.dbc, so removing it from the overlay
-- ends the swap. Needs a worldserver restart (SpellDifficulty is loaded at startup).
DELETE FROM `spelldifficulty_dbc`
WHERE `ID` = 15654 AND `DifficultySpellID_1` = 15654 AND `DifficultySpellID_2` = 59864;
