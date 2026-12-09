-- DarkChaos professions phase 7, revert of rev_1796410922034286200.sql (acore_world): takes the crafting orders
-- board's clerk out of the world (her spawn) and removes her texts. Her template and model stay, unspawned, as the
-- earlier phases' vendors do (creature_template rows are not deleted). The characters tables keep their orders: with
-- the clerk gone nothing can be posted or filled, and open orders can still be cancelled and still expire (a
-- worldserver with the board's code keeps doing that).

DELETE FROM `creature` WHERE `id` = 360014 AND `guid` = 9010516;
DELETE FROM `npc_text` WHERE `ID` IN (360014, 360015);
