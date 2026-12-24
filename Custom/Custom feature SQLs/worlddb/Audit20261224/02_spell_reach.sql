-- The reach of 105 Cataclysm and Pandaria spells of creatures.
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- Since Cataclysm an effect can hold two distances: the first belongs to target A (mostly the caster's own place), the
-- second to target B, the players around it. 3.3.5 has room for one, and our converters took the first. So Astral Rain
-- hit within 100 yards instead of 20, Noxious Spores within 40 instead of 6 and the Blaze of the Heavens within 15
-- instead of 3, while raid-wide abilities such as Heat Wave (10 instead of the whole room) missed most of the group.
-- The Cataclysm 4.3.4 and the Mists of Pandaria tables agree on every second value used here.
--
-- Not touched: effects that only call a script, a summon or a patch on the ground; stock 3.3.5 spells.
-- Way back: 02_spell_reach.revert.sql. Can be run again.

START TRANSACTION;

-- 50000 -> 45 yards: Flame Buffet
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 11 WHERE `EffectRadiusIndex_1` = 28 AND `ID` IN (93513);
-- 50000 -> 500 yards: Reverberating Hymn
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 30 WHERE `EffectRadiusIndex_1` = 28 AND `ID` IN (75323);
-- 500 -> 100 yards: Omega Stance
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 12 WHERE `EffectRadiusIndex_1` = 30 AND `ID` IN (75623,91207);
-- 200 -> 50000 yards: Blast Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `EffectRadiusIndex_1` = 22 AND `ID` IN (80735);
-- 100 -> 20 yards: Astral Rain
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `EffectRadiusIndex_1` = 12 AND `ID` IN (74135,74366,74370,89883,89884,89885);
-- 100 -> 200 yards: Essence of the Red
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 22 WHERE `EffectRadiusIndex_1` = 12 AND `ID` IN (87946);
-- 60 -> 100 yards: Lava Spew
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 12 WHERE `EffectRadiusIndex_1` = 48 AND `ID` IN (77690);
-- 50 -> 20 yards: Blast of Air
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `EffectRadiusIndex_1` = 27 AND `ID` IN (75079);
-- 45 -> 15 yards: Magma Shackles
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 11 AND `ID` IN (93507);
-- 40 -> 6 yards: Noxious Spores
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 29 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (75702,89889);
-- 40 -> 10 yards: Shadow Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (76588,93673);
-- 40 -> 13 yards: Hallowed Ground
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 17 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (88814,90010);
-- 40 -> 50 yards: Gathered Storms
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 27 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (84987,90011);
-- 40 -> 60 yards: Backdraft
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 48 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (98839);
-- 40 -> 50000 yards: Crystal Storm, Electrical Overload
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (78999,92300);
-- 30 -> 20 yards: Massive Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `EffectRadiusIndex_1` = 10 AND `ID` IN (93508);
-- 30 -> 40 yards: Hungering Shadows
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 10 AND `ID` IN (84856);
-- 20 -> 9 yards: Blight Bomb
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 40 WHERE `EffectRadiusIndex_1` = 9 AND `ID` IN (83021);
-- 20 -> 10 yards: Lightning Charge, Lightning Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 9 AND `ID` IN (84544,90015,91872);
-- 15 -> 3 yards: Blaze of the Heavens
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 15 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (91196,95249);
-- 15 -> 4 yards: Conjure Poisonous Mixture, Solar Winds
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (74108,89130,93697);
-- 15 -> 5 yards: Burning Hunger
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (98268);
-- 15 -> 6 yards: Thunderstorm
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 29 WHERE `EffectRadiusIndex_1` = 47 AND `ID` IN (80068);
-- 15 -> 7 yards: Divine Reckoning
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 37 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (75591,94950);
-- 15 -> 8 yards: Splash
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 14 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (78542);
-- 15 -> 10 yards: Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (93512);
-- 15 -> 12 yards: Seed of Chaos
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 32 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (76870,89867);
-- 15 -> 20 yards: Thunderclap
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (80649);
-- 15 -> 30 yards: Battle Shout
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 10 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (81219);
-- 15 -> 45 yards: Conjure Frost Mixture
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 11 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (93505);
-- 15 -> 100 yards: Manifested Nightmare
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 12 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (75821);
-- 14 -> 5 yards: Pound
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 61 AND `ID` IN (139016);
-- 10 -> 5 yards: Twilight Pulse
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (92958,92959);
-- 10 -> 6 yards: Air Nova, Piercing Howl
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 29 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (85691,87933,92753);
-- 10 -> 12 yards: Flamebreak
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 32 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (76032,93583);
-- 10 -> 25 yards: Thunderclap
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 20 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (76186);
-- 10 -> 99 yards: Terrifying Roar
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 33 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (76028,93586);
-- 10 -> 50000 yards: Heat Wave
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (75851);
-- 8 -> 5 yards: Log Smash
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 14 AND `ID` IN (88421);
-- 8 -> 11 yards: Storm Surge
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 42 WHERE `EffectRadiusIndex_1` = 14 AND `ID` IN (88056);
-- 7 -> 3 yards: Twisting Winds
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 15 WHERE `EffectRadiusIndex_1` = 37 AND `ID` IN (88314);
-- 7 -> 10 yards: Grounded
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 37 AND `ID` IN (83581);
-- 5 -> 2 yards: Ground Shock
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 7 WHERE `EffectRadiusIndex_1` = 52 AND `ID` IN (81530,92628);
-- 5 -> 2 yards: Throw Dynamite
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 7 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (86088);
-- 5 -> 4 yards: Whirlwind
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (80651,84785,90012);
-- 5 -> 100 yards: Overcharged Power Generator
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 12 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (91858);
-- 5 -> 50000 yards: Crumbling Ruin
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (75609,91206);
-- 4 -> 3 yards: Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 15 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (83692,92534,92535,92536);
-- 4 -> 7 yards: Quicksand
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 37 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (75547,89880);
-- 4 -> 10 yards: Chaos Burn, Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (76684,89874,147500,147512);
-- 4 -> 12 yards: Chaos Blast
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 32 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (76681,89875);
-- 3 -> 4 yards: Earth Spike
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 15 AND `ID` IN (75339,89882);
-- 3 -> 5 yards: Molten Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 15 AND `ID` IN (97243);
-- 2 -> 5 yards: Electric Smash, Throw Explosive Mixture
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 7 AND `ID` IN (120688,140316);
-- 1 -> 2 yards: Back Kick Knockback
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 7 WHERE `EffectRadiusIndex_1` = 16 AND `ID` IN (107937);
-- 50000 -> 45 yards: Flame Buffet
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 11 WHERE `EffectRadiusIndex_2` = 28 AND `ID` IN (93513);
-- 100 -> 200 yards: Essence of the Red
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 22 WHERE `EffectRadiusIndex_2` = 12 AND `ID` IN (87946);
-- 60 -> 90 yards: Wind Chill
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 49 WHERE `EffectRadiusIndex_2` = 48 AND `ID` IN (84645,93123,93124,93125);
-- 30 -> 20 yards: Massive Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 9 WHERE `EffectRadiusIndex_2` = 10 AND `ID` IN (93508);
-- 30 -> 50000 yards: Shadow Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 28 WHERE `EffectRadiusIndex_2` = 10 AND `ID` IN (83703,86166,86167,86168);
-- 20 -> 60 yards: Heat Exhaustion
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 48 WHERE `EffectRadiusIndex_2` = 9 AND `ID` IN (76617,87381);
-- 20 -> 100 yards: Armageddon
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 12 WHERE `EffectRadiusIndex_2` = 9 AND `ID` IN (92182);
-- 15 -> 6 yards: Thunderstorm
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 29 WHERE `EffectRadiusIndex_2` = 18 AND `ID` IN (80068);
-- 15 -> 8 yards: Splash
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 14 WHERE `EffectRadiusIndex_2` = 18 AND `ID` IN (78542);
-- 15 -> 10 yards: Thunderclap
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 13 WHERE `EffectRadiusIndex_2` = 18 AND `ID` IN (80649);
-- 14 -> 4 yards: Pound
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 26 WHERE `EffectRadiusIndex_2` = 61 AND `ID` IN (139016);
-- 12 -> 4 yards: Heaven's Fury
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 26 WHERE `EffectRadiusIndex_2` = 32 AND `ID` IN (81942);
-- 10 -> 12 yards: Flamebreak
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 32 WHERE `EffectRadiusIndex_2` = 13 AND `ID` IN (76032,93583);
-- 7 -> 3 yards: Twisting Winds
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 15 WHERE `EffectRadiusIndex_2` = 37 AND `ID` IN (88314);
-- 5 -> 2 yards: Ground Shock
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 7 WHERE `EffectRadiusIndex_2` = 52 AND `ID` IN (81530,92628);
-- 5 -> 2.5 yards: Sha Barbs
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 15 WHERE `EffectRadiusIndex_2` = 8 AND `ID` IN (131032);
-- 4 -> 3 yards: Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 15 WHERE `EffectRadiusIndex_2` = 26 AND `ID` IN (83692,92534,92535,92536);
-- 4 -> 10 yards: Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 13 WHERE `EffectRadiusIndex_2` = 26 AND `ID` IN (147500,147512);
-- 3 -> 4 yards: Earth Spike
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 26 WHERE `EffectRadiusIndex_2` = 15 AND `ID` IN (75339,89882);
-- 3 -> 5 yards: Molten Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 8 WHERE `EffectRadiusIndex_2` = 15 AND `ID` IN (97243);

COMMIT;
