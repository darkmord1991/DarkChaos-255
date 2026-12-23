-- World bosses of Pandaria: dc_world_boss_schedule: on which weekdays a Celestial may come
--
-- Undo 50_schedule.sql: every row it touched as it was on live on 2026-12-22.

DELETE FROM `dc_world_boss_schedule` WHERE `id` IN (101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128);
