-- The Bastion of Twilight (map 671): load-time fixes from the minipc Errors.log after the 2026-12-13 deploy.
--
-- Needs 03_ and 06_. Re-runnable: DELETE + INSERT, and UPDATEs to fixed values.
--
-- 1. Halfus' dragons could not be freed. The dragon roll turns the chosen dragons into the *_ENCOUNTER entries
--    (44653 / 44826 / 44828 / 44829, difficulty entries 46212-46223) with UpdateEntry, and those templates carry
--    UNIT_NPC_FLAG_SPELLCLICK. ObjectMgr::LoadNPCSpellClickSpells strips that flag from every template without an
--    npc_spellclick_spells row, so the client never offered the click and BeforeSpellClick never ran. One row per
--    entry keeps the flag. npc_halfus_enslaved_dragon handles the click in BeforeSpellClick and returns false, so
--    the row's spell is never cast: 56685 is the dummy the DC zone scripts already use. Cata's own spells (83447 /
--    83589 / 83590 / 83591) are not in our Spell.dbc, and a row with an unknown spell is skipped at load.
-- 2. 18 boss loot rows reference a reference_loot_template with MinCount 1 and MaxCount 2 / 3 / 6. LootMgr rolls a
--    reference MaxCount times and ignores MinCount, so MinCount = MaxCount keeps the drops as they are and ends the
--    "minCount != maxCount" load error.
-- 3. Lava Scarab 47079: Cata creature family 53 is not in our CreatureFamily.dbc (the core reset it to 0 at load).
-- 4. Collapsing Twilight Portal 46301 (not ported, never summoned) and Twilight Portal 51551 (9 decorative spawns,
--    Cata click spell 86296 not ported): the spellclick flag goes, as the core already did at load.

DELETE FROM `npc_spellclick_spells` WHERE `spell_id` = 56685 AND `npc_entry` IN (44653,44826,44828,44829,46212,46213,46214,46215,46216,46217,46218,46219,46220,46221,46222,46223);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(44653, 56685, 1, 0), -- Time Warden (encounter)
(44826, 56685, 1, 0), -- Storm Rider (encounter)
(44828, 56685, 1, 0), -- Nether Scion (encounter)
(44829, 56685, 1, 0), -- Slate Dragon (encounter)
(46212, 56685, 1, 0), -- Nether Scion (1)
(46213, 56685, 1, 0), -- Nether Scion (2)
(46214, 56685, 1, 0), -- Nether Scion (3)
(46215, 56685, 1, 0), -- Slate Dragon (1)
(46216, 56685, 1, 0), -- Slate Dragon (2)
(46217, 56685, 1, 0), -- Slate Dragon (3)
(46218, 56685, 1, 0), -- Storm Rider (1)
(46219, 56685, 1, 0), -- Storm Rider (2)
(46220, 56685, 1, 0), -- Storm Rider (3)
(46221, 56685, 1, 0), -- Time Warden (1)
(46222, 56685, 1, 0), -- Time Warden (2)
(46223, 56685, 1, 0); -- Time Warden (3)

UPDATE `creature_loot_template` SET `MinCount` = `MaxCount`
WHERE `Entry` IN (43324,43735,44600,45213,46209,46210,46211,49619,49620,49621,49744,49897,49899,49903,49905,50131,50132,50133)
  AND `Reference` IN (34411,433240,433241,437350,437351,446000,459920,462100,498980)
  AND `MinCount` <> `MaxCount`;

UPDATE `creature_template` SET `family` = 0 WHERE `entry` = 47079 AND `family` = 53;

UPDATE `creature_template` SET `npcflag` = `npcflag` & ~16777216 WHERE `entry` IN (46301,51551);
