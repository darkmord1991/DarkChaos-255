-- Blackwing Descent: Maimgor (42768) onto the walkway (world database). Takes effect at the next server start.
-- He sat 4 yards beyond the railing, 8 yards above the walkway: whoever ran to him fell into the pit, and he could not follow and healed.
-- His companions Pyrecraw and Ivoroc hover right above the walkway and stay as they are. Undo: 42_maimgor_place_revert.sql
UPDATE `creature` SET `position_y` = -308, `position_z` = 67.1 WHERE `guid` = 9555060 AND `id` = 42768;
