-- Undo of 2026_12_26_34_raid_boss_health.sql: the health before the longer raid boss fights
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Emerald Nightmare
UPDATE `creature_template` SET `HealthModifier` = 458.52771 WHERE `entry` = 102672 AND `HealthModifier` BETWEEN 889.5438 - 0.01 AND 889.5438 + 0.01; -- Nythendra, 10
UPDATE `creature_template` SET `HealthModifier` = 1270.1217 WHERE `entry` = 1502672 AND `HealthModifier` BETWEEN 2464.0361 - 0.01 AND 2464.0361 + 0.01; -- Nythendra, 25
UPDATE `creature_template` SET `HealthModifier` = 573.159607 WHERE `entry` = 1602672 AND `HealthModifier` BETWEEN 1111.9296 - 0.01 AND 1111.9296 + 0.01; -- Nythendra, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1587.65222 WHERE `entry` = 1702672 AND `HealthModifier` BETWEEN 3080.0453 - 0.01 AND 3080.0453 + 0.01; -- Nythendra, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 416.843414 WHERE `entry` = 106087 AND `HealthModifier` BETWEEN 621.0967 - 0.01 AND 621.0967 + 0.01; -- Elerethe Renferal, 10
UPDATE `creature_template` SET `HealthModifier` = 1154.65625 WHERE `entry` = 1506087 AND `HealthModifier` BETWEEN 1720.4378 - 0.01 AND 1720.4378 + 0.01; -- Elerethe Renferal, 25
UPDATE `creature_template` SET `HealthModifier` = 521.054199 WHERE `entry` = 1606087 AND `HealthModifier` BETWEEN 776.3708 - 0.01 AND 776.3708 + 0.01; -- Elerethe Renferal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1443.32031 WHERE `entry` = 1706087 AND `HealthModifier` BETWEEN 2150.5473 - 0.01 AND 2150.5473 + 0.01; -- Elerethe Renferal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 361.264313 WHERE `entry` = 100497 AND `HealthModifier` BETWEEN 1293.3262 - 0.01 AND 1293.3262 + 0.01; -- Ursoc, 10
UPDATE `creature_template` SET `HealthModifier` = 1000.70209 WHERE `entry` = 1500497 AND `HealthModifier` BETWEEN 3582.5135 - 0.01 AND 3582.5135 + 0.01; -- Ursoc, 25
UPDATE `creature_template` SET `HealthModifier` = 451.580414 WHERE `entry` = 1600497 AND `HealthModifier` BETWEEN 1616.6579 - 0.01 AND 1616.6579 + 0.01; -- Ursoc, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1250.87756 WHERE `entry` = 1700497 AND `HealthModifier` BETWEEN 4478.1417 - 0.01 AND 4478.1417 + 0.01; -- Ursoc, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 444.632904 WHERE `entry` = 102679 AND `HealthModifier` BETWEEN 1351.684 - 0.01 AND 1351.684 + 0.01; -- Ysondre, 10
UPDATE `creature_template` SET `HealthModifier` = 1231.63306 WHERE `entry` = 1502679 AND `HealthModifier` BETWEEN 3744.1645 - 0.01 AND 3744.1645 + 0.01; -- Ysondre, 25
UPDATE `creature_template` SET `HealthModifier` = 555.791077 WHERE `entry` = 1602679 AND `HealthModifier` BETWEEN 1689.6049 - 0.01 AND 1689.6049 + 0.01; -- Ysondre, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1539.54138 WHERE `entry` = 1702679 AND `HealthModifier` BETWEEN 4680.2058 - 0.01 AND 4680.2058 + 0.01; -- Ysondre, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 444.632904 WHERE `entry` = 102683 AND `HealthModifier` BETWEEN 1351.684 - 0.01 AND 1351.684 + 0.01; -- Emeriss, 10
UPDATE `creature_template` SET `HealthModifier` = 1231.63306 WHERE `entry` = 1502683 AND `HealthModifier` BETWEEN 3744.1645 - 0.01 AND 3744.1645 + 0.01; -- Emeriss, 25
UPDATE `creature_template` SET `HealthModifier` = 555.791077 WHERE `entry` = 1602683 AND `HealthModifier` BETWEEN 1689.6049 - 0.01 AND 1689.6049 + 0.01; -- Emeriss, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1539.54138 WHERE `entry` = 1702683 AND `HealthModifier` BETWEEN 4680.2058 - 0.01 AND 4680.2058 + 0.01; -- Emeriss, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 444.632904 WHERE `entry` = 102682 AND `HealthModifier` BETWEEN 1351.684 - 0.01 AND 1351.684 + 0.01; -- Lethon, 10
UPDATE `creature_template` SET `HealthModifier` = 1231.63306 WHERE `entry` = 1502682 AND `HealthModifier` BETWEEN 3744.1645 - 0.01 AND 3744.1645 + 0.01; -- Lethon, 25
UPDATE `creature_template` SET `HealthModifier` = 555.791077 WHERE `entry` = 1602682 AND `HealthModifier` BETWEEN 1689.6049 - 0.01 AND 1689.6049 + 0.01; -- Lethon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1539.54138 WHERE `entry` = 1702682 AND `HealthModifier` BETWEEN 4680.2058 - 0.01 AND 4680.2058 + 0.01; -- Lethon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 444.632904 WHERE `entry` = 102681 AND `HealthModifier` BETWEEN 1351.684 - 0.01 AND 1351.684 + 0.01; -- Taerar, 10
UPDATE `creature_template` SET `HealthModifier` = 1231.63306 WHERE `entry` = 1502681 AND `HealthModifier` BETWEEN 3744.1645 - 0.01 AND 3744.1645 + 0.01; -- Taerar, 25
UPDATE `creature_template` SET `HealthModifier` = 555.791077 WHERE `entry` = 1602681 AND `HealthModifier` BETWEEN 1689.6049 - 0.01 AND 1689.6049 + 0.01; -- Taerar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1539.54138 WHERE `entry` = 1702681 AND `HealthModifier` BETWEEN 4680.2058 - 0.01 AND 4680.2058 + 0.01; -- Taerar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 416.843414 WHERE `entry` = 104636 AND `HealthModifier` BETWEEN 1146.3194 - 0.01 AND 1146.3194 + 0.01; -- Cenarius, 10
UPDATE `creature_template` SET `HealthModifier` = 1154.65625 WHERE `entry` = 1504636 AND `HealthModifier` BETWEEN 3175.3047 - 0.01 AND 3175.3047 + 0.01; -- Cenarius, 25
UPDATE `creature_template` SET `HealthModifier` = 521.054199 WHERE `entry` = 1604636 AND `HealthModifier` BETWEEN 1432.899 - 0.01 AND 1432.899 + 0.01; -- Cenarius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1443.32031 WHERE `entry` = 1704636 AND `HealthModifier` BETWEEN 3969.1309 - 0.01 AND 3969.1309 + 0.01; -- Cenarius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 583.580688 WHERE `entry` = 103769 AND `HealthModifier` BETWEEN 1552.3246 - 0.01 AND 1552.3246 + 0.01; -- Xavius, 10
UPDATE `creature_template` SET `HealthModifier` = 1616.51855 WHERE `entry` = 1503769 AND `HealthModifier` BETWEEN 4299.9394 - 0.01 AND 4299.9394 + 0.01; -- Xavius, 25
UPDATE `creature_template` SET `HealthModifier` = 729.475891 WHERE `entry` = 1603769 AND `HealthModifier` BETWEEN 1940.4059 - 0.01 AND 1940.4059 + 0.01; -- Xavius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2020.64819 WHERE `entry` = 1703769 AND `HealthModifier` BETWEEN 5374.9242 - 0.01 AND 5374.9242 + 0.01; -- Xavius, 25 heroic

-- Trial of Valor
UPDATE `creature_template` SET `HealthModifier` = 369.876587 WHERE `entry` = 114263 AND `HealthModifier` BETWEEN 591.8025 - 0.01 AND 591.8025 + 0.01; -- Odyn, 10
UPDATE `creature_template` SET `HealthModifier` = 1024.55823 WHERE `entry` = 1514263 AND `HealthModifier` BETWEEN 1639.2932 - 0.01 AND 1639.2932 + 0.01; -- Odyn, 25
UPDATE `creature_template` SET `HealthModifier` = 462.345795 WHERE `entry` = 1614263 AND `HealthModifier` BETWEEN 739.7533 - 0.01 AND 739.7533 + 0.01; -- Odyn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1280.69775 WHERE `entry` = 1714263 AND `HealthModifier` BETWEEN 2049.1164 - 0.01 AND 2049.1164 + 0.01; -- Odyn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 118.360497 WHERE `entry` = 114361 AND `HealthModifier` BETWEEN 189.3768 - 0.01 AND 189.3768 + 0.01; -- Hymdall, 10
UPDATE `creature_template` SET `HealthModifier` = 327.858612 WHERE `entry` = 1514361 AND `HealthModifier` BETWEEN 524.5738 - 0.01 AND 524.5738 + 0.01; -- Hymdall, 25
UPDATE `creature_template` SET `HealthModifier` = 147.950607 WHERE `entry` = 1614361 AND `HealthModifier` BETWEEN 236.721 - 0.01 AND 236.721 + 0.01; -- Hymdall, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 409.823212 WHERE `entry` = 1714361 AND `HealthModifier` BETWEEN 655.7171 - 0.01 AND 655.7171 + 0.01; -- Hymdall, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 118.360497 WHERE `entry` = 114360 AND `HealthModifier` BETWEEN 189.3768 - 0.01 AND 189.3768 + 0.01; -- Hyrja, 10
UPDATE `creature_template` SET `HealthModifier` = 327.858612 WHERE `entry` = 1514360 AND `HealthModifier` BETWEEN 524.5738 - 0.01 AND 524.5738 + 0.01; -- Hyrja, 25
UPDATE `creature_template` SET `HealthModifier` = 147.950607 WHERE `entry` = 1614360 AND `HealthModifier` BETWEEN 236.721 - 0.01 AND 236.721 + 0.01; -- Hyrja, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 409.823212 WHERE `entry` = 1714360 AND `HealthModifier` BETWEEN 655.7171 - 0.01 AND 655.7171 + 0.01; -- Hyrja, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 429.056885 WHERE `entry` = 114323 AND `HealthModifier` BETWEEN 1505.9897 - 0.01 AND 1505.9897 + 0.01; -- Guarm, 10
UPDATE `creature_template` SET `HealthModifier` = 1188.48755 WHERE `entry` = 1514323 AND `HealthModifier` BETWEEN 4171.5913 - 0.01 AND 4171.5913 + 0.01; -- Guarm, 25
UPDATE `creature_template` SET `HealthModifier` = 536.321106 WHERE `entry` = 1614323 AND `HealthModifier` BETWEEN 1882.4871 - 0.01 AND 1882.4871 + 0.01; -- Guarm, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1485.6095 WHERE `entry` = 1714323 AND `HealthModifier` BETWEEN 5214.4893 - 0.01 AND 5214.4893 + 0.01; -- Guarm, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 488.237213 WHERE `entry` = 114537 AND `HealthModifier` BETWEEN 952.0626 - 0.01 AND 952.0626 + 0.01; -- Helya, 10
UPDATE `creature_template` SET `HealthModifier` = 1352.41699 WHERE `entry` = 1514537 AND `HealthModifier` BETWEEN 2637.2131 - 0.01 AND 2637.2131 + 0.01; -- Helya, 25
UPDATE `creature_template` SET `HealthModifier` = 610.296509 WHERE `entry` = 1614537 AND `HealthModifier` BETWEEN 1190.0782 - 0.01 AND 1190.0782 + 0.01; -- Helya, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1690.52124 WHERE `entry` = 1714537 AND `HealthModifier` BETWEEN 3296.5164 - 0.01 AND 3296.5164 + 0.01; -- Helya, 25 heroic

-- The Nighthold
UPDATE `creature_template` SET `HealthModifier` = 469.325195 WHERE `entry` = 102263 AND `HealthModifier` BETWEEN 680.5215 - 0.01 AND 680.5215 + 0.01; -- Skorpyron, 10
UPDATE `creature_template` SET `HealthModifier` = 1300.03076 WHERE `entry` = 1502263 AND `HealthModifier` BETWEEN 1885.0446 - 0.01 AND 1885.0446 + 0.01; -- Skorpyron, 25
UPDATE `creature_template` SET `HealthModifier` = 586.656494 WHERE `entry` = 1602263 AND `HealthModifier` BETWEEN 850.6519 - 0.01 AND 850.6519 + 0.01; -- Skorpyron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1625.03845 WHERE `entry` = 1702263 AND `HealthModifier` BETWEEN 2356.3058 - 0.01 AND 2356.3058 + 0.01; -- Skorpyron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 516.257812 WHERE `entry` = 104415 AND `HealthModifier` BETWEEN 1115.1169 - 0.01 AND 1115.1169 + 0.01; -- Chronomatic Anomaly, 10
UPDATE `creature_template` SET `HealthModifier` = 1430.03406 WHERE `entry` = 1504415 AND `HealthModifier` BETWEEN 3088.8736 - 0.01 AND 3088.8736 + 0.01; -- Chronomatic Anomaly, 25
UPDATE `creature_template` SET `HealthModifier` = 645.322205 WHERE `entry` = 1604415 AND `HealthModifier` BETWEEN 1393.896 - 0.01 AND 1393.896 + 0.01; -- Chronomatic Anomaly, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1787.5426 WHERE `entry` = 1704415 AND `HealthModifier` BETWEEN 3861.092 - 0.01 AND 3861.092 + 0.01; -- Chronomatic Anomaly, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 516.257812 WHERE `entry` = 104288 AND `HealthModifier` BETWEEN 1027.353 - 0.01 AND 1027.353 + 0.01; -- Trilliax, 10
UPDATE `creature_template` SET `HealthModifier` = 1430.03406 WHERE `entry` = 1504288 AND `HealthModifier` BETWEEN 2845.7678 - 0.01 AND 2845.7678 + 0.01; -- Trilliax, 25
UPDATE `creature_template` SET `HealthModifier` = 645.322205 WHERE `entry` = 1604288 AND `HealthModifier` BETWEEN 1284.1912 - 0.01 AND 1284.1912 + 0.01; -- Trilliax, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1787.5426 WHERE `entry` = 1704288 AND `HealthModifier` BETWEEN 3557.2098 - 0.01 AND 3557.2098 + 0.01; -- Trilliax, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 516.257812 WHERE `entry` = 104881 AND `HealthModifier` BETWEEN 1290.6445 - 0.01 AND 1290.6445 + 0.01; -- Spellblade Aluriel, 10
UPDATE `creature_template` SET `HealthModifier` = 1430.03406 WHERE `entry` = 1504881 AND `HealthModifier` BETWEEN 3575.0851 - 0.01 AND 3575.0851 + 0.01; -- Spellblade Aluriel, 25
UPDATE `creature_template` SET `HealthModifier` = 645.322205 WHERE `entry` = 1604881 AND `HealthModifier` BETWEEN 1613.3055 - 0.01 AND 1613.3055 + 0.01; -- Spellblade Aluriel, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1787.5426 WHERE `entry` = 1704881 AND `HealthModifier` BETWEEN 4468.8565 - 0.01 AND 4468.8565 + 0.01; -- Spellblade Aluriel, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 531.901917 WHERE `entry` = 103685 AND `HealthModifier` BETWEEN 984.0185 - 0.01 AND 984.0185 + 0.01; -- Tichondrius, 10
UPDATE `creature_template` SET `HealthModifier` = 1473.36829 WHERE `entry` = 1503685 AND `HealthModifier` BETWEEN 2725.7313 - 0.01 AND 2725.7313 + 0.01; -- Tichondrius, 25
UPDATE `creature_template` SET `HealthModifier` = 664.87738 WHERE `entry` = 1603685 AND `HealthModifier` BETWEEN 1230.0232 - 0.01 AND 1230.0232 + 0.01; -- Tichondrius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1841.71033 WHERE `entry` = 1703685 AND `HealthModifier` BETWEEN 3407.1641 - 0.01 AND 3407.1641 + 0.01; -- Tichondrius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 453.681091 WHERE `entry` = 101002 AND `HealthModifier` BETWEEN 1383.7273 - 0.01 AND 1383.7273 + 0.01; -- Krosus, 10
UPDATE `creature_template` SET `HealthModifier` = 1256.69666 WHERE `entry` = 1501002 AND `HealthModifier` BETWEEN 3832.9248 - 0.01 AND 3832.9248 + 0.01; -- Krosus, 25
UPDATE `creature_template` SET `HealthModifier` = 567.101379 WHERE `entry` = 1601002 AND `HealthModifier` BETWEEN 1729.6592 - 0.01 AND 1729.6592 + 0.01; -- Krosus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1570.87085 WHERE `entry` = 1701002 AND `HealthModifier` BETWEEN 4791.1561 - 0.01 AND 4791.1561 + 0.01; -- Krosus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 516.257812 WHERE `entry` = 104528 AND `HealthModifier` BETWEEN 1688.163 - 0.01 AND 1688.163 + 0.01; -- High Botanist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 1430.03406 WHERE `entry` = 1504528 AND `HealthModifier` BETWEEN 4676.2114 - 0.01 AND 4676.2114 + 0.01; -- High Botanist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 645.322205 WHERE `entry` = 1604528 AND `HealthModifier` BETWEEN 2110.2036 - 0.01 AND 2110.2036 + 0.01; -- High Botanist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1787.5426 WHERE `entry` = 1704528 AND `HealthModifier` BETWEEN 4844.2405 - 0.01 AND 4844.2405 + 0.01; -- High Botanist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 494.463409 WHERE `entry` = 109038 AND `HealthModifier` BETWEEN 1616.8953 - 0.01 AND 1616.8953 + 0.01; -- Solarist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 1369.66357 WHERE `entry` = 1509038 AND `HealthModifier` BETWEEN 4478.7999 - 0.01 AND 4478.7999 + 0.01; -- Solarist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 618.079285 WHERE `entry` = 1609038 AND `HealthModifier` BETWEEN 2021.1193 - 0.01 AND 2021.1193 + 0.01; -- Solarist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1712.07947 WHERE `entry` = 1709038 AND `HealthModifier` BETWEEN 4639.7354 - 0.01 AND 4639.7354 + 0.01; -- Solarist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 494.463409 WHERE `entry` = 109041 AND `HealthModifier` BETWEEN 1616.8953 - 0.01 AND 1616.8953 + 0.01; -- Naturalist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 1369.66357 WHERE `entry` = 1509041 AND `HealthModifier` BETWEEN 4478.7999 - 0.01 AND 4478.7999 + 0.01; -- Naturalist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 618.079285 WHERE `entry` = 1609041 AND `HealthModifier` BETWEEN 2021.1193 - 0.01 AND 2021.1193 + 0.01; -- Naturalist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1712.07947 WHERE `entry` = 1709041 AND `HealthModifier` BETWEEN 4639.7354 - 0.01 AND 4639.7354 + 0.01; -- Naturalist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 802.757019 WHERE `entry` = 109040 AND `HealthModifier` BETWEEN 2625.0155 - 0.01 AND 2625.0155 + 0.01; -- Arcanist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 2223.63696 WHERE `entry` = 1509040 AND `HealthModifier` BETWEEN 7271.2929 - 0.01 AND 7271.2929 + 0.01; -- Arcanist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 1003.44623 WHERE `entry` = 1609040 AND `HealthModifier` BETWEEN 3281.2692 - 0.01 AND 3281.2692 + 0.01; -- Arcanist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2779.54614 WHERE `entry` = 1709040 AND `HealthModifier` BETWEEN 7532.57 - 0.01 AND 7532.57 + 0.01; -- Arcanist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 516.257812 WHERE `entry` = 103758 AND `HealthModifier` BETWEEN 1600.3992 - 0.01 AND 1600.3992 + 0.01; -- Star Augur Etraeus, 10
UPDATE `creature_template` SET `HealthModifier` = 1430.03406 WHERE `entry` = 1503758 AND `HealthModifier` BETWEEN 4433.1056 - 0.01 AND 4433.1056 + 0.01; -- Star Augur Etraeus, 25
UPDATE `creature_template` SET `HealthModifier` = 645.322205 WHERE `entry` = 1603758 AND `HealthModifier` BETWEEN 2000.4988 - 0.01 AND 2000.4988 + 0.01; -- Star Augur Etraeus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1787.5426 WHERE `entry` = 1703758 AND `HealthModifier` BETWEEN 5541.3821 - 0.01 AND 5541.3821 + 0.01; -- Star Augur Etraeus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 203.374298 WHERE `entry` = 106643 AND `HealthModifier` BETWEEN 341.6688 - 0.01 AND 341.6688 + 0.01; -- Elisande, 10
UPDATE `creature_template` SET `HealthModifier` = 563.346802 WHERE `entry` = 1506643 AND `HealthModifier` BETWEEN 946.4226 - 0.01 AND 946.4226 + 0.01; -- Elisande, 25
UPDATE `creature_template` SET `HealthModifier` = 254.217896 WHERE `entry` = 1606643 AND `HealthModifier` BETWEEN 427.0861 - 0.01 AND 427.0861 + 0.01; -- Elisande, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 704.183472 WHERE `entry` = 1706643 AND `HealthModifier` BETWEEN 1183.0282 - 0.01 AND 1183.0282 + 0.01; -- Elisande, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 375.460205 WHERE `entry` = 104154 AND `HealthModifier` BETWEEN 792.221 - 0.01 AND 792.221 + 0.01; -- Gul'dan, 10
UPDATE `creature_template` SET `HealthModifier` = 1040.02478 WHERE `entry` = 1504154 AND `HealthModifier` BETWEEN 2194.4523 - 0.01 AND 2194.4523 + 0.01; -- Gul'dan, 25
UPDATE `creature_template` SET `HealthModifier` = 469.325195 WHERE `entry` = 1604154 AND `HealthModifier` BETWEEN 990.2762 - 0.01 AND 990.2762 + 0.01; -- Gul'dan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1300.03088 WHERE `entry` = 1704154 AND `HealthModifier` BETWEEN 2743.0652 - 0.01 AND 2743.0652 + 0.01; -- Gul'dan, 25 heroic

-- Tomb of Sargeras
UPDATE `creature_template` SET `HealthModifier` = 496.260498 WHERE `entry` = 115844 AND `HealthModifier` BETWEEN 967.708 - 0.01 AND 967.708 + 0.01; -- Goroth, 10
UPDATE `creature_template` SET `HealthModifier` = 1374.6416 WHERE `entry` = 1515844 AND `HealthModifier` BETWEEN 2680.5511 - 0.01 AND 2680.5511 + 0.01; -- Goroth, 25
UPDATE `creature_template` SET `HealthModifier` = 620.325623 WHERE `entry` = 1615844 AND `HealthModifier` BETWEEN 1209.635 - 0.01 AND 1209.635 + 0.01; -- Goroth, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1718.302 WHERE `entry` = 1715844 AND `HealthModifier` BETWEEN 3350.6889 - 0.01 AND 3350.6889 + 0.01; -- Goroth, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 529.344482 WHERE `entry` = 116689 AND `HealthModifier` BETWEEN 989.8742 - 0.01 AND 989.8742 + 0.01; -- Atrigan, 10
UPDATE `creature_template` SET `HealthModifier` = 1466.2843 WHERE `entry` = 1516689 AND `HealthModifier` BETWEEN 2741.9516 - 0.01 AND 2741.9516 + 0.01; -- Atrigan, 25
UPDATE `creature_template` SET `HealthModifier` = 661.680603 WHERE `entry` = 1616689 AND `HealthModifier` BETWEEN 1237.3427 - 0.01 AND 1237.3427 + 0.01; -- Atrigan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1832.85535 WHERE `entry` = 1716689 AND `HealthModifier` BETWEEN 3427.4395 - 0.01 AND 3427.4395 + 0.01; -- Atrigan, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 529.344482 WHERE `entry` = 116691 AND `HealthModifier` BETWEEN 989.8742 - 0.01 AND 989.8742 + 0.01; -- Belac, 10
UPDATE `creature_template` SET `HealthModifier` = 1466.2843 WHERE `entry` = 1516691 AND `HealthModifier` BETWEEN 2741.9516 - 0.01 AND 2741.9516 + 0.01; -- Belac, 25
UPDATE `creature_template` SET `HealthModifier` = 661.680603 WHERE `entry` = 1616691 AND `HealthModifier` BETWEEN 1237.3427 - 0.01 AND 1237.3427 + 0.01; -- Belac, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1832.85535 WHERE `entry` = 1716691 AND `HealthModifier` BETWEEN 3427.4395 - 0.01 AND 3427.4395 + 0.01; -- Belac, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 463.176392 WHERE `entry` = 116407 AND `HealthModifier` BETWEEN 852.2446 - 0.01 AND 852.2446 + 0.01; -- Harjatan, 10
UPDATE `creature_template` SET `HealthModifier` = 1282.99866 WHERE `entry` = 1516407 AND `HealthModifier` BETWEEN 2360.7175 - 0.01 AND 2360.7175 + 0.01; -- Harjatan, 25
UPDATE `creature_template` SET `HealthModifier` = 578.97052 WHERE `entry` = 1616407 AND `HealthModifier` BETWEEN 1065.3058 - 0.01 AND 1065.3058 + 0.01; -- Harjatan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1603.74829 WHERE `entry` = 1716407 AND `HealthModifier` BETWEEN 2950.8969 - 0.01 AND 2950.8969 + 0.01; -- Harjatan, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 545.886475 WHERE `entry` = 118523 AND `HealthModifier` BETWEEN 1097.2318 - 0.01 AND 1097.2318 + 0.01; -- Huntress Kasparian, 10
UPDATE `creature_template` SET `HealthModifier` = 1512.10559 WHERE `entry` = 1518523 AND `HealthModifier` BETWEEN 3039.3322 - 0.01 AND 3039.3322 + 0.01; -- Huntress Kasparian, 25
UPDATE `creature_template` SET `HealthModifier` = 682.358093 WHERE `entry` = 1618523 AND `HealthModifier` BETWEEN 1371.5398 - 0.01 AND 1371.5398 + 0.01; -- Huntress Kasparian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1890.13196 WHERE `entry` = 1718523 AND `HealthModifier` BETWEEN 3799.1652 - 0.01 AND 3799.1652 + 0.01; -- Huntress Kasparian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 545.886475 WHERE `entry` = 118374 AND `HealthModifier` BETWEEN 1097.2318 - 0.01 AND 1097.2318 + 0.01; -- Captain Yathae Moonstrike, 10
UPDATE `creature_template` SET `HealthModifier` = 1512.10559 WHERE `entry` = 1518374 AND `HealthModifier` BETWEEN 3039.3322 - 0.01 AND 3039.3322 + 0.01; -- Captain Yathae Moonstrike, 25
UPDATE `creature_template` SET `HealthModifier` = 682.358093 WHERE `entry` = 1618374 AND `HealthModifier` BETWEEN 1371.5398 - 0.01 AND 1371.5398 + 0.01; -- Captain Yathae Moonstrike, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1890.13196 WHERE `entry` = 1718374 AND `HealthModifier` BETWEEN 3799.1652 - 0.01 AND 3799.1652 + 0.01; -- Captain Yathae Moonstrike, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 545.886475 WHERE `entry` = 118518 AND `HealthModifier` BETWEEN 1097.2318 - 0.01 AND 1097.2318 + 0.01; -- Priestess Lunaspyre, 10
UPDATE `creature_template` SET `HealthModifier` = 1512.10559 WHERE `entry` = 1518518 AND `HealthModifier` BETWEEN 3039.3322 - 0.01 AND 3039.3322 + 0.01; -- Priestess Lunaspyre, 25
UPDATE `creature_template` SET `HealthModifier` = 682.358093 WHERE `entry` = 1618518 AND `HealthModifier` BETWEEN 1371.5398 - 0.01 AND 1371.5398 + 0.01; -- Priestess Lunaspyre, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1890.13196 WHERE `entry` = 1718518 AND `HealthModifier` BETWEEN 3799.1652 - 0.01 AND 3799.1652 + 0.01; -- Priestess Lunaspyre, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 496.260498 WHERE `entry` = 115767 AND `HealthModifier` BETWEEN 1270.4269 - 0.01 AND 1270.4269 + 0.01; -- Mistress Sassz'ine, 10
UPDATE `creature_template` SET `HealthModifier` = 1374.6416 WHERE `entry` = 1515767 AND `HealthModifier` BETWEEN 3519.0825 - 0.01 AND 3519.0825 + 0.01; -- Mistress Sassz'ine, 25
UPDATE `creature_template` SET `HealthModifier` = 620.325623 WHERE `entry` = 1615767 AND `HealthModifier` BETWEEN 1588.0336 - 0.01 AND 1588.0336 + 0.01; -- Mistress Sassz'ine, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1718.302 WHERE `entry` = 1715767 AND `HealthModifier` BETWEEN 4398.8531 - 0.01 AND 4398.8531 + 0.01; -- Mistress Sassz'ine, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 330.840302 WHERE `entry` = 118460 AND `HealthModifier` BETWEEN 999.1377 - 0.01 AND 999.1377 + 0.01; -- Engine of Souls, 10
UPDATE `creature_template` SET `HealthModifier` = 916.427612 WHERE `entry` = 1518460 AND `HealthModifier` BETWEEN 2767.6114 - 0.01 AND 2767.6114 + 0.01; -- Engine of Souls, 25
UPDATE `creature_template` SET `HealthModifier` = 413.550415 WHERE `entry` = 1618460 AND `HealthModifier` BETWEEN 1248.9223 - 0.01 AND 1248.9223 + 0.01; -- Engine of Souls, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1145.53455 WHERE `entry` = 1718460 AND `HealthModifier` BETWEEN 3459.5143 - 0.01 AND 3459.5143 + 0.01; -- Engine of Souls, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 330.840302 WHERE `entry` = 118462 AND `HealthModifier` BETWEEN 999.1377 - 0.01 AND 999.1377 + 0.01; -- Soul Queen Dejahna, 10
UPDATE `creature_template` SET `HealthModifier` = 916.427612 WHERE `entry` = 1518462 AND `HealthModifier` BETWEEN 2767.6114 - 0.01 AND 2767.6114 + 0.01; -- Soul Queen Dejahna, 25
UPDATE `creature_template` SET `HealthModifier` = 413.550415 WHERE `entry` = 1618462 AND `HealthModifier` BETWEEN 1248.9223 - 0.01 AND 1248.9223 + 0.01; -- Soul Queen Dejahna, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1145.53455 WHERE `entry` = 1718462 AND `HealthModifier` BETWEEN 3459.5143 - 0.01 AND 3459.5143 + 0.01; -- Soul Queen Dejahna, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 330.840302 WHERE `entry` = 119072 AND `HealthModifier` BETWEEN 999.1377 - 0.01 AND 999.1377 + 0.01; -- The Desolate Host, 10
UPDATE `creature_template` SET `HealthModifier` = 916.427612 WHERE `entry` = 1519072 AND `HealthModifier` BETWEEN 2767.6114 - 0.01 AND 2767.6114 + 0.01; -- The Desolate Host, 25
UPDATE `creature_template` SET `HealthModifier` = 413.550415 WHERE `entry` = 1619072 AND `HealthModifier` BETWEEN 1248.9223 - 0.01 AND 1248.9223 + 0.01; -- The Desolate Host, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1145.53455 WHERE `entry` = 1719072 AND `HealthModifier` BETWEEN 3459.5143 - 0.01 AND 3459.5143 + 0.01; -- The Desolate Host, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 479.718414 WHERE `entry` = 118289 AND `HealthModifier` BETWEEN 1357.6031 - 0.01 AND 1357.6031 + 0.01; -- Maiden of Vigilance, 10
UPDATE `creature_template` SET `HealthModifier` = 1328.81995 WHERE `entry` = 1518289 AND `HealthModifier` BETWEEN 3760.5604 - 0.01 AND 3760.5604 + 0.01; -- Maiden of Vigilance, 25
UPDATE `creature_template` SET `HealthModifier` = 599.64801 WHERE `entry` = 1618289 AND `HealthModifier` BETWEEN 1697.0039 - 0.01 AND 1697.0039 + 0.01; -- Maiden of Vigilance, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1661.02502 WHERE `entry` = 1718289 AND `HealthModifier` BETWEEN 4700.7008 - 0.01 AND 4700.7008 + 0.01; -- Maiden of Vigilance, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 397.008392 WHERE `entry` = 116939 AND `HealthModifier` BETWEEN 1127.5038 - 0.01 AND 1127.5038 + 0.01; -- Fallen Avatar, 10
UPDATE `creature_template` SET `HealthModifier` = 1099.71326 WHERE `entry` = 1516939 AND `HealthModifier` BETWEEN 3123.1856 - 0.01 AND 3123.1856 + 0.01; -- Fallen Avatar, 25
UPDATE `creature_template` SET `HealthModifier` = 496.260498 WHERE `entry` = 1616939 AND `HealthModifier` BETWEEN 1409.3798 - 0.01 AND 1409.3798 + 0.01; -- Fallen Avatar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1374.6416 WHERE `entry` = 1716939 AND `HealthModifier` BETWEEN 3903.9821 - 0.01 AND 3903.9821 + 0.01; -- Fallen Avatar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 132.336105 WHERE `entry` = 117264 AND `HealthModifier` BETWEEN 375.8345 - 0.01 AND 375.8345 + 0.01; -- Maiden of Valor, 10
UPDATE `creature_template` SET `HealthModifier` = 366.571014 WHERE `entry` = 1517264 AND `HealthModifier` BETWEEN 1041.0617 - 0.01 AND 1041.0617 + 0.01; -- Maiden of Valor, 25
UPDATE `creature_template` SET `HealthModifier` = 165.420105 WHERE `entry` = 1617264 AND `HealthModifier` BETWEEN 469.7931 - 0.01 AND 469.7931 + 0.01; -- Maiden of Valor, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 458.213715 WHERE `entry` = 1717264 AND `HealthModifier` BETWEEN 1301.3269 - 0.01 AND 1301.3269 + 0.01; -- Maiden of Valor, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 545.886475 WHERE `entry` = 117269 AND `HealthModifier` BETWEEN 878.8772 - 0.01 AND 878.8772 + 0.01; -- Kil'jaeden, 10
UPDATE `creature_template` SET `HealthModifier` = 1512.10559 WHERE `entry` = 1517269 AND `HealthModifier` BETWEEN 2434.49 - 0.01 AND 2434.49 + 0.01; -- Kil'jaeden, 25
UPDATE `creature_template` SET `HealthModifier` = 682.358093 WHERE `entry` = 1617269 AND `HealthModifier` BETWEEN 1098.5965 - 0.01 AND 1098.5965 + 0.01; -- Kil'jaeden, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1890.13196 WHERE `entry` = 1717269 AND `HealthModifier` BETWEEN 3043.1125 - 0.01 AND 3043.1125 + 0.01; -- Kil'jaeden, 25 heroic

-- Antorus
UPDATE `creature_template` SET `HealthModifier` = 539.589294 WHERE `entry` = 122450 AND `HealthModifier` BETWEEN 620.5277 - 0.01 AND 620.5277 + 0.01; -- Garothi Worldbreaker, 10
UPDATE `creature_template` SET `HealthModifier` = 1494.66235 WHERE `entry` = 1522450 AND `HealthModifier` BETWEEN 1718.8617 - 0.01 AND 1718.8617 + 0.01; -- Garothi Worldbreaker, 25
UPDATE `creature_template` SET `HealthModifier` = 674.486572 WHERE `entry` = 1622450 AND `HealthModifier` BETWEEN 775.6596 - 0.01 AND 775.6596 + 0.01; -- Garothi Worldbreaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1868.328 WHERE `entry` = 1722450 AND `HealthModifier` BETWEEN 2148.5772 - 0.01 AND 2148.5772 + 0.01; -- Garothi Worldbreaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 575.56189 WHERE `entry` = 122477 AND `HealthModifier` BETWEEN 972.6996 - 0.01 AND 972.6996 + 0.01; -- F'harg, 10
UPDATE `creature_template` SET `HealthModifier` = 1594.30652 WHERE `entry` = 1522477 AND `HealthModifier` BETWEEN 2694.378 - 0.01 AND 2694.378 + 0.01; -- F'harg, 25
UPDATE `creature_template` SET `HealthModifier` = 719.452393 WHERE `entry` = 1622477 AND `HealthModifier` BETWEEN 1215.8745 - 0.01 AND 1215.8745 + 0.01; -- F'harg, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1992.88306 WHERE `entry` = 1722477 AND `HealthModifier` BETWEEN 3367.9724 - 0.01 AND 3367.9724 + 0.01; -- F'harg, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 575.56189 WHERE `entry` = 122135 AND `HealthModifier` BETWEEN 972.6996 - 0.01 AND 972.6996 + 0.01; -- Shatug, 10
UPDATE `creature_template` SET `HealthModifier` = 1594.30652 WHERE `entry` = 1522135 AND `HealthModifier` BETWEEN 2694.378 - 0.01 AND 2694.378 + 0.01; -- Shatug, 25
UPDATE `creature_template` SET `HealthModifier` = 719.452393 WHERE `entry` = 1622135 AND `HealthModifier` BETWEEN 1215.8745 - 0.01 AND 1215.8745 + 0.01; -- Shatug, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1992.88306 WHERE `entry` = 1722135 AND `HealthModifier` BETWEEN 3367.9724 - 0.01 AND 3367.9724 + 0.01; -- Shatug, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 539.589294 WHERE `entry` = 122104 AND `HealthModifier` BETWEEN 755.425 - 0.01 AND 755.425 + 0.01; -- Portal Keeper Hasabel, 10
UPDATE `creature_template` SET `HealthModifier` = 1494.66235 WHERE `entry` = 1522104 AND `HealthModifier` BETWEEN 2092.5273 - 0.01 AND 2092.5273 + 0.01; -- Portal Keeper Hasabel, 25
UPDATE `creature_template` SET `HealthModifier` = 674.486572 WHERE `entry` = 1622104 AND `HealthModifier` BETWEEN 944.2812 - 0.01 AND 944.2812 + 0.01; -- Portal Keeper Hasabel, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1868.328 WHERE `entry` = 1722104 AND `HealthModifier` BETWEEN 2615.6592 - 0.01 AND 2615.6592 + 0.01; -- Portal Keeper Hasabel, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 539.589294 WHERE `entry` = 124158 AND `HealthModifier` BETWEEN 658.2989 - 0.01 AND 658.2989 + 0.01; -- Imonar the Soulhunter, 10
UPDATE `creature_template` SET `HealthModifier` = 1494.66235 WHERE `entry` = 1524158 AND `HealthModifier` BETWEEN 1823.4881 - 0.01 AND 1823.4881 + 0.01; -- Imonar the Soulhunter, 25
UPDATE `creature_template` SET `HealthModifier` = 674.486572 WHERE `entry` = 1624158 AND `HealthModifier` BETWEEN 822.8736 - 0.01 AND 822.8736 + 0.01; -- Imonar the Soulhunter, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1868.328 WHERE `entry` = 1724158 AND `HealthModifier` BETWEEN 2279.3602 - 0.01 AND 2279.3602 + 0.01; -- Imonar the Soulhunter, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 539.589294 WHERE `entry` = 122578 AND `HealthModifier` BETWEEN 955.0731 - 0.01 AND 955.0731 + 0.01; -- Kin'garoth, 10
UPDATE `creature_template` SET `HealthModifier` = 1494.66235 WHERE `entry` = 1522578 AND `HealthModifier` BETWEEN 2645.5524 - 0.01 AND 2645.5524 + 0.01; -- Kin'garoth, 25
UPDATE `creature_template` SET `HealthModifier` = 674.486572 WHERE `entry` = 1622578 AND `HealthModifier` BETWEEN 1193.8412 - 0.01 AND 1193.8412 + 0.01; -- Kin'garoth, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1868.328 WHERE `entry` = 1722578 AND `HealthModifier` BETWEEN 3306.9406 - 0.01 AND 3306.9406 + 0.01; -- Kin'garoth, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 521.603027 WHERE `entry` = 122366 AND `HealthModifier` BETWEEN 1559.5931 - 0.01 AND 1559.5931 + 0.01; -- Varimathras, 10
UPDATE `creature_template` SET `HealthModifier` = 1444.84033 WHERE `entry` = 1522366 AND `HealthModifier` BETWEEN 4320.0726 - 0.01 AND 4320.0726 + 0.01; -- Varimathras, 25
UPDATE `creature_template` SET `HealthModifier` = 652.003723 WHERE `entry` = 1622366 AND `HealthModifier` BETWEEN 1949.4911 - 0.01 AND 1949.4911 + 0.01; -- Varimathras, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1806.05042 WHERE `entry` = 1722366 AND `HealthModifier` BETWEEN 5400.0907 - 0.01 AND 5400.0907 + 0.01; -- Varimathras, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 593.548218 WHERE `entry` = 122467 AND `HealthModifier` BETWEEN 1038.7094 - 0.01 AND 1038.7094 + 0.01; -- Asara, Mother of Night, 10
UPDATE `creature_template` SET `HealthModifier` = 1644.12854 WHERE `entry` = 1522467 AND `HealthModifier` BETWEEN 2877.2249 - 0.01 AND 2877.2249 + 0.01; -- Asara, Mother of Night, 25
UPDATE `creature_template` SET `HealthModifier` = 741.935181 WHERE `entry` = 1622467 AND `HealthModifier` BETWEEN 1298.3866 - 0.01 AND 1298.3866 + 0.01; -- Asara, Mother of Night, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2055.16064 WHERE `entry` = 1722467 AND `HealthModifier` BETWEEN 3596.5311 - 0.01 AND 3596.5311 + 0.01; -- Asara, Mother of Night, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 593.548218 WHERE `entry` = 122468 AND `HealthModifier` BETWEEN 1038.7094 - 0.01 AND 1038.7094 + 0.01; -- Noura, Mother of Flames, 10
UPDATE `creature_template` SET `HealthModifier` = 1644.12854 WHERE `entry` = 1522468 AND `HealthModifier` BETWEEN 2877.2249 - 0.01 AND 2877.2249 + 0.01; -- Noura, Mother of Flames, 25
UPDATE `creature_template` SET `HealthModifier` = 741.935181 WHERE `entry` = 1622468 AND `HealthModifier` BETWEEN 1298.3866 - 0.01 AND 1298.3866 + 0.01; -- Noura, Mother of Flames, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2055.16064 WHERE `entry` = 1722468 AND `HealthModifier` BETWEEN 3596.5311 - 0.01 AND 3596.5311 + 0.01; -- Noura, Mother of Flames, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 593.548218 WHERE `entry` = 122469 AND `HealthModifier` BETWEEN 1038.7094 - 0.01 AND 1038.7094 + 0.01; -- Diima, Mother of Gloom, 10
UPDATE `creature_template` SET `HealthModifier` = 1644.12854 WHERE `entry` = 1522469 AND `HealthModifier` BETWEEN 2877.2249 - 0.01 AND 2877.2249 + 0.01; -- Diima, Mother of Gloom, 25
UPDATE `creature_template` SET `HealthModifier` = 741.935181 WHERE `entry` = 1622469 AND `HealthModifier` BETWEEN 1298.3866 - 0.01 AND 1298.3866 + 0.01; -- Diima, Mother of Gloom, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2055.16064 WHERE `entry` = 1722469 AND `HealthModifier` BETWEEN 3596.5311 - 0.01 AND 3596.5311 + 0.01; -- Diima, Mother of Gloom, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 647.507202 WHERE `entry` = 121975 AND `HealthModifier` BETWEEN 925.9353 - 0.01 AND 925.9353 + 0.01; -- Aggramar, 10
UPDATE `creature_template` SET `HealthModifier` = 1793.59485 WHERE `entry` = 1521975 AND `HealthModifier` BETWEEN 2564.8406 - 0.01 AND 2564.8406 + 0.01; -- Aggramar, 25
UPDATE `creature_template` SET `HealthModifier` = 809.383972 WHERE `entry` = 1621975 AND `HealthModifier` BETWEEN 1157.4191 - 0.01 AND 1157.4191 + 0.01; -- Aggramar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2241.99365 WHERE `entry` = 1721975 AND `HealthModifier` BETWEEN 3206.0509 - 0.01 AND 3206.0509 + 0.01; -- Aggramar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 611.534485 WHERE `entry` = 124828 AND `HealthModifier` BETWEEN 807.2255 - 0.01 AND 807.2255 + 0.01; -- Argus the Unmaker, 10
UPDATE `creature_template` SET `HealthModifier` = 1693.95056 WHERE `entry` = 1524828 AND `HealthModifier` BETWEEN 2236.0147 - 0.01 AND 2236.0147 + 0.01; -- Argus the Unmaker, 25
UPDATE `creature_template` SET `HealthModifier` = 764.418091 WHERE `entry` = 1624828 AND `HealthModifier` BETWEEN 1009.0319 - 0.01 AND 1009.0319 + 0.01; -- Argus the Unmaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2117.43823 WHERE `entry` = 1724828 AND `HealthModifier` BETWEEN 2795.0185 - 0.01 AND 2795.0185 + 0.01; -- Argus the Unmaker, 25 heroic

-- Throne of the Four Winds
UPDATE `creature_template` SET `HealthModifier` = 19.3810349 WHERE `entry` = 45870 AND `HealthModifier` BETWEEN 45.7392 - 0.01 AND 45.7392 + 0.01; -- Anshal, 10
UPDATE `creature_template` SET `HealthModifier` = 65.8955154 WHERE `entry` = 50103 AND `HealthModifier` BETWEEN 155.5134 - 0.01 AND 155.5134 + 0.01; -- Anshal, 25
UPDATE `creature_template` SET `HealthModifier` = 31.009655 WHERE `entry` = 50113 AND `HealthModifier` BETWEEN 73.1828 - 0.01 AND 73.1828 + 0.01; -- Anshal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 105.432823 WHERE `entry` = 50123 AND `HealthModifier` BETWEEN 248.8215 - 0.01 AND 248.8215 + 0.01; -- Anshal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 32.9477577 WHERE `entry` = 45871 AND `HealthModifier` BETWEEN 77.7567 - 0.01 AND 77.7567 + 0.01; -- Nezir, 10
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 50098 AND `HealthModifier` BETWEEN 274.4354 - 0.01 AND 274.4354 + 0.01; -- Nezir, 25
UPDATE `creature_template` SET `HealthModifier` = 52.3287926 WHERE `entry` = 50108 AND `HealthModifier` BETWEEN 123.496 - 0.01 AND 123.496 + 0.01; -- Nezir, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 186.057922 WHERE `entry` = 50118 AND `HealthModifier` BETWEEN 439.0967 - 0.01 AND 439.0967 + 0.01; -- Nezir, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 19.3810349 WHERE `entry` = 45872 AND `HealthModifier` BETWEEN 45.7392 - 0.01 AND 45.7392 + 0.01; -- Rohash, 10
UPDATE `creature_template` SET `HealthModifier` = 65.8955154 WHERE `entry` = 50095 AND `HealthModifier` BETWEEN 155.5134 - 0.01 AND 155.5134 + 0.01; -- Rohash, 25
UPDATE `creature_template` SET `HealthModifier` = 31.009655 WHERE `entry` = 50105 AND `HealthModifier` BETWEEN 73.1828 - 0.01 AND 73.1828 + 0.01; -- Rohash, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 105.432823 WHERE `entry` = 50115 AND `HealthModifier` BETWEEN 248.8215 - 0.01 AND 248.8215 + 0.01; -- Rohash, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 108.533791 WHERE `entry` = 46753 AND `HealthModifier` BETWEEN 355.9908 - 0.01 AND 355.9908 + 0.01; -- Al'Akir, 10
UPDATE `creature_template` SET `HealthModifier` = 379.868256 WHERE `entry` = 50203 AND `HealthModifier` BETWEEN 1245.9679 - 0.01 AND 1245.9679 + 0.01; -- Al'Akir, 25
UPDATE `creature_template` SET `HealthModifier` = 217.067581 WHERE `entry` = 50217 AND `HealthModifier` BETWEEN 711.9817 - 0.01 AND 711.9817 + 0.01; -- Al'Akir, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 759.736511 WHERE `entry` = 50231 AND `HealthModifier` BETWEEN 2491.9358 - 0.01 AND 2491.9358 + 0.01; -- Al'Akir, 25 heroic

-- Bastion of Twilight
UPDATE `creature_template` SET `HealthModifier` = 117.061447 WHERE `entry` = 44600 AND `HealthModifier` BETWEEN 187.2983 - 0.01 AND 187.2983 + 0.01; -- Halfus Wyrmbreaker, 10
UPDATE `creature_template` SET `HealthModifier` = 418.630341 WHERE `entry` = 46209 AND `HealthModifier` BETWEEN 669.8085 - 0.01 AND 669.8085 + 0.01; -- Halfus Wyrmbreaker, 25
UPDATE `creature_template` SET `HealthModifier` = 232.572403 WHERE `entry` = 46210 AND `HealthModifier` BETWEEN 372.1158 - 0.01 AND 372.1158 + 0.01; -- Halfus Wyrmbreaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 833.38446 WHERE `entry` = 46211 AND `HealthModifier` BETWEEN 1333.4151 - 0.01 AND 1333.4151 + 0.01; -- Halfus Wyrmbreaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 45992 AND `HealthModifier` BETWEEN 339.5557 - 0.01 AND 339.5557 + 0.01; -- Valiona, 10
UPDATE `creature_template` SET `HealthModifier` = 353.510071 WHERE `entry` = 49897 AND `HealthModifier` BETWEEN 1032.2494 - 0.01 AND 1032.2494 + 0.01; -- Valiona, 25
UPDATE `creature_template` SET `HealthModifier` = 217.067581 WHERE `entry` = 49898 AND `HealthModifier` BETWEEN 633.8373 - 0.01 AND 633.8373 + 0.01; -- Valiona, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 744.231689 WHERE `entry` = 49899 AND `HealthModifier` BETWEEN 2173.1565 - 0.01 AND 2173.1565 + 0.01; -- Valiona, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 45993 AND `HealthModifier` BETWEEN 339.5557 - 0.01 AND 339.5557 + 0.01; -- Theralion, 10
UPDATE `creature_template` SET `HealthModifier` = 353.510071 WHERE `entry` = 49903 AND `HealthModifier` BETWEEN 1032.2494 - 0.01 AND 1032.2494 + 0.01; -- Theralion, 25
UPDATE `creature_template` SET `HealthModifier` = 217.067581 WHERE `entry` = 49904 AND `HealthModifier` BETWEEN 633.8373 - 0.01 AND 633.8373 + 0.01; -- Theralion, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 744.231689 WHERE `entry` = 49905 AND `HealthModifier` BETWEEN 2173.1565 - 0.01 AND 2173.1565 + 0.01; -- Theralion, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 31.009655 WHERE `entry` = 43686 AND `HealthModifier` BETWEEN 63.2597 - 0.01 AND 63.2597 + 0.01; -- Ignacious, 10
UPDATE `creature_template` SET `HealthModifier` = 98.8432693 WHERE `entry` = 49615 AND `HealthModifier` BETWEEN 201.6403 - 0.01 AND 201.6403 + 0.01; -- Ignacious, 25
UPDATE `creature_template` SET `HealthModifier` = 57.9492912 WHERE `entry` = 49616 AND `HealthModifier` BETWEEN 118.2166 - 0.01 AND 118.2166 + 0.01; -- Ignacious, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 171.328339 WHERE `entry` = 49617 AND `HealthModifier` BETWEEN 349.5098 - 0.01 AND 349.5098 + 0.01; -- Ignacious, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 31.009655 WHERE `entry` = 43687 AND `HealthModifier` BETWEEN 63.2597 - 0.01 AND 63.2597 + 0.01; -- Feludius, 10
UPDATE `creature_template` SET `HealthModifier` = 98.8432693 WHERE `entry` = 49612 AND `HealthModifier` BETWEEN 201.6403 - 0.01 AND 201.6403 + 0.01; -- Feludius, 25
UPDATE `creature_template` SET `HealthModifier` = 57.9492912 WHERE `entry` = 49613 AND `HealthModifier` BETWEEN 118.2166 - 0.01 AND 118.2166 + 0.01; -- Feludius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 171.328339 WHERE `entry` = 49614 AND `HealthModifier` BETWEEN 349.5098 - 0.01 AND 349.5098 + 0.01; -- Feludius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 21.3191376 WHERE `entry` = 43688 AND `HealthModifier` BETWEEN 43.491 - 0.01 AND 43.491 + 0.01; -- Arion, 10
UPDATE `creature_template` SET `HealthModifier` = 65.8955154 WHERE `entry` = 49606 AND `HealthModifier` BETWEEN 134.4269 - 0.01 AND 134.4269 + 0.01; -- Arion, 25
UPDATE `creature_template` SET `HealthModifier` = 37.7930145 WHERE `entry` = 49607 AND `HealthModifier` BETWEEN 77.0977 - 0.01 AND 77.0977 + 0.01; -- Arion, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 110.859512 WHERE `entry` = 49608 AND `HealthModifier` BETWEEN 226.1534 - 0.01 AND 226.1534 + 0.01; -- Arion, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 21.3191376 WHERE `entry` = 43689 AND `HealthModifier` BETWEEN 43.491 - 0.01 AND 43.491 + 0.01; -- Terrastra, 10
UPDATE `creature_template` SET `HealthModifier` = 65.8955154 WHERE `entry` = 49609 AND `HealthModifier` BETWEEN 134.4269 - 0.01 AND 134.4269 + 0.01; -- Terrastra, 25
UPDATE `creature_template` SET `HealthModifier` = 37.7930145 WHERE `entry` = 49610 AND `HealthModifier` BETWEEN 77.0977 - 0.01 AND 77.0977 + 0.01; -- Terrastra, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 110.859512 WHERE `entry` = 49611 AND `HealthModifier` BETWEEN 226.1534 - 0.01 AND 226.1534 + 0.01; -- Terrastra, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 104.657585 WHERE `entry` = 43735 AND `HealthModifier` BETWEEN 213.5015 - 0.01 AND 213.5015 + 0.01; -- Elementium Monstrosity, 10
UPDATE `creature_template` SET `HealthModifier` = 329.47757 WHERE `entry` = 49619 AND `HealthModifier` BETWEEN 672.1342 - 0.01 AND 672.1342 + 0.01; -- Elementium Monstrosity, 25
UPDATE `creature_template` SET `HealthModifier` = 191.484619 WHERE `entry` = 49620 AND `HealthModifier` BETWEEN 390.6286 - 0.01 AND 390.6286 + 0.01; -- Elementium Monstrosity, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 564.375732 WHERE `entry` = 49621 AND `HealthModifier` BETWEEN 1151.3265 - 0.01 AND 1151.3265 + 0.01; -- Elementium Monstrosity, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 120.937653 WHERE `entry` = 43324 AND `HealthModifier` BETWEEN 305.9723 - 0.01 AND 305.9723 + 0.01; -- Cho'gall, 10
UPDATE `creature_template` SET `HealthModifier` = 365.91391 WHERE `entry` = 50131 AND `HealthModifier` BETWEEN 925.7622 - 0.01 AND 925.7622 + 0.01; -- Cho'gall, 25
UPDATE `creature_template` SET `HealthModifier` = 240.324814 WHERE `entry` = 50132 AND `HealthModifier` BETWEEN 608.0218 - 0.01 AND 608.0218 + 0.01; -- Cho'gall, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 743.456482 WHERE `entry` = 50133 AND `HealthModifier` BETWEEN 1880.9449 - 0.01 AND 1880.9449 + 0.01; -- Cho'gall, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 193.810333 WHERE `entry` = 45213 AND `HealthModifier` BETWEEN 426.3827 - 0.01 AND 426.3827 + 0.01; -- Sinestra, 10
UPDATE `creature_template` SET `HealthModifier` = 581.43103 WHERE `entry` = 49744 AND `HealthModifier` BETWEEN 1279.1483 - 0.01 AND 1279.1483 + 0.01; -- Sinestra, 25

-- Blackwing Descent
UPDATE `creature_template` SET `HealthModifier` = 120.937698 WHERE `entry` = 41570 AND `HealthModifier` BETWEEN 238.2473 - 0.01 AND 238.2473 + 0.01; -- Magmaw, 10
UPDATE `creature_template` SET `HealthModifier` = 365.91391 WHERE `entry` = 51101 AND `HealthModifier` BETWEEN 720.8504 - 0.01 AND 720.8504 + 0.01; -- Magmaw, 25
UPDATE `creature_template` SET `HealthModifier` = 177.088394 WHERE `entry` = 51102 AND `HealthModifier` BETWEEN 348.8641 - 0.01 AND 348.8641 + 0.01; -- Magmaw, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 541.61853 WHERE `entry` = 51103 AND `HealthModifier` BETWEEN 1066.9885 - 0.01 AND 1066.9885 + 0.01; -- Magmaw, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 120.937698 WHERE `entry` = 42347 AND `HealthModifier` BETWEEN 238.2473 - 0.01 AND 238.2473 + 0.01; -- Exposed Head of Magmaw, 10
UPDATE `creature_template` SET `HealthModifier` = 365.91391 WHERE `entry` = 51248 AND `HealthModifier` BETWEEN 720.8504 - 0.01 AND 720.8504 + 0.01; -- Exposed Head of Magmaw, 25
UPDATE `creature_template` SET `HealthModifier` = 177.088394 WHERE `entry` = 51249 AND `HealthModifier` BETWEEN 348.8641 - 0.01 AND 348.8641 + 0.01; -- Exposed Head of Magmaw, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 541.61853 WHERE `entry` = 51250 AND `HealthModifier` BETWEEN 1066.9885 - 0.01 AND 1066.9885 + 0.01; -- Exposed Head of Magmaw, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 120.937698 WHERE `entry` = 48270 AND `HealthModifier` BETWEEN 238.2473 - 0.01 AND 238.2473 + 0.01; -- Exposed Head of Magmaw, 10
UPDATE `creature_template` SET `HealthModifier` = 365.91391 WHERE `entry` = 51251 AND `HealthModifier` BETWEEN 720.8504 - 0.01 AND 720.8504 + 0.01; -- Exposed Head of Magmaw, 25
UPDATE `creature_template` SET `HealthModifier` = 177.088394 WHERE `entry` = 51252 AND `HealthModifier` BETWEEN 348.8641 - 0.01 AND 348.8641 + 0.01; -- Exposed Head of Magmaw, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 541.61853 WHERE `entry` = 51253 AND `HealthModifier` BETWEEN 1066.9885 - 0.01 AND 1066.9885 + 0.01; -- Exposed Head of Magmaw, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 42166 AND `HealthModifier` BETWEEN 176.755 - 0.01 AND 176.755 + 0.01; -- Arcanotron, 10
UPDATE `creature_template` SET `HealthModifier` = 358.161499 WHERE `entry` = 49056 AND `HealthModifier` BETWEEN 544.4055 - 0.01 AND 544.4055 + 0.01; -- Arcanotron, 25
UPDATE `creature_template` SET `HealthModifier` = 167.452103 WHERE `entry` = 49057 AND `HealthModifier` BETWEEN 254.5272 - 0.01 AND 254.5272 + 0.01; -- Arcanotron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 512.822205 WHERE `entry` = 49058 AND `HealthModifier` BETWEEN 779.4898 - 0.01 AND 779.4898 + 0.01; -- Arcanotron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 42179 AND `HealthModifier` BETWEEN 176.755 - 0.01 AND 176.755 + 0.01; -- Electron, 10
UPDATE `creature_template` SET `HealthModifier` = 358.161499 WHERE `entry` = 49047 AND `HealthModifier` BETWEEN 544.4055 - 0.01 AND 544.4055 + 0.01; -- Electron, 25
UPDATE `creature_template` SET `HealthModifier` = 167.452103 WHERE `entry` = 49048 AND `HealthModifier` BETWEEN 254.5272 - 0.01 AND 254.5272 + 0.01; -- Electron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 512.822205 WHERE `entry` = 49049 AND `HealthModifier` BETWEEN 779.4898 - 0.01 AND 779.4898 + 0.01; -- Electron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 42178 AND `HealthModifier` BETWEEN 176.755 - 0.01 AND 176.755 + 0.01; -- Magmatron, 10
UPDATE `creature_template` SET `HealthModifier` = 358.161499 WHERE `entry` = 49053 AND `HealthModifier` BETWEEN 544.4055 - 0.01 AND 544.4055 + 0.01; -- Magmatron, 25
UPDATE `creature_template` SET `HealthModifier` = 167.452103 WHERE `entry` = 49054 AND `HealthModifier` BETWEEN 254.5272 - 0.01 AND 254.5272 + 0.01; -- Magmatron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 512.822205 WHERE `entry` = 49055 AND `HealthModifier` BETWEEN 779.4898 - 0.01 AND 779.4898 + 0.01; -- Magmatron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 116.286201 WHERE `entry` = 42180 AND `HealthModifier` BETWEEN 176.755 - 0.01 AND 176.755 + 0.01; -- Toxitron, 10
UPDATE `creature_template` SET `HealthModifier` = 358.161499 WHERE `entry` = 49050 AND `HealthModifier` BETWEEN 544.4055 - 0.01 AND 544.4055 + 0.01; -- Toxitron, 25
UPDATE `creature_template` SET `HealthModifier` = 167.452103 WHERE `entry` = 49051 AND `HealthModifier` BETWEEN 254.5272 - 0.01 AND 254.5272 + 0.01; -- Toxitron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 512.822205 WHERE `entry` = 49052 AND `HealthModifier` BETWEEN 779.4898 - 0.01 AND 779.4898 + 0.01; -- Toxitron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 89.1528015 WHERE `entry` = 41378 AND `HealthModifier` BETWEEN 309.3602 - 0.01 AND 309.3602 + 0.01; -- Maloriak, 10
UPDATE `creature_template` SET `HealthModifier` = 310.096497 WHERE `entry` = 49974 AND `HealthModifier` BETWEEN 1076.0348 - 0.01 AND 1076.0348 + 0.01; -- Maloriak, 25
UPDATE `creature_template` SET `HealthModifier` = 156.288696 WHERE `entry` = 49980 AND `HealthModifier` BETWEEN 542.3218 - 0.01 AND 542.3218 + 0.01; -- Maloriak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 547.010315 WHERE `entry` = 49986 AND `HealthModifier` BETWEEN 1898.1258 - 0.01 AND 1898.1258 + 0.01; -- Maloriak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 117.8367 WHERE `entry` = 41442 AND `HealthModifier` BETWEEN 348.7966 - 0.01 AND 348.7966 + 0.01; -- Atramedes, 10
UPDATE `creature_template` SET `HealthModifier` = 353.510101 WHERE `entry` = 49583 AND `HealthModifier` BETWEEN 1046.3899 - 0.01 AND 1046.3899 + 0.01; -- Atramedes, 25
UPDATE `creature_template` SET `HealthModifier` = 159.079498 WHERE `entry` = 49584 AND `HealthModifier` BETWEEN 470.8753 - 0.01 AND 470.8753 + 0.01; -- Atramedes, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 477.238586 WHERE `entry` = 49585 AND `HealthModifier` BETWEEN 1412.6262 - 0.01 AND 1412.6262 + 0.01; -- Atramedes, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 93.4166031 WHERE `entry` = 43296 AND `HealthModifier` BETWEEN 326.0239 - 0.01 AND 326.0239 + 0.01; -- Chimaeron, 10
UPDATE `creature_template` SET `HealthModifier` = 327.151886 WHERE `entry` = 47774 AND `HealthModifier` BETWEEN 1141.7601 - 0.01 AND 1141.7601 + 0.01; -- Chimaeron, 25
UPDATE `creature_template` SET `HealthModifier` = 163.575897 WHERE `entry` = 47775 AND `HealthModifier` BETWEEN 570.8799 - 0.01 AND 570.8799 + 0.01; -- Chimaeron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 572.128113 WHERE `entry` = 47776 AND `HealthModifier` BETWEEN 1996.7271 - 0.01 AND 1996.7271 + 0.01; -- Chimaeron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 102.719498 WHERE `entry` = 41376 AND `HealthModifier` BETWEEN 410.878 - 0.01 AND 410.878 + 0.01; -- Nefarian, 10
UPDATE `creature_template` SET `HealthModifier` = 359.712006 WHERE `entry` = 51104 AND `HealthModifier` BETWEEN 1438.848 - 0.01 AND 1438.848 + 0.01; -- Nefarian, 25
UPDATE `creature_template` SET `HealthModifier` = 231.797195 WHERE `entry` = 51105 AND `HealthModifier` BETWEEN 927.1888 - 0.01 AND 927.1888 + 0.01; -- Nefarian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 809.35199 WHERE `entry` = 51106 AND `HealthModifier` BETWEEN 3237.408 - 0.01 AND 3237.408 + 0.01; -- Nefarian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 25.1952991 WHERE `entry` = 41270 AND `HealthModifier` BETWEEN 100.7812 - 0.01 AND 100.7812 + 0.01; -- Onyxia, 10
UPDATE `creature_template` SET `HealthModifier` = 89.1528015 WHERE `entry` = 51116 AND `HealthModifier` BETWEEN 356.6112 - 0.01 AND 356.6112 + 0.01; -- Onyxia, 25
UPDATE `creature_template` SET `HealthModifier` = 44.5764008 WHERE `entry` = 51117 AND `HealthModifier` BETWEEN 178.3056 - 0.01 AND 178.3056 + 0.01; -- Onyxia, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 156.986404 WHERE `entry` = 51118 AND `HealthModifier` BETWEEN 627.9456 - 0.01 AND 627.9456 + 0.01; -- Onyxia, 25 heroic

-- Props that only stand or lie there: no fighting along
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 112307 AND `AIName` = 'NullCreatureAI'; -- Cosmetic Nightmare Tentacle, Emerald Nightmare
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 117783 AND `AIName` = 'NullCreatureAI'; -- Gripping Tentacle, Trial of Valor
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 117784 AND `AIName` = 'NullCreatureAI'; -- Gripping Tentacle, Trial of Valor
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 121024 AND `AIName` = 'NullCreatureAI'; -- Felguard Invader (lies dead), Tomb of Sargeras
