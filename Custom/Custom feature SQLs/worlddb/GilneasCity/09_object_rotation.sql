-- Gilneas City (map 815): exact rotation values for 18 objects. For acore_world. No build.
-- 04_objects.sql wrote them with five digits. That is too coarse for the check at the start, and the server log named all 18.
-- The server already used the facing instead, so nothing looks different. Way back: 09_object_rotation_undo.sql
UPDATE `gameobject` SET `rotation2` = SIN(`orientation` / 2), `rotation3` = COS(`orientation` / 2)
WHERE `map` = 815 AND `guid` IN (16580008, 16580017, 16580064, 16580065, 16580090, 16580092, 16580101, 16580108, 16580159, 16580179, 16580180, 16580184, 16580190, 16580220, 16580227, 16580229, 16580239, 16580252);
