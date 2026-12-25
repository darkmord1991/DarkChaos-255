-- Spells of the Broken Isles hit in the width Legion gives them, and small faults in the Legion dungeons.
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 2026_12_24_09_cones_and_dungeon_faults_undo.sql
--
-- 1. spell_cone: Legion's own widths in degrees. Without a row the core takes 104, 54, 24 or 60 degrees from the target type of the spell.
--    The heroic copies of the raid spells (number + 300000) have rows of their own, the core does not look at the normal spell for them.
-- 2. The dungeon faults are explained one by one below.

-- Neltharion's Lair
DELETE FROM `spell_cone` WHERE `ID` IN (183465, 188169, 193505, 226296, 226406);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(183465, 35), -- Viscid Bile
(188169, 60), -- Razor Shards
(193505, 60), -- Fracture
(226296, 60), -- Piercing Shards
(226406, 60); -- Ember Swipe

-- Violet Hold (Fel Slash 203641: Legion has 20 on normal and 45 on heroic, our table has one row per spell)
DELETE FROM `spell_cone` WHERE `ID` IN (201354, 201355, 201380, 201598, 202414, 203641, 204895, 204901);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(201354, 82), -- Tail Sweep
(201355, 82), -- Wing Buffet
(201380, 82), -- Frost Breath
(201598, 45), -- Congealing Vomit
(202414, 60), -- Venom Spray
(203641, 45), -- Fel Slash
(204895, 90), -- Soul Slash
(204901, 82); -- Carrion Swarm

-- Emerald Nightmare
DELETE FROM `spell_cone` WHERE `ID` IN (223704, 225296, 523704, 525296);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(223704, 80), -- Gruesome Cleave
(225296, 60), -- Rotting Gasp
(523704, 80), -- Gruesome Cleave (heroic)
(525296, 60); -- Rotting Gasp (heroic)

-- Nighthold
DELETE FROM `spell_cone` WHERE `ID` IN (224510, 230438, 524510, 530438);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(224510, 10), -- Crackling Slice
(230438, 80), -- Devastating Strike
(524510, 10), -- Crackling Slice (heroic)
(530438, 80); -- Devastating Strike (heroic)

-- Trial of Valor
DELETE FROM `spell_cone` WHERE `ID` IN (228891, 528891);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(228891, 180), -- Frigid Spray
(528891, 180); -- Frigid Spray (heroic)

-- Tomb of Sargeras
DELETE FROM `spell_cone` WHERE `ID` IN (231854, 233426, 234129, 235569, 235573, 239439, 241173, 241233, 241343, 531854, 533426, 534129, 535569, 535573, 539439, 541173, 541233, 541343);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(231854, 90), -- Unchecked Rage
(233426, 120), -- Scythe Sweep
(234129, 80), -- Splashy Cleave
(235569, 60), -- Hammer of Creation
(235573, 60), -- Hammer of Obliteration
(239439, 60), -- Obliterating Smash
(241173, 45), -- Umbra Cleave
(241233, 30), -- Empowered Felblast
(241343, 30), -- Bile Spew
(531854, 90), -- Unchecked Rage (heroic)
(533426, 120), -- Scythe Sweep (heroic)
(534129, 80), -- Splashy Cleave (heroic)
(535569, 60), -- Hammer of Creation (heroic)
(535573, 60), -- Hammer of Obliteration (heroic)
(539439, 60), -- Obliterating Smash (heroic)
(541173, 45), -- Umbra Cleave (heroic)
(541233, 30), -- Empowered Felblast (heroic)
(541343, 30); -- Bile Spew (heroic)

-- Antorus
DELETE FROM `spell_cone` WHERE `ID` IN (243960, 244892, 244899, 245098, 245857, 246444, 248499, 250701, 250703, 251445, 258039, 543960, 544892, 544899, 545098, 545857, 546444, 548499, 550701, 550703, 551445);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(243960, 30), -- Shadow Strike
(244892, 60), -- Exploit Weakness
(244899, 40), -- Fiery Strike
(245098, 45), -- Decay
(245857, 60), -- Searing Rend
(246444, 160), -- Searing Slash
(248499, 120), -- Sweeping Scythe
(250701, 60), -- Fel Swipe
(250703, 60), -- Fel Swipe
(251445, 45), -- Smouldering
(258039, 120), -- Deadly Scythe
(543960, 30), -- Shadow Strike (heroic)
(544892, 60), -- Exploit Weakness (heroic)
(544899, 40), -- Fiery Strike (heroic)
(545098, 45), -- Decay (heroic)
(545857, 60), -- Searing Rend (heroic)
(546444, 160), -- Searing Slash (heroic)
(548499, 120), -- Sweeping Scythe (heroic)
(550701, 60), -- Fel Swipe (heroic)
(550703, 60), -- Fel Swipe (heroic)
(551445, 45); -- Smouldering (heroic)

-- Creatures of the open world
DELETE FROM `spell_cone` WHERE `ID` IN (181346, 181393, 183202, 183386, 185119, 185827, 186409, 187341, 187482, 189150, 189601, 189707, 190419, 192270, 194425, 194501, 196122, 196198, 200431, 201026, 201203, 201574, 201873, 203294, 203323, 203360, 203414, 203671, 204041, 204052, 204083, 204114, 204221, 204311, 204312, 204339, 204478, 205646, 209612, 209619, 211713, 211949, 212179, 212513, 212967, 213208, 213232, 213582, 214301, 215348, 215395, 215450, 215746, 215820, 215825, 216142, 216194, 217221, 218077, 218389, 218401, 218404, 218500, 218524, 218613, 219032, 219126, 219200, 219286, 219596, 219859, 220089, 220139, 220145, 220622, 220786, 220980, 220987, 221504, 222165, 222198, 223204, 224667, 224801, 226837, 230484, 230487, 231043, 231044, 231225, 231461, 232114, 232212);
INSERT INTO `spell_cone` (`ID`, `ConeDegrees`) VALUES
(181346, 60), -- Lacerating Swipe
(181393, 60), -- Salt Spray
(183202, 45), -- Overhand Slash
(183386, 30), -- Lightning Breath
(185119, 60), -- Felblade Slash
(185827, 60), -- Blazing Arc
(186409, 45), -- Severing Blow
(187341, 60), -- Arcing Smash
(187482, 30), -- Lightning Breath
(189150, 60), -- Spectral Swipe
(189601, 40), -- Flames of the Forge
(189707, 45), -- Retched Belch
(190419, 30), -- Bug Sprayer
(192270, 25), -- Petrifying Breath
(194425, 30), -- Plague Blast
(194501, 60), -- Tormenting Breath
(196122, 60), -- Severing Swipe
(196198, 40), -- Thunderous Gasp
(200431, 60), -- Petrifying Gaze
(201026, 90), -- Dread Blade
(201203, 60), -- Double Swing
(201574, 60), -- Caustic Slice
(201873, 60), -- Brulbash
(203294, 90), -- Broad Slash
(203323, 35), -- Club Smash
(203360, 60), -- Shield Smash
(203414, 60), -- Double Tap
(203671, 35), -- Club Slam
(204041, 60), -- Shield Smash
(204052, 90), -- Broad Slash
(204083, 60), -- Flurry
(204114, 60), -- Emblazoned Swipe
(204221, 40), -- Flurry
(204311, 60), -- Shield Smash
(204312, 60), -- Shield Smash
(204339, 30), -- Raging Bite
(204478, 60), -- Spray Plague
(205646, 60), -- Felsoul Cleave
(209612, 60), -- Arcing Smash
(209619, 60), -- Smashed Armor
(211713, 30), -- Feflame Breath
(211949, 45), -- Ground Slam
(212179, 90), -- Berserker Barrage
(212513, 45), -- Storm Breath
(212967, 35), -- Vile Putrescence
(213208, 45), -- Bash n Smash
(213232, 60), -- Rotten Eggs
(213582, 30), -- Screaming Blast
(214301, 10), -- Crackling Slice
(215348, 40), -- Lightning Jabs
(215395, 60), -- Staggering Slam
(215450, 20), -- Crystal Breath
(215746, 10), -- Confounding Cry
(215820, 25), -- Foul Breath
(215825, 25), -- Foul Breath
(216142, 30), -- Feather Dance
(216194, 40), -- Steam Blast
(217221, 25), -- Blade Barrage
(218077, 60), -- Giant Slam
(218389, 60), -- Flurry
(218401, 45), -- Bite Frenzy
(218404, 45), -- Felblaze Arc
(218500, 45), -- Azure Breath
(218524, 60), -- Anvil Strike
(218613, 35), -- Brutal Slash
(219032, 30), -- Arcane Breath
(219126, 30), -- Fishy Vomit
(219200, 15), -- Glittering Blast
(219286, 60), -- Thrash
(219596, 60), -- Flame Thrower
(219859, 60), -- Claw Flurry
(220089, 90), -- Stagnant Spray
(220139, 40), -- Shatter
(220145, 45), -- Collossal Strike
(220622, 60), -- Decaying Strike
(220786, 45), -- Double Crush
(220980, 60), -- Mana Breath
(220987, 60), -- Beat Down
(221504, 30), -- Burning Hands
(222165, 90), -- Vampiric Cleave
(222198, 60), -- Thorn
(223204, 30), -- Breath of Annihilation
(224667, 35), -- Chop
(224801, 53), -- Astral Breath
(226837, 30), -- Wyrm Bile
(230484, 25), -- Fel Blast
(230487, 25), -- Fel Blast
(231043, 25), -- Fire Blast
(231044, 25), -- Fire Blast
(231225, 75), -- Cascading Strikes
(231461, 80), -- Arcano Cleave
(232114, 30), -- Scorching Strikes
(232212, 10); -- Demonic Slice

-- Antorus: this Fel Swipe strikes behind its caster (2 = the cone is at the back; the other one, 250703, strikes ahead).
DELETE FROM `spell_custom_attr` WHERE `spell_id` IN (250701, 550701);
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(250701, 2),
(550701, 2);

-- Seat of the Triumvirate, Zuraal: the slow of the void sludge and the slow on himself had the wrong sign and did nothing.
UPDATE `spell_dbc` SET `EffectBasePoints_2` = -60 WHERE `ID` = 247038 AND `EffectBasePoints_2` = 60;
UPDATE `spell_dbc` SET `EffectBasePoints_1` = -50 WHERE `ID` = 246677 AND `EffectBasePoints_1` = 50;

-- Karazhan, Moroes: the missile of Whirling Edge brought a second blade beside the one the script summons. Damage and knock back stay.
UPDATE `spell_dbc` SET `Effect_1` = 0 WHERE `ID` = 227469 AND `Effect_1` = 28;

-- Cathedral of Eternal Night, Agronox: the Choking Vines can be selected and killed, as their script expects.
UPDATE `creature_template` SET `unit_flags` = 0 WHERE `entry` = 120014 AND `unit_flags` = 33554432;

-- Violet Hold, Shivermaw: the size of a dragon (Legion's values). Without them the melee stood inside.
UPDATE `creature_model_info` SET `BoundingRadius` = 0.93, `CombatReach` = 9.9 WHERE `DisplayID` = 27767 AND `BoundingRadius` = 0 AND `CombatReach` = 0;

-- Black Rook Hold: the instance script moves these four doors; the old SmartAI rows on them are left over.
DELETE FROM `smart_scripts` WHERE `source_type` = 1 AND ((`entryorguid` IN (245104, 247402, 247498) AND `id` = 0) OR (`entryorguid` = 245105 AND `id` IN (0, 1)));
UPDATE `gameobject_template` SET `AIName` = '' WHERE `entry` IN (245104, 245105, 247402, 247498) AND `AIName` = 'SmartGameObjectAI';
