-- Firelands (map 720), Shannox: the crystal prisons (53819, heroic and 25 players 53820 to 53822) no longer regain health.
-- They cannot enter combat, so the server took them for idle and gave back a third of their health every 2 seconds.
-- That is about 36,000 a second: a raid of ten hardly breaks a prison that way, and whoever sits in one is lost for the fight.
-- Works at once for new prisons after: .reload creature_template 53819 53820 53821 53822 (or from the next start).
-- Undo: 15_prison_health_revert.sql

UPDATE `creature_template` SET `RegenHealth` = 0 WHERE `entry` IN (53819, 53820, 53821, 53822);
