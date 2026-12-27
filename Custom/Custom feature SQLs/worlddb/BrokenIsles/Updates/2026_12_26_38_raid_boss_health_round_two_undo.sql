-- Undo of the second round of raid boss health: the health before it
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Blackwing Descent
UPDATE `creature_template` SET `HealthModifier` = 176.755005 WHERE `entry` = 42166 AND `HealthModifier` BETWEEN 381.7908 - 0.01 AND 381.7908 + 0.01; -- Arcanotron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.405518 WHERE `entry` = 49056 AND `HealthModifier` BETWEEN 1175.9159 - 0.01 AND 1175.9159 + 0.01; -- Arcanotron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.527206 WHERE `entry` = 49057 AND `HealthModifier` BETWEEN 549.7788 - 0.01 AND 549.7788 + 0.01; -- Arcanotron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.489807 WHERE `entry` = 49058 AND `HealthModifier` BETWEEN 1683.698 - 0.01 AND 1683.698 + 0.01; -- Arcanotron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755005 WHERE `entry` = 42179 AND `HealthModifier` BETWEEN 381.7908 - 0.01 AND 381.7908 + 0.01; -- Electron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.405518 WHERE `entry` = 49047 AND `HealthModifier` BETWEEN 1175.9159 - 0.01 AND 1175.9159 + 0.01; -- Electron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.527206 WHERE `entry` = 49048 AND `HealthModifier` BETWEEN 549.7788 - 0.01 AND 549.7788 + 0.01; -- Electron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.489807 WHERE `entry` = 49049 AND `HealthModifier` BETWEEN 1683.698 - 0.01 AND 1683.698 + 0.01; -- Electron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755005 WHERE `entry` = 42178 AND `HealthModifier` BETWEEN 381.7908 - 0.01 AND 381.7908 + 0.01; -- Magmatron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.405518 WHERE `entry` = 49053 AND `HealthModifier` BETWEEN 1175.9159 - 0.01 AND 1175.9159 + 0.01; -- Magmatron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.527206 WHERE `entry` = 49054 AND `HealthModifier` BETWEEN 549.7788 - 0.01 AND 549.7788 + 0.01; -- Magmatron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.489807 WHERE `entry` = 49055 AND `HealthModifier` BETWEEN 1683.698 - 0.01 AND 1683.698 + 0.01; -- Magmatron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755005 WHERE `entry` = 42180 AND `HealthModifier` BETWEEN 381.7908 - 0.01 AND 381.7908 + 0.01; -- Toxitron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.405518 WHERE `entry` = 49050 AND `HealthModifier` BETWEEN 1175.9159 - 0.01 AND 1175.9159 + 0.01; -- Toxitron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.527206 WHERE `entry` = 49051 AND `HealthModifier` BETWEEN 549.7788 - 0.01 AND 549.7788 + 0.01; -- Toxitron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.489807 WHERE `entry` = 49052 AND `HealthModifier` BETWEEN 1683.698 - 0.01 AND 1683.698 + 0.01; -- Toxitron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 309.360199 WHERE `entry` = 41378 AND `HealthModifier` BETWEEN 377.4194 - 0.01 AND 377.4194 + 0.01; -- Maloriak, 10
UPDATE `creature_template` SET `HealthModifier` = 1076.03479 WHERE `entry` = 49974 AND `HealthModifier` BETWEEN 1312.7624 - 0.01 AND 1312.7624 + 0.01; -- Maloriak, 25
UPDATE `creature_template` SET `HealthModifier` = 542.321777 WHERE `entry` = 49980 AND `HealthModifier` BETWEEN 661.6326 - 0.01 AND 661.6326 + 0.01; -- Maloriak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1898.12585 WHERE `entry` = 49986 AND `HealthModifier` BETWEEN 2315.7135 - 0.01 AND 2315.7135 + 0.01; -- Maloriak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 326.023895 WHERE `entry` = 43296 AND `HealthModifier` BETWEEN 397.7492 - 0.01 AND 397.7492 + 0.01; -- Chimaeron, 10
UPDATE `creature_template` SET `HealthModifier` = 1141.76013 WHERE `entry` = 47774 AND `HealthModifier` BETWEEN 1392.9474 - 0.01 AND 1392.9474 + 0.01; -- Chimaeron, 25
UPDATE `creature_template` SET `HealthModifier` = 570.879883 WHERE `entry` = 47775 AND `HealthModifier` BETWEEN 696.4735 - 0.01 AND 696.4735 + 0.01; -- Chimaeron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1996.72705 WHERE `entry` = 47776 AND `HealthModifier` BETWEEN 2436.007 - 0.01 AND 2436.007 + 0.01; -- Chimaeron, 25 heroic

-- Throne of the Four Winds
UPDATE `creature_template` SET `HealthModifier` = 45.7392006 WHERE `entry` = 45870 AND `HealthModifier` BETWEEN 66.7792 - 0.01 AND 66.7792 + 0.01; -- Anshal, 10
UPDATE `creature_template` SET `HealthModifier` = 155.513397 WHERE `entry` = 50103 AND `HealthModifier` BETWEEN 227.0496 - 0.01 AND 227.0496 + 0.01; -- Anshal, 25
UPDATE `creature_template` SET `HealthModifier` = 73.1828003 WHERE `entry` = 50113 AND `HealthModifier` BETWEEN 106.8469 - 0.01 AND 106.8469 + 0.01; -- Anshal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 248.821503 WHERE `entry` = 50123 AND `HealthModifier` BETWEEN 363.2794 - 0.01 AND 363.2794 + 0.01; -- Anshal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 77.7566986 WHERE `entry` = 45871 AND `HealthModifier` BETWEEN 113.5248 - 0.01 AND 113.5248 + 0.01; -- Nezir, 10
UPDATE `creature_template` SET `HealthModifier` = 274.435394 WHERE `entry` = 50098 AND `HealthModifier` BETWEEN 400.6757 - 0.01 AND 400.6757 + 0.01; -- Nezir, 25
UPDATE `creature_template` SET `HealthModifier` = 123.496002 WHERE `entry` = 50108 AND `HealthModifier` BETWEEN 180.3042 - 0.01 AND 180.3042 + 0.01; -- Nezir, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 439.09671 WHERE `entry` = 50118 AND `HealthModifier` BETWEEN 641.0812 - 0.01 AND 641.0812 + 0.01; -- Nezir, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 45.7392006 WHERE `entry` = 45872 AND `HealthModifier` BETWEEN 66.7792 - 0.01 AND 66.7792 + 0.01; -- Rohash, 10
UPDATE `creature_template` SET `HealthModifier` = 155.513397 WHERE `entry` = 50095 AND `HealthModifier` BETWEEN 227.0496 - 0.01 AND 227.0496 + 0.01; -- Rohash, 25
UPDATE `creature_template` SET `HealthModifier` = 73.1828003 WHERE `entry` = 50105 AND `HealthModifier` BETWEEN 106.8469 - 0.01 AND 106.8469 + 0.01; -- Rohash, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 248.821503 WHERE `entry` = 50115 AND `HealthModifier` BETWEEN 363.2794 - 0.01 AND 363.2794 + 0.01; -- Rohash, 25 heroic

-- Emerald Nightmare
UPDATE `creature_template` SET `HealthModifier` = 1146.31946 WHERE `entry` = 104636 AND `HealthModifier` BETWEEN 1375.5833 - 0.01 AND 1375.5833 + 0.01; -- Cenarius, 10
UPDATE `creature_template` SET `HealthModifier` = 3175.30469 WHERE `entry` = 1504636 AND `HealthModifier` BETWEEN 3810.3656 - 0.01 AND 3810.3656 + 0.01; -- Cenarius, 25
UPDATE `creature_template` SET `HealthModifier` = 1432.89905 WHERE `entry` = 1604636 AND `HealthModifier` BETWEEN 1719.4789 - 0.01 AND 1719.4789 + 0.01; -- Cenarius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3969.13086 WHERE `entry` = 1704636 AND `HealthModifier` BETWEEN 4762.957 - 0.01 AND 4762.957 + 0.01; -- Cenarius, 25 heroic

-- The Nighthold
UPDATE `creature_template` SET `HealthModifier` = 1027.35303 WHERE `entry` = 104288 AND `HealthModifier` BETWEEN 1191.7295 - 0.01 AND 1191.7295 + 0.01; -- Trilliax, 10
UPDATE `creature_template` SET `HealthModifier` = 2845.76782 WHERE `entry` = 1504288 AND `HealthModifier` BETWEEN 3301.0907 - 0.01 AND 3301.0907 + 0.01; -- Trilliax, 25
UPDATE `creature_template` SET `HealthModifier` = 1284.19116 WHERE `entry` = 1604288 AND `HealthModifier` BETWEEN 1489.6617 - 0.01 AND 1489.6617 + 0.01; -- Trilliax, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3557.20972 WHERE `entry` = 1704288 AND `HealthModifier` BETWEEN 4126.3633 - 0.01 AND 4126.3633 + 0.01; -- Trilliax, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 792.221008 WHERE `entry` = 104154 AND `HealthModifier` BETWEEN 1021.9651 - 0.01 AND 1021.9651 + 0.01; -- Gul'dan, 10
UPDATE `creature_template` SET `HealthModifier` = 2194.45239 WHERE `entry` = 1504154 AND `HealthModifier` BETWEEN 2830.8436 - 0.01 AND 2830.8436 + 0.01; -- Gul'dan, 25
UPDATE `creature_template` SET `HealthModifier` = 990.276184 WHERE `entry` = 1604154 AND `HealthModifier` BETWEEN 1277.4563 - 0.01 AND 1277.4563 + 0.01; -- Gul'dan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2743.06519 WHERE `entry` = 1704154 AND `HealthModifier` BETWEEN 3538.5541 - 0.01 AND 3538.5541 + 0.01; -- Gul'dan, 25 heroic

-- Trial of Valor
UPDATE `creature_template` SET `HealthModifier` = 952.062622 WHERE `entry` = 114537 AND `HealthModifier` BETWEEN 1123.4339 - 0.01 AND 1123.4339 + 0.01; -- Helya, 10
UPDATE `creature_template` SET `HealthModifier` = 2637.21313 WHERE `entry` = 1514537 AND `HealthModifier` BETWEEN 3111.9115 - 0.01 AND 3111.9115 + 0.01; -- Helya, 25
UPDATE `creature_template` SET `HealthModifier` = 1190.07825 WHERE `entry` = 1614537 AND `HealthModifier` BETWEEN 1404.2923 - 0.01 AND 1404.2923 + 0.01; -- Helya, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3296.51636 WHERE `entry` = 1714537 AND `HealthModifier` BETWEEN 3889.8893 - 0.01 AND 3889.8893 + 0.01; -- Helya, 25 heroic

-- Tomb of Sargeras
UPDATE `creature_template` SET `HealthModifier` = 999.137695 WHERE `entry` = 118460 AND `HealthModifier` BETWEEN 1238.9307 - 0.01 AND 1238.9307 + 0.01; -- Engine of Souls, 10
UPDATE `creature_template` SET `HealthModifier` = 2767.61133 WHERE `entry` = 1518460 AND `HealthModifier` BETWEEN 3431.838 - 0.01 AND 3431.838 + 0.01; -- Engine of Souls, 25
UPDATE `creature_template` SET `HealthModifier` = 1248.92224 WHERE `entry` = 1618460 AND `HealthModifier` BETWEEN 1548.6636 - 0.01 AND 1548.6636 + 0.01; -- Engine of Souls, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3459.5144 WHERE `entry` = 1718460 AND `HealthModifier` BETWEEN 4289.7979 - 0.01 AND 4289.7979 + 0.01; -- Engine of Souls, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 999.137695 WHERE `entry` = 118462 AND `HealthModifier` BETWEEN 1238.9307 - 0.01 AND 1238.9307 + 0.01; -- Soul Queen Dejahna, 10
UPDATE `creature_template` SET `HealthModifier` = 2767.61133 WHERE `entry` = 1518462 AND `HealthModifier` BETWEEN 3431.838 - 0.01 AND 3431.838 + 0.01; -- Soul Queen Dejahna, 25
UPDATE `creature_template` SET `HealthModifier` = 1248.92224 WHERE `entry` = 1618462 AND `HealthModifier` BETWEEN 1548.6636 - 0.01 AND 1548.6636 + 0.01; -- Soul Queen Dejahna, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3459.5144 WHERE `entry` = 1718462 AND `HealthModifier` BETWEEN 4289.7979 - 0.01 AND 4289.7979 + 0.01; -- Soul Queen Dejahna, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 999.137695 WHERE `entry` = 119072 AND `HealthModifier` BETWEEN 1238.9307 - 0.01 AND 1238.9307 + 0.01; -- The Desolate Host, 10
UPDATE `creature_template` SET `HealthModifier` = 2767.61133 WHERE `entry` = 1519072 AND `HealthModifier` BETWEEN 3431.838 - 0.01 AND 3431.838 + 0.01; -- The Desolate Host, 25
UPDATE `creature_template` SET `HealthModifier` = 1248.92224 WHERE `entry` = 1619072 AND `HealthModifier` BETWEEN 1548.6636 - 0.01 AND 1548.6636 + 0.01; -- The Desolate Host, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3459.5144 WHERE `entry` = 1719072 AND `HealthModifier` BETWEEN 4289.7979 - 0.01 AND 4289.7979 + 0.01; -- The Desolate Host, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1357.60315 WHERE `entry` = 118289 AND `HealthModifier` BETWEEN 1506.9395 - 0.01 AND 1506.9395 + 0.01; -- Maiden of Vigilance, 10
UPDATE `creature_template` SET `HealthModifier` = 3760.5603 WHERE `entry` = 1518289 AND `HealthModifier` BETWEEN 4174.2219 - 0.01 AND 4174.2219 + 0.01; -- Maiden of Vigilance, 25
UPDATE `creature_template` SET `HealthModifier` = 1697.00391 WHERE `entry` = 1618289 AND `HealthModifier` BETWEEN 1883.6743 - 0.01 AND 1883.6743 + 0.01; -- Maiden of Vigilance, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4700.70068 WHERE `entry` = 1718289 AND `HealthModifier` BETWEEN 5217.7778 - 0.01 AND 5217.7778 + 0.01; -- Maiden of Vigilance, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1127.50378 WHERE `entry` = 116939 AND `HealthModifier` BETWEEN 1431.9298 - 0.01 AND 1431.9298 + 0.01; -- Fallen Avatar, 10
UPDATE `creature_template` SET `HealthModifier` = 3123.18555 WHERE `entry` = 1516939 AND `HealthModifier` BETWEEN 3966.4456 - 0.01 AND 3966.4456 + 0.01; -- Fallen Avatar, 25
UPDATE `creature_template` SET `HealthModifier` = 1409.37976 WHERE `entry` = 1616939 AND `HealthModifier` BETWEEN 1789.9123 - 0.01 AND 1789.9123 + 0.01; -- Fallen Avatar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3903.98218 WHERE `entry` = 1716939 AND `HealthModifier` BETWEEN 4958.0574 - 0.01 AND 4958.0574 + 0.01; -- Fallen Avatar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 375.834503 WHERE `entry` = 117264 AND `HealthModifier` BETWEEN 477.3098 - 0.01 AND 477.3098 + 0.01; -- Maiden of Valor, 10
UPDATE `creature_template` SET `HealthModifier` = 1041.06165 WHERE `entry` = 1517264 AND `HealthModifier` BETWEEN 1322.1483 - 0.01 AND 1322.1483 + 0.01; -- Maiden of Valor, 25
UPDATE `creature_template` SET `HealthModifier` = 469.793091 WHERE `entry` = 1617264 AND `HealthModifier` BETWEEN 596.6372 - 0.01 AND 596.6372 + 0.01; -- Maiden of Valor, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1301.3269 WHERE `entry` = 1717264 AND `HealthModifier` BETWEEN 1652.6852 - 0.01 AND 1652.6852 + 0.01; -- Maiden of Valor, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 878.877197 WHERE `entry` = 117269 AND `HealthModifier` BETWEEN 1028.2863 - 0.01 AND 1028.2863 + 0.01; -- Kil'jaeden, 10
UPDATE `creature_template` SET `HealthModifier` = 2434.48999 WHERE `entry` = 1517269 AND `HealthModifier` BETWEEN 2848.3533 - 0.01 AND 2848.3533 + 0.01; -- Kil'jaeden, 25
UPDATE `creature_template` SET `HealthModifier` = 1098.59656 WHERE `entry` = 1617269 AND `HealthModifier` BETWEEN 1285.358 - 0.01 AND 1285.358 + 0.01; -- Kil'jaeden, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3043.11255 WHERE `entry` = 1717269 AND `HealthModifier` BETWEEN 3560.4417 - 0.01 AND 3560.4417 + 0.01; -- Kil'jaeden, 25 heroic

-- Antorus
UPDATE `creature_template` SET `HealthModifier` = 620.52771 WHERE `entry` = 122450 AND `HealthModifier` BETWEEN 750.8385 - 0.01 AND 750.8385 + 0.01; -- Garothi Worldbreaker, 10
UPDATE `creature_template` SET `HealthModifier` = 1718.86169 WHERE `entry` = 1522450 AND `HealthModifier` BETWEEN 2079.8227 - 0.01 AND 2079.8227 + 0.01; -- Garothi Worldbreaker, 25
UPDATE `creature_template` SET `HealthModifier` = 775.659607 WHERE `entry` = 1622450 AND `HealthModifier` BETWEEN 938.5481 - 0.01 AND 938.5481 + 0.01; -- Garothi Worldbreaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2148.57715 WHERE `entry` = 1722450 AND `HealthModifier` BETWEEN 2599.7783 - 0.01 AND 2599.7783 + 0.01; -- Garothi Worldbreaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 755.424988 WHERE `entry` = 122104 AND `HealthModifier` BETWEEN 914.0642 - 0.01 AND 914.0642 + 0.01; -- Portal Keeper Hasabel, 10
UPDATE `creature_template` SET `HealthModifier` = 2092.52734 WHERE `entry` = 1522104 AND `HealthModifier` BETWEEN 2531.9581 - 0.01 AND 2531.9581 + 0.01; -- Portal Keeper Hasabel, 25
UPDATE `creature_template` SET `HealthModifier` = 944.281189 WHERE `entry` = 1622104 AND `HealthModifier` BETWEEN 1142.5802 - 0.01 AND 1142.5802 + 0.01; -- Portal Keeper Hasabel, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2615.65918 WHERE `entry` = 1722104 AND `HealthModifier` BETWEEN 3164.9476 - 0.01 AND 3164.9476 + 0.01; -- Portal Keeper Hasabel, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 955.07312 WHERE `entry` = 122578 AND `HealthModifier` BETWEEN 1184.2907 - 0.01 AND 1184.2907 + 0.01; -- Kin'garoth, 10
UPDATE `creature_template` SET `HealthModifier` = 2645.55249 WHERE `entry` = 1522578 AND `HealthModifier` BETWEEN 3280.4851 - 0.01 AND 3280.4851 + 0.01; -- Kin'garoth, 25
UPDATE `creature_template` SET `HealthModifier` = 1193.84119 WHERE `entry` = 1622578 AND `HealthModifier` BETWEEN 1480.3631 - 0.01 AND 1480.3631 + 0.01; -- Kin'garoth, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3306.94067 WHERE `entry` = 1722578 AND `HealthModifier` BETWEEN 4100.6064 - 0.01 AND 4100.6064 + 0.01; -- Kin'garoth, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1559.59314 WHERE `entry` = 122366 AND `HealthModifier` BETWEEN 1699.9565 - 0.01 AND 1699.9565 + 0.01; -- Varimathras, 10
UPDATE `creature_template` SET `HealthModifier` = 4320.07275 WHERE `entry` = 1522366 AND `HealthModifier` BETWEEN 4708.8793 - 0.01 AND 4708.8793 + 0.01; -- Varimathras, 25
UPDATE `creature_template` SET `HealthModifier` = 1949.49109 WHERE `entry` = 1622366 AND `HealthModifier` BETWEEN 2124.9453 - 0.01 AND 2124.9453 + 0.01; -- Varimathras, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5400.09082 WHERE `entry` = 1722366 AND `HealthModifier` BETWEEN 5886.099 - 0.01 AND 5886.099 + 0.01; -- Varimathras, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1038.70935 WHERE `entry` = 122467 AND `HealthModifier` BETWEEN 1246.4512 - 0.01 AND 1246.4512 + 0.01; -- Asara, Mother of Night, 10
UPDATE `creature_template` SET `HealthModifier` = 2877.22485 WHERE `entry` = 1522467 AND `HealthModifier` BETWEEN 3452.6698 - 0.01 AND 3452.6698 + 0.01; -- Asara, Mother of Night, 25
UPDATE `creature_template` SET `HealthModifier` = 1298.3866 WHERE `entry` = 1622467 AND `HealthModifier` BETWEEN 1558.0639 - 0.01 AND 1558.0639 + 0.01; -- Asara, Mother of Night, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3596.53101 WHERE `entry` = 1722467 AND `HealthModifier` BETWEEN 4315.8372 - 0.01 AND 4315.8372 + 0.01; -- Asara, Mother of Night, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1038.70935 WHERE `entry` = 122468 AND `HealthModifier` BETWEEN 1246.4512 - 0.01 AND 1246.4512 + 0.01; -- Noura, Mother of Flames, 10
UPDATE `creature_template` SET `HealthModifier` = 2877.22485 WHERE `entry` = 1522468 AND `HealthModifier` BETWEEN 3452.6698 - 0.01 AND 3452.6698 + 0.01; -- Noura, Mother of Flames, 25
UPDATE `creature_template` SET `HealthModifier` = 1298.3866 WHERE `entry` = 1622468 AND `HealthModifier` BETWEEN 1558.0639 - 0.01 AND 1558.0639 + 0.01; -- Noura, Mother of Flames, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3596.53101 WHERE `entry` = 1722468 AND `HealthModifier` BETWEEN 4315.8372 - 0.01 AND 4315.8372 + 0.01; -- Noura, Mother of Flames, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1038.70935 WHERE `entry` = 122469 AND `HealthModifier` BETWEEN 1246.4512 - 0.01 AND 1246.4512 + 0.01; -- Diima, Mother of Gloom, 10
UPDATE `creature_template` SET `HealthModifier` = 2877.22485 WHERE `entry` = 1522469 AND `HealthModifier` BETWEEN 3452.6698 - 0.01 AND 3452.6698 + 0.01; -- Diima, Mother of Gloom, 25
UPDATE `creature_template` SET `HealthModifier` = 1298.3866 WHERE `entry` = 1622469 AND `HealthModifier` BETWEEN 1558.0639 - 0.01 AND 1558.0639 + 0.01; -- Diima, Mother of Gloom, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3596.53101 WHERE `entry` = 1722469 AND `HealthModifier` BETWEEN 4315.8372 - 0.01 AND 4315.8372 + 0.01; -- Diima, Mother of Gloom, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 925.935303 WHERE `entry` = 121975 AND `HealthModifier` BETWEEN 1055.5662 - 0.01 AND 1055.5662 + 0.01; -- Aggramar, 10
UPDATE `creature_template` SET `HealthModifier` = 2564.84058 WHERE `entry` = 1521975 AND `HealthModifier` BETWEEN 2923.9183 - 0.01 AND 2923.9183 + 0.01; -- Aggramar, 25
UPDATE `creature_template` SET `HealthModifier` = 1157.41907 WHERE `entry` = 1621975 AND `HealthModifier` BETWEEN 1319.4577 - 0.01 AND 1319.4577 + 0.01; -- Aggramar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3206.05078 WHERE `entry` = 1721975 AND `HealthModifier` BETWEEN 3654.8979 - 0.01 AND 3654.8979 + 0.01; -- Aggramar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 807.225525 WHERE `entry` = 124828 AND `HealthModifier` BETWEEN 904.0926 - 0.01 AND 904.0926 + 0.01; -- Argus the Unmaker, 10
UPDATE `creature_template` SET `HealthModifier` = 2236.01465 WHERE `entry` = 1524828 AND `HealthModifier` BETWEEN 2504.3364 - 0.01 AND 2504.3364 + 0.01; -- Argus the Unmaker, 25
UPDATE `creature_template` SET `HealthModifier` = 1009.03192 WHERE `entry` = 1624828 AND `HealthModifier` BETWEEN 1130.1158 - 0.01 AND 1130.1158 + 0.01; -- Argus the Unmaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2795.01855 WHERE `entry` = 1724828 AND `HealthModifier` BETWEEN 3130.4208 - 0.01 AND 3130.4208 + 0.01; -- Argus the Unmaker, 25 heroic
