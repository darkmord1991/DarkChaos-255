-- Undo of 06_flight_license_1220.sql: every row it adds has an id of its own, nothing existing is changed.
-- Characters who learned 300615 keep the entry in acore_chars.character_spell; the server ignores it once the spell is gone.
DELETE FROM `spell_dbc` WHERE `ID` = 300615;
DELETE FROM `spell_script_names` WHERE `spell_id` = 300615;
DELETE FROM `trainer_spell` WHERE `SpellId` = 300615;
DELETE FROM `quest_template` WHERE `ID` = 81335;
DELETE FROM `quest_offer_reward` WHERE `ID` = 81335;
DELETE FROM `creature_questender` WHERE `quest` = 81335;
DELETE FROM `quest_poi` WHERE `QuestID` = 81335;
DELETE FROM `quest_poi_points` WHERE `QuestID` = 81335;
