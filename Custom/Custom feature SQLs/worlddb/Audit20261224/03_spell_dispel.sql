-- Dispel types, mechanics and chain targets of 134 Cataclysm spells of creatures.
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- The first converted Cataclysm zones (maps 750, 751 and 752, Silverpine, Shadowfang Keep) and the helpers of Blackwing
-- Descent came without these values, because the 4.3.4 client files hold them in tables we do not have. So nobody could
-- dispel a Frost Nova, a Serpent Sting or a Curse of Doom, a trinket did not end a stun or a root, and four cleaves hit
-- one target instead of two or three. The values are those of Mists of Pandaria Classic; heroic versions follow the
-- normal one.
--
-- Not touched: spells of items, professions and tier sets, the Pandaria spells (checked, right), charges and procs.
-- Way back: 03_spell_dispel.revert.sql. Can be run again.

START TRANSACTION;

-- Dispel type 1 (magic): Arcane Explosion, Blessing of Might, Blinding Shadows, Chain Fireball and 61 more
UPDATE `spell_dbc` SET `DispelType` = 1 WHERE `DispelType` = 0 AND `ID` IN (62682, 62804, 62856, 66967, 75011, 75061, 75062, 77457, 77471, 77912, 78128, 78578, 78702, 79735,
    79833, 79840, 79849, 79850, 79858, 79865, 79880, 79890, 79892, 79897, 79927, 79949, 79977, 80336,
    80341, 80471, 80472, 80473, 80638, 80648, 80649, 81119, 81140, 83004, 83366, 84308, 84868, 84873,
    85524, 85525, 85536, 85788, 85800, 85873, 85965, 86002, 86817, 86867, 87191, 91220, 91291, 91324,
    91563, 91624, 91629, 91896, 93402, 93507, 93581, 93712, 93863, 93952, 93956, 95970, 96633, 96693,
    97154, 97426);
-- Dispel type 2 (curse): Curse of Doom, Curse of Mending, Curse of Shadows, Cursed Bullets, Prismatic Gaze
UPDATE `spell_dbc` SET `DispelType` = 2 WHERE `DispelType` = 0 AND `ID` IN (75015, 75017, 75021, 80295, 93629, 93761);
-- Dispel type 3 (disease): Blood Plague, Diseased Spit, Plague Bite, Plague Strike, Rotting Bile
UPDATE `spell_dbc` SET `DispelType` = 3 WHERE `DispelType` = 0 AND `ID` IN (79901, 79902, 81236, 90789, 91099);
-- Dispel type 4 (poison): Bile Blast, Conjure Poisonous Mixture, Dirt Toss, Flame Injection and 6 more
UPDATE `spell_dbc` SET `DispelType` = 4 WHERE `DispelType` = 0 AND `ID` IN (80009, 80011, 80382, 80546, 81039, 81109, 85278, 85713, 93697, 98054);
-- Dispel type 5 (stealth): Stalking, Stealth, Stealth Field Generator
UPDATE `spell_dbc` SET `DispelType` = 5 WHERE `DispelType` = 0 AND `ID` IN (69744, 77806, 86237);
-- Dispel type 9 (enrage): Enrage, Ludicrous Speed, Unstable Strength
UPDATE `spell_dbc` SET `DispelType` = 9 WHERE `DispelType` = 0 AND `ID` IN (80084, 91668, 115006);
-- Mechanic 2 (disoriented): Dirt Toss
UPDATE `spell_dbc` SET `Mechanic` = 2 WHERE `Mechanic` = 0 AND `ID` IN (80382);
-- Mechanic 5 (fear): Cowering Roar
UPDATE `spell_dbc` SET `Mechanic` = 5 WHERE `Mechanic` = 0 AND `ID` IN (91220);
-- Mechanic 6 (grip): Death Grip, Impaling Pull, Lilian's Death Grip
UPDATE `spell_dbc` SET `Mechanic` = 6 WHERE `Mechanic` = 0 AND `ID` IN (73309, 79894, 92072);
-- Mechanic 7 (rooted): Entangling Roots, Frost Nova, Netgun Blast, Zapper Gun
UPDATE `spell_dbc` SET `Mechanic` = 7 WHERE `Mechanic` = 0 AND `ID` IN (66967, 68658, 68664, 75062, 79850, 96633);
-- Mechanic 11 (slowed): Bubblebeam, Burning Hatred, Chains of Ice, Concussive Shot and 6 more
UPDATE `spell_dbc` SET `Mechanic` = 11 WHERE `Mechanic` = 0 AND `ID` IN (78744, 78751, 79880, 79899, 80649, 81119, 81140, 83366, 85691, 93507, 93521, 97154);
-- Mechanic 12 (stunned): Constricting Chains, Stomp, Stormbolt, Tail Lash
UPDATE `spell_dbc` SET `Mechanic` = 12 WHERE `Mechanic` = 0 AND `ID` IN (77827, 79589, 80648, 84709);
-- Mechanic 13 (freeze): Chain Trap
UPDATE `spell_dbc` SET `Mechanic` = 13 WHERE `Mechanic` = 0 AND `ID` IN (97565);
-- Mechanic 15 (bleeding): Carnivorous Bite, Grievous Wound, Impale, Mangle and 4 more
UPDATE `spell_dbc` SET `Mechanic` = 15 WHERE `Mechanic` = 0 AND `ID` IN (69203, 78842, 79444, 80051, 81043, 85415, 91348, 91910, 93675);
-- Mechanic 21 (mounted): Dark Phoenix, Golden King, Kor'kron Annihilator
UPDATE `spell_dbc` SET `Mechanic` = 21 WHERE `Mechanic` = 0 AND `ID` IN (88990, 90621, 93644);
-- Hits 2 targets, one after the other: Flaming Slice
UPDATE `spell_dbc` SET `EffectChainTargets_1` = 2 WHERE `EffectChainTargets_1` = 0 AND `ID` IN (80031);
-- Hits 3 targets, one after the other: Evil Cleave, Leaping Cleave, Sundering Cleave
UPDATE `spell_dbc` SET `EffectChainTargets_1` = 3 WHERE `EffectChainTargets_1` = 0 AND `ID` IN (78894, 80606, 85240);
-- Hits 3 targets, one after the other: Leaping Cleave, Sundering Cleave
UPDATE `spell_dbc` SET `EffectChainTargets_2` = 3 WHERE `EffectChainTargets_2` = 0 AND `ID` IN (78894, 85240);
-- At most 5 targets: Divine Storm
UPDATE `spell_dbc` SET `MaxTargets` = 5 WHERE `MaxTargets` = 0 AND `ID` IN (79970);
-- Up to 5 stacks: Harden, Shadra's Venom, Sundering Cleave, Sundering Swipe
UPDATE `spell_dbc` SET `CumulativeAura` = 5 WHERE `CumulativeAura` = 0 AND `ID` IN (79840, 84867, 85240, 85278);
-- Up to 10 stacks: Bloody Strike, Melt Armor
UPDATE `spell_dbc` SET `CumulativeAura` = 10 WHERE `CumulativeAura` = 0 AND `ID` IN (77558, 93514);
-- Up to 50 stacks: Flame Buffet
UPDATE `spell_dbc` SET `CumulativeAura` = 50 WHERE `CumulativeAura` = 0 AND `ID` IN (80127);

COMMIT;
