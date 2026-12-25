-- Pandaria 66: quest 30084 "Borderlands" can be finished: the Memorial Flames of Rin and Po
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 66_memorial_flames_revert.sql
--
-- Why: the Flame of Zhu's Watch works only within 10 yards of a memorial flame. Two of the three flames carry the numbers 210213 and
-- 210214, which an old row of ours already used for New Year banners. So a banner stood at both places and the item did nothing there.
-- Nobody else uses the two rows: each has one spawn, at its flame. They get the data of the source, like the first flame (210191).

UPDATE `gameobject_template` SET `type` = 8, `displayId` = 11113, `name` = 'Memorial Flame of Rin', `size` = 3, `Data0` = 1752, `Data1` = 10, `Data4` = 30084 WHERE `entry` = 210213;
UPDATE `gameobject_template` SET `type` = 8, `displayId` = 11114, `name` = 'Memorial Flame of Po', `size` = 3, `Data0` = 1752, `Data1` = 10, `Data4` = 30084 WHERE `entry` = 210214;
UPDATE `gameobject_template_addon` SET `flags` = 4 WHERE `entry` IN (210213, 210214);
