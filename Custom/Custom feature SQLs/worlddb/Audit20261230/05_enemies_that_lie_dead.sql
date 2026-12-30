-- Enemies that look dead although they are alive (maps 750, 753 and 870), 2026-12-30
--
-- A few corpses of these kinds lie around in the original, and our sources gave their look (29266 and 96733, "Permanent Feign Death") to the
-- whole kind. For a player's client such an enemy is dead: nobody can attack it, and it does not fight. Bots do not notice, they can kill it.
-- 13 kinds, 147 spawns stand up again:
--   Twilight Highlands: Citadel Veteran (goal of 27654/27655), Twilight Sentinel, Stalker, Earthbinder and Cryomagus (goals of 28094/28107)
--   Badlands: Stonevault Wanderer
--   Pandaria: The Ook of Dook (goal of 30612, which no player could finish), Murkscale Striker (quest item of 30268), Krasari Mauler,
--             Wandering Greenback, Strongarm Private and Medic (goals of 31775)
--   Hyjal, Darkwhisper Gorge: 13 Fallen Cultists (goal of 751264 "The Fallen", which no player could finish)
-- The two Murkscale Strikers in the Crane Wing Refuge are real corpses: they keep the look and no longer crawl around.
-- Can be run again. Works from the next server start. Undo: 05_enemies_that_lie_dead_revert.sql.

UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (46205, 46713, 47401, 47406, 47407, 47409, 59105, 60188, 65841, 65842) AND `auras` = '29266';
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (58631, 58887) AND `auras` = '96733';

-- Stonevault Wanderer 46713 and Fallen Cultist 3640465 have the look on each spawn
UPDATE `creature_addon` SET `auras` = '' WHERE `guid` BETWEEN 14227450 AND 14227474 AND `auras` = '29266';
UPDATE `creature_addon` SET `auras` = '' WHERE `guid` IN (9844272, 9844273, 9844274, 9844276, 9844278, 9844283, 9844706, 9844708, 9844710, 9844723, 9844724, 9844726, 9845012) AND `auras` = '29266';

-- The two corpses in the Crane Wing Refuge
UPDATE `creature` SET `MovementType` = 0, `wander_distance` = 0 WHERE `id` = 58631 AND `guid` IN (4418711, 4418714);
DELETE FROM `creature_addon` WHERE `guid` IN (4418711, 4418714);
INSERT INTO `creature_addon` (`guid`, `path_id`, `mount`, `bytes1`, `bytes2`, `emote`, `visibilityDistanceType`, `auras`) VALUES
(4418711, 0, 0, 0, 1, 0, 0, '96733'),
(4418714, 0, 0, 0, 1, 0, 0, '96733');
