-- Vortex Pinnacle (map 657): the Young Storm Dragon (45919) healed itself to full health every 12 seconds or so.
-- It takes off in the fight and then hovers 7.875 yards above the floor. It cannot fly, and from more than 7 yards above
-- the floor the server finds no way to its target. After 5 seconds without a way it cannot be hurt and gets all its
-- health back. With 4.5 yards it still hovers, and the server finds the way.
-- Keystone groups lost up to 20 minutes on it. Runs that start after ".reload creature_template 45919" have the new height.
-- Run it again after 03_creature_templates.sql.
UPDATE `creature_template` SET `HoverHeight` = 4.5 WHERE `entry` = 45919;
