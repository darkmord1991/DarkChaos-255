-- DarkChaos professions, phase 4: removes the crater anvil and forge of rev_1796410922034272700.sql (map 37).
-- Apply to acore_world, then restart the worldserver.

DELETE FROM `gameobject` WHERE `guid` IN (9001582, 9001583) AND `id` IN (1684, 1685);
