-- Way back of 56_raid_boss_health_2.sql: the health of the bosses of Throne of Thunder and Siege of Orgrimmar as before
--
-- Database: acore_world. Active after a restart of the worldserver.

-- Throne of Thunder
UPDATE `creature_template` SET `HealthModifier` = 174.5894 WHERE `entry` = 69465 AND `HealthModifier` BETWEEN 523.76 AND 523.78; -- Jin'rokh the Breaker, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 523.76813 WHERE `entry` = 469465 AND `HealthModifier` BETWEEN 1571.27 AND 1571.33; -- Jin'rokh the Breaker, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 266.7619 WHERE `entry` = 569465 AND `HealthModifier` BETWEEN 733.585 AND 733.615; -- Jin'rokh the Breaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 801.04242 WHERE `entry` = 669465 AND `HealthModifier` BETWEEN 2202.83 AND 2202.91; -- Jin'rokh the Breaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 300.76321 WHERE `entry` = 68476 AND `HealthModifier` BETWEEN 902.272 AND 902.308; -- Horridon, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 990.43152 WHERE `entry` = 468476 AND `HealthModifier` BETWEEN 2971.24 AND 2971.36; -- Horridon, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 550.13623 WHERE `entry` = 568476 AND `HealthModifier` BETWEEN 1512.84 AND 1512.9; -- Horridon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1650.6654 WHERE `entry` = 668476 AND `HealthModifier` BETWEEN 4539.25 AND 4539.43; -- Horridon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 62.976898 WHERE `entry` = 69131 AND `HealthModifier` BETWEEN 188.926 AND 188.934; -- Frost King Malakk, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 188.8466 WHERE `entry` = 469131 AND `HealthModifier` BETWEEN 566.529 AND 566.551; -- Frost King Malakk, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 98.879601 WHERE `entry` = 569131 AND `HealthModifier` BETWEEN 296.634 AND 296.646; -- Frost King Malakk, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 296.55469 WHERE `entry` = 669131 AND `HealthModifier` BETWEEN 889.642 AND 889.678; -- Frost King Malakk, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 62.976898 WHERE `entry` = 69132 AND `HealthModifier` BETWEEN 188.926 AND 188.934; -- High Priestess Mar'li, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 188.8466 WHERE `entry` = 469132 AND `HealthModifier` BETWEEN 566.529 AND 566.551; -- High Priestess Mar'li, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 98.879601 WHERE `entry` = 569132 AND `HealthModifier` BETWEEN 296.634 AND 296.646; -- High Priestess Mar'li, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 296.55469 WHERE `entry` = 669132 AND `HealthModifier` BETWEEN 889.642 AND 889.678; -- High Priestess Mar'li, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 62.976898 WHERE `entry` = 69134 AND `HealthModifier` BETWEEN 188.926 AND 188.934; -- Kazra'jin, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 188.8466 WHERE `entry` = 469134 AND `HealthModifier` BETWEEN 566.529 AND 566.551; -- Kazra'jin, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 98.879601 WHERE `entry` = 569134 AND `HealthModifier` BETWEEN 296.634 AND 296.646; -- Kazra'jin, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 296.55469 WHERE `entry` = 669134 AND `HealthModifier` BETWEEN 889.642 AND 889.678; -- Kazra'jin, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 62.976898 WHERE `entry` = 69078 AND `HealthModifier` BETWEEN 188.926 AND 188.934; -- Sul the Sandcrawler, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 188.8466 WHERE `entry` = 469078 AND `HealthModifier` BETWEEN 566.529 AND 566.551; -- Sul the Sandcrawler, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 98.879601 WHERE `entry` = 569078 AND `HealthModifier` BETWEEN 296.634 AND 296.646; -- Sul the Sandcrawler, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 296.55469 WHERE `entry` = 669078 AND `HealthModifier` BETWEEN 889.642 AND 889.678; -- Sul the Sandcrawler, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 151.377 WHERE `entry` = 67977 AND `HealthModifier` BETWEEN 454.121 AND 454.139; -- Tortos, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 504.5889 WHERE `entry` = 467977 AND `HealthModifier` BETWEEN 1513.74 AND 1513.8; -- Tortos, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 268.2738 WHERE `entry` = 567977 AND `HealthModifier` BETWEEN 737.735 AND 737.765; -- Tortos, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 840.98523 WHERE `entry` = 667977 AND `HealthModifier` BETWEEN 2102.42 AND 2102.5; -- Tortos, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 265.73529 WHERE `entry` = 68065 AND `HealthModifier` BETWEEN 797.194 AND 797.226; -- Megaera, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 797.20581 WHERE `entry` = 468065 AND `HealthModifier` BETWEEN 2391.57 AND 2391.67; -- Megaera, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 345.5842 WHERE `entry` = 568065 AND `HealthModifier` BETWEEN 1036.73 AND 1036.77; -- Megaera, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1036.7894 WHERE `entry` = 668065 AND `HealthModifier` BETWEEN 3110.31 AND 3110.43; -- Megaera, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 31.635201 WHERE `entry` = 70212 AND `HealthModifier` BETWEEN 94.908 AND 94.912; -- Flaming Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 94.989403 WHERE `entry` = 470212 AND `HealthModifier` BETWEEN 284.964 AND 284.976; -- Flaming Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 41.142601 WHERE `entry` = 570212 AND `HealthModifier` BETWEEN 123.428 AND 123.432; -- Flaming Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 123.4277 WHERE `entry` = 670212 AND `HealthModifier` BETWEEN 370.273 AND 370.287; -- Flaming Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 31.635201 WHERE `entry` = 70235 AND `HealthModifier` BETWEEN 94.908 AND 94.912; -- Frozen Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 94.989403 WHERE `entry` = 470235 AND `HealthModifier` BETWEEN 284.964 AND 284.976; -- Frozen Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 41.142601 WHERE `entry` = 570235 AND `HealthModifier` BETWEEN 123.428 AND 123.432; -- Frozen Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 123.4277 WHERE `entry` = 670235 AND `HealthModifier` BETWEEN 370.273 AND 370.287; -- Frozen Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 31.635201 WHERE `entry` = 70247 AND `HealthModifier` BETWEEN 94.908 AND 94.912; -- Venomous Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 94.989403 WHERE `entry` = 470247 AND `HealthModifier` BETWEEN 284.964 AND 284.976; -- Venomous Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 41.142601 WHERE `entry` = 570247 AND `HealthModifier` BETWEEN 123.428 AND 123.432; -- Venomous Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 123.4277 WHERE `entry` = 670247 AND `HealthModifier` BETWEEN 370.273 AND 370.287; -- Venomous Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 33.010601 WHERE `entry` = 70252 AND `HealthModifier` BETWEEN 99.028 AND 99.032; -- Arcane Head, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 99.031799 WHERE `entry` = 470252 AND `HealthModifier` BETWEEN 297.094 AND 297.106; -- Arcane Head, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 41.074299 WHERE `entry` = 570252 AND `HealthModifier` BETWEEN 123.218 AND 123.222; -- Arcane Head, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 123.2227 WHERE `entry` = 670252 AND `HealthModifier` BETWEEN 369.663 AND 369.677; -- Arcane Head, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 205.4726 WHERE `entry` = 69712 AND `HealthModifier` BETWEEN 616.408 AND 616.432; -- Ji-Kun, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 616.39209 WHERE `entry` = 469712 AND `HealthModifier` BETWEEN 1849.14 AND 1849.22; -- Ji-Kun, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 308.19531 WHERE `entry` = 569712 AND `HealthModifier` BETWEEN 924.572 AND 924.608; -- Ji-Kun, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 924.58643 WHERE `entry` = 669712 AND `HealthModifier` BETWEEN 2773.7 AND 2773.82; -- Ji-Kun, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 220.0706 WHERE `entry` = 68036 AND `HealthModifier` BETWEEN 660.197 AND 660.223; -- Durumu the Forgotten, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 660.17151 WHERE `entry` = 468036 AND `HealthModifier` BETWEEN 1980.48 AND 1980.56; -- Durumu the Forgotten, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 329.6658 WHERE `entry` = 568036 AND `HealthModifier` BETWEEN 988.98 AND 989.02; -- Durumu the Forgotten, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 989.83728 WHERE `entry` = 668036 AND `HealthModifier` BETWEEN 2969.45 AND 2969.57; -- Durumu the Forgotten, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 183.3922 WHERE `entry` = 69017 AND `HealthModifier` BETWEEN 458.471 AND 458.489; -- Primordius, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 550.09222 WHERE `entry` = 469017 AND `HealthModifier` BETWEEN 1237.69 AND 1237.73; -- Primordius, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 256.46329 WHERE `entry` = 569017 AND `HealthModifier` BETWEEN 641.147 AND 641.173; -- Primordius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 770.14807 WHERE `entry` = 669017 AND `HealthModifier` BETWEEN 1925.33 AND 1925.41; -- Primordius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 68.119598 WHERE `entry` = 69427 AND `HealthModifier` BETWEEN 204.356 AND 204.364; -- Dark Animus, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 227.0652 WHERE `entry` = 469427 AND `HealthModifier` BETWEEN 681.186 AND 681.214; -- Dark Animus, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 242.2028 WHERE `entry` = 569427 AND `HealthModifier` BETWEEN 726.595 AND 726.625; -- Dark Animus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 756.87793 WHERE `entry` = 669427 AND `HealthModifier` BETWEEN 2270.58 AND 2270.68; -- Dark Animus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 100.8657 WHERE `entry` = 68078 AND `HealthModifier` BETWEEN 302.594 AND 302.606; -- Iron Qon, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 302.69211 WHERE `entry` = 468078 AND `HealthModifier` BETWEEN 908.062 AND 908.098; -- Iron Qon, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 130.98241 WHERE `entry` = 568078 AND `HealthModifier` BETWEEN 392.942 AND 392.958; -- Iron Qon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 392.94711 WHERE `entry` = 668078 AND `HealthModifier` BETWEEN 1178.82 AND 1178.86; -- Iron Qon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 91.696098 WHERE `entry` = 68079 AND `HealthModifier` BETWEEN 275.084 AND 275.096; -- Ro'shak, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 275.17371 WHERE `entry` = 468079 AND `HealthModifier` BETWEEN 825.503 AND 825.537; -- Ro'shak, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 137.5871 WHERE `entry` = 568079 AND `HealthModifier` BETWEEN 412.752 AND 412.768; -- Ro'shak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 412.7608 WHERE `entry` = 668079 AND `HealthModifier` BETWEEN 1238.26 AND 1238.3; -- Ro'shak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 84.360397 WHERE `entry` = 68080 AND `HealthModifier` BETWEEN 253.075 AND 253.085; -- Quet'zal, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 253.1098 WHERE `entry` = 468080 AND `HealthModifier` BETWEEN 759.315 AND 759.345; -- Quet'zal, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 111.8813 WHERE `entry` = 568080 AND `HealthModifier` BETWEEN 335.633 AND 335.647; -- Quet'zal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 335.64581 WHERE `entry` = 668080 AND `HealthModifier` BETWEEN 1006.92 AND 1006.96; -- Quet'zal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 67.488297 WHERE `entry` = 68081 AND `HealthModifier` BETWEEN 202.456 AND 202.464; -- Dam'ren, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 202.58859 WHERE `entry` = 468081 AND `HealthModifier` BETWEEN 607.758 AND 607.782; -- Dam'ren, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 91.017197 WHERE `entry` = 568081 AND `HealthModifier` BETWEEN 273.045 AND 273.055; -- Dam'ren, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 273.422 WHERE `entry` = 668081 AND `HealthModifier` BETWEEN 820.254 AND 820.286; -- Dam'ren, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 288.32501 WHERE `entry` = 68905 AND `HealthModifier` BETWEEN 576.638 AND 576.662; -- Lu'lin, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 691.89313 WHERE `entry` = 468905 AND `HealthModifier` BETWEEN 1556.73 AND 1556.79; -- Lu'lin, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 329.47311 WHERE `entry` = 568905 AND `HealthModifier` BETWEEN 741.295 AND 741.325; -- Lu'lin, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 840.15619 WHERE `entry` = 668905 AND `HealthModifier` BETWEEN 2310.38 AND 2310.48; -- Lu'lin, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 288.32501 WHERE `entry` = 68904 AND `HealthModifier` BETWEEN 576.638 AND 576.662; -- Suen, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 691.89313 WHERE `entry` = 468904 AND `HealthModifier` BETWEEN 1556.73 AND 1556.79; -- Suen, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 329.47311 WHERE `entry` = 568904 AND `HealthModifier` BETWEEN 741.295 AND 741.325; -- Suen, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 840.15619 WHERE `entry` = 668904 AND `HealthModifier` BETWEEN 2310.38 AND 2310.48; -- Suen, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 276.92221 WHERE `entry` = 68397 AND `HealthModifier` BETWEEN 830.753 AND 830.787; -- Lei Shen, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 832.55652 WHERE `entry` = 468397 AND `HealthModifier` BETWEEN 2497.62 AND 2497.72; -- Lei Shen, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 488.16431 WHERE `entry` = 568397 AND `HealthModifier` BETWEEN 1464.46 AND 1464.52; -- Lei Shen, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1469.6316 WHERE `entry` = 668397 AND `HealthModifier` BETWEEN 4408.8 AND 4408.98; -- Lei Shen, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 412.99921 WHERE `entry` = 69473 AND `HealthModifier` BETWEEN 825.983 AND 826.017; -- Ra-den, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1238.9976 WHERE `entry` = 469473 AND `HealthModifier` BETWEEN 2477.95 AND 2478.05; -- Ra-den, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 412.99921 WHERE `entry` = 569473 AND `HealthModifier` BETWEEN 825.983 AND 826.017; -- Ra-den, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1238.9976 WHERE `entry` = 669473 AND `HealthModifier` BETWEEN 2477.95 AND 2478.05; -- Ra-den, 25 heroic

-- Siege of Orgrimmar
UPDATE `creature_template` SET `HealthModifier` = 52.083401 WHERE `entry` = 71543 AND `HealthModifier` BETWEEN 130.207 AND 130.213; -- Immerseus, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 183.0878 WHERE `entry` = 471543 AND `HealthModifier` BETWEEN 457.711 AND 457.729; -- Immerseus, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 77.071701 WHERE `entry` = 571543 AND `HealthModifier` BETWEEN 192.676 AND 192.684; -- Immerseus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 225.3299 WHERE `entry` = 671543 AND `HealthModifier` BETWEEN 563.319 AND 563.341; -- Immerseus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 96.162399 WHERE `entry` = 71475 AND `HealthModifier` BETWEEN 240.405 AND 240.415; -- Rook Stonetoe, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 269.22079 WHERE `entry` = 471475 AND `HealthModifier` BETWEEN 673.037 AND 673.063; -- Rook Stonetoe, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 210.2632 WHERE `entry` = 571475 AND `HealthModifier` BETWEEN 420.522 AND 420.538; -- Rook Stonetoe, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 589.82959 WHERE `entry` = 671475 AND `HealthModifier` BETWEEN 1179.64 AND 1179.68; -- Rook Stonetoe, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 95.367599 WHERE `entry` = 71479 AND `HealthModifier` BETWEEN 238.415 AND 238.425; -- He Softfoot, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 266.59171 WHERE `entry` = 471479 AND `HealthModifier` BETWEEN 666.467 AND 666.493; -- He Softfoot, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 208.5639 WHERE `entry` = 571479 AND `HealthModifier` BETWEEN 417.122 AND 417.138; -- He Softfoot, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 579.1012 WHERE `entry` = 671479 AND `HealthModifier` BETWEEN 1158.18 AND 1158.22; -- He Softfoot, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 94.414001 WHERE `entry` = 71480 AND `HealthModifier` BETWEEN 236.025 AND 236.035; -- Sun Tenderheart, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 292.36639 WHERE `entry` = 471480 AND `HealthModifier` BETWEEN 730.895 AND 730.925; -- Sun Tenderheart, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 206.0694 WHERE `entry` = 571480 AND `HealthModifier` BETWEEN 412.132 AND 412.148; -- Sun Tenderheart, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 584.98438 WHERE `entry` = 671480 AND `HealthModifier` BETWEEN 1169.95 AND 1169.99; -- Sun Tenderheart, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 337.44159 WHERE `entry` = 72276 AND `HealthModifier` BETWEEN 590.508 AND 590.532; -- Amalgam of Corruption, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 938.6452 WHERE `entry` = 472276 AND `HealthModifier` BETWEEN 1642.6 AND 1642.66; -- Amalgam of Corruption, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 590.55219 WHERE `entry` = 572276 AND `HealthModifier` BETWEEN 885.812 AND 885.848; -- Amalgam of Corruption, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1597.9071 WHERE `entry` = 672276 AND `HealthModifier` BETWEEN 2396.81 AND 2396.91; -- Amalgam of Corruption, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 357.98151 WHERE `entry` = 71734 AND `HealthModifier` BETWEEN 715.946 AND 715.974; -- Sha of Pride, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1108.8588 WHERE `entry` = 471734 AND `HealthModifier` BETWEEN 1940.47 AND 1940.55; -- Sha of Pride, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 555.81403 WHERE `entry` = 571734 AND `HealthModifier` BETWEEN 972.651 AND 972.689; -- Sha of Pride, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1556.1816 WHERE `entry` = 671734 AND `HealthModifier` BETWEEN 2723.27 AND 2723.37; -- Sha of Pride, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.6374 WHERE `entry` = 72249 AND `HealthModifier` BETWEEN 291.584 AND 291.596; -- Galakras, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 349.82791 WHERE `entry` = 472249 AND `HealthModifier` BETWEEN 874.553 AND 874.587; -- Galakras, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 183.3232 WHERE `entry` = 572249 AND `HealthModifier` BETWEEN 458.301 AND 458.319; -- Galakras, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 550.13989 WHERE `entry` = 672249 AND `HealthModifier` BETWEEN 1375.32 AND 1375.38; -- Galakras, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 379.6218 WHERE `entry` = 71466 AND `HealthModifier` BETWEEN 949.031 AND 949.069; -- Iron Juggernaut, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1138.8655 WHERE `entry` = 471466 AND `HealthModifier` BETWEEN 2562.41 AND 2562.51; -- Iron Juggernaut, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 498.1152 WHERE `entry` = 571466 AND `HealthModifier` BETWEEN 1245.27 AND 1245.31; -- Iron Juggernaut, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1503.8525 WHERE `entry` = 671466 AND `HealthModifier` BETWEEN 3759.54 AND 3759.7; -- Iron Juggernaut, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 366.12701 WHERE `entry` = 71859 AND `HealthModifier` BETWEEN 915.302 AND 915.338; -- Earthbreaker Haromm, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1098.381 WHERE `entry` = 471859 AND `HealthModifier` BETWEEN 2745.9 AND 2746; -- Earthbreaker Haromm, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 686.50189 WHERE `entry` = 571859 AND `HealthModifier` BETWEEN 1372.97 AND 1373.03; -- Earthbreaker Haromm, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2059.5056 WHERE `entry` = 671859 AND `HealthModifier` BETWEEN 4118.94 AND 4119.1; -- Earthbreaker Haromm, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 366.12701 WHERE `entry` = 71858 AND `HealthModifier` BETWEEN 915.302 AND 915.338; -- Wavebinder Kardris, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1098.381 WHERE `entry` = 471858 AND `HealthModifier` BETWEEN 2745.9 AND 2746; -- Wavebinder Kardris, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 686.50189 WHERE `entry` = 571858 AND `HealthModifier` BETWEEN 1372.97 AND 1373.03; -- Wavebinder Kardris, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2059.5056 WHERE `entry` = 671858 AND `HealthModifier` BETWEEN 4118.94 AND 4119.1; -- Wavebinder Kardris, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 293.42749 WHERE `entry` = 71515 AND `HealthModifier` BETWEEN 660.197 AND 660.223; -- General Nazgrim, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 821.57861 WHERE `entry` = 471515 AND `HealthModifier` BETWEEN 1848.51 AND 1848.59; -- General Nazgrim, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 440.18161 WHERE `entry` = 571515 AND `HealthModifier` BETWEEN 880.342 AND 880.378; -- General Nazgrim, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1320.3834 WHERE `entry` = 671515 AND `HealthModifier` BETWEEN 2640.71 AND 2640.81; -- General Nazgrim, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 316.9017 WHERE `entry` = 71454 AND `HealthModifier` BETWEEN 554.569 AND 554.591; -- Malkorok, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 950.6134 WHERE `entry` = 471454 AND `HealthModifier` BETWEEN 1425.89 AND 1425.95; -- Malkorok, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 566.76617 WHERE `entry` = 571454 AND `HealthModifier` BETWEEN 708.446 AND 708.474; -- Malkorok, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1588.5651 WHERE `entry` = 671454 AND `HealthModifier` BETWEEN 1985.67 AND 1985.75; -- Malkorok, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 374.12009 WHERE `entry` = 71529 AND `HealthModifier` BETWEEN 935.281 AND 935.319; -- Thok the Bloodthirsty, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 1121.7733 WHERE `entry` = 471529 AND `HealthModifier` BETWEEN 2523.93 AND 2524.03; -- Thok the Bloodthirsty, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 550.12152 WHERE `entry` = 571529 AND `HealthModifier` BETWEEN 1237.75 AND 1237.79; -- Thok the Bloodthirsty, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1613.7045 WHERE `entry` = 671529 AND `HealthModifier` BETWEEN 3630.75 AND 3630.89; -- Thok the Bloodthirsty, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 250.27679 WHERE `entry` = 71504 AND `HealthModifier` BETWEEN 625.677 AND 625.703; -- Siegecrafter Blackfuse, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 849.72931 WHERE `entry` = 471504 AND `HealthModifier` BETWEEN 2124.28 AND 2124.36; -- Siegecrafter Blackfuse, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 421.84601 WHERE `entry` = 571504 AND `HealthModifier` BETWEEN 1054.6 AND 1054.64; -- Siegecrafter Blackfuse, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1492.4749 WHERE `entry` = 671504 AND `HealthModifier` BETWEEN 3357.99 AND 3358.13; -- Siegecrafter Blackfuse, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 51.3498 WHERE `entry` = 71161 AND `HealthModifier` BETWEEN 128.367 AND 128.373; -- Kil'ruk the Wind-Reaver, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 146.377 WHERE `entry` = 471161 AND `HealthModifier` BETWEEN 365.933 AND 365.947; -- Kil'ruk the Wind-Reaver, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 120.2638 WHERE `entry` = 571161 AND `HealthModifier` BETWEEN 180.396 AND 180.404; -- Kil'ruk the Wind-Reaver, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 337.4119 WHERE `entry` = 671161 AND `HealthModifier` BETWEEN 506.11 AND 506.13; -- Kil'ruk the Wind-Reaver, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 51.3498 WHERE `entry` = 71152 AND `HealthModifier` BETWEEN 128.367 AND 128.373; -- Skeer the Bloodseeker, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 146.377 WHERE `entry` = 471152 AND `HealthModifier` BETWEEN 365.933 AND 365.947; -- Skeer the Bloodseeker, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 120.2638 WHERE `entry` = 571152 AND `HealthModifier` BETWEEN 180.396 AND 180.404; -- Skeer the Bloodseeker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 337.4119 WHERE `entry` = 671152 AND `HealthModifier` BETWEEN 506.11 AND 506.13; -- Skeer the Bloodseeker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 45.848 WHERE `entry` = 71153 AND `HealthModifier` BETWEEN 114.618 AND 114.622; -- Hisek the Swarmkeeper, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 127.8229 WHERE `entry` = 471153 AND `HealthModifier` BETWEEN 319.554 AND 319.566; -- Hisek the Swarmkeeper, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 105.1259 WHERE `entry` = 571153 AND `HealthModifier` BETWEEN 157.687 AND 157.693; -- Hisek the Swarmkeeper, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 295.27759 WHERE `entry` = 671153 AND `HealthModifier` BETWEEN 442.911 AND 442.929; -- Hisek the Swarmkeeper, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 36.678398 WHERE `entry` = 71154 AND `HealthModifier` BETWEEN 91.698 AND 91.702; -- Ka'roz the Locust, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 102.6321 WHERE `entry` = 471154 AND `HealthModifier` BETWEEN 256.575 AND 256.585; -- Ka'roz the Locust, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 84.1007 WHERE `entry` = 571154 AND `HealthModifier` BETWEEN 126.147 AND 126.153; -- Ka'roz the Locust, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 235.4818 WHERE `entry` = 671154 AND `HealthModifier` BETWEEN 353.213 AND 353.227; -- Ka'roz the Locust, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 51.3498 WHERE `entry` = 71155 AND `HealthModifier` BETWEEN 128.367 AND 128.373; -- Korven the Prime, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 146.377 WHERE `entry` = 471155 AND `HealthModifier` BETWEEN 365.933 AND 365.947; -- Korven the Prime, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 120.2638 WHERE `entry` = 571155 AND `HealthModifier` BETWEEN 180.396 AND 180.404; -- Korven the Prime, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 337.4119 WHERE `entry` = 671155 AND `HealthModifier` BETWEEN 506.11 AND 506.13; -- Korven the Prime, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 45.848 WHERE `entry` = 71156 AND `HealthModifier` BETWEEN 114.618 AND 114.622; -- Kaz'tik the Manipulator, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 127.8229 WHERE `entry` = 471156 AND `HealthModifier` BETWEEN 319.554 AND 319.566; -- Kaz'tik the Manipulator, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 105.1259 WHERE `entry` = 571156 AND `HealthModifier` BETWEEN 157.687 AND 157.693; -- Kaz'tik the Manipulator, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 295.27759 WHERE `entry` = 671156 AND `HealthModifier` BETWEEN 442.911 AND 442.929; -- Kaz'tik the Manipulator, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 45.848 WHERE `entry` = 71157 AND `HealthModifier` BETWEEN 114.618 AND 114.622; -- Xaril the Poisoned Mind, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 127.8229 WHERE `entry` = 471157 AND `HealthModifier` BETWEEN 319.554 AND 319.566; -- Xaril the Poisoned Mind, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 105.1259 WHERE `entry` = 571157 AND `HealthModifier` BETWEEN 157.687 AND 157.693; -- Xaril the Poisoned Mind, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 295.27759 WHERE `entry` = 671157 AND `HealthModifier` BETWEEN 442.911 AND 442.929; -- Xaril the Poisoned Mind, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 36.678398 WHERE `entry` = 71158 AND `HealthModifier` BETWEEN 91.698 AND 91.702; -- Rik'kal the Dissector, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 102.6321 WHERE `entry` = 471158 AND `HealthModifier` BETWEEN 256.575 AND 256.585; -- Rik'kal the Dissector, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 105.1259 WHERE `entry` = 571158 AND `HealthModifier` BETWEEN 157.687 AND 157.693; -- Rik'kal the Dissector, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 295.27759 WHERE `entry` = 671158 AND `HealthModifier` BETWEEN 442.911 AND 442.929; -- Rik'kal the Dissector, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 45.848 WHERE `entry` = 71160 AND `HealthModifier` BETWEEN 114.618 AND 114.622; -- Iyyokuk the Lucid, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 127.8229 WHERE `entry` = 471160 AND `HealthModifier` BETWEEN 319.554 AND 319.566; -- Iyyokuk the Lucid, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 105.1259 WHERE `entry` = 571160 AND `HealthModifier` BETWEEN 157.687 AND 157.693; -- Iyyokuk the Lucid, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 295.27759 WHERE `entry` = 671160 AND `HealthModifier` BETWEEN 442.911 AND 442.929; -- Iyyokuk the Lucid, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 145.0816 WHERE `entry` = 71865 AND `HealthModifier` BETWEEN 362.693 AND 362.707; -- Garrosh Hellscream, 10 normal
UPDATE `creature_template` SET `HealthModifier` = 406.76749 WHERE `entry` = 471865 AND `HealthModifier` BETWEEN 1016.9 AND 1016.94; -- Garrosh Hellscream, 25 normal
UPDATE `creature_template` SET `HealthModifier` = 216.1805 WHERE `entry` = 571865 AND `HealthModifier` BETWEEN 540.439 AND 540.461; -- Garrosh Hellscream, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 609.16278 WHERE `entry` = 671865 AND `HealthModifier` BETWEEN 1522.88 AND 1522.94; -- Garrosh Hellscream, 25 heroic
