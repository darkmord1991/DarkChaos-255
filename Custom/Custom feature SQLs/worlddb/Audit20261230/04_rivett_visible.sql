-- Boom Goes the Doonamite! (29967, Horde, The Jade Forest, map 870): make the second Rivett Clutchpop visible (2026-12-30)
--
-- The Rivett (56525) on the hill of Grookin Hill sends in the Jinyu attackers of this quest and also takes the quest back. Rivett wore an
-- invisibility (80852) that no player can see through, so no player could do or hand in the quest. The same aura hid Grookin Dooker (56530),
-- who stands beside them without a quest. It is of a kind this core has no room for (type 18 of 12), so it should not be used at all.
-- Both have no second copy on the same spot.
-- Can be run again. Works from the next server start. Undo: 04_rivett_visible_revert.sql.

UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (56525, 56530) AND `auras` = '80852';
