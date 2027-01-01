-- Undo of 15_prison_health.sql. Works at once after: .reload creature_template 53819 53820 53821 53822
UPDATE `creature_template` SET `RegenHealth` = 1 WHERE `entry` IN (53819, 53820, 53821, 53822);
