-- DarkChaos: Deepholm - the Temperamental Rumbler and the Raging Crystal-walker can be killed
--
-- 43480 Temperamental Rumbler (25 spawns) and 43373 Raging Crystal-walker (12 spawns) came in with the Neltharion
-- SmartAI of rev ...002. Their row id 2 runs SET_INVINCIBILITY_HP_LEVEL (action 42) at 1 % of max health as soon as
-- the mob enters combat, so the mob stops taking damage at 1 %, against players and bots too. Bot fights against
-- them in the 2026-12-09 run: 13, every one lost by the bot after 3-4 minutes on average (the longest 10 minutes).
-- After: both die like any other mob. Their other rows stay: the spells (80835, 36645) and the Rumbler's attack on a
-- Verlok Pillartumbler 43513 within 20 yd. That fight can now end with either one dead, and both respawn as usual.
-- Owner's choice 2026-12-09.
--
-- Rev ...002 holds the two rows: run this file again after a re-run of 002.
-- Revert: invincible_revert_1796500000000000033.sql. Apply to acore_world, then restart the worldserver.

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (43373,43480) AND `id` = 2 AND `action_type` = 42;
