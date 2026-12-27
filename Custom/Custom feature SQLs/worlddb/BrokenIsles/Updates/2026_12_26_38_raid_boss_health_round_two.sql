-- Longer raid boss fights, second round: more health for the bosses that still died too fast on 12-26; all four modes of a boss alike
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Blackwing Descent
UPDATE `creature_template` SET `HealthModifier` = 381.7908 WHERE `entry` = 42166 AND `HealthModifier` BETWEEN 176.755005 - 0.01 AND 176.755005 + 0.01; -- Arcanotron, 10
UPDATE `creature_template` SET `HealthModifier` = 1175.9159 WHERE `entry` = 49056 AND `HealthModifier` BETWEEN 544.405518 - 0.01 AND 544.405518 + 0.01; -- Arcanotron, 25
UPDATE `creature_template` SET `HealthModifier` = 549.7788 WHERE `entry` = 49057 AND `HealthModifier` BETWEEN 254.527206 - 0.01 AND 254.527206 + 0.01; -- Arcanotron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1683.698 WHERE `entry` = 49058 AND `HealthModifier` BETWEEN 779.489807 - 0.01 AND 779.489807 + 0.01; -- Arcanotron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 381.7908 WHERE `entry` = 42179 AND `HealthModifier` BETWEEN 176.755005 - 0.01 AND 176.755005 + 0.01; -- Electron, 10
UPDATE `creature_template` SET `HealthModifier` = 1175.9159 WHERE `entry` = 49047 AND `HealthModifier` BETWEEN 544.405518 - 0.01 AND 544.405518 + 0.01; -- Electron, 25
UPDATE `creature_template` SET `HealthModifier` = 549.7788 WHERE `entry` = 49048 AND `HealthModifier` BETWEEN 254.527206 - 0.01 AND 254.527206 + 0.01; -- Electron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1683.698 WHERE `entry` = 49049 AND `HealthModifier` BETWEEN 779.489807 - 0.01 AND 779.489807 + 0.01; -- Electron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 381.7908 WHERE `entry` = 42178 AND `HealthModifier` BETWEEN 176.755005 - 0.01 AND 176.755005 + 0.01; -- Magmatron, 10
UPDATE `creature_template` SET `HealthModifier` = 1175.9159 WHERE `entry` = 49053 AND `HealthModifier` BETWEEN 544.405518 - 0.01 AND 544.405518 + 0.01; -- Magmatron, 25
UPDATE `creature_template` SET `HealthModifier` = 549.7788 WHERE `entry` = 49054 AND `HealthModifier` BETWEEN 254.527206 - 0.01 AND 254.527206 + 0.01; -- Magmatron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1683.698 WHERE `entry` = 49055 AND `HealthModifier` BETWEEN 779.489807 - 0.01 AND 779.489807 + 0.01; -- Magmatron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 381.7908 WHERE `entry` = 42180 AND `HealthModifier` BETWEEN 176.755005 - 0.01 AND 176.755005 + 0.01; -- Toxitron, 10
UPDATE `creature_template` SET `HealthModifier` = 1175.9159 WHERE `entry` = 49050 AND `HealthModifier` BETWEEN 544.405518 - 0.01 AND 544.405518 + 0.01; -- Toxitron, 25
UPDATE `creature_template` SET `HealthModifier` = 549.7788 WHERE `entry` = 49051 AND `HealthModifier` BETWEEN 254.527206 - 0.01 AND 254.527206 + 0.01; -- Toxitron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1683.698 WHERE `entry` = 49052 AND `HealthModifier` BETWEEN 779.489807 - 0.01 AND 779.489807 + 0.01; -- Toxitron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 377.4194 WHERE `entry` = 41378 AND `HealthModifier` BETWEEN 309.360199 - 0.01 AND 309.360199 + 0.01; -- Maloriak, 10
UPDATE `creature_template` SET `HealthModifier` = 1312.7624 WHERE `entry` = 49974 AND `HealthModifier` BETWEEN 1076.03479 - 0.01 AND 1076.03479 + 0.01; -- Maloriak, 25
UPDATE `creature_template` SET `HealthModifier` = 661.6326 WHERE `entry` = 49980 AND `HealthModifier` BETWEEN 542.321777 - 0.01 AND 542.321777 + 0.01; -- Maloriak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2315.7135 WHERE `entry` = 49986 AND `HealthModifier` BETWEEN 1898.12585 - 0.01 AND 1898.12585 + 0.01; -- Maloriak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 397.7492 WHERE `entry` = 43296 AND `HealthModifier` BETWEEN 326.023895 - 0.01 AND 326.023895 + 0.01; -- Chimaeron, 10
UPDATE `creature_template` SET `HealthModifier` = 1392.9474 WHERE `entry` = 47774 AND `HealthModifier` BETWEEN 1141.76013 - 0.01 AND 1141.76013 + 0.01; -- Chimaeron, 25
UPDATE `creature_template` SET `HealthModifier` = 696.4735 WHERE `entry` = 47775 AND `HealthModifier` BETWEEN 570.879883 - 0.01 AND 570.879883 + 0.01; -- Chimaeron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2436.007 WHERE `entry` = 47776 AND `HealthModifier` BETWEEN 1996.72705 - 0.01 AND 1996.72705 + 0.01; -- Chimaeron, 25 heroic

-- Throne of the Four Winds
UPDATE `creature_template` SET `HealthModifier` = 66.7792 WHERE `entry` = 45870 AND `HealthModifier` BETWEEN 45.7392006 - 0.01 AND 45.7392006 + 0.01; -- Anshal, 10
UPDATE `creature_template` SET `HealthModifier` = 227.0496 WHERE `entry` = 50103 AND `HealthModifier` BETWEEN 155.513397 - 0.01 AND 155.513397 + 0.01; -- Anshal, 25
UPDATE `creature_template` SET `HealthModifier` = 106.8469 WHERE `entry` = 50113 AND `HealthModifier` BETWEEN 73.1828003 - 0.01 AND 73.1828003 + 0.01; -- Anshal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 363.2794 WHERE `entry` = 50123 AND `HealthModifier` BETWEEN 248.821503 - 0.01 AND 248.821503 + 0.01; -- Anshal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 113.5248 WHERE `entry` = 45871 AND `HealthModifier` BETWEEN 77.7566986 - 0.01 AND 77.7566986 + 0.01; -- Nezir, 10
UPDATE `creature_template` SET `HealthModifier` = 400.6757 WHERE `entry` = 50098 AND `HealthModifier` BETWEEN 274.435394 - 0.01 AND 274.435394 + 0.01; -- Nezir, 25
UPDATE `creature_template` SET `HealthModifier` = 180.3042 WHERE `entry` = 50108 AND `HealthModifier` BETWEEN 123.496002 - 0.01 AND 123.496002 + 0.01; -- Nezir, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 641.0812 WHERE `entry` = 50118 AND `HealthModifier` BETWEEN 439.09671 - 0.01 AND 439.09671 + 0.01; -- Nezir, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 66.7792 WHERE `entry` = 45872 AND `HealthModifier` BETWEEN 45.7392006 - 0.01 AND 45.7392006 + 0.01; -- Rohash, 10
UPDATE `creature_template` SET `HealthModifier` = 227.0496 WHERE `entry` = 50095 AND `HealthModifier` BETWEEN 155.513397 - 0.01 AND 155.513397 + 0.01; -- Rohash, 25
UPDATE `creature_template` SET `HealthModifier` = 106.8469 WHERE `entry` = 50105 AND `HealthModifier` BETWEEN 73.1828003 - 0.01 AND 73.1828003 + 0.01; -- Rohash, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 363.2794 WHERE `entry` = 50115 AND `HealthModifier` BETWEEN 248.821503 - 0.01 AND 248.821503 + 0.01; -- Rohash, 25 heroic

-- Emerald Nightmare
UPDATE `creature_template` SET `HealthModifier` = 1375.5833 WHERE `entry` = 104636 AND `HealthModifier` BETWEEN 1146.31946 - 0.01 AND 1146.31946 + 0.01; -- Cenarius, 10
UPDATE `creature_template` SET `HealthModifier` = 3810.3656 WHERE `entry` = 1504636 AND `HealthModifier` BETWEEN 3175.30469 - 0.01 AND 3175.30469 + 0.01; -- Cenarius, 25
UPDATE `creature_template` SET `HealthModifier` = 1719.4789 WHERE `entry` = 1604636 AND `HealthModifier` BETWEEN 1432.89905 - 0.01 AND 1432.89905 + 0.01; -- Cenarius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4762.957 WHERE `entry` = 1704636 AND `HealthModifier` BETWEEN 3969.13086 - 0.01 AND 3969.13086 + 0.01; -- Cenarius, 25 heroic

-- The Nighthold
UPDATE `creature_template` SET `HealthModifier` = 1191.7295 WHERE `entry` = 104288 AND `HealthModifier` BETWEEN 1027.35303 - 0.01 AND 1027.35303 + 0.01; -- Trilliax, 10
UPDATE `creature_template` SET `HealthModifier` = 3301.0907 WHERE `entry` = 1504288 AND `HealthModifier` BETWEEN 2845.76782 - 0.01 AND 2845.76782 + 0.01; -- Trilliax, 25
UPDATE `creature_template` SET `HealthModifier` = 1489.6617 WHERE `entry` = 1604288 AND `HealthModifier` BETWEEN 1284.19116 - 0.01 AND 1284.19116 + 0.01; -- Trilliax, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4126.3633 WHERE `entry` = 1704288 AND `HealthModifier` BETWEEN 3557.20972 - 0.01 AND 3557.20972 + 0.01; -- Trilliax, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1021.9651 WHERE `entry` = 104154 AND `HealthModifier` BETWEEN 792.221008 - 0.01 AND 792.221008 + 0.01; -- Gul'dan, 10
UPDATE `creature_template` SET `HealthModifier` = 2830.8436 WHERE `entry` = 1504154 AND `HealthModifier` BETWEEN 2194.45239 - 0.01 AND 2194.45239 + 0.01; -- Gul'dan, 25
UPDATE `creature_template` SET `HealthModifier` = 1277.4563 WHERE `entry` = 1604154 AND `HealthModifier` BETWEEN 990.276184 - 0.01 AND 990.276184 + 0.01; -- Gul'dan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3538.5541 WHERE `entry` = 1704154 AND `HealthModifier` BETWEEN 2743.06519 - 0.01 AND 2743.06519 + 0.01; -- Gul'dan, 25 heroic

-- Trial of Valor
UPDATE `creature_template` SET `HealthModifier` = 1123.4339 WHERE `entry` = 114537 AND `HealthModifier` BETWEEN 952.062622 - 0.01 AND 952.062622 + 0.01; -- Helya, 10
UPDATE `creature_template` SET `HealthModifier` = 3111.9115 WHERE `entry` = 1514537 AND `HealthModifier` BETWEEN 2637.21313 - 0.01 AND 2637.21313 + 0.01; -- Helya, 25
UPDATE `creature_template` SET `HealthModifier` = 1404.2923 WHERE `entry` = 1614537 AND `HealthModifier` BETWEEN 1190.07825 - 0.01 AND 1190.07825 + 0.01; -- Helya, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3889.8893 WHERE `entry` = 1714537 AND `HealthModifier` BETWEEN 3296.51636 - 0.01 AND 3296.51636 + 0.01; -- Helya, 25 heroic

-- Tomb of Sargeras
UPDATE `creature_template` SET `HealthModifier` = 1238.9307 WHERE `entry` = 118460 AND `HealthModifier` BETWEEN 999.137695 - 0.01 AND 999.137695 + 0.01; -- Engine of Souls, 10
UPDATE `creature_template` SET `HealthModifier` = 3431.838 WHERE `entry` = 1518460 AND `HealthModifier` BETWEEN 2767.61133 - 0.01 AND 2767.61133 + 0.01; -- Engine of Souls, 25
UPDATE `creature_template` SET `HealthModifier` = 1548.6636 WHERE `entry` = 1618460 AND `HealthModifier` BETWEEN 1248.92224 - 0.01 AND 1248.92224 + 0.01; -- Engine of Souls, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4289.7979 WHERE `entry` = 1718460 AND `HealthModifier` BETWEEN 3459.5144 - 0.01 AND 3459.5144 + 0.01; -- Engine of Souls, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1238.9307 WHERE `entry` = 118462 AND `HealthModifier` BETWEEN 999.137695 - 0.01 AND 999.137695 + 0.01; -- Soul Queen Dejahna, 10
UPDATE `creature_template` SET `HealthModifier` = 3431.838 WHERE `entry` = 1518462 AND `HealthModifier` BETWEEN 2767.61133 - 0.01 AND 2767.61133 + 0.01; -- Soul Queen Dejahna, 25
UPDATE `creature_template` SET `HealthModifier` = 1548.6636 WHERE `entry` = 1618462 AND `HealthModifier` BETWEEN 1248.92224 - 0.01 AND 1248.92224 + 0.01; -- Soul Queen Dejahna, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4289.7979 WHERE `entry` = 1718462 AND `HealthModifier` BETWEEN 3459.5144 - 0.01 AND 3459.5144 + 0.01; -- Soul Queen Dejahna, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1238.9307 WHERE `entry` = 119072 AND `HealthModifier` BETWEEN 999.137695 - 0.01 AND 999.137695 + 0.01; -- The Desolate Host, 10
UPDATE `creature_template` SET `HealthModifier` = 3431.838 WHERE `entry` = 1519072 AND `HealthModifier` BETWEEN 2767.61133 - 0.01 AND 2767.61133 + 0.01; -- The Desolate Host, 25
UPDATE `creature_template` SET `HealthModifier` = 1548.6636 WHERE `entry` = 1619072 AND `HealthModifier` BETWEEN 1248.92224 - 0.01 AND 1248.92224 + 0.01; -- The Desolate Host, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4289.7979 WHERE `entry` = 1719072 AND `HealthModifier` BETWEEN 3459.5144 - 0.01 AND 3459.5144 + 0.01; -- The Desolate Host, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1506.9395 WHERE `entry` = 118289 AND `HealthModifier` BETWEEN 1357.60315 - 0.01 AND 1357.60315 + 0.01; -- Maiden of Vigilance, 10
UPDATE `creature_template` SET `HealthModifier` = 4174.2219 WHERE `entry` = 1518289 AND `HealthModifier` BETWEEN 3760.5603 - 0.01 AND 3760.5603 + 0.01; -- Maiden of Vigilance, 25
UPDATE `creature_template` SET `HealthModifier` = 1883.6743 WHERE `entry` = 1618289 AND `HealthModifier` BETWEEN 1697.00391 - 0.01 AND 1697.00391 + 0.01; -- Maiden of Vigilance, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5217.7778 WHERE `entry` = 1718289 AND `HealthModifier` BETWEEN 4700.70068 - 0.01 AND 4700.70068 + 0.01; -- Maiden of Vigilance, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1431.9298 WHERE `entry` = 116939 AND `HealthModifier` BETWEEN 1127.50378 - 0.01 AND 1127.50378 + 0.01; -- Fallen Avatar, 10
UPDATE `creature_template` SET `HealthModifier` = 3966.4456 WHERE `entry` = 1516939 AND `HealthModifier` BETWEEN 3123.18555 - 0.01 AND 3123.18555 + 0.01; -- Fallen Avatar, 25
UPDATE `creature_template` SET `HealthModifier` = 1789.9123 WHERE `entry` = 1616939 AND `HealthModifier` BETWEEN 1409.37976 - 0.01 AND 1409.37976 + 0.01; -- Fallen Avatar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4958.0574 WHERE `entry` = 1716939 AND `HealthModifier` BETWEEN 3903.98218 - 0.01 AND 3903.98218 + 0.01; -- Fallen Avatar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 477.3098 WHERE `entry` = 117264 AND `HealthModifier` BETWEEN 375.834503 - 0.01 AND 375.834503 + 0.01; -- Maiden of Valor, 10
UPDATE `creature_template` SET `HealthModifier` = 1322.1483 WHERE `entry` = 1517264 AND `HealthModifier` BETWEEN 1041.06165 - 0.01 AND 1041.06165 + 0.01; -- Maiden of Valor, 25
UPDATE `creature_template` SET `HealthModifier` = 596.6372 WHERE `entry` = 1617264 AND `HealthModifier` BETWEEN 469.793091 - 0.01 AND 469.793091 + 0.01; -- Maiden of Valor, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1652.6852 WHERE `entry` = 1717264 AND `HealthModifier` BETWEEN 1301.3269 - 0.01 AND 1301.3269 + 0.01; -- Maiden of Valor, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1028.2863 WHERE `entry` = 117269 AND `HealthModifier` BETWEEN 878.877197 - 0.01 AND 878.877197 + 0.01; -- Kil'jaeden, 10
UPDATE `creature_template` SET `HealthModifier` = 2848.3533 WHERE `entry` = 1517269 AND `HealthModifier` BETWEEN 2434.48999 - 0.01 AND 2434.48999 + 0.01; -- Kil'jaeden, 25
UPDATE `creature_template` SET `HealthModifier` = 1285.358 WHERE `entry` = 1617269 AND `HealthModifier` BETWEEN 1098.59656 - 0.01 AND 1098.59656 + 0.01; -- Kil'jaeden, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3560.4417 WHERE `entry` = 1717269 AND `HealthModifier` BETWEEN 3043.11255 - 0.01 AND 3043.11255 + 0.01; -- Kil'jaeden, 25 heroic

-- Antorus
UPDATE `creature_template` SET `HealthModifier` = 750.8385 WHERE `entry` = 122450 AND `HealthModifier` BETWEEN 620.52771 - 0.01 AND 620.52771 + 0.01; -- Garothi Worldbreaker, 10
UPDATE `creature_template` SET `HealthModifier` = 2079.8227 WHERE `entry` = 1522450 AND `HealthModifier` BETWEEN 1718.86169 - 0.01 AND 1718.86169 + 0.01; -- Garothi Worldbreaker, 25
UPDATE `creature_template` SET `HealthModifier` = 938.5481 WHERE `entry` = 1622450 AND `HealthModifier` BETWEEN 775.659607 - 0.01 AND 775.659607 + 0.01; -- Garothi Worldbreaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2599.7783 WHERE `entry` = 1722450 AND `HealthModifier` BETWEEN 2148.57715 - 0.01 AND 2148.57715 + 0.01; -- Garothi Worldbreaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 914.0642 WHERE `entry` = 122104 AND `HealthModifier` BETWEEN 755.424988 - 0.01 AND 755.424988 + 0.01; -- Portal Keeper Hasabel, 10
UPDATE `creature_template` SET `HealthModifier` = 2531.9581 WHERE `entry` = 1522104 AND `HealthModifier` BETWEEN 2092.52734 - 0.01 AND 2092.52734 + 0.01; -- Portal Keeper Hasabel, 25
UPDATE `creature_template` SET `HealthModifier` = 1142.5802 WHERE `entry` = 1622104 AND `HealthModifier` BETWEEN 944.281189 - 0.01 AND 944.281189 + 0.01; -- Portal Keeper Hasabel, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3164.9476 WHERE `entry` = 1722104 AND `HealthModifier` BETWEEN 2615.65918 - 0.01 AND 2615.65918 + 0.01; -- Portal Keeper Hasabel, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1184.2907 WHERE `entry` = 122578 AND `HealthModifier` BETWEEN 955.07312 - 0.01 AND 955.07312 + 0.01; -- Kin'garoth, 10
UPDATE `creature_template` SET `HealthModifier` = 3280.4851 WHERE `entry` = 1522578 AND `HealthModifier` BETWEEN 2645.55249 - 0.01 AND 2645.55249 + 0.01; -- Kin'garoth, 25
UPDATE `creature_template` SET `HealthModifier` = 1480.3631 WHERE `entry` = 1622578 AND `HealthModifier` BETWEEN 1193.84119 - 0.01 AND 1193.84119 + 0.01; -- Kin'garoth, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4100.6064 WHERE `entry` = 1722578 AND `HealthModifier` BETWEEN 3306.94067 - 0.01 AND 3306.94067 + 0.01; -- Kin'garoth, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1699.9565 WHERE `entry` = 122366 AND `HealthModifier` BETWEEN 1559.59314 - 0.01 AND 1559.59314 + 0.01; -- Varimathras, 10
UPDATE `creature_template` SET `HealthModifier` = 4708.8793 WHERE `entry` = 1522366 AND `HealthModifier` BETWEEN 4320.07275 - 0.01 AND 4320.07275 + 0.01; -- Varimathras, 25
UPDATE `creature_template` SET `HealthModifier` = 2124.9453 WHERE `entry` = 1622366 AND `HealthModifier` BETWEEN 1949.49109 - 0.01 AND 1949.49109 + 0.01; -- Varimathras, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5886.099 WHERE `entry` = 1722366 AND `HealthModifier` BETWEEN 5400.09082 - 0.01 AND 5400.09082 + 0.01; -- Varimathras, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1246.4512 WHERE `entry` = 122467 AND `HealthModifier` BETWEEN 1038.70935 - 0.01 AND 1038.70935 + 0.01; -- Asara, Mother of Night, 10
UPDATE `creature_template` SET `HealthModifier` = 3452.6698 WHERE `entry` = 1522467 AND `HealthModifier` BETWEEN 2877.22485 - 0.01 AND 2877.22485 + 0.01; -- Asara, Mother of Night, 25
UPDATE `creature_template` SET `HealthModifier` = 1558.0639 WHERE `entry` = 1622467 AND `HealthModifier` BETWEEN 1298.3866 - 0.01 AND 1298.3866 + 0.01; -- Asara, Mother of Night, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4315.8372 WHERE `entry` = 1722467 AND `HealthModifier` BETWEEN 3596.53101 - 0.01 AND 3596.53101 + 0.01; -- Asara, Mother of Night, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1246.4512 WHERE `entry` = 122468 AND `HealthModifier` BETWEEN 1038.70935 - 0.01 AND 1038.70935 + 0.01; -- Noura, Mother of Flames, 10
UPDATE `creature_template` SET `HealthModifier` = 3452.6698 WHERE `entry` = 1522468 AND `HealthModifier` BETWEEN 2877.22485 - 0.01 AND 2877.22485 + 0.01; -- Noura, Mother of Flames, 25
UPDATE `creature_template` SET `HealthModifier` = 1558.0639 WHERE `entry` = 1622468 AND `HealthModifier` BETWEEN 1298.3866 - 0.01 AND 1298.3866 + 0.01; -- Noura, Mother of Flames, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4315.8372 WHERE `entry` = 1722468 AND `HealthModifier` BETWEEN 3596.53101 - 0.01 AND 3596.53101 + 0.01; -- Noura, Mother of Flames, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1246.4512 WHERE `entry` = 122469 AND `HealthModifier` BETWEEN 1038.70935 - 0.01 AND 1038.70935 + 0.01; -- Diima, Mother of Gloom, 10
UPDATE `creature_template` SET `HealthModifier` = 3452.6698 WHERE `entry` = 1522469 AND `HealthModifier` BETWEEN 2877.22485 - 0.01 AND 2877.22485 + 0.01; -- Diima, Mother of Gloom, 25
UPDATE `creature_template` SET `HealthModifier` = 1558.0639 WHERE `entry` = 1622469 AND `HealthModifier` BETWEEN 1298.3866 - 0.01 AND 1298.3866 + 0.01; -- Diima, Mother of Gloom, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4315.8372 WHERE `entry` = 1722469 AND `HealthModifier` BETWEEN 3596.53101 - 0.01 AND 3596.53101 + 0.01; -- Diima, Mother of Gloom, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1055.5662 WHERE `entry` = 121975 AND `HealthModifier` BETWEEN 925.935303 - 0.01 AND 925.935303 + 0.01; -- Aggramar, 10
UPDATE `creature_template` SET `HealthModifier` = 2923.9183 WHERE `entry` = 1521975 AND `HealthModifier` BETWEEN 2564.84058 - 0.01 AND 2564.84058 + 0.01; -- Aggramar, 25
UPDATE `creature_template` SET `HealthModifier` = 1319.4577 WHERE `entry` = 1621975 AND `HealthModifier` BETWEEN 1157.41907 - 0.01 AND 1157.41907 + 0.01; -- Aggramar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3654.8979 WHERE `entry` = 1721975 AND `HealthModifier` BETWEEN 3206.05078 - 0.01 AND 3206.05078 + 0.01; -- Aggramar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 904.0926 WHERE `entry` = 124828 AND `HealthModifier` BETWEEN 807.225525 - 0.01 AND 807.225525 + 0.01; -- Argus the Unmaker, 10
UPDATE `creature_template` SET `HealthModifier` = 2504.3364 WHERE `entry` = 1524828 AND `HealthModifier` BETWEEN 2236.01465 - 0.01 AND 2236.01465 + 0.01; -- Argus the Unmaker, 25
UPDATE `creature_template` SET `HealthModifier` = 1130.1158 WHERE `entry` = 1624828 AND `HealthModifier` BETWEEN 1009.03192 - 0.01 AND 1009.03192 + 0.01; -- Argus the Unmaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3130.4208 WHERE `entry` = 1724828 AND `HealthModifier` BETWEEN 2795.01855 - 0.01 AND 2795.01855 + 0.01; -- Argus the Unmaker, 25 heroic
