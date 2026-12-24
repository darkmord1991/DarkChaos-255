-- Pandaria: the bosses of Throne of Thunder and Siege of Orgrimmar get up to 3 times their health
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- The second part of 50_raid_boss_health.sql, which gave the first three raids 4 times their health. The health of all
-- five raids came from the same plan, and ten bots of level 230 do 650,000 to 850,000 damage a second instead of the
-- planned 170,000 to 190,000 (measured in Mogu'shan Vaults on 2026-12-24). Without this file Jin'rokh would last about
-- 60 seconds and Lei Shen about 90.
--
-- Times 3 in Throne of Thunder and times 2.5 in Siege of Orgrimmar, less where the time limit of a boss is short:
-- a normal group then needs at most about half of the measured damage. Fights last about three to six minutes; Dark
-- Animus, Galakras and Garrosh less, because their fights have other parts. Each mode has its own factor.
-- Included are the partners that have to die with the boss: Megaera's heads, the elders, Iron Qon's quilen, the Twin
-- Consorts, the Fallen Protectors, the Dark Shamans and the Paragons. Soldiers, golems, puddles, shredders and the
-- Spoils of Pandaria (a race against the clock) stay. The scripts use shares of the health only, no fixed numbers.
-- Way back: 56_raid_boss_health_2_revert.sql. Safe to run twice: a row that has the new value already is left alone.

-- Throne of Thunder
UPDATE `creature_template` SET `HealthModifier` = 523.77 WHERE `entry` = 69465 AND `HealthModifier` BETWEEN 174.586 AND 174.593; -- Jin'rokh the Breaker, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1571.3 WHERE `entry` = 469465 AND `HealthModifier` BETWEEN 523.758 AND 523.779; -- Jin'rokh the Breaker, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 733.6 WHERE `entry` = 569465 AND `HealthModifier` BETWEEN 266.757 AND 266.767; -- Jin'rokh the Breaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2202.87 WHERE `entry` = 669465 AND `HealthModifier` BETWEEN 801.026 AND 801.058; -- Jin'rokh the Breaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 902.29 WHERE `entry` = 68476 AND `HealthModifier` BETWEEN 300.757 AND 300.769; -- Horridon, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2971.3 WHERE `entry` = 468476 AND `HealthModifier` BETWEEN 990.412 AND 990.451; -- Horridon, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1512.87 WHERE `entry` = 568476 AND `HealthModifier` BETWEEN 550.125 AND 550.147; -- Horridon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4539.34 WHERE `entry` = 668476 AND `HealthModifier` BETWEEN 1650.63 AND 1650.7; -- Horridon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 188.93 WHERE `entry` = 69131 AND `HealthModifier` BETWEEN 62.9749 AND 62.9789; -- Frost King Malakk, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 566.54 WHERE `entry` = 469131 AND `HealthModifier` BETWEEN 188.843 AND 188.85; -- Frost King Malakk, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 296.64 WHERE `entry` = 569131 AND `HealthModifier` BETWEEN 98.8776 AND 98.8816; -- Frost King Malakk, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 889.66 WHERE `entry` = 669131 AND `HealthModifier` BETWEEN 296.549 AND 296.561; -- Frost King Malakk, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 188.93 WHERE `entry` = 69132 AND `HealthModifier` BETWEEN 62.9749 AND 62.9789; -- High Priestess Mar'li, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 566.54 WHERE `entry` = 469132 AND `HealthModifier` BETWEEN 188.843 AND 188.85; -- High Priestess Mar'li, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 296.64 WHERE `entry` = 569132 AND `HealthModifier` BETWEEN 98.8776 AND 98.8816; -- High Priestess Mar'li, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 889.66 WHERE `entry` = 669132 AND `HealthModifier` BETWEEN 296.549 AND 296.561; -- High Priestess Mar'li, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 188.93 WHERE `entry` = 69134 AND `HealthModifier` BETWEEN 62.9749 AND 62.9789; -- Kazra'jin, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 566.54 WHERE `entry` = 469134 AND `HealthModifier` BETWEEN 188.843 AND 188.85; -- Kazra'jin, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 296.64 WHERE `entry` = 569134 AND `HealthModifier` BETWEEN 98.8776 AND 98.8816; -- Kazra'jin, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 889.66 WHERE `entry` = 669134 AND `HealthModifier` BETWEEN 296.549 AND 296.561; -- Kazra'jin, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 188.93 WHERE `entry` = 69078 AND `HealthModifier` BETWEEN 62.9749 AND 62.9789; -- Sul the Sandcrawler, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 566.54 WHERE `entry` = 469078 AND `HealthModifier` BETWEEN 188.843 AND 188.85; -- Sul the Sandcrawler, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 296.64 WHERE `entry` = 569078 AND `HealthModifier` BETWEEN 98.8776 AND 98.8816; -- Sul the Sandcrawler, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 889.66 WHERE `entry` = 669078 AND `HealthModifier` BETWEEN 296.549 AND 296.561; -- Sul the Sandcrawler, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 454.13 WHERE `entry` = 67977 AND `HealthModifier` BETWEEN 151.374 AND 151.38; -- Tortos, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1513.77 WHERE `entry` = 467977 AND `HealthModifier` BETWEEN 504.579 AND 504.599; -- Tortos, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 737.75 WHERE `entry` = 567977 AND `HealthModifier` BETWEEN 268.268 AND 268.279; -- Tortos, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2102.46 WHERE `entry` = 667977 AND `HealthModifier` BETWEEN 840.968 AND 841.002; -- Tortos, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 797.21 WHERE `entry` = 68065 AND `HealthModifier` BETWEEN 265.73 AND 265.741; -- Megaera, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2391.62 WHERE `entry` = 468065 AND `HealthModifier` BETWEEN 797.19 AND 797.222; -- Megaera, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1036.75 WHERE `entry` = 568065 AND `HealthModifier` BETWEEN 345.577 AND 345.591; -- Megaera, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3110.37 WHERE `entry` = 668065 AND `HealthModifier` BETWEEN 1036.77 AND 1036.81; -- Megaera, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 94.91 WHERE `entry` = 70212 AND `HealthModifier` BETWEEN 31.6332 AND 31.6372; -- Flaming Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 284.97 WHERE `entry` = 470212 AND `HealthModifier` BETWEEN 94.9874 AND 94.9914; -- Flaming Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 123.43 WHERE `entry` = 570212 AND `HealthModifier` BETWEEN 41.1406 AND 41.1446; -- Flaming Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 370.28 WHERE `entry` = 670212 AND `HealthModifier` BETWEEN 123.425 AND 123.43; -- Flaming Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 94.91 WHERE `entry` = 70235 AND `HealthModifier` BETWEEN 31.6332 AND 31.6372; -- Frozen Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 284.97 WHERE `entry` = 470235 AND `HealthModifier` BETWEEN 94.9874 AND 94.9914; -- Frozen Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 123.43 WHERE `entry` = 570235 AND `HealthModifier` BETWEEN 41.1406 AND 41.1446; -- Frozen Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 370.28 WHERE `entry` = 670235 AND `HealthModifier` BETWEEN 123.425 AND 123.43; -- Frozen Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 94.91 WHERE `entry` = 70247 AND `HealthModifier` BETWEEN 31.6332 AND 31.6372; -- Venomous Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 284.97 WHERE `entry` = 470247 AND `HealthModifier` BETWEEN 94.9874 AND 94.9914; -- Venomous Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 123.43 WHERE `entry` = 570247 AND `HealthModifier` BETWEEN 41.1406 AND 41.1446; -- Venomous Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 370.28 WHERE `entry` = 670247 AND `HealthModifier` BETWEEN 123.425 AND 123.43; -- Venomous Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 99.03 WHERE `entry` = 70252 AND `HealthModifier` BETWEEN 33.0086 AND 33.0126; -- Arcane Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 297.1 WHERE `entry` = 470252 AND `HealthModifier` BETWEEN 99.0298 AND 99.0338; -- Arcane Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 123.22 WHERE `entry` = 570252 AND `HealthModifier` BETWEEN 41.0723 AND 41.0763; -- Arcane Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 369.67 WHERE `entry` = 670252 AND `HealthModifier` BETWEEN 123.22 AND 123.225; -- Arcane Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 616.42 WHERE `entry` = 69712 AND `HealthModifier` BETWEEN 205.468 AND 205.477; -- Ji-Kun, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1849.18 WHERE `entry` = 469712 AND `HealthModifier` BETWEEN 616.38 AND 616.404; -- Ji-Kun, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 924.59 WHERE `entry` = 569712 AND `HealthModifier` BETWEEN 308.189 AND 308.201; -- Ji-Kun, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2773.76 WHERE `entry` = 669712 AND `HealthModifier` BETWEEN 924.568 AND 924.605; -- Ji-Kun, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.21 WHERE `entry` = 68036 AND `HealthModifier` BETWEEN 220.066 AND 220.075; -- Durumu the Forgotten, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1980.52 WHERE `entry` = 468036 AND `HealthModifier` BETWEEN 660.158 AND 660.185; -- Durumu the Forgotten, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 989 WHERE `entry` = 568036 AND `HealthModifier` BETWEEN 329.659 AND 329.672; -- Durumu the Forgotten, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2969.51 WHERE `entry` = 668036 AND `HealthModifier` BETWEEN 989.817 AND 989.857; -- Durumu the Forgotten, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 458.48 WHERE `entry` = 69017 AND `HealthModifier` BETWEEN 183.389 AND 183.396; -- Primordius, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1237.71 WHERE `entry` = 469017 AND `HealthModifier` BETWEEN 550.081 AND 550.103; -- Primordius, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 641.16 WHERE `entry` = 569017 AND `HealthModifier` BETWEEN 256.458 AND 256.468; -- Primordius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1925.37 WHERE `entry` = 669017 AND `HealthModifier` BETWEEN 770.133 AND 770.163; -- Primordius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 204.36 WHERE `entry` = 69427 AND `HealthModifier` BETWEEN 68.1176 AND 68.1216; -- Dark Animus, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 681.2 WHERE `entry` = 469427 AND `HealthModifier` BETWEEN 227.061 AND 227.07; -- Dark Animus, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 726.61 WHERE `entry` = 569427 AND `HealthModifier` BETWEEN 242.198 AND 242.208; -- Dark Animus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2270.63 WHERE `entry` = 669427 AND `HealthModifier` BETWEEN 756.863 AND 756.893; -- Dark Animus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 302.6 WHERE `entry` = 68078 AND `HealthModifier` BETWEEN 100.864 AND 100.868; -- Iron Qon, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 908.08 WHERE `entry` = 468078 AND `HealthModifier` BETWEEN 302.686 AND 302.698; -- Iron Qon, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 392.95 WHERE `entry` = 568078 AND `HealthModifier` BETWEEN 130.98 AND 130.985; -- Iron Qon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1178.84 WHERE `entry` = 668078 AND `HealthModifier` BETWEEN 392.939 AND 392.955; -- Iron Qon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 275.09 WHERE `entry` = 68079 AND `HealthModifier` BETWEEN 91.6941 AND 91.6981; -- Ro'shak, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 825.52 WHERE `entry` = 468079 AND `HealthModifier` BETWEEN 275.168 AND 275.179; -- Ro'shak, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 412.76 WHERE `entry` = 568079 AND `HealthModifier` BETWEEN 137.584 AND 137.59; -- Ro'shak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1238.28 WHERE `entry` = 668079 AND `HealthModifier` BETWEEN 412.753 AND 412.769; -- Ro'shak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 253.08 WHERE `entry` = 68080 AND `HealthModifier` BETWEEN 84.3584 AND 84.3624; -- Quet'zal, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 759.33 WHERE `entry` = 468080 AND `HealthModifier` BETWEEN 253.105 AND 253.115; -- Quet'zal, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 335.64 WHERE `entry` = 568080 AND `HealthModifier` BETWEEN 111.879 AND 111.884; -- Quet'zal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1006.94 WHERE `entry` = 668080 AND `HealthModifier` BETWEEN 335.639 AND 335.653; -- Quet'zal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 202.46 WHERE `entry` = 68081 AND `HealthModifier` BETWEEN 67.4863 AND 67.4903; -- Dam'ren, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 607.77 WHERE `entry` = 468081 AND `HealthModifier` BETWEEN 202.585 AND 202.593; -- Dam'ren, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 273.05 WHERE `entry` = 568081 AND `HealthModifier` BETWEEN 91.0152 AND 91.0192; -- Dam'ren, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 820.27 WHERE `entry` = 668081 AND `HealthModifier` BETWEEN 273.417 AND 273.427; -- Dam'ren, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 576.65 WHERE `entry` = 68905 AND `HealthModifier` BETWEEN 288.319 AND 288.331; -- Lu'lin, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1556.76 WHERE `entry` = 468905 AND `HealthModifier` BETWEEN 691.879 AND 691.907; -- Lu'lin, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 741.31 WHERE `entry` = 568905 AND `HealthModifier` BETWEEN 329.467 AND 329.48; -- Lu'lin, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2310.43 WHERE `entry` = 668905 AND `HealthModifier` BETWEEN 840.139 AND 840.173; -- Lu'lin, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 576.65 WHERE `entry` = 68904 AND `HealthModifier` BETWEEN 288.319 AND 288.331; -- Suen, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1556.76 WHERE `entry` = 468904 AND `HealthModifier` BETWEEN 691.879 AND 691.907; -- Suen, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 741.31 WHERE `entry` = 568904 AND `HealthModifier` BETWEEN 329.467 AND 329.48; -- Suen, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2310.43 WHERE `entry` = 668904 AND `HealthModifier` BETWEEN 840.139 AND 840.173; -- Suen, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 830.77 WHERE `entry` = 68397 AND `HealthModifier` BETWEEN 276.917 AND 276.928; -- Lei Shen, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2497.67 WHERE `entry` = 468397 AND `HealthModifier` BETWEEN 832.54 AND 832.573; -- Lei Shen, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1464.49 WHERE `entry` = 568397 AND `HealthModifier` BETWEEN 488.155 AND 488.174; -- Lei Shen, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4408.89 WHERE `entry` = 668397 AND `HealthModifier` BETWEEN 1469.6 AND 1469.66; -- Lei Shen, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 826 WHERE `entry` = 69473 AND `HealthModifier` BETWEEN 412.991 AND 413.007; -- Ra-den, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2478 WHERE `entry` = 469473 AND `HealthModifier` BETWEEN 1238.97 AND 1239.02; -- Ra-den, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 826 WHERE `entry` = 569473 AND `HealthModifier` BETWEEN 412.991 AND 413.007; -- Ra-den, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2478 WHERE `entry` = 669473 AND `HealthModifier` BETWEEN 1238.97 AND 1239.02; -- Ra-den, 25 heroic

-- Siege of Orgrimmar
UPDATE `creature_template` SET `HealthModifier` = 130.21 WHERE `entry` = 71543 AND `HealthModifier` BETWEEN 52.0814 AND 52.0854; -- Immerseus, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 457.72 WHERE `entry` = 471543 AND `HealthModifier` BETWEEN 183.084 AND 183.091; -- Immerseus, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 192.68 WHERE `entry` = 571543 AND `HealthModifier` BETWEEN 77.0697 AND 77.0737; -- Immerseus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 563.33 WHERE `entry` = 671543 AND `HealthModifier` BETWEEN 225.325 AND 225.334; -- Immerseus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 240.41 WHERE `entry` = 71475 AND `HealthModifier` BETWEEN 96.1604 AND 96.1644; -- Rook Stonetoe, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 673.05 WHERE `entry` = 471475 AND `HealthModifier` BETWEEN 269.215 AND 269.226; -- Rook Stonetoe, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 420.53 WHERE `entry` = 571475 AND `HealthModifier` BETWEEN 210.259 AND 210.267; -- Rook Stonetoe, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1179.66 WHERE `entry` = 671475 AND `HealthModifier` BETWEEN 589.818 AND 589.841; -- Rook Stonetoe, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 238.42 WHERE `entry` = 71479 AND `HealthModifier` BETWEEN 95.3656 AND 95.3696; -- He Softfoot, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 666.48 WHERE `entry` = 471479 AND `HealthModifier` BETWEEN 266.586 AND 266.597; -- He Softfoot, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 417.13 WHERE `entry` = 571479 AND `HealthModifier` BETWEEN 208.56 AND 208.568; -- He Softfoot, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1158.2 WHERE `entry` = 671479 AND `HealthModifier` BETWEEN 579.09 AND 579.113; -- He Softfoot, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 236.03 WHERE `entry` = 71480 AND `HealthModifier` BETWEEN 94.412 AND 94.416; -- Sun Tenderheart, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 730.91 WHERE `entry` = 471480 AND `HealthModifier` BETWEEN 292.361 AND 292.372; -- Sun Tenderheart, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 412.14 WHERE `entry` = 571480 AND `HealthModifier` BETWEEN 206.065 AND 206.074; -- Sun Tenderheart, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1169.97 WHERE `entry` = 671480 AND `HealthModifier` BETWEEN 584.973 AND 584.996; -- Sun Tenderheart, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 590.52 WHERE `entry` = 72276 AND `HealthModifier` BETWEEN 337.435 AND 337.448; -- Amalgam of Corruption, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1642.63 WHERE `entry` = 472276 AND `HealthModifier` BETWEEN 938.626 AND 938.664; -- Amalgam of Corruption, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 885.83 WHERE `entry` = 572276 AND `HealthModifier` BETWEEN 590.54 AND 590.564; -- Amalgam of Corruption, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2396.86 WHERE `entry` = 672276 AND `HealthModifier` BETWEEN 1597.88 AND 1597.94; -- Amalgam of Corruption, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 715.96 WHERE `entry` = 71734 AND `HealthModifier` BETWEEN 357.974 AND 357.989; -- Sha of Pride, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1940.51 WHERE `entry` = 471734 AND `HealthModifier` BETWEEN 1108.84 AND 1108.88; -- Sha of Pride, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 972.67 WHERE `entry` = 571734 AND `HealthModifier` BETWEEN 555.803 AND 555.825; -- Sha of Pride, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2723.32 WHERE `entry` = 671734 AND `HealthModifier` BETWEEN 1556.15 AND 1556.21; -- Sha of Pride, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 291.59 WHERE `entry` = 72249 AND `HealthModifier` BETWEEN 116.635 AND 116.64; -- Galakras, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 874.57 WHERE `entry` = 472249 AND `HealthModifier` BETWEEN 349.821 AND 349.835; -- Galakras, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 458.31 WHERE `entry` = 572249 AND `HealthModifier` BETWEEN 183.32 AND 183.327; -- Galakras, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1375.35 WHERE `entry` = 672249 AND `HealthModifier` BETWEEN 550.129 AND 550.151; -- Galakras, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 949.05 WHERE `entry` = 71466 AND `HealthModifier` BETWEEN 379.614 AND 379.629; -- Iron Juggernaut, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2562.46 WHERE `entry` = 471466 AND `HealthModifier` BETWEEN 1138.84 AND 1138.89; -- Iron Juggernaut, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1245.29 WHERE `entry` = 571466 AND `HealthModifier` BETWEEN 498.105 AND 498.125; -- Iron Juggernaut, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3759.62 WHERE `entry` = 671466 AND `HealthModifier` BETWEEN 1503.82 AND 1503.88; -- Iron Juggernaut, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 915.32 WHERE `entry` = 71859 AND `HealthModifier` BETWEEN 366.12 AND 366.134; -- Earthbreaker Haromm, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2745.95 WHERE `entry` = 471859 AND `HealthModifier` BETWEEN 1098.36 AND 1098.4; -- Earthbreaker Haromm, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1373 WHERE `entry` = 571859 AND `HealthModifier` BETWEEN 686.488 AND 686.516; -- Earthbreaker Haromm, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4119.02 WHERE `entry` = 671859 AND `HealthModifier` BETWEEN 2059.46 AND 2059.55; -- Earthbreaker Haromm, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 915.32 WHERE `entry` = 71858 AND `HealthModifier` BETWEEN 366.12 AND 366.134; -- Wavebinder Kardris, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2745.95 WHERE `entry` = 471858 AND `HealthModifier` BETWEEN 1098.36 AND 1098.4; -- Wavebinder Kardris, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1373 WHERE `entry` = 571858 AND `HealthModifier` BETWEEN 686.488 AND 686.516; -- Wavebinder Kardris, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4119.02 WHERE `entry` = 671858 AND `HealthModifier` BETWEEN 2059.46 AND 2059.55; -- Wavebinder Kardris, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 660.21 WHERE `entry` = 71515 AND `HealthModifier` BETWEEN 293.422 AND 293.433; -- General Nazgrim, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1848.55 WHERE `entry` = 471515 AND `HealthModifier` BETWEEN 821.562 AND 821.595; -- General Nazgrim, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 880.36 WHERE `entry` = 571515 AND `HealthModifier` BETWEEN 440.173 AND 440.19; -- General Nazgrim, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2640.76 WHERE `entry` = 671515 AND `HealthModifier` BETWEEN 1320.36 AND 1320.41; -- General Nazgrim, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 554.58 WHERE `entry` = 71454 AND `HealthModifier` BETWEEN 316.895 AND 316.908; -- Malkorok, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1425.92 WHERE `entry` = 471454 AND `HealthModifier` BETWEEN 950.594 AND 950.632; -- Malkorok, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 708.46 WHERE `entry` = 571454 AND `HealthModifier` BETWEEN 566.755 AND 566.778; -- Malkorok, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1985.71 WHERE `entry` = 671454 AND `HealthModifier` BETWEEN 1588.53 AND 1588.6; -- Malkorok, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 935.3 WHERE `entry` = 71529 AND `HealthModifier` BETWEEN 374.113 AND 374.128; -- Thok the Bloodthirsty, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2523.98 WHERE `entry` = 471529 AND `HealthModifier` BETWEEN 1121.75 AND 1121.8; -- Thok the Bloodthirsty, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1237.77 WHERE `entry` = 571529 AND `HealthModifier` BETWEEN 550.111 AND 550.133; -- Thok the Bloodthirsty, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3630.82 WHERE `entry` = 671529 AND `HealthModifier` BETWEEN 1613.67 AND 1613.74; -- Thok the Bloodthirsty, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 625.69 WHERE `entry` = 71504 AND `HealthModifier` BETWEEN 250.272 AND 250.282; -- Siegecrafter Blackfuse, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 2124.32 WHERE `entry` = 471504 AND `HealthModifier` BETWEEN 849.712 AND 849.746; -- Siegecrafter Blackfuse, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 1054.62 WHERE `entry` = 571504 AND `HealthModifier` BETWEEN 421.838 AND 421.854; -- Siegecrafter Blackfuse, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3358.06 WHERE `entry` = 671504 AND `HealthModifier` BETWEEN 1492.45 AND 1492.5; -- Siegecrafter Blackfuse, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 128.37 WHERE `entry` = 71161 AND `HealthModifier` BETWEEN 51.3478 AND 51.3518; -- Kil'ruk the Wind-Reaver, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 365.94 WHERE `entry` = 471161 AND `HealthModifier` BETWEEN 146.374 AND 146.38; -- Kil'ruk the Wind-Reaver, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 180.4 WHERE `entry` = 571161 AND `HealthModifier` BETWEEN 120.261 AND 120.266; -- Kil'ruk the Wind-Reaver, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 506.12 WHERE `entry` = 671161 AND `HealthModifier` BETWEEN 337.405 AND 337.419; -- Kil'ruk the Wind-Reaver, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 128.37 WHERE `entry` = 71152 AND `HealthModifier` BETWEEN 51.3478 AND 51.3518; -- Skeer the Bloodseeker, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 365.94 WHERE `entry` = 471152 AND `HealthModifier` BETWEEN 146.374 AND 146.38; -- Skeer the Bloodseeker, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 180.4 WHERE `entry` = 571152 AND `HealthModifier` BETWEEN 120.261 AND 120.266; -- Skeer the Bloodseeker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 506.12 WHERE `entry` = 671152 AND `HealthModifier` BETWEEN 337.405 AND 337.419; -- Skeer the Bloodseeker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 114.62 WHERE `entry` = 71153 AND `HealthModifier` BETWEEN 45.846 AND 45.85; -- Hisek the Swarmkeeper, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 319.56 WHERE `entry` = 471153 AND `HealthModifier` BETWEEN 127.82 AND 127.825; -- Hisek the Swarmkeeper, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 157.69 WHERE `entry` = 571153 AND `HealthModifier` BETWEEN 105.124 AND 105.128; -- Hisek the Swarmkeeper, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 442.92 WHERE `entry` = 671153 AND `HealthModifier` BETWEEN 295.272 AND 295.283; -- Hisek the Swarmkeeper, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 91.7 WHERE `entry` = 71154 AND `HealthModifier` BETWEEN 36.6764 AND 36.6804; -- Ka'roz the Locust, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 256.58 WHERE `entry` = 471154 AND `HealthModifier` BETWEEN 102.63 AND 102.634; -- Ka'roz the Locust, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 126.15 WHERE `entry` = 571154 AND `HealthModifier` BETWEEN 84.0987 AND 84.1027; -- Ka'roz the Locust, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 353.22 WHERE `entry` = 671154 AND `HealthModifier` BETWEEN 235.477 AND 235.487; -- Ka'roz the Locust, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 128.37 WHERE `entry` = 71155 AND `HealthModifier` BETWEEN 51.3478 AND 51.3518; -- Korven the Prime, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 365.94 WHERE `entry` = 471155 AND `HealthModifier` BETWEEN 146.374 AND 146.38; -- Korven the Prime, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 180.4 WHERE `entry` = 571155 AND `HealthModifier` BETWEEN 120.261 AND 120.266; -- Korven the Prime, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 506.12 WHERE `entry` = 671155 AND `HealthModifier` BETWEEN 337.405 AND 337.419; -- Korven the Prime, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 114.62 WHERE `entry` = 71156 AND `HealthModifier` BETWEEN 45.846 AND 45.85; -- Kaz'tik the Manipulator, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 319.56 WHERE `entry` = 471156 AND `HealthModifier` BETWEEN 127.82 AND 127.825; -- Kaz'tik the Manipulator, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 157.69 WHERE `entry` = 571156 AND `HealthModifier` BETWEEN 105.124 AND 105.128; -- Kaz'tik the Manipulator, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 442.92 WHERE `entry` = 671156 AND `HealthModifier` BETWEEN 295.272 AND 295.283; -- Kaz'tik the Manipulator, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 114.62 WHERE `entry` = 71157 AND `HealthModifier` BETWEEN 45.846 AND 45.85; -- Xaril the Poisoned Mind, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 319.56 WHERE `entry` = 471157 AND `HealthModifier` BETWEEN 127.82 AND 127.825; -- Xaril the Poisoned Mind, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 157.69 WHERE `entry` = 571157 AND `HealthModifier` BETWEEN 105.124 AND 105.128; -- Xaril the Poisoned Mind, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 442.92 WHERE `entry` = 671157 AND `HealthModifier` BETWEEN 295.272 AND 295.283; -- Xaril the Poisoned Mind, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 91.7 WHERE `entry` = 71158 AND `HealthModifier` BETWEEN 36.6764 AND 36.6804; -- Rik'kal the Dissector, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 256.58 WHERE `entry` = 471158 AND `HealthModifier` BETWEEN 102.63 AND 102.634; -- Rik'kal the Dissector, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 157.69 WHERE `entry` = 571158 AND `HealthModifier` BETWEEN 105.124 AND 105.128; -- Rik'kal the Dissector, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 442.92 WHERE `entry` = 671158 AND `HealthModifier` BETWEEN 295.272 AND 295.283; -- Rik'kal the Dissector, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 114.62 WHERE `entry` = 71160 AND `HealthModifier` BETWEEN 45.846 AND 45.85; -- Iyyokuk the Lucid, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 319.56 WHERE `entry` = 471160 AND `HealthModifier` BETWEEN 127.82 AND 127.825; -- Iyyokuk the Lucid, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 157.69 WHERE `entry` = 571160 AND `HealthModifier` BETWEEN 105.124 AND 105.128; -- Iyyokuk the Lucid, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 442.92 WHERE `entry` = 671160 AND `HealthModifier` BETWEEN 295.272 AND 295.283; -- Iyyokuk the Lucid, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 362.7 WHERE `entry` = 71865 AND `HealthModifier` BETWEEN 145.079 AND 145.085; -- Garrosh Hellscream, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1016.92 WHERE `entry` = 471865 AND `HealthModifier` BETWEEN 406.759 AND 406.776; -- Garrosh Hellscream, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 540.45 WHERE `entry` = 571865 AND `HealthModifier` BETWEEN 216.176 AND 216.185; -- Garrosh Hellscream, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1522.91 WHERE `entry` = 671865 AND `HealthModifier` BETWEEN 609.151 AND 609.175; -- Garrosh Hellscream, 25 heroic
