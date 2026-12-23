-- Undo of 17_medallion_and_glider.sql.
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0 WHERE `entry` = 86526;
UPDATE `conditions` SET `ConditionValue1` = 1 WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 115146 AND `ConditionTypeOrReference` = 36;
