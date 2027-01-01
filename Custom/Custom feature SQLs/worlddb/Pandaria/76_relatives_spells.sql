-- Pandaria: abilities for 32 kinds of enemies that no source gives any (908 spawns)
--
-- After 36 and 72 these still only swung their weapons, casters among them. Each gets one or two spells of a close relative that already uses them here:
-- * Bristlespine 50944: Paralyzing Quill from Smoky Porcupine
-- * Orchard Wasp 56201: Poison from Spider Mite
-- * Snagtooth Hooligan 56462: Boop!, Rake Shake from Snagtooth Virmen, Snagtooth Tool-Grabber
-- * Angry Spirit 56712: Anguish from Tortured Spirit
-- * Razorback Snapper 56832: Rank Bite from Shoreshell Snapper
-- * Grainhunter Hawk 57215: Eye Gouge from Bluff Hawk
-- * Weeping Horror 57649: Shadow Claw from Sha Remnant
-- * Ik'thik Precursor 58367: Infected Slash from Ik'thik Infestor
-- * Ik'thik Vanguard 58368: Pierce Armor from Ik'thik Warrior
-- * Shao-Tien Marauder 58412: Dominating Strike from Shao-Tien Dominator
-- * Ashweb Piercer 58475: Poison from Spider Mite
-- * Korjan Reclaimer 58614: Dominating Strike from Shao-Tien Dominator
-- * Murkscale Striker 58631: Poison from Spider Mite
-- * Murkscale Asp 58888: Poison from Spider Mite
-- * Hozen Gutripper 58943: Savage Strikes from Broketooth Charger
-- * Kunzen Ritualist 59123: Lightning Bolt from Dak Dak
-- * Broketooth Spear-Haver 59443: Throw Spear from Broketooth Sneaker
-- * Broketooth Leaper 60742: Savage Strikes from Broketooth Charger
-- * Broketooth Charger 60744: Savage Strikes, Charge from the other Broketooth Charger
-- * Longfang Pack Wolf 60783: Tendon Rip from Longfang Den-Mother
-- * Darkwoods Pixie 62268: Starsurge from Darkwoods Faerie
-- * Kri'thik Aggressor 62572: Slice Bone from Kri'thik Boneslicer
-- * Sik'thik Drone 62576: Caustic Spray from Sra'thik Drone
-- * Defiled Spirit 62679: Anguish from Tortured Spirit
-- * Kor'thik Resonator 62755: Sonic Scream from Kri'thik Screamer
-- * Darkhatched Broodling 63425: Vicious Stabbing from Darkhatched Skulker
-- * Snagtooth Pesterling 65504: Boop! from Snagtooth Virmen
-- * Seething Sha 65761: Shadow Claw from Sha Remnant
-- * Sra'thik Subjugate 66788: Infected Slash from Sra'thik Guard
-- * Polluted Viseclaw 67896: Slap & Chop from Colossal Viseclaw
-- * Spiritbound Arcanist 68070: Jolting Pain from Shao-Tien Soul-Render
-- * Spiritbound Brutalizer 68073: Dominating Strike from Shao-Tien Dominator
-- Amounts as in 72, as a share of a player's health at that level: a strike 6.5 %, a spell with a cast time 8 to 11 %, damage over time 10 to 12 %
-- in all; elites a quarter more. Where the relative has the same level, its spell is taken as it is.
-- Left as they are on purpose: insect swarms, cubs and hatchlings.
-- Made by gen76.py; do not edit by hand. Works from the next start of the server. Can be run again. Undo: 76_relatives_spells_revert.sql.

UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `AIName` = '' AND `ScriptName` = '' AND `entry` IN (
    50944, 56201, 56462, 56712, 56832, 57215, 57649, 58367, 58368, 58412, 58475, 58614, 58631, 58888, 58943, 59123,
    59443, 60742, 60744, 60783, 62268, 62572, 62576, 62679, 62755, 63425, 65504, 65761, 66788, 67896, 68070, 68073);

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (50944, 56201, 56462, 56712, 56832, 57215, 57649, 58367, 58368, 58412, 58475, 58614, 58631, 58888, 58943, 59123, 59443, 60742, 60744, 60783, 62268, 62572, 62576, 62679, 62755, 63425, 65504, 65761, 66788, 67896, 68070, 68073);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(50944, 0, 0, 0, 0, 0, 100, 0, 5000, 9000, 120000, 124000, 0, 0, 11, 126355, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Bristlespine - In Combat - Cast ''Paralyzing Quill'' (DC)'),
(56201, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 32000, 37000, 0, 0, 218, 744, 0, 4, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Orchard Wasp - In Combat - Cast ''Poison'' (DC)'),
(56462, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 118597, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Snagtooth Hooligan - In Combat - Cast ''Boop!'' (DC)'),
(56462, 0, 1, 0, 0, 0, 100, 0, 8000, 10000, 20000, 25000, 0, 0, 11, 129034, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Snagtooth Hooligan - In Combat - Cast ''Rake Shake'' (DC)'),
(56712, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 116293, 0, 36, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Angry Spirit - In Combat - Cast ''Anguish'' (DC)'),
(56832, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 125353, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Razorback Snapper - In Combat - Cast ''Rank Bite'' (DC)'),
(57215, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 117507, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Grainhunter Hawk - In Combat - Cast ''Eye Gouge'' (DC)'),
(57649, 0, 0, 0, 0, 0, 100, 0, 4000, 8000, 10000, 15000, 0, 0, 11, 116128, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Weeping Horror - In Combat - Cast ''Shadow Claw'' (DC)'),
(58367, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 118532, 0, 0, 9, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Precursor - In Combat - Cast ''Infected Slash'' (DC)'),
(58368, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 6016, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ik''thik Vanguard - In Combat - Cast ''Pierce Armor'' (DC)'),
(58412, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 126177, 0, 0, 15, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Shao-Tien Marauder - In Combat - Cast ''Dominating Strike'' (DC)'),
(58475, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 32000, 37000, 0, 0, 218, 744, 0, 4, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Ashweb Piercer - In Combat - Cast ''Poison'' (DC)'),
(58614, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 126177, 0, 0, 14, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Korjan Reclaimer - In Combat - Cast ''Dominating Strike'' (DC)'),
(58631, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 32000, 37000, 0, 0, 218, 744, 0, 4, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Murkscale Striker - In Combat - Cast ''Poison'' (DC)'),
(58888, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 32000, 37000, 0, 0, 218, 744, 0, 4, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Murkscale Asp - In Combat - Cast ''Poison'' (DC)'),
(58943, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Hozen Gutripper - In Combat - Cast ''Savage Strikes'' (DC)'),
(59123, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 9532, 0, 27, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Kunzen Ritualist - In Combat - Cast ''Lightning Bolt'' (DC)'),
(59443, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 123429, 0, 35, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Broketooth Spear-Haver - In Combat - Cast ''Throw Spear'' (DC)'),
(60742, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Broketooth Leaper - In Combat - Cast ''Savage Strikes'' (DC)'),
(60744, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 9000, 14000, 0, 0, 11, 119569, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Broketooth Charger - In Combat - Cast ''Savage Strikes'' (DC)'),
(60744, 0, 1, 0, 9, 0, 100, 0, 1000, 3000, 15000, 22000, 8, 25, 11, 22120, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Broketooth Charger - At 8 to 25 yd - Cast ''Charge'' (DC)'),
(60783, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 3604, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Longfang Pack Wolf - In Combat - Cast ''Tendon Rip'' (DC)'),
(62268, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 123330, 0, 38, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkwoods Pixie - In Combat - Cast ''Starsurge'' (DC)'),
(62572, 0, 0, 0, 0, 0, 100, 0, 6000, 10000, 16000, 23000, 0, 0, 218, 125431, 0, 0, 3910, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 'Kri''thik Aggressor - In Combat - Cast ''Slice Bone'' (DC)'),
(62576, 0, 0, 0, 0, 0, 100, 0, 6000, 8000, 20000, 22000, 0, 0, 11, 125825, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sik''thik Drone - In Combat - Cast ''Caustic Spray'' (DC)'),
(62679, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 116293, 0, 36, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Defiled Spirit - In Combat - Cast ''Anguish'' (DC)'),
(62755, 0, 0, 0, 0, 0, 100, 0, 7000, 9000, 19000, 24000, 0, 0, 11, 125441, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Kor''thik Resonator - In Combat - Cast ''Sonic Scream'' (DC)'),
(63425, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 12000, 15000, 0, 0, 11, 131661, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Darkhatched Broodling - In Combat - Cast ''Vicious Stabbing'' (DC)'),
(65504, 0, 0, 0, 0, 0, 100, 0, 2000, 5000, 12000, 20000, 0, 0, 11, 118597, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Snagtooth Pesterling - In Combat - Cast ''Boop!'' (DC)'),
(65761, 0, 0, 0, 0, 0, 100, 0, 4000, 8000, 10000, 15000, 0, 0, 11, 116128, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Seething Sha - In Combat - Cast ''Shadow Claw'' (DC)'),
(66788, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 14000, 19000, 0, 0, 218, 118532, 0, 0, 9, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Sra''thik Subjugate - In Combat - Cast ''Infected Slash'' (DC)'),
(67896, 0, 0, 0, 0, 0, 100, 0, 4000, 8000, 14000, 20000, 0, 0, 11, 133057, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Polluted Viseclaw - In Combat - Cast ''Slap & Chop'' (DC)'),
(68070, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 10000, 15000, 0, 0, 218, 113501, 0, 14, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spiritbound Arcanist - In Combat - Cast ''Jolting Pain'' (DC)'),
(68073, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 11000, 16000, 0, 0, 218, 126177, 0, 0, 15, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 'Spiritbound Brutalizer - In Combat - Cast ''Dominating Strike'' (DC)');
