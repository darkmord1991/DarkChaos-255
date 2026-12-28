-- "Trapped!" (29929, Jade Forest, level 191) can be finished (2026-12-27).
--
-- Free 8 Greenstone Miners: a click on a miner gave the credit to the enemy the miner was fighting. A miner fights nobody, so
-- the credit went nowhere. Nobody, player or bot, could finish the quest, nor get the ones behind it (29930, 29931, 30495).
-- Now the credit goes to the player who clicks. The miner cheers and leaves after 3 seconds, so each one counts once.
-- He is back after a minute, as before.
--
DELETE FROM `smart_scripts` WHERE (`entryorguid` = 56464) AND (`source_type` = 0) AND (`id` IN (0, 1, 2, 3, 4));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(56464, 0, 0, 1, 64, 0, 100, 0, 0, 0, 0, 0, 0, 0, 33, 56464, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Greenstone Miner - On Gossip Hello - Quest Credit Trapped! for the Player'),
(56464, 0, 1, 2, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 83, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Greenstone Miner - Linked - Remove Npc Flag Gossip'),
(56464, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 72, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Greenstone Miner - Linked - Close Gossip'),
(56464, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 5, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Greenstone Miner - Linked - Play Emote Cheer'),
(56464, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 41, 3000, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Greenstone Miner - Linked - Despawn in 3 Seconds');
