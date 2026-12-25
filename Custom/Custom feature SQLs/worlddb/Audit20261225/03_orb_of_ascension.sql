-- Quest 25299 Mental Training: Speaking the Truth to Power (Hyjal): the Orb of Ascension works (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 03_orb_of_ascension_revert.sql
--
-- RUN IT ONLY AFTER THE CLIENT FILES OF THE SAME CHANGE ARE IN PLACE (Spell.dbc, SpellIcon.dbc, OverrideSpellData.dbc, two icons):
-- the orb holds the player in place until ten questions are answered, and without those files the buttons "Yes", "No" and
-- "Dismiss" do not show.
--
-- The orb, its questions and the answers are on the server already; the item had no spell and the bar with the buttons was missing.

DELETE FROM `overridespelldata_dbc` WHERE `ID` = 267;
INSERT INTO `overridespelldata_dbc` (`ID`, `Spells_1`, `Spells_2`, `Spells_3`, `Spells_4`, `Spells_5`, `Spells_6`, `Spells_7`, `Spells_8`, `Spells_9`, `Spells_10`, `Flags`) VALUES
(267, 73982, 73983, 0, 76643, 0, 0, 0, 0, 0, 0, 0);

UPDATE `item_template` SET `spellid_1` = 73984, `spelltrigger_1` = 0, `spellcooldown_1` = -1, `Flags` = 64 WHERE `entry` = 52828;

UPDATE `version` SET `cache_id` = `cache_id` + 1;
