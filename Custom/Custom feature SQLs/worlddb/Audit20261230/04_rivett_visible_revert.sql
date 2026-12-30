-- Undo of 04_rivett_visible.sql: Rivett Clutchpop (56525) and Grookin Dooker (56530) are invisible again.

UPDATE `creature_template_addon` SET `auras` = '80852' WHERE `entry` IN (56525, 56530) AND `auras` = '';
