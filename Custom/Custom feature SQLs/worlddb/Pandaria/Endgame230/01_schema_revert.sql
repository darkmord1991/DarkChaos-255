-- Undo 01_schema.sql. The tables and the columns stay: they are empty or 0 then, and the worldserver may still read them.
DELETE FROM `dc_mplus_reward_band` WHERE `band_id` = 1;
UPDATE `dc_dungeon_mythic_profile` SET `reward_band` = 0, `spell_level` = 0 WHERE `reward_band` = 1;
