-- Reverts 13_void_add_spells.sql.
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (41148,41208);
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (41148,41208) AND `AIName` = 'SmartAI';
DELETE FROM `spelldifficulty_dbc` WHERE `ID` IN (76146);
DELETE FROM `spell_dbc` WHERE `ID` IN (77238,76959,76903,76146,89846);
