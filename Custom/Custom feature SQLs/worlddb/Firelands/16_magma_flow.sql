-- Firelands (map 720), Lord Rhyolith: the lava lines out of a broken volcano (97230) explode only once, at their end.
-- The row also set off the explosion (97234, 37,500 damage within 2 yards) at every single yard while the line still grows, so whoever stood
-- on it took several of them within a second. The script of the boss does the explosion at the end, after 8 seconds.
-- The burning ground (2,500 every 3 seconds) stays. Needs a restart. Undo: 16_magma_flow_revert.sql

UPDATE `spell_dbc` SET `Effect_2` = 0, `ImplicitTargetA_2` = 0, `EffectTriggerSpell_2` = 0 WHERE `ID` = 97230;
