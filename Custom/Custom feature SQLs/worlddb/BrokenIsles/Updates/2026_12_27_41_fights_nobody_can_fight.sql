-- Broken Isles: creatures that kept players in a fight they could not fight (world database). Takes effect at the next server start.
-- Nobody can select or hit these creatures. Whoever met one stayed in combat: no rest, no mount, no enemy.

-- They hurt with an area spell of their own and do not attack. They still hurt, but no longer start a fight (8192 = cannot enter combat).
-- 92792 Nightmare Rider, 93151 Titan Beam, 106751 Unstable Energy, 109022 Arcane Ward
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 8192 WHERE `entry` IN (92792, 93151, 106751, 109022);

-- They joined the fights of their neighbours, or attacked on sight. Now they keep out (2 = civilian).
-- 94109 Entangling Vines, 96174 Lightforged Sentinel, 97675 Invisible Man, 102206 Xavius, 102837 Servant of Azoran, 104531 Hexxing Fetish,
-- 104642 Ancient Sentry Construct, 106349 Damaged Spell Seeker Construct, 111228 Image of Xavius, 113629 Exasperated Child
UPDATE `creature_template` SET `flags_extra` = `flags_extra` | 2 WHERE `entry` IN (94109, 96174, 97675, 102206, 102837, 104531, 104642, 106349, 111228, 113629);
