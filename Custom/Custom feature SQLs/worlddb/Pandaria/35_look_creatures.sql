-- Pandaria: looks that spells take from a creature the server does not have, three yaks for sale without a mount, and
-- two sources of log lines
--
-- 1. A spell that changes a look names a creature and uses its model. Without the creature the target turns into a pink
--    pig and the server writes an error. These seven are only looks, they are never spawned. Names and models are the
--    5.4.8 dump's; the client has all the models.
--      53845 Tauren Form (100200)                Gart Mistrunner
--      59375 Chomp (126131)                      what Vicejaw bites
--      59657 ground form (114740)                Wascally Wirmen under the ground
--      65878 Korven's Experimental Grenade       quest 31507 Meltdown, the broken amber husk
--            (127506)
--      66431 Oddly-Shaped Horn (130678)          the ride of item 89682, dropped by creature 58895
--      67073 Smelly (131909)                     Wild Townlong Yaks
--      70564 Loa of the Ravasaur (140417)        Loa Speakers, Isle of Thunder
-- 2. The three yaks of the vendor in Kun-Lai (64518) taught the original mount spells, which have no speed and no
--    creature here. Now they teach the versions that the mount collection already has: 84101 Grand Expedition Yak
--    300791, 87788 Grey 301051, 87789 Blonde 301050. Nobody owns one of them yet.
-- 3. Three innkeepers and traders speak to who comes near. Their rows also fired for creatures, and then the creature
--    was asked to speak a line it does not have. Now only players count.
-- 4. Silk Patch (209833, 25 in the Jade Forest) looked for players and cast 105434, which hangs two small spiders on
--    the player. Neither the spell nor the spiders exist here. It stays as a decoration and no longer looks for
--    players.
--
-- Works from the next start of the server. Safe to run twice.

DELETE FROM `creature_template` WHERE `entry` IN (53845, 59375, 59657, 65878, 66431, 67073, 70564);
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `unit_class`, `unit_flags`,
    `type`, `HealthModifier`, `flags_extra`, `VerifiedBuild`) VALUES
(53845, 'Gart Mistrunner', 1, 1, 0, 35, 1, 0, 7, 1, 0, 18414),
(59375, 'Cosmetic Meat Pile', 230, 230, 2, 35, 1, 0, 10, 1, 0, 18414),
(59657, 'Wascally Wirmen Ground Transform', 211, 211, 2, 35, 1, 0, 7, 1, 0, 18414),
(65878, 'Broken Zan''thik Amberhusk', 227, 227, 2, 35, 1, 0, 1, 1, 0, 18414),
(66431, 'Unruly Behemoth', 230, 230, 2, 35, 1, 0, 1, 1, 0, 18414),
(67073, 'Smelly Townlong Yak', 220, 220, 2, 35, 1, 0, 1, 1, 0, 18414),
(70564, 'Raptor Transform', 230, 230, 2, 14, 1, 0, 1, 1, 0, 18414);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (53845, 59375, 59657, 65878, 66431, 67073, 70564);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`,
    `VerifiedBuild`) VALUES
(53845, 0, 3819, 1, 1, 18414),
(59375, 0, 24001, 1, 1, 18414),
(59375, 1, 31171, 1, 1, 18414),
(59375, 2, 40753, 1, 1, 18414),
(59375, 3, 32183, 1, 1, 18414),
(59657, 0, 40929, 1, 1, 18414),
(65878, 0, 38431, 1, 1, 18414),
(66431, 0, 44635, 1, 1, 18414),
(67073, 0, 40733, 1, 1, 18414),
(70564, 0, 5291, 1, 1, 18414);

UPDATE `item_template` SET `spellid_2` = CASE `entry` WHEN 84101 THEN 300791 WHEN 87788 THEN 301051 ELSE 301050 END
WHERE `spellid_1` = 55884
  AND (`entry`, `spellid_2`) IN ((84101, 122708), (87788, 127216), (87789, 127220));

-- event 10 = someone comes into sight, param 5 = players only; action 1 = speak
UPDATE `smart_scripts` SET `event_param5` = 1
WHERE `source_type` = 0 AND `event_type` = 10 AND `action_type` = 1 AND `event_param5` = 0
  AND ((`entryorguid` = 63013 AND `id` = 1) OR (`entryorguid` = 64149 AND `id` = 2)
    OR (`entryorguid` = 64164 AND `id` = 1));

UPDATE `gameobject_template` SET `Data2` = 0, `Data3` = 0
WHERE `entry` = 209833 AND `type` = 6 AND `Data3` = 105434;
