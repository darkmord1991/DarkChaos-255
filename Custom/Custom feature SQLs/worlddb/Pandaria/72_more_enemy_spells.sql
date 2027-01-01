-- Pandaria: abilities for 57 more kinds of enemies that only swung their weapons (1187 spawns, most of them in the Dread Wastes)
--
-- 36_enemy_spells.sql left out every spell that would hit too hard or too weakly at level 190-230. SmartAI action 218 casts a spell with a set
-- amount, so these spells can be used now:
-- * 47 kinds (589 spawns) get one or two of their own spells.
-- * 10 kinds (598 spawns) have no spell in any source. They get one of a close relative: Shek'zeer Swarmborn 62582 from Ik'thik Swarmborn; Amber
--   Parasite 63865 from Ik'thik Harvester; Needleback Porcupine 65118 from Smoky Porcupine; Haunt of Fear 65251 from Nagging Dreadling, Haunt of
--   Despair; Zan'thik Impaler 65273 from Zan'thik Impaler 64971; Vor'thik Swarmborn 65575 from Ik'thik Swarmborn; Amberscale Basilisk 66188 from
--   Veiled Basilisk; Wasteland Yak 66549 from Rikkilea Strider; Krik'thik Subjugate 66789 from Krik'thik Warrior; Lake Strider 66880 from Rikkilea
--   Strider.
-- Amounts, as a share of a player's health at that level: a strike 6.5 %, a spell with a cast time 8 to 11 %, damage over time 10 to 12 % in all;
-- elites a quarter more. A spell that adds to a weapon hit adds 3 %.
-- Made by gen72.py; do not edit by hand. Works from the next start of the server. Can be run again. Undo: 72_more_enemy_spells_revert.sql.

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (
    56239, 59120, 59131, 59132, 59133, 59134, 59135, 59166, 59424, 59488, 59715, 59969, 60030, 60032, 60127, 60603,
    60683, 60713, 60756, 60769, 61302, 61571, 61641, 62266, 62530, 62582, 62613, 63206, 63257, 63339, 63673, 63827,
    63865, 64008, 64831, 64970, 64973, 65118, 65231, 65251, 65273, 65274, 65575, 65820, 66188, 66267, 66268, 66270,
    66273, 66467, 66471, 66549, 66593, 66783, 66789, 66880, 2566471);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (56239, 59120, 59131, 59132, 59133, 59134, 59135, 59166, 59424, 59488, 59715, 59969, 60030, 60032, 60127, 60603, 60683, 60713, 60756, 60769, 61302, 61571, 61641, 62266, 62530, 62582, 62613, 63206, 63257, 63339, 63673, 63827, 63865, 64008, 64831, 64970, 64973, 65118, 65231, 65251, 65273, 65274, 65575, 65820, 66188, 66267, 66268, 66270, 66273, 66467, 66471, 66549, 66593, 66783, 66789, 66880, 2566471);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(56239, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 125384, 0, 3640, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Adolescent Mushan - In Combat - Cast ''Belly Flop'' (DC)'),
(59120, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 11, 130775, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Kunzen Rockflinger - In Combat - Cast ''Fling Rock'' (DC)'),
(59131, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9672, 0, 30, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Lor-Lor - In Combat - Cast ''Frostbolt'' (DC)'),
(59132, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9672, 0, 30, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Rit-Rit - In Combat - Cast ''Frostbolt'' (DC)'),
(59133, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9672, 0, 30, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Buk-Buk - In Combat - Cast ''Frostbolt'' (DC)'),
(59134, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9672, 0, 30, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Yammo - In Combat - Cast ''Frostbolt'' (DC)'),
(59135, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9672, 0, 30, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bimba - In Combat - Cast ''Frostbolt'' (DC)'),
(59166, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 31516, 0, 33, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Enraged Priest - In Combat - Cast ''Mind Blast'' (DC)'),
(59166, 0, 1, 0, 0, 0, 100, 0, 8000, 11000, 14000, 19000, 0, 0, 218, 9613, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Enraged Priest - In Combat - Cast ''Shadow Bolt'' (DC)'),
(59424, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9532, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Dak Dak - In Combat - Cast ''Lightning Bolt'' (DC)'),
(59488, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 32000, 37000, 0, 0, 218, 744, 0, 4, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spider Mite - In Combat - Cast ''Poison'' (DC)'),
(59715, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9613, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Riverblade Chieftain - In Combat - Cast ''Shadow Bolt'' (DC)'),
(59715, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 17000, 22000, 0, 0, 218, 18266, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Riverblade Chieftain - In Combat - Cast ''Curse of Agony'' (DC)'),
(59969, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9053, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Musaan the Blazecaster - In Combat - Cast ''Fireball'' (DC)'),
(59969, 0, 1, 0, 0, 0, 100, 0, 8000, 11000, 17000, 22000, 0, 0, 218, 11962, 0, 5, 21, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Musaan the Blazecaster - In Combat - Cast ''Immolate'' (DC)'),
(60030, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9053, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Harala the Firespeaker - In Combat - Cast ''Fireball'' (DC)'),
(60030, 0, 1, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 37638, 0, 32, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Harala the Firespeaker - In Combat - Cast ''Flame Breath'' (DC)'),
(60032, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9053, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Akonu the Embercaller - In Combat - Cast ''Fireball'' (DC)'),
(60127, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 79886, 0, 7580, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ordo Warbringer - In Combat - Cast ''Lava Burst'' (DC)'),
(60127, 0, 1, 0, 0, 0, 100, 0, 8000, 11000, 14000, 19000, 0, 0, 218, 79884, 0, 7580, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ordo Warbringer - In Combat - Cast ''Lightning Bolt'' (DC)'),
(60603, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 129636, 0, 7720, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Student of Chi-Ji - In Combat - Cast ''Mighty Chop'' (DC)'),
(60683, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 131555, 0, 845, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Dmong Naruuk - In Combat - Cast ''Blizzard'' (DC)'),
(60683, 0, 1, 0, 0, 0, 100, 0, 8000, 11000, 14000, 19000, 0, 0, 218, 20297, 0, 28, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Dmong Naruuk - In Combat - Cast ''Frostbolt'' (DC)'),
(60713, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 123851, 0, 1800, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Osul Charger - In Combat - Cast ''Crushing Charge'' (DC)'),
(60756, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 79913, 0, 8300, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Osul Mistbreaker - In Combat - Cast ''Chain Lightning'' (DC)'),
(60769, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 128954, 0, 0, 33, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'General Sho Lien - In Combat - Cast ''Tormentor''s Slash'' (DC)'),
(61302, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 11, 120429, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Agitated Seedstealer - In Combat - Cast ''Throw Volatile Orb'' (DC)'),
(61571, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 120788, 0, 33, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Soul-Harvester - In Combat - Cast ''Shadow Bolt'' (DC)'),
(61641, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 120788, 0, 33, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Imperial Antiquator - In Combat - Cast ''Shadow Bolt'' (DC)'),
(62266, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 24331, 0, 3230, 1660, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Bronze Quilen - In Combat - Cast ''Rake'' (DC)'),
(62530, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 125971, 0, 22, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Shan''ze Beastmaster - In Combat - Cast ''Ground Pummel'' (DC)'),
(62582, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 131203, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Shek''zeer Swarmborn - In Combat - Cast ''Serrated Slash'' (DC)'),
(62613, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 15232, 0, 5, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Uruk - In Combat - Cast ''Shadow Bolt'' (DC)'),
(62613, 0, 1, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 122797, 0, 28, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Uruk - In Combat - Cast ''Shadow Nova'' (DC)'),
(63206, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 131085, 0, 1030, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Harvester - In Combat - Cast ''Amber Corrosion'' (DC)'),
(63257, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 17000, 22000, 0, 0, 218, 37950, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Genemancer - In Combat - Cast ''Mutated Blood'' (DC)'),
(63339, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 12000, 17000, 0, 0, 218, 15583, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Muckscale Skinflayer - In Combat - Cast ''Rupture'' (DC)'),
(63673, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 131524, 0, 0, 7, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Farraki Sand-Stormer - In Combat - Cast ''Burning Winds'' (DC)'),
(63673, 0, 1, 0, 0, 0, 100, 0, 8000, 11000, 14000, 19000, 0, 0, 218, 131553, 0, 7930, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Farraki Sand-Stormer - In Combat - Cast ''Heat Lightning'' (DC)'),
(63827, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 22000, 32000, 0, 0, 11, 80362, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Young Bluehide Mushan - In Combat - Cast ''Crushing Bite'' (DC)'),
(63865, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 131085, 0, 1030, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Amber Parasite - In Combat - Cast ''Amber Corrosion'' (DC)'),
(64008, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 56326, 0, 16, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Muckscale Shaman - In Combat - Cast ''Lightning Bolt'' (DC)'),
(64831, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 131203, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Swarmborn - In Combat - Cast ''Serrated Slash'' (DC)'),
(64970, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 22000, 32000, 0, 0, 11, 58461, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thought-Bound Miner - In Combat - Cast ''Sunder Armor'' (DC)'),
(64970, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 22000, 32000, 0, 0, 11, 16172, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Thought-Bound Miner - In Combat - Cast ''Head Crack'' (DC)'),
(64973, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 32417, 0, 11, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Zan''thik Manipulator - In Combat - Cast ''Mind Flay'' (DC)'),
(64973, 0, 1, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 128287, 0, 1550, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Zan''thik Manipulator - In Combat - Cast ''Wasting Dread'' (DC)'),
(65118, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 120000, 124000, 0, 0, 11, 126355, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Needleback Porcupine - In Combat - Cast ''Paralyzing Quill'' (DC)'),
(65231, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 128287, 0, 1550, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kypari Crawler - In Combat - Cast ''Wasting Dread'' (DC)'),
(65251, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 128059, 0, 24, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Haunt of Fear - In Combat - Cast ''Shadow Claw'' (DC)'),
(65251, 0, 1, 0, 0, 0, 100, 0, 5000, 9000, 22000, 32000, 0, 0, 11, 129793, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Haunt of Fear - In Combat - Cast ''Languor'' (DC)'),
(65273, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 79444, 0, 0, 2920, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Zan''thik Impaler - In Combat - Cast ''Impale'' (DC)'),
(65274, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 32417, 0, 12, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Zan''thik Manipulator - In Combat - Cast ''Mind Flay'' (DC)'),
(65575, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 131203, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Vor''thik Swarmborn - In Combat - Cast ''Serrated Slash'' (DC)'),
(65820, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 17000, 22000, 0, 0, 218, 129462, 0, 5, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Yellowback Water Moccasin - In Combat - Cast ''Poison-Tipped Fangs'' (DC)'),
(66188, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 32906, 0, 5, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Amberscale Basilisk - In Combat - Cast ''Chomp'' (DC)'),
(66267, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 26000, 31000, 0, 0, 218, 32197, 0, 5, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gatrul''lon Curseweaver - In Combat - Cast ''Corruption'' (DC)'),
(66267, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 11000, 16000, 0, 0, 218, 74402, 0, 7, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gatrul''lon Curseweaver - In Combat - Cast ''Drain Soul'' (DC)'),
(66268, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 131492, 0, 9, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Gatrul''lon Flamecaller - In Combat - Cast ''Rain of Fire'' (DC)'),
(66270, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9613, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Felstorm Warlock - In Combat - Cast ''Shadow Bolt'' (DC)'),
(66273, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 11, 131414, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Twinspire Demolitionist - In Combat - Cast ''Throw Grenade'' (DC)'),
(66467, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 38133, 0, 9, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'G''nathus - In Combat - Cast ''Lightning Breath'' (DC)'),
(66471, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 38058, 0, 43, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spawn of G''nathus - In Combat - Cast ''Lightning Breath'' (DC)'),
(66549, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 29577, 0, 2480, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Wasteland Yak - In Combat - Cast ''Hoof Strike'' (DC)'),
(66593, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 17000, 22000, 0, 0, 218, 130897, 0, 9, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ancient Leviathan - In Combat - Cast ''Vicious Bite'' (DC)'),
(66783, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 128022, 0, 6400, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Akkolon - In Combat - Cast ''Dread Slash'' (DC)'),
(66789, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 126398, 0, 0, 12, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Krik''thik Subjugate - In Combat - Cast ''Hemorrhage'' (DC)'),
(66880, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 29577, 0, 2480, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Lake Strider - In Combat - Cast ''Hoof Strike'' (DC)'),
(2566471, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 38058, 0, 43, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spawn of G''nathus - In Combat - Cast ''Lightning Breath'' (DC)');
