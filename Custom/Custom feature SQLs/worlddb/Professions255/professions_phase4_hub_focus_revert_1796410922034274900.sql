-- DarkChaos professions, phase 4: removes the hub anvil and forge of rev_1796410922034272500.sql (map 745).
-- Apply to acore_world, then restart the worldserver.

DELETE FROM `gameobject` WHERE `guid` IN (9001580, 9001581) AND `id` IN (1684, 1685);
