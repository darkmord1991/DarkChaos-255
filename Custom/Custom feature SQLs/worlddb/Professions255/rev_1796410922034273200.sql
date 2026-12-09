-- DarkChaos professions, phase 6 groundwork: the table that keeps a greater glyph and its base glyph apart
--
-- Each row names a greater glyph and the glyph it improves, both by GlyphProperties id (the glyph id a glyph
-- spell's SPELL_EFFECT_APPLY_GLYPH carries in MiscValue, and the value character_glyphs stores). Both must be of
-- the same kind (TypeFlags: major or minor). dc_professions.cpp reads the table at startup and then refuses to
-- inscribe either glyph while the other sits in another glyph slot of the active spec (the client shows "unique
-- glyph"). Putting one in the slot that holds the other replaces it, as with any glyph.
-- tools/professions/check_professions.py checks the rows against GlyphProperties.dbc and the characters'
-- glyphs against the rows.
--
-- The table starts empty: the greater glyphs come later with their own rows and revert. Nothing to undo here
-- (the reverts of the other phases keep their tables too). Re-running gives the same result.
-- Apply to acore_world, then restart the worldserver.

CREATE TABLE IF NOT EXISTS `dc_profession_glyph_link` (
  `glyph` INT UNSIGNED NOT NULL COMMENT 'GlyphProperties id of the greater glyph',
  `base_glyph` INT UNSIGNED NOT NULL COMMENT 'GlyphProperties id of the glyph it improves',
  `comment` VARCHAR(100) NOT NULL DEFAULT '',
  PRIMARY KEY (`glyph`, `base_glyph`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DC professions: glyph pairs';
