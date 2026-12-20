-- DarkChaos: revert of 04_quest_item_spells_3.sql (quest item spells round 3, 2026-12-19). Restart afterwards.
-- The Spell.dbc rows stay unless the *.pre-questspells3-20261219.bak copies are restored; with the items reset
-- below, nothing casts them.

UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = -1
    WHERE `entry` = 46094 AND `spellid_1` = 64558;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = -1
    WHERE `entry` = 60678 AND `spellid_1` = 83108;
UPDATE `item_template` SET `spellid_1` = 0, `spelltrigger_1` = 0, `spellcharges_1` = 0, `spellcooldown_1` = -1
    WHERE `entry` = 55152 AND `spellid_1` = 65308;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (64558, 65308, 83108) AND `SourceId` = 0;

UPDATE `quest_template` SET `StartItem` = 0 WHERE `ID` = 25622 AND `StartItem` = 55152;
UPDATE `quest_template_addon` SET `ProvidedItemCount` = 0 WHERE `ID` = 25622 AND `ProvidedItemCount` = 1;
UPDATE `quest_template` SET `LogDescription` = CONCAT('Obtain a Warsong Flame Thrower from a Krom''gar Incinerator ',
    'and use the Warsong Flame Thrower to destroy 8 Warsong Stockpiles.')
    WHERE `ID` = 25622 AND `LogDescription` = 'Use the Warsong Flame Thrower to destroy 8 Warsong Stockpiles.';
DELETE FROM `quest_poi` WHERE `QuestID` = 25622 AND `id` = 0;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 25622 AND `Idx1` = 0;

DELETE FROM `creature` WHERE `guid` IN (9039111, 9039112, 9039113, 9039114, 9039115, 9039116, 9039117, 9039118, 9039119, 9039120) AND `map` = 750;

DELETE FROM `smart_scripts` WHERE `entryorguid` IN (3640957, 3634123, 3644360) AND `source_type` = 0;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` IN (3640957, 3634123, 3644360) AND `AIName` = 'SmartAI';

UPDATE `creature` SET `spawntimesecs` = 300
    WHERE `guid` IN (13215167, 13215168) AND `id` = 3644360 AND `spawntimesecs` = 60;
