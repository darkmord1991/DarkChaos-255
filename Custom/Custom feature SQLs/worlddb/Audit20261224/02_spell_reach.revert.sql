-- Way back of 02_spell_reach.sql: the first of the two distances again.
--
-- Database: acore_world. Active after a restart of the worldserver.

START TRANSACTION;

-- 50000 -> 5 yards: Crumbling Ruin
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 28 AND `ID` IN (75609,91206);
-- 50000 -> 10 yards: Heat Wave
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 28 AND `ID` IN (75851);
-- 50000 -> 40 yards: Crystal Storm, Electrical Overload
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 28 AND `ID` IN (78999,92300);
-- 50000 -> 200 yards: Blast Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 22 WHERE `EffectRadiusIndex_1` = 28 AND `ID` IN (80735);
-- 500 -> 50000 yards: Reverberating Hymn
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `EffectRadiusIndex_1` = 30 AND `ID` IN (75323);
-- 200 -> 100 yards: Essence of the Red
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 12 WHERE `EffectRadiusIndex_1` = 22 AND `ID` IN (87946);
-- 100 -> 5 yards: Overcharged Power Generator
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 12 AND `ID` IN (91858);
-- 100 -> 15 yards: Manifested Nightmare
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 12 AND `ID` IN (75821);
-- 100 -> 60 yards: Lava Spew
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 48 WHERE `EffectRadiusIndex_1` = 12 AND `ID` IN (77690);
-- 100 -> 500 yards: Omega Stance
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 30 WHERE `EffectRadiusIndex_1` = 12 AND `ID` IN (75623,91207);
-- 99 -> 10 yards: Terrifying Roar
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 33 AND `ID` IN (76028,93586);
-- 60 -> 40 yards: Backdraft
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 48 AND `ID` IN (98839);
-- 50 -> 40 yards: Gathered Storms
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 27 AND `ID` IN (84987,90011);
-- 45 -> 15 yards: Conjure Frost Mixture
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 11 AND `ID` IN (93505);
-- 45 -> 50000 yards: Flame Buffet
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 28 WHERE `EffectRadiusIndex_1` = 11 AND `ID` IN (93513);
-- 40 -> 30 yards: Hungering Shadows
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 10 WHERE `EffectRadiusIndex_1` = 23 AND `ID` IN (84856);
-- 30 -> 15 yards: Battle Shout
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 10 AND `ID` IN (81219);
-- 25 -> 10 yards: Thunderclap
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 20 AND `ID` IN (76186);
-- 20 -> 15 yards: Thunderclap
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 9 AND `ID` IN (80649);
-- 20 -> 30 yards: Massive Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 10 WHERE `EffectRadiusIndex_1` = 9 AND `ID` IN (93508);
-- 20 -> 50 yards: Blast of Air
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 27 WHERE `EffectRadiusIndex_1` = 9 AND `ID` IN (75079);
-- 20 -> 100 yards: Astral Rain
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 12 WHERE `EffectRadiusIndex_1` = 9 AND `ID` IN (74135,74366,74370,89883,89884,89885);
-- 15 -> 45 yards: Magma Shackles
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 11 WHERE `EffectRadiusIndex_1` = 18 AND `ID` IN (93507);
-- 13 -> 40 yards: Hallowed Ground
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 17 AND `ID` IN (88814,90010);
-- 12 -> 4 yards: Chaos Blast
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 32 AND `ID` IN (76681,89875);
-- 12 -> 10 yards: Flamebreak
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 32 AND `ID` IN (76032,93583);
-- 12 -> 15 yards: Seed of Chaos
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 32 AND `ID` IN (76870,89867);
-- 11 -> 8 yards: Storm Surge
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 14 WHERE `EffectRadiusIndex_1` = 42 AND `ID` IN (88056);
-- 10 -> 4 yards: Chaos Burn, Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (76684,89874,147500,147512);
-- 10 -> 7 yards: Grounded
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 37 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (83581);
-- 10 -> 15 yards: Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (93512);
-- 10 -> 20 yards: Lightning Charge, Lightning Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (84544,90015,91872);
-- 10 -> 40 yards: Shadow Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 13 AND `ID` IN (76588,93673);
-- 9 -> 20 yards: Blight Bomb
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 9 WHERE `EffectRadiusIndex_1` = 40 AND `ID` IN (83021);
-- 8 -> 15 yards: Splash
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 14 AND `ID` IN (78542);
-- 7 -> 4 yards: Quicksand
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 37 AND `ID` IN (75547,89880);
-- 7 -> 15 yards: Divine Reckoning
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 37 AND `ID` IN (75591,94950);
-- 6 -> 10 yards: Air Nova, Piercing Howl
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 29 AND `ID` IN (85691,87933,92753);
-- 6 -> 15 yards: Thunderstorm
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 47 WHERE `EffectRadiusIndex_1` = 29 AND `ID` IN (80068);
-- 6 -> 40 yards: Noxious Spores
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 23 WHERE `EffectRadiusIndex_1` = 29 AND `ID` IN (75702,89889);
-- 5 -> 2 yards: Electric Smash, Throw Explosive Mixture
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 7 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (120688,140316);
-- 5 -> 3 yards: Molten Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 15 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (97243);
-- 5 -> 8 yards: Log Smash
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 14 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (88421);
-- 5 -> 10 yards: Twilight Pulse
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 13 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (92958,92959);
-- 5 -> 14 yards: Pound
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 61 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (139016);
-- 5 -> 15 yards: Burning Hunger
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 8 AND `ID` IN (98268);
-- 4 -> 3 yards: Earth Spike
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 15 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (75339,89882);
-- 4 -> 5 yards: Whirlwind
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (80651,84785,90012);
-- 4 -> 15 yards: Conjure Poisonous Mixture, Solar Winds
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 26 AND `ID` IN (74108,89130,93697);
-- 3 -> 4 yards: Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 26 WHERE `EffectRadiusIndex_1` = 15 AND `ID` IN (83692,92534,92535,92536);
-- 3 -> 7 yards: Twisting Winds
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 37 WHERE `EffectRadiusIndex_1` = 15 AND `ID` IN (88314);
-- 3 -> 15 yards: Blaze of the Heavens
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 18 WHERE `EffectRadiusIndex_1` = 15 AND `ID` IN (91196,95249);
-- 2 -> 1 yards: Back Kick Knockback
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 16 WHERE `EffectRadiusIndex_1` = 7 AND `ID` IN (107937);
-- 2 -> 5 yards: Ground Shock
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 52 WHERE `EffectRadiusIndex_1` = 7 AND `ID` IN (81530,92628);
-- 2 -> 5 yards: Throw Dynamite
UPDATE `spell_dbc` SET `EffectRadiusIndex_1` = 8 WHERE `EffectRadiusIndex_1` = 7 AND `ID` IN (86088);
-- 50000 -> 30 yards: Shadow Nova
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 10 WHERE `EffectRadiusIndex_2` = 28 AND `ID` IN (83703,86166,86167,86168);
-- 200 -> 100 yards: Essence of the Red
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 12 WHERE `EffectRadiusIndex_2` = 22 AND `ID` IN (87946);
-- 100 -> 20 yards: Armageddon
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 9 WHERE `EffectRadiusIndex_2` = 12 AND `ID` IN (92182);
-- 90 -> 60 yards: Wind Chill
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 48 WHERE `EffectRadiusIndex_2` = 49 AND `ID` IN (84645,93123,93124,93125);
-- 60 -> 20 yards: Heat Exhaustion
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 9 WHERE `EffectRadiusIndex_2` = 48 AND `ID` IN (76617,87381);
-- 45 -> 50000 yards: Flame Buffet
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 28 WHERE `EffectRadiusIndex_2` = 11 AND `ID` IN (93513);
-- 20 -> 30 yards: Massive Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 10 WHERE `EffectRadiusIndex_2` = 9 AND `ID` IN (93508);
-- 12 -> 10 yards: Flamebreak
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 13 WHERE `EffectRadiusIndex_2` = 32 AND `ID` IN (76032,93583);
-- 10 -> 4 yards: Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 26 WHERE `EffectRadiusIndex_2` = 13 AND `ID` IN (147500,147512);
-- 10 -> 15 yards: Thunderclap
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 18 WHERE `EffectRadiusIndex_2` = 13 AND `ID` IN (80649);
-- 8 -> 15 yards: Splash
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 18 WHERE `EffectRadiusIndex_2` = 14 AND `ID` IN (78542);
-- 6 -> 15 yards: Thunderstorm
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 18 WHERE `EffectRadiusIndex_2` = 29 AND `ID` IN (80068);
-- 5 -> 3 yards: Molten Stomp
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 15 WHERE `EffectRadiusIndex_2` = 8 AND `ID` IN (97243);
-- 4 -> 3 yards: Earth Spike
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 15 WHERE `EffectRadiusIndex_2` = 26 AND `ID` IN (75339,89882);
-- 4 -> 12 yards: Heaven's Fury
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 32 WHERE `EffectRadiusIndex_2` = 26 AND `ID` IN (81942);
-- 4 -> 14 yards: Pound
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 61 WHERE `EffectRadiusIndex_2` = 26 AND `ID` IN (139016);
-- 3 -> 4 yards: Eruption
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 26 WHERE `EffectRadiusIndex_2` = 15 AND `ID` IN (83692,92534,92535,92536);
-- 3 -> 7 yards: Twisting Winds
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 37 WHERE `EffectRadiusIndex_2` = 15 AND `ID` IN (88314);
-- 2.5 -> 5 yards: Sha Barbs
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 8 WHERE `EffectRadiusIndex_2` = 15 AND `ID` IN (131032);
-- 2 -> 5 yards: Ground Shock
UPDATE `spell_dbc` SET `EffectRadiusIndex_2` = 52 WHERE `EffectRadiusIndex_2` = 7 AND `ID` IN (81530,92628);

COMMIT;
