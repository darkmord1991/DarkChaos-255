-- Pandaria: the bosses of the first three raids get 4 times their health
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- Measured with ten bots of level 230 (item level 715) on 2026-12-24. Their damage together was five times what the
-- health had been planned for: 700,000 to 1,000,000 a second instead of 170,000 to 190,000. Stone Guard lasted 28
-- seconds, the Sha of Fear 29, Feng 37, Lei Shi 47, the Spirit Kings 53, Gara'jal 56. Nobody died, and most abilities
-- never came. With 4 times the health the fights last about two to four minutes; the time limits of the bosses (six to
-- fifteen minutes) stay as they are.
-- Heart of Fear was not played yet; its health came from the same plan. All four modes change alike. Included are the
-- partners in a fight: Mel'jarak's swarm, Garalon's legs and Un'sok's Amber Monstrosity. Damage stays as it is. The
-- scripts use shares of the health only, no fixed numbers. Throne of Thunder and Siege of Orgrimmar follow after their
-- first runs.
-- Way back: 50_raid_boss_health_revert.sql. Safe to run twice: a row that has the new value already is left alone.

-- Terrace of Endless Spring
UPDATE `creature_template` SET `HealthModifier` = 154.542 WHERE `entry` = 60585 AND `HealthModifier` BETWEEN 38.6336 AND 38.6376; -- Elder Regail, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 464.14 WHERE `entry` = 460585 AND `HealthModifier` BETWEEN 116.033 AND 116.037; -- Elder Regail, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 234.372 WHERE `entry` = 560585 AND `HealthModifier` BETWEEN 58.5909 AND 58.5949; -- Elder Regail, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 703.116 WHERE `entry` = 660585 AND `HealthModifier` BETWEEN 175.775 AND 175.783; -- Elder Regail, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 154.542 WHERE `entry` = 60586 AND `HealthModifier` BETWEEN 38.6336 AND 38.6376; -- Elder Asani, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 464.14 WHERE `entry` = 460586 AND `HealthModifier` BETWEEN 116.033 AND 116.037; -- Elder Asani, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 234.372 WHERE `entry` = 560586 AND `HealthModifier` BETWEEN 58.5909 AND 58.5949; -- Elder Asani, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 703.116 WHERE `entry` = 660586 AND `HealthModifier` BETWEEN 175.775 AND 175.783; -- Elder Asani, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 472.212 WHERE `entry` = 60999 AND `HealthModifier` BETWEEN 118.051 AND 118.055; -- Sha of Fear, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1517.9 WHERE `entry` = 460999 AND `HealthModifier` BETWEEN 379.466 AND 379.482; -- Sha of Fear, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1490.04 WHERE `entry` = 560999 AND `HealthModifier` BETWEEN 372.503 AND 372.517; -- Sha of Fear, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4470.4 WHERE `entry` = 660999 AND `HealthModifier` BETWEEN 1117.58 AND 1117.62; -- Sha of Fear, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 446.008 WHERE `entry` = 62442 AND `HealthModifier` BETWEEN 111.5 AND 111.504; -- Tsulong, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1433.34 WHERE `entry` = 462442 AND `HealthModifier` BETWEEN 358.328 AND 358.342; -- Tsulong, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 764.452 WHERE `entry` = 562442 AND `HealthModifier` BETWEEN 191.109 AND 191.117; -- Tsulong, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2293.36 WHERE `entry` = 662442 AND `HealthModifier` BETWEEN 573.329 AND 573.351; -- Tsulong, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 353.24 WHERE `entry` = 62983 AND `HealthModifier` BETWEEN 88.3079 AND 88.3119; -- Lei Shi, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1059.36 WHERE `entry` = 462983 AND `HealthModifier` BETWEEN 264.836 AND 264.846; -- Lei Shi, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 693.4 WHERE `entry` = 562983 AND `HealthModifier` BETWEEN 173.347 AND 173.353; -- Lei Shi, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2311.34 WHERE `entry` = 662983 AND `HealthModifier` BETWEEN 577.824 AND 577.848; -- Lei Shi, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 237.946 WHERE `entry` = 2360583 AND `HealthModifier` BETWEEN 59.4846 AND 59.4886; -- Protector Kaolan, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 713.584 WHERE `entry` = 460583 AND `HealthModifier` BETWEEN 178.392 AND 178.4; -- Protector Kaolan, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 411.232 WHERE `entry` = 560583 AND `HealthModifier` BETWEEN 102.806 AND 102.81; -- Protector Kaolan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1234.97 WHERE `entry` = 660583 AND `HealthModifier` BETWEEN 308.736 AND 308.748; -- Protector Kaolan, 25 heroic

-- Mogu'shan Vaults
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 59915 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Jasper Guardian, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1320.57 WHERE `entry` = 459915 AND `HealthModifier` BETWEEN 330.136 AND 330.15; -- Jasper Guardian, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 848.884 WHERE `entry` = 559915 AND `HealthModifier` BETWEEN 212.217 AND 212.225; -- Jasper Guardian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2773.18 WHERE `entry` = 659915 AND `HealthModifier` BETWEEN 693.282 AND 693.31; -- Jasper Guardian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 60043 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Jade Guardian, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1320.57 WHERE `entry` = 460043 AND `HealthModifier` BETWEEN 330.136 AND 330.15; -- Jade Guardian, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 848.884 WHERE `entry` = 560043 AND `HealthModifier` BETWEEN 212.217 AND 212.225; -- Jade Guardian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2773.18 WHERE `entry` = 660043 AND `HealthModifier` BETWEEN 693.282 AND 693.31; -- Jade Guardian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 60047 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Amethyst Guardian, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1320.57 WHERE `entry` = 460047 AND `HealthModifier` BETWEEN 330.136 AND 330.15; -- Amethyst Guardian, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 848.884 WHERE `entry` = 560047 AND `HealthModifier` BETWEEN 212.217 AND 212.225; -- Amethyst Guardian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2773.18 WHERE `entry` = 660047 AND `HealthModifier` BETWEEN 693.282 AND 693.31; -- Amethyst Guardian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 60051 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Cobalt Guardian, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1320.57 WHERE `entry` = 460051 AND `HealthModifier` BETWEEN 330.136 AND 330.15; -- Cobalt Guardian, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 848.884 WHERE `entry` = 560051 AND `HealthModifier` BETWEEN 212.217 AND 212.225; -- Cobalt Guardian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2773.18 WHERE `entry` = 660051 AND `HealthModifier` BETWEEN 693.282 AND 693.31; -- Cobalt Guardian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 396.127 WHERE `entry` = 60143 AND `HealthModifier` BETWEEN 99.0298 AND 99.0338; -- Gara''jal the Spiritbinder, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1041.52 WHERE `entry` = 460143 AND `HealthModifier` BETWEEN 260.375 AND 260.385; -- Gara''jal the Spiritbinder, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 602.848 WHERE `entry` = 560143 AND `HealthModifier` BETWEEN 150.709 AND 150.715; -- Gara''jal the Spiritbinder, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1826.44 WHERE `entry` = 660143 AND `HealthModifier` BETWEEN 456.601 AND 456.619; -- Gara''jal the Spiritbinder, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 528.168 WHERE `entry` = 60399 AND `HealthModifier` BETWEEN 132.039 AND 132.045; -- Qin-xi, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1584.07 WHERE `entry` = 460399 AND `HealthModifier` BETWEEN 396.009 AND 396.025; -- Qin-xi, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 791.96 WHERE `entry` = 560399 AND `HealthModifier` BETWEEN 197.986 AND 197.994; -- Qin-xi, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2376.03 WHERE `entry` = 660399 AND `HealthModifier` BETWEEN 593.995 AND 594.019; -- Qin-xi, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 528.168 WHERE `entry` = 60400 AND `HealthModifier` BETWEEN 132.039 AND 132.045; -- Jan-xi, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1584.07 WHERE `entry` = 460400 AND `HealthModifier` BETWEEN 396.009 AND 396.025; -- Jan-xi, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 791.96 WHERE `entry` = 560400 AND `HealthModifier` BETWEEN 197.986 AND 197.994; -- Jan-xi, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2376.03 WHERE `entry` = 660400 AND `HealthModifier` BETWEEN 593.995 AND 594.019; -- Jan-xi, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 990.316 WHERE `entry` = 60410 AND `HealthModifier` BETWEEN 247.574 AND 247.584; -- Elegon, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2970.81 WHERE `entry` = 460410 AND `HealthModifier` BETWEEN 742.687 AND 742.717; -- Elegon, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1142.75 WHERE `entry` = 560410 AND `HealthModifier` BETWEEN 285.682 AND 285.694; -- Elegon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3427.09 WHERE `entry` = 660410 AND `HealthModifier` BETWEEN 856.755 AND 856.789; -- Elegon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 146.714 WHERE `entry` = 60701 AND `HealthModifier` BETWEEN 36.6764 AND 36.6804; -- Zian of the Endless Shadow, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 460701 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Zian of the Endless Shadow, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 220.071 WHERE `entry` = 560701 AND `HealthModifier` BETWEEN 55.0157 AND 55.0197; -- Zian of the Endless Shadow, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.064 WHERE `entry` = 660701 AND `HealthModifier` BETWEEN 165.013 AND 165.019; -- Zian of the Endless Shadow, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 146.714 WHERE `entry` = 60708 AND `HealthModifier` BETWEEN 36.6764 AND 36.6804; -- Meng the Demented, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 460708 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Meng the Demented, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 220.071 WHERE `entry` = 560708 AND `HealthModifier` BETWEEN 55.0157 AND 55.0197; -- Meng the Demented, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.064 WHERE `entry` = 660708 AND `HealthModifier` BETWEEN 165.013 AND 165.019; -- Meng the Demented, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 146.714 WHERE `entry` = 60709 AND `HealthModifier` BETWEEN 36.6764 AND 36.6804; -- Qiang the Merciless, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 460709 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Qiang the Merciless, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 220.071 WHERE `entry` = 560709 AND `HealthModifier` BETWEEN 55.0157 AND 55.0197; -- Qiang the Merciless, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.064 WHERE `entry` = 660709 AND `HealthModifier` BETWEEN 165.013 AND 165.019; -- Qiang the Merciless, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 146.714 WHERE `entry` = 60710 AND `HealthModifier` BETWEEN 36.6764 AND 36.6804; -- Subetai the Swift, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 440.14 WHERE `entry` = 460710 AND `HealthModifier` BETWEEN 110.033 AND 110.037; -- Subetai the Swift, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 220.071 WHERE `entry` = 560710 AND `HealthModifier` BETWEEN 55.0157 AND 55.0197; -- Subetai the Swift, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.064 WHERE `entry` = 660710 AND `HealthModifier` BETWEEN 165.013 AND 165.019; -- Subetai the Swift, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 513.496 WHERE `entry` = 2360009 AND `HealthModifier` BETWEEN 128.371 AND 128.377; -- Feng the Accursed, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1540.35 WHERE `entry` = 460009 AND `HealthModifier` BETWEEN 385.079 AND 385.095; -- Feng the Accursed, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 704.228 WHERE `entry` = 560009 AND `HealthModifier` BETWEEN 176.053 AND 176.061; -- Feng the Accursed, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2112.53 WHERE `entry` = 660009 AND `HealthModifier` BETWEEN 528.122 AND 528.144; -- Feng the Accursed, 25 heroic

-- Heart of Fear
UPDATE `creature_template` SET `HealthModifier` = 733.568 WHERE `entry` = 62164 AND `HealthModifier` BETWEEN 183.388 AND 183.396; -- Garalon, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2200.27 WHERE `entry` = 462164 AND `HealthModifier` BETWEEN 550.056 AND 550.078; -- Garalon, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 977.996 WHERE `entry` = 562164 AND `HealthModifier` BETWEEN 244.494 AND 244.504; -- Garalon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2933.84 WHERE `entry` = 662164 AND `HealthModifier` BETWEEN 733.444 AND 733.474; -- Garalon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 958.04 WHERE `entry` = 62397 AND `HealthModifier` BETWEEN 239.505 AND 239.515; -- Wind Lord Mel''jarak, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2874.12 WHERE `entry` = 462397 AND `HealthModifier` BETWEEN 718.517 AND 718.545; -- Wind Lord Mel''jarak, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1980.64 WHERE `entry` = 562397 AND `HealthModifier` BETWEEN 495.149 AND 495.169; -- Wind Lord Mel''jarak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5941.92 WHERE `entry` = 662397 AND `HealthModifier` BETWEEN 1485.45 AND 1485.51; -- Wind Lord Mel''jarak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 733.568 WHERE `entry` = 62511 AND `HealthModifier` BETWEEN 183.388 AND 183.396; -- Amber-Shaper Un''sok, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2200.71 WHERE `entry` = 462511 AND `HealthModifier` BETWEEN 550.166 AND 550.188; -- Amber-Shaper Un''sok, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1144.37 WHERE `entry` = 562511 AND `HealthModifier` BETWEEN 286.086 AND 286.098; -- Amber-Shaper Un''sok, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3433.1 WHERE `entry` = 662511 AND `HealthModifier` BETWEEN 858.258 AND 858.292; -- Amber-Shaper Un''sok, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 506.164 WHERE `entry` = 62543 AND `HealthModifier` BETWEEN 126.538 AND 126.544; -- Blade Lord Ta''yak, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1518.05 WHERE `entry` = 462543 AND `HealthModifier` BETWEEN 379.504 AND 379.52; -- Blade Lord Ta''yak, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 659.92 WHERE `entry` = 562543 AND `HealthModifier` BETWEEN 164.977 AND 164.983; -- Blade Lord Ta''yak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1972.71 WHERE `entry` = 662543 AND `HealthModifier` BETWEEN 493.168 AND 493.188; -- Blade Lord Ta''yak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 220.071 WHERE `entry` = 62711 AND `HealthModifier` BETWEEN 55.0157 AND 55.0197; -- Amber Monstrosity, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 550.176 WHERE `entry` = 462711 AND `HealthModifier` BETWEEN 137.541 AND 137.547; -- Amber Monstrosity, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 325.264 WHERE `entry` = 562711 AND `HealthModifier` BETWEEN 81.3141 AND 81.3181; -- Amber Monstrosity, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 813.16 WHERE `entry` = 662711 AND `HealthModifier` BETWEEN 203.286 AND 203.294; -- Amber Monstrosity, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.212 WHERE `entry` = 62837 AND `HealthModifier` BETWEEN 165.05 AND 165.056; -- Grand Empress Shek''zeer, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2053.4 WHERE `entry` = 462837 AND `HealthModifier` BETWEEN 513.341 AND 513.361; -- Grand Empress Shek''zeer, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1034.04 WHERE `entry` = 562837 AND `HealthModifier` BETWEEN 258.505 AND 258.515; -- Grand Empress Shek''zeer, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3162.42 WHERE `entry` = 662837 AND `HealthModifier` BETWEEN 790.588 AND 790.62; -- Grand Empress Shek''zeer, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 586.856 WHERE `entry` = 62980 AND `HealthModifier` BETWEEN 146.711 AND 146.717; -- Imperial Vizier Zor''lok, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1467.14 WHERE `entry` = 462980 AND `HealthModifier` BETWEEN 366.777 AND 366.791; -- Imperial Vizier Zor''lok, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 733.568 WHERE `entry` = 562980 AND `HealthModifier` BETWEEN 183.388 AND 183.396; -- Imperial Vizier Zor''lok, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2200.71 WHERE `entry` = 662980 AND `HealthModifier` BETWEEN 550.166 AND 550.188; -- Imperial Vizier Zor''lok, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 22.0072 WHERE `entry` = 63053 AND `HealthModifier` BETWEEN 5.4998 AND 5.5038; -- Garalon''s Leg, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 55.0176 WHERE `entry` = 463053 AND `HealthModifier` BETWEEN 13.7524 AND 13.7564; -- Garalon''s Leg, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 32.5264 WHERE `entry` = 563053 AND `HealthModifier` BETWEEN 8.1296 AND 8.1336; -- Garalon''s Leg, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 81.3088 WHERE `entry` = 663053 AND `HealthModifier` BETWEEN 20.3252 AND 20.3292; -- Garalon''s Leg, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 203.932 WHERE `entry` = 65498 AND `HealthModifier` BETWEEN 50.981 AND 50.985; -- Zar''thik Battle-Mender, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 552.816 WHERE `entry` = 465498 AND `HealthModifier` BETWEEN 138.201 AND 138.207; -- Zar''thik Battle-Mender, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 331.866 WHERE `entry` = 565498 AND `HealthModifier` BETWEEN 82.9646 AND 82.9686; -- Zar''thik Battle-Mender, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1152.58 WHERE `entry` = 665498 AND `HealthModifier` BETWEEN 288.14 AND 288.152; -- Zar''thik Battle-Mender, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 203.932 WHERE `entry` = 65499 AND `HealthModifier` BETWEEN 50.981 AND 50.985; -- Sra''thik Amber-Trapper, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 552.816 WHERE `entry` = 465499 AND `HealthModifier` BETWEEN 138.201 AND 138.207; -- Sra''thik Amber-Trapper, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 331.866 WHERE `entry` = 565499 AND `HealthModifier` BETWEEN 82.9646 AND 82.9686; -- Sra''thik Amber-Trapper, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1152.58 WHERE `entry` = 665499 AND `HealthModifier` BETWEEN 288.14 AND 288.152; -- Sra''thik Amber-Trapper, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 203.932 WHERE `entry` = 65500 AND `HealthModifier` BETWEEN 50.981 AND 50.985; -- Kor''thik Elite Blademaster, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 552.816 WHERE `entry` = 465500 AND `HealthModifier` BETWEEN 138.201 AND 138.207; -- Kor''thik Elite Blademaster, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 331.866 WHERE `entry` = 565500 AND `HealthModifier` BETWEEN 82.9646 AND 82.9686; -- Kor''thik Elite Blademaster, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1152.58 WHERE `entry` = 665500 AND `HealthModifier` BETWEEN 288.14 AND 288.152; -- Kor''thik Elite Blademaster, 25 heroic
