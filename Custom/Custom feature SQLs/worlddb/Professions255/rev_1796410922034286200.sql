-- DarkChaos professions phase 7: the crafting orders board's clerk (acore_world).
--
-- Merra Quillstone <Crafting Orders> (creature 360014, ScriptName npc_dc_profession_orders, in
-- Professions/dc_professions_orders.cpp) stands in the Jade Forest ring between the Alchemy and First Aid trainers.
-- Talking to her opens the Orders page of the Professions window; posting and filling an order happen within
-- DC.Professions.Orders.BoardRange yards of her. Her gossip texts are npc_text 360014 (board open) and 360015
-- (closed).
-- The orders themselves live in the characters database (chardb/Professions255/rev_1796410922034286210.sql).
-- Revert: professions_phase7_orders_revert_1796410922034286960.sql.

-- 1. The clerk (copy of the Artisan Quartermaster 360000)
DROP TEMPORARY TABLE IF EXISTS `dc_tmp_clerk`;
CREATE TEMPORARY TABLE `dc_tmp_clerk` SELECT * FROM `creature_template` WHERE `entry` = 360000;
UPDATE `dc_tmp_clerk` SET `entry` = 360014, `name` = 'Merra Quillstone', `subname` = 'Crafting Orders', `minlevel` = 80, `maxlevel` = 80, `faction` = 35, `npcflag` = 1, `gossip_menu_id` = 0, `AIName` = '', `ScriptName` = 'npc_dc_profession_orders', `VerifiedBuild` = 0;
REPLACE INTO `creature_template` SELECT * FROM `dc_tmp_clerk`;
DROP TEMPORARY TABLE IF EXISTS `dc_tmp_clerk`;
DELETE FROM `creature_template_model` WHERE `CreatureID` = 360014;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(360014, 0, 25649, 1.0, 1.0, 0);

-- 2. Her spot in the ring (map 745)
DELETE FROM `creature` WHERE `id` = 360014 AND `guid` = 9010516;
INSERT INTO `creature` (`guid`, `id`, `map`, `zoneId`, `areaId`, `spawnMask`, `phaseMask`, `equipment_id`, `position_x`, `position_y`, `position_z`, `orientation`, `spawntimesecs`, `wander_distance`, `currentwaypoint`, `MovementType`) VALUES
(9010516, 360014, 745, 0, 0, 1, 1, 0, 856.5, -2445.0, 176.3, 4.0, 300, 0, 0, 0);

-- 3. Her texts
DELETE FROM `npc_text` WHERE `ID` IN (360014, 360015);
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`) VALUES
(360014, 'Leave an order on the board: a recipe past Grand Master, every reagent it needs, and a tip for the crafter. Whoever knows the recipe makes it, and it comes to you by mail. Crafters fill the orders here; the tip follows them by mail.$B$BThe board opens in your Professions window. An order nobody fills comes back to you by mail, reagents, tip and all.', 'Leave an order on the board: a recipe past Grand Master, every reagent it needs, and a tip for the crafter. Whoever knows the recipe makes it, and it comes to you by mail. Crafters fill the orders here; the tip follows them by mail.$B$BThe board opens in your Professions window. An order nobody fills comes back to you by mail, reagents, tip and all.', 0, 0, 1),
(360015, 'The board is closed for now. An order already on it can still be cancelled from your Professions window, and one nobody fills comes back by mail when its time runs out.', 'The board is closed for now. An order already on it can still be cancelled from your Professions window, and one nobody fills comes back by mail when its time runs out.', 0, 0, 1);
