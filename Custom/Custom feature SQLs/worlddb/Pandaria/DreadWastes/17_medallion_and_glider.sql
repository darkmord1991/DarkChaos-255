-- Dread Wastes: Swarmkeeper's Medallion (item 86526) gets its equip effect, and one condition loses a value the server does not use.
-- The equip spell 128887 was not in our tables, so the item had no effect and the 48 `spell_area` rows of the speed bonus 128882
-- (04_spawns.sql) could never apply; the server named each of them at its start. Needs 05_spell_dbc.sql and the DBCs of release 6 first.
UPDATE `item_template` SET `spellid_1` = 128887, `spelltrigger_1` = 1 WHERE `entry` = 86526;
-- Gate of the Setting Sun, spell 115146: "is alive" (type 36) takes no value; the server said so at its start. No other effect.
UPDATE `conditions` SET `ConditionValue1` = 0 WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 115146 AND `ConditionTypeOrReference` = 36;
