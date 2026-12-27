-- Longer raid boss fights (Broken Isles and Cataclysm raids): more health, two to four minutes for ten bots; all four modes of a boss alike
-- Measured with ten bots on normal, 12-24 to 12-26. Calculated only: Sinestra, Maloriak, Atramedes, Nefarian and Onyxia.
-- High Botanist Tel'arn on 25 heroic gets a little less: the client shows no health above 2,147 million.
-- For the database acore_world. Can be run again. Takes effect at the next restart.

-- Emerald Nightmare
UPDATE `creature_template` SET `HealthModifier` = 889.5438 WHERE `entry` = 102672 AND `HealthModifier` BETWEEN 458.52771 - 0.01 AND 458.52771 + 0.01; -- Nythendra, 10
UPDATE `creature_template` SET `HealthModifier` = 2464.0361 WHERE `entry` = 1502672 AND `HealthModifier` BETWEEN 1270.1217 - 0.01 AND 1270.1217 + 0.01; -- Nythendra, 25
UPDATE `creature_template` SET `HealthModifier` = 1111.9296 WHERE `entry` = 1602672 AND `HealthModifier` BETWEEN 573.159607 - 0.01 AND 573.159607 + 0.01; -- Nythendra, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3080.0453 WHERE `entry` = 1702672 AND `HealthModifier` BETWEEN 1587.65222 - 0.01 AND 1587.65222 + 0.01; -- Nythendra, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 621.0967 WHERE `entry` = 106087 AND `HealthModifier` BETWEEN 416.843414 - 0.01 AND 416.843414 + 0.01; -- Elerethe Renferal, 10
UPDATE `creature_template` SET `HealthModifier` = 1720.4378 WHERE `entry` = 1506087 AND `HealthModifier` BETWEEN 1154.65625 - 0.01 AND 1154.65625 + 0.01; -- Elerethe Renferal, 25
UPDATE `creature_template` SET `HealthModifier` = 776.3708 WHERE `entry` = 1606087 AND `HealthModifier` BETWEEN 521.054199 - 0.01 AND 521.054199 + 0.01; -- Elerethe Renferal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2150.5473 WHERE `entry` = 1706087 AND `HealthModifier` BETWEEN 1443.32031 - 0.01 AND 1443.32031 + 0.01; -- Elerethe Renferal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1293.3262 WHERE `entry` = 100497 AND `HealthModifier` BETWEEN 361.264313 - 0.01 AND 361.264313 + 0.01; -- Ursoc, 10
UPDATE `creature_template` SET `HealthModifier` = 3582.5135 WHERE `entry` = 1500497 AND `HealthModifier` BETWEEN 1000.70209 - 0.01 AND 1000.70209 + 0.01; -- Ursoc, 25
UPDATE `creature_template` SET `HealthModifier` = 1616.6579 WHERE `entry` = 1600497 AND `HealthModifier` BETWEEN 451.580414 - 0.01 AND 451.580414 + 0.01; -- Ursoc, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4478.1417 WHERE `entry` = 1700497 AND `HealthModifier` BETWEEN 1250.87756 - 0.01 AND 1250.87756 + 0.01; -- Ursoc, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1351.684 WHERE `entry` = 102679 AND `HealthModifier` BETWEEN 444.632904 - 0.01 AND 444.632904 + 0.01; -- Ysondre, 10
UPDATE `creature_template` SET `HealthModifier` = 3744.1645 WHERE `entry` = 1502679 AND `HealthModifier` BETWEEN 1231.63306 - 0.01 AND 1231.63306 + 0.01; -- Ysondre, 25
UPDATE `creature_template` SET `HealthModifier` = 1689.6049 WHERE `entry` = 1602679 AND `HealthModifier` BETWEEN 555.791077 - 0.01 AND 555.791077 + 0.01; -- Ysondre, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4680.2058 WHERE `entry` = 1702679 AND `HealthModifier` BETWEEN 1539.54138 - 0.01 AND 1539.54138 + 0.01; -- Ysondre, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1351.684 WHERE `entry` = 102683 AND `HealthModifier` BETWEEN 444.632904 - 0.01 AND 444.632904 + 0.01; -- Emeriss, 10
UPDATE `creature_template` SET `HealthModifier` = 3744.1645 WHERE `entry` = 1502683 AND `HealthModifier` BETWEEN 1231.63306 - 0.01 AND 1231.63306 + 0.01; -- Emeriss, 25
UPDATE `creature_template` SET `HealthModifier` = 1689.6049 WHERE `entry` = 1602683 AND `HealthModifier` BETWEEN 555.791077 - 0.01 AND 555.791077 + 0.01; -- Emeriss, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4680.2058 WHERE `entry` = 1702683 AND `HealthModifier` BETWEEN 1539.54138 - 0.01 AND 1539.54138 + 0.01; -- Emeriss, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1351.684 WHERE `entry` = 102682 AND `HealthModifier` BETWEEN 444.632904 - 0.01 AND 444.632904 + 0.01; -- Lethon, 10
UPDATE `creature_template` SET `HealthModifier` = 3744.1645 WHERE `entry` = 1502682 AND `HealthModifier` BETWEEN 1231.63306 - 0.01 AND 1231.63306 + 0.01; -- Lethon, 25
UPDATE `creature_template` SET `HealthModifier` = 1689.6049 WHERE `entry` = 1602682 AND `HealthModifier` BETWEEN 555.791077 - 0.01 AND 555.791077 + 0.01; -- Lethon, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4680.2058 WHERE `entry` = 1702682 AND `HealthModifier` BETWEEN 1539.54138 - 0.01 AND 1539.54138 + 0.01; -- Lethon, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1351.684 WHERE `entry` = 102681 AND `HealthModifier` BETWEEN 444.632904 - 0.01 AND 444.632904 + 0.01; -- Taerar, 10
UPDATE `creature_template` SET `HealthModifier` = 3744.1645 WHERE `entry` = 1502681 AND `HealthModifier` BETWEEN 1231.63306 - 0.01 AND 1231.63306 + 0.01; -- Taerar, 25
UPDATE `creature_template` SET `HealthModifier` = 1689.6049 WHERE `entry` = 1602681 AND `HealthModifier` BETWEEN 555.791077 - 0.01 AND 555.791077 + 0.01; -- Taerar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4680.2058 WHERE `entry` = 1702681 AND `HealthModifier` BETWEEN 1539.54138 - 0.01 AND 1539.54138 + 0.01; -- Taerar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1146.3194 WHERE `entry` = 104636 AND `HealthModifier` BETWEEN 416.843414 - 0.01 AND 416.843414 + 0.01; -- Cenarius, 10
UPDATE `creature_template` SET `HealthModifier` = 3175.3047 WHERE `entry` = 1504636 AND `HealthModifier` BETWEEN 1154.65625 - 0.01 AND 1154.65625 + 0.01; -- Cenarius, 25
UPDATE `creature_template` SET `HealthModifier` = 1432.899 WHERE `entry` = 1604636 AND `HealthModifier` BETWEEN 521.054199 - 0.01 AND 521.054199 + 0.01; -- Cenarius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3969.1309 WHERE `entry` = 1704636 AND `HealthModifier` BETWEEN 1443.32031 - 0.01 AND 1443.32031 + 0.01; -- Cenarius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1552.3246 WHERE `entry` = 103769 AND `HealthModifier` BETWEEN 583.580688 - 0.01 AND 583.580688 + 0.01; -- Xavius, 10
UPDATE `creature_template` SET `HealthModifier` = 4299.9394 WHERE `entry` = 1503769 AND `HealthModifier` BETWEEN 1616.51855 - 0.01 AND 1616.51855 + 0.01; -- Xavius, 25
UPDATE `creature_template` SET `HealthModifier` = 1940.4059 WHERE `entry` = 1603769 AND `HealthModifier` BETWEEN 729.475891 - 0.01 AND 729.475891 + 0.01; -- Xavius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5374.9242 WHERE `entry` = 1703769 AND `HealthModifier` BETWEEN 2020.64819 - 0.01 AND 2020.64819 + 0.01; -- Xavius, 25 heroic

-- Trial of Valor
UPDATE `creature_template` SET `HealthModifier` = 591.8025 WHERE `entry` = 114263 AND `HealthModifier` BETWEEN 369.876587 - 0.01 AND 369.876587 + 0.01; -- Odyn, 10
UPDATE `creature_template` SET `HealthModifier` = 1639.2932 WHERE `entry` = 1514263 AND `HealthModifier` BETWEEN 1024.55823 - 0.01 AND 1024.55823 + 0.01; -- Odyn, 25
UPDATE `creature_template` SET `HealthModifier` = 739.7533 WHERE `entry` = 1614263 AND `HealthModifier` BETWEEN 462.345795 - 0.01 AND 462.345795 + 0.01; -- Odyn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2049.1164 WHERE `entry` = 1714263 AND `HealthModifier` BETWEEN 1280.69775 - 0.01 AND 1280.69775 + 0.01; -- Odyn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 189.3768 WHERE `entry` = 114361 AND `HealthModifier` BETWEEN 118.360497 - 0.01 AND 118.360497 + 0.01; -- Hymdall, 10
UPDATE `creature_template` SET `HealthModifier` = 524.5738 WHERE `entry` = 1514361 AND `HealthModifier` BETWEEN 327.858612 - 0.01 AND 327.858612 + 0.01; -- Hymdall, 25
UPDATE `creature_template` SET `HealthModifier` = 236.721 WHERE `entry` = 1614361 AND `HealthModifier` BETWEEN 147.950607 - 0.01 AND 147.950607 + 0.01; -- Hymdall, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 655.7171 WHERE `entry` = 1714361 AND `HealthModifier` BETWEEN 409.823212 - 0.01 AND 409.823212 + 0.01; -- Hymdall, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 189.3768 WHERE `entry` = 114360 AND `HealthModifier` BETWEEN 118.360497 - 0.01 AND 118.360497 + 0.01; -- Hyrja, 10
UPDATE `creature_template` SET `HealthModifier` = 524.5738 WHERE `entry` = 1514360 AND `HealthModifier` BETWEEN 327.858612 - 0.01 AND 327.858612 + 0.01; -- Hyrja, 25
UPDATE `creature_template` SET `HealthModifier` = 236.721 WHERE `entry` = 1614360 AND `HealthModifier` BETWEEN 147.950607 - 0.01 AND 147.950607 + 0.01; -- Hyrja, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 655.7171 WHERE `entry` = 1714360 AND `HealthModifier` BETWEEN 409.823212 - 0.01 AND 409.823212 + 0.01; -- Hyrja, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1505.9897 WHERE `entry` = 114323 AND `HealthModifier` BETWEEN 429.056885 - 0.01 AND 429.056885 + 0.01; -- Guarm, 10
UPDATE `creature_template` SET `HealthModifier` = 4171.5913 WHERE `entry` = 1514323 AND `HealthModifier` BETWEEN 1188.48755 - 0.01 AND 1188.48755 + 0.01; -- Guarm, 25
UPDATE `creature_template` SET `HealthModifier` = 1882.4871 WHERE `entry` = 1614323 AND `HealthModifier` BETWEEN 536.321106 - 0.01 AND 536.321106 + 0.01; -- Guarm, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5214.4893 WHERE `entry` = 1714323 AND `HealthModifier` BETWEEN 1485.6095 - 0.01 AND 1485.6095 + 0.01; -- Guarm, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 952.0626 WHERE `entry` = 114537 AND `HealthModifier` BETWEEN 488.237213 - 0.01 AND 488.237213 + 0.01; -- Helya, 10
UPDATE `creature_template` SET `HealthModifier` = 2637.2131 WHERE `entry` = 1514537 AND `HealthModifier` BETWEEN 1352.41699 - 0.01 AND 1352.41699 + 0.01; -- Helya, 25
UPDATE `creature_template` SET `HealthModifier` = 1190.0782 WHERE `entry` = 1614537 AND `HealthModifier` BETWEEN 610.296509 - 0.01 AND 610.296509 + 0.01; -- Helya, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3296.5164 WHERE `entry` = 1714537 AND `HealthModifier` BETWEEN 1690.52124 - 0.01 AND 1690.52124 + 0.01; -- Helya, 25 heroic

-- The Nighthold
UPDATE `creature_template` SET `HealthModifier` = 680.5215 WHERE `entry` = 102263 AND `HealthModifier` BETWEEN 469.325195 - 0.01 AND 469.325195 + 0.01; -- Skorpyron, 10
UPDATE `creature_template` SET `HealthModifier` = 1885.0446 WHERE `entry` = 1502263 AND `HealthModifier` BETWEEN 1300.03076 - 0.01 AND 1300.03076 + 0.01; -- Skorpyron, 25
UPDATE `creature_template` SET `HealthModifier` = 850.6519 WHERE `entry` = 1602263 AND `HealthModifier` BETWEEN 586.656494 - 0.01 AND 586.656494 + 0.01; -- Skorpyron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2356.3058 WHERE `entry` = 1702263 AND `HealthModifier` BETWEEN 1625.03845 - 0.01 AND 1625.03845 + 0.01; -- Skorpyron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1115.1169 WHERE `entry` = 104415 AND `HealthModifier` BETWEEN 516.257812 - 0.01 AND 516.257812 + 0.01; -- Chronomatic Anomaly, 10
UPDATE `creature_template` SET `HealthModifier` = 3088.8736 WHERE `entry` = 1504415 AND `HealthModifier` BETWEEN 1430.03406 - 0.01 AND 1430.03406 + 0.01; -- Chronomatic Anomaly, 25
UPDATE `creature_template` SET `HealthModifier` = 1393.896 WHERE `entry` = 1604415 AND `HealthModifier` BETWEEN 645.322205 - 0.01 AND 645.322205 + 0.01; -- Chronomatic Anomaly, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3861.092 WHERE `entry` = 1704415 AND `HealthModifier` BETWEEN 1787.5426 - 0.01 AND 1787.5426 + 0.01; -- Chronomatic Anomaly, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1027.353 WHERE `entry` = 104288 AND `HealthModifier` BETWEEN 516.257812 - 0.01 AND 516.257812 + 0.01; -- Trilliax, 10
UPDATE `creature_template` SET `HealthModifier` = 2845.7678 WHERE `entry` = 1504288 AND `HealthModifier` BETWEEN 1430.03406 - 0.01 AND 1430.03406 + 0.01; -- Trilliax, 25
UPDATE `creature_template` SET `HealthModifier` = 1284.1912 WHERE `entry` = 1604288 AND `HealthModifier` BETWEEN 645.322205 - 0.01 AND 645.322205 + 0.01; -- Trilliax, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3557.2098 WHERE `entry` = 1704288 AND `HealthModifier` BETWEEN 1787.5426 - 0.01 AND 1787.5426 + 0.01; -- Trilliax, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1290.6445 WHERE `entry` = 104881 AND `HealthModifier` BETWEEN 516.257812 - 0.01 AND 516.257812 + 0.01; -- Spellblade Aluriel, 10
UPDATE `creature_template` SET `HealthModifier` = 3575.0851 WHERE `entry` = 1504881 AND `HealthModifier` BETWEEN 1430.03406 - 0.01 AND 1430.03406 + 0.01; -- Spellblade Aluriel, 25
UPDATE `creature_template` SET `HealthModifier` = 1613.3055 WHERE `entry` = 1604881 AND `HealthModifier` BETWEEN 645.322205 - 0.01 AND 645.322205 + 0.01; -- Spellblade Aluriel, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4468.8565 WHERE `entry` = 1704881 AND `HealthModifier` BETWEEN 1787.5426 - 0.01 AND 1787.5426 + 0.01; -- Spellblade Aluriel, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 984.0185 WHERE `entry` = 103685 AND `HealthModifier` BETWEEN 531.901917 - 0.01 AND 531.901917 + 0.01; -- Tichondrius, 10
UPDATE `creature_template` SET `HealthModifier` = 2725.7313 WHERE `entry` = 1503685 AND `HealthModifier` BETWEEN 1473.36829 - 0.01 AND 1473.36829 + 0.01; -- Tichondrius, 25
UPDATE `creature_template` SET `HealthModifier` = 1230.0232 WHERE `entry` = 1603685 AND `HealthModifier` BETWEEN 664.87738 - 0.01 AND 664.87738 + 0.01; -- Tichondrius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3407.1641 WHERE `entry` = 1703685 AND `HealthModifier` BETWEEN 1841.71033 - 0.01 AND 1841.71033 + 0.01; -- Tichondrius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1383.7273 WHERE `entry` = 101002 AND `HealthModifier` BETWEEN 453.681091 - 0.01 AND 453.681091 + 0.01; -- Krosus, 10
UPDATE `creature_template` SET `HealthModifier` = 3832.9248 WHERE `entry` = 1501002 AND `HealthModifier` BETWEEN 1256.69666 - 0.01 AND 1256.69666 + 0.01; -- Krosus, 25
UPDATE `creature_template` SET `HealthModifier` = 1729.6592 WHERE `entry` = 1601002 AND `HealthModifier` BETWEEN 567.101379 - 0.01 AND 567.101379 + 0.01; -- Krosus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4791.1561 WHERE `entry` = 1701002 AND `HealthModifier` BETWEEN 1570.87085 - 0.01 AND 1570.87085 + 0.01; -- Krosus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1688.163 WHERE `entry` = 104528 AND `HealthModifier` BETWEEN 516.257812 - 0.01 AND 516.257812 + 0.01; -- High Botanist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 4676.2114 WHERE `entry` = 1504528 AND `HealthModifier` BETWEEN 1430.03406 - 0.01 AND 1430.03406 + 0.01; -- High Botanist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 2110.2036 WHERE `entry` = 1604528 AND `HealthModifier` BETWEEN 645.322205 - 0.01 AND 645.322205 + 0.01; -- High Botanist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4844.2405 WHERE `entry` = 1704528 AND `HealthModifier` BETWEEN 1787.5426 - 0.01 AND 1787.5426 + 0.01; -- High Botanist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1616.8953 WHERE `entry` = 109038 AND `HealthModifier` BETWEEN 494.463409 - 0.01 AND 494.463409 + 0.01; -- Solarist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 4478.7999 WHERE `entry` = 1509038 AND `HealthModifier` BETWEEN 1369.66357 - 0.01 AND 1369.66357 + 0.01; -- Solarist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 2021.1193 WHERE `entry` = 1609038 AND `HealthModifier` BETWEEN 618.079285 - 0.01 AND 618.079285 + 0.01; -- Solarist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4639.7354 WHERE `entry` = 1709038 AND `HealthModifier` BETWEEN 1712.07947 - 0.01 AND 1712.07947 + 0.01; -- Solarist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1616.8953 WHERE `entry` = 109041 AND `HealthModifier` BETWEEN 494.463409 - 0.01 AND 494.463409 + 0.01; -- Naturalist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 4478.7999 WHERE `entry` = 1509041 AND `HealthModifier` BETWEEN 1369.66357 - 0.01 AND 1369.66357 + 0.01; -- Naturalist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 2021.1193 WHERE `entry` = 1609041 AND `HealthModifier` BETWEEN 618.079285 - 0.01 AND 618.079285 + 0.01; -- Naturalist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4639.7354 WHERE `entry` = 1709041 AND `HealthModifier` BETWEEN 1712.07947 - 0.01 AND 1712.07947 + 0.01; -- Naturalist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 2625.0155 WHERE `entry` = 109040 AND `HealthModifier` BETWEEN 802.757019 - 0.01 AND 802.757019 + 0.01; -- Arcanist Tel'arn, 10
UPDATE `creature_template` SET `HealthModifier` = 7271.2929 WHERE `entry` = 1509040 AND `HealthModifier` BETWEEN 2223.63696 - 0.01 AND 2223.63696 + 0.01; -- Arcanist Tel'arn, 25
UPDATE `creature_template` SET `HealthModifier` = 3281.2692 WHERE `entry` = 1609040 AND `HealthModifier` BETWEEN 1003.44623 - 0.01 AND 1003.44623 + 0.01; -- Arcanist Tel'arn, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 7532.57 WHERE `entry` = 1709040 AND `HealthModifier` BETWEEN 2779.54614 - 0.01 AND 2779.54614 + 0.01; -- Arcanist Tel'arn, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1600.3992 WHERE `entry` = 103758 AND `HealthModifier` BETWEEN 516.257812 - 0.01 AND 516.257812 + 0.01; -- Star Augur Etraeus, 10
UPDATE `creature_template` SET `HealthModifier` = 4433.1056 WHERE `entry` = 1503758 AND `HealthModifier` BETWEEN 1430.03406 - 0.01 AND 1430.03406 + 0.01; -- Star Augur Etraeus, 25
UPDATE `creature_template` SET `HealthModifier` = 2000.4988 WHERE `entry` = 1603758 AND `HealthModifier` BETWEEN 645.322205 - 0.01 AND 645.322205 + 0.01; -- Star Augur Etraeus, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5541.3821 WHERE `entry` = 1703758 AND `HealthModifier` BETWEEN 1787.5426 - 0.01 AND 1787.5426 + 0.01; -- Star Augur Etraeus, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 341.6688 WHERE `entry` = 106643 AND `HealthModifier` BETWEEN 203.374298 - 0.01 AND 203.374298 + 0.01; -- Elisande, 10
UPDATE `creature_template` SET `HealthModifier` = 946.4226 WHERE `entry` = 1506643 AND `HealthModifier` BETWEEN 563.346802 - 0.01 AND 563.346802 + 0.01; -- Elisande, 25
UPDATE `creature_template` SET `HealthModifier` = 427.0861 WHERE `entry` = 1606643 AND `HealthModifier` BETWEEN 254.217896 - 0.01 AND 254.217896 + 0.01; -- Elisande, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1183.0282 WHERE `entry` = 1706643 AND `HealthModifier` BETWEEN 704.183472 - 0.01 AND 704.183472 + 0.01; -- Elisande, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 792.221 WHERE `entry` = 104154 AND `HealthModifier` BETWEEN 375.460205 - 0.01 AND 375.460205 + 0.01; -- Gul'dan, 10
UPDATE `creature_template` SET `HealthModifier` = 2194.4523 WHERE `entry` = 1504154 AND `HealthModifier` BETWEEN 1040.02478 - 0.01 AND 1040.02478 + 0.01; -- Gul'dan, 25
UPDATE `creature_template` SET `HealthModifier` = 990.2762 WHERE `entry` = 1604154 AND `HealthModifier` BETWEEN 469.325195 - 0.01 AND 469.325195 + 0.01; -- Gul'dan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2743.0652 WHERE `entry` = 1704154 AND `HealthModifier` BETWEEN 1300.03088 - 0.01 AND 1300.03088 + 0.01; -- Gul'dan, 25 heroic

-- Tomb of Sargeras
UPDATE `creature_template` SET `HealthModifier` = 967.708 WHERE `entry` = 115844 AND `HealthModifier` BETWEEN 496.260498 - 0.01 AND 496.260498 + 0.01; -- Goroth, 10
UPDATE `creature_template` SET `HealthModifier` = 2680.5511 WHERE `entry` = 1515844 AND `HealthModifier` BETWEEN 1374.6416 - 0.01 AND 1374.6416 + 0.01; -- Goroth, 25
UPDATE `creature_template` SET `HealthModifier` = 1209.635 WHERE `entry` = 1615844 AND `HealthModifier` BETWEEN 620.325623 - 0.01 AND 620.325623 + 0.01; -- Goroth, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3350.6889 WHERE `entry` = 1715844 AND `HealthModifier` BETWEEN 1718.302 - 0.01 AND 1718.302 + 0.01; -- Goroth, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 989.8742 WHERE `entry` = 116689 AND `HealthModifier` BETWEEN 529.344482 - 0.01 AND 529.344482 + 0.01; -- Atrigan, 10
UPDATE `creature_template` SET `HealthModifier` = 2741.9516 WHERE `entry` = 1516689 AND `HealthModifier` BETWEEN 1466.2843 - 0.01 AND 1466.2843 + 0.01; -- Atrigan, 25
UPDATE `creature_template` SET `HealthModifier` = 1237.3427 WHERE `entry` = 1616689 AND `HealthModifier` BETWEEN 661.680603 - 0.01 AND 661.680603 + 0.01; -- Atrigan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3427.4395 WHERE `entry` = 1716689 AND `HealthModifier` BETWEEN 1832.85535 - 0.01 AND 1832.85535 + 0.01; -- Atrigan, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 989.8742 WHERE `entry` = 116691 AND `HealthModifier` BETWEEN 529.344482 - 0.01 AND 529.344482 + 0.01; -- Belac, 10
UPDATE `creature_template` SET `HealthModifier` = 2741.9516 WHERE `entry` = 1516691 AND `HealthModifier` BETWEEN 1466.2843 - 0.01 AND 1466.2843 + 0.01; -- Belac, 25
UPDATE `creature_template` SET `HealthModifier` = 1237.3427 WHERE `entry` = 1616691 AND `HealthModifier` BETWEEN 661.680603 - 0.01 AND 661.680603 + 0.01; -- Belac, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3427.4395 WHERE `entry` = 1716691 AND `HealthModifier` BETWEEN 1832.85535 - 0.01 AND 1832.85535 + 0.01; -- Belac, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 852.2446 WHERE `entry` = 116407 AND `HealthModifier` BETWEEN 463.176392 - 0.01 AND 463.176392 + 0.01; -- Harjatan, 10
UPDATE `creature_template` SET `HealthModifier` = 2360.7175 WHERE `entry` = 1516407 AND `HealthModifier` BETWEEN 1282.99866 - 0.01 AND 1282.99866 + 0.01; -- Harjatan, 25
UPDATE `creature_template` SET `HealthModifier` = 1065.3058 WHERE `entry` = 1616407 AND `HealthModifier` BETWEEN 578.97052 - 0.01 AND 578.97052 + 0.01; -- Harjatan, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2950.8969 WHERE `entry` = 1716407 AND `HealthModifier` BETWEEN 1603.74829 - 0.01 AND 1603.74829 + 0.01; -- Harjatan, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1097.2318 WHERE `entry` = 118523 AND `HealthModifier` BETWEEN 545.886475 - 0.01 AND 545.886475 + 0.01; -- Huntress Kasparian, 10
UPDATE `creature_template` SET `HealthModifier` = 3039.3322 WHERE `entry` = 1518523 AND `HealthModifier` BETWEEN 1512.10559 - 0.01 AND 1512.10559 + 0.01; -- Huntress Kasparian, 25
UPDATE `creature_template` SET `HealthModifier` = 1371.5398 WHERE `entry` = 1618523 AND `HealthModifier` BETWEEN 682.358093 - 0.01 AND 682.358093 + 0.01; -- Huntress Kasparian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3799.1652 WHERE `entry` = 1718523 AND `HealthModifier` BETWEEN 1890.13196 - 0.01 AND 1890.13196 + 0.01; -- Huntress Kasparian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1097.2318 WHERE `entry` = 118374 AND `HealthModifier` BETWEEN 545.886475 - 0.01 AND 545.886475 + 0.01; -- Captain Yathae Moonstrike, 10
UPDATE `creature_template` SET `HealthModifier` = 3039.3322 WHERE `entry` = 1518374 AND `HealthModifier` BETWEEN 1512.10559 - 0.01 AND 1512.10559 + 0.01; -- Captain Yathae Moonstrike, 25
UPDATE `creature_template` SET `HealthModifier` = 1371.5398 WHERE `entry` = 1618374 AND `HealthModifier` BETWEEN 682.358093 - 0.01 AND 682.358093 + 0.01; -- Captain Yathae Moonstrike, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3799.1652 WHERE `entry` = 1718374 AND `HealthModifier` BETWEEN 1890.13196 - 0.01 AND 1890.13196 + 0.01; -- Captain Yathae Moonstrike, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1097.2318 WHERE `entry` = 118518 AND `HealthModifier` BETWEEN 545.886475 - 0.01 AND 545.886475 + 0.01; -- Priestess Lunaspyre, 10
UPDATE `creature_template` SET `HealthModifier` = 3039.3322 WHERE `entry` = 1518518 AND `HealthModifier` BETWEEN 1512.10559 - 0.01 AND 1512.10559 + 0.01; -- Priestess Lunaspyre, 25
UPDATE `creature_template` SET `HealthModifier` = 1371.5398 WHERE `entry` = 1618518 AND `HealthModifier` BETWEEN 682.358093 - 0.01 AND 682.358093 + 0.01; -- Priestess Lunaspyre, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3799.1652 WHERE `entry` = 1718518 AND `HealthModifier` BETWEEN 1890.13196 - 0.01 AND 1890.13196 + 0.01; -- Priestess Lunaspyre, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1270.4269 WHERE `entry` = 115767 AND `HealthModifier` BETWEEN 496.260498 - 0.01 AND 496.260498 + 0.01; -- Mistress Sassz'ine, 10
UPDATE `creature_template` SET `HealthModifier` = 3519.0825 WHERE `entry` = 1515767 AND `HealthModifier` BETWEEN 1374.6416 - 0.01 AND 1374.6416 + 0.01; -- Mistress Sassz'ine, 25
UPDATE `creature_template` SET `HealthModifier` = 1588.0336 WHERE `entry` = 1615767 AND `HealthModifier` BETWEEN 620.325623 - 0.01 AND 620.325623 + 0.01; -- Mistress Sassz'ine, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4398.8531 WHERE `entry` = 1715767 AND `HealthModifier` BETWEEN 1718.302 - 0.01 AND 1718.302 + 0.01; -- Mistress Sassz'ine, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 999.1377 WHERE `entry` = 118460 AND `HealthModifier` BETWEEN 330.840302 - 0.01 AND 330.840302 + 0.01; -- Engine of Souls, 10
UPDATE `creature_template` SET `HealthModifier` = 2767.6114 WHERE `entry` = 1518460 AND `HealthModifier` BETWEEN 916.427612 - 0.01 AND 916.427612 + 0.01; -- Engine of Souls, 25
UPDATE `creature_template` SET `HealthModifier` = 1248.9223 WHERE `entry` = 1618460 AND `HealthModifier` BETWEEN 413.550415 - 0.01 AND 413.550415 + 0.01; -- Engine of Souls, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3459.5143 WHERE `entry` = 1718460 AND `HealthModifier` BETWEEN 1145.53455 - 0.01 AND 1145.53455 + 0.01; -- Engine of Souls, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 999.1377 WHERE `entry` = 118462 AND `HealthModifier` BETWEEN 330.840302 - 0.01 AND 330.840302 + 0.01; -- Soul Queen Dejahna, 10
UPDATE `creature_template` SET `HealthModifier` = 2767.6114 WHERE `entry` = 1518462 AND `HealthModifier` BETWEEN 916.427612 - 0.01 AND 916.427612 + 0.01; -- Soul Queen Dejahna, 25
UPDATE `creature_template` SET `HealthModifier` = 1248.9223 WHERE `entry` = 1618462 AND `HealthModifier` BETWEEN 413.550415 - 0.01 AND 413.550415 + 0.01; -- Soul Queen Dejahna, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3459.5143 WHERE `entry` = 1718462 AND `HealthModifier` BETWEEN 1145.53455 - 0.01 AND 1145.53455 + 0.01; -- Soul Queen Dejahna, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 999.1377 WHERE `entry` = 119072 AND `HealthModifier` BETWEEN 330.840302 - 0.01 AND 330.840302 + 0.01; -- The Desolate Host, 10
UPDATE `creature_template` SET `HealthModifier` = 2767.6114 WHERE `entry` = 1519072 AND `HealthModifier` BETWEEN 916.427612 - 0.01 AND 916.427612 + 0.01; -- The Desolate Host, 25
UPDATE `creature_template` SET `HealthModifier` = 1248.9223 WHERE `entry` = 1619072 AND `HealthModifier` BETWEEN 413.550415 - 0.01 AND 413.550415 + 0.01; -- The Desolate Host, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3459.5143 WHERE `entry` = 1719072 AND `HealthModifier` BETWEEN 1145.53455 - 0.01 AND 1145.53455 + 0.01; -- The Desolate Host, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1357.6031 WHERE `entry` = 118289 AND `HealthModifier` BETWEEN 479.718414 - 0.01 AND 479.718414 + 0.01; -- Maiden of Vigilance, 10
UPDATE `creature_template` SET `HealthModifier` = 3760.5604 WHERE `entry` = 1518289 AND `HealthModifier` BETWEEN 1328.81995 - 0.01 AND 1328.81995 + 0.01; -- Maiden of Vigilance, 25
UPDATE `creature_template` SET `HealthModifier` = 1697.0039 WHERE `entry` = 1618289 AND `HealthModifier` BETWEEN 599.64801 - 0.01 AND 599.64801 + 0.01; -- Maiden of Vigilance, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 4700.7008 WHERE `entry` = 1718289 AND `HealthModifier` BETWEEN 1661.02502 - 0.01 AND 1661.02502 + 0.01; -- Maiden of Vigilance, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1127.5038 WHERE `entry` = 116939 AND `HealthModifier` BETWEEN 397.008392 - 0.01 AND 397.008392 + 0.01; -- Fallen Avatar, 10
UPDATE `creature_template` SET `HealthModifier` = 3123.1856 WHERE `entry` = 1516939 AND `HealthModifier` BETWEEN 1099.71326 - 0.01 AND 1099.71326 + 0.01; -- Fallen Avatar, 25
UPDATE `creature_template` SET `HealthModifier` = 1409.3798 WHERE `entry` = 1616939 AND `HealthModifier` BETWEEN 496.260498 - 0.01 AND 496.260498 + 0.01; -- Fallen Avatar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3903.9821 WHERE `entry` = 1716939 AND `HealthModifier` BETWEEN 1374.6416 - 0.01 AND 1374.6416 + 0.01; -- Fallen Avatar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 375.8345 WHERE `entry` = 117264 AND `HealthModifier` BETWEEN 132.336105 - 0.01 AND 132.336105 + 0.01; -- Maiden of Valor, 10
UPDATE `creature_template` SET `HealthModifier` = 1041.0617 WHERE `entry` = 1517264 AND `HealthModifier` BETWEEN 366.571014 - 0.01 AND 366.571014 + 0.01; -- Maiden of Valor, 25
UPDATE `creature_template` SET `HealthModifier` = 469.7931 WHERE `entry` = 1617264 AND `HealthModifier` BETWEEN 165.420105 - 0.01 AND 165.420105 + 0.01; -- Maiden of Valor, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1301.3269 WHERE `entry` = 1717264 AND `HealthModifier` BETWEEN 458.213715 - 0.01 AND 458.213715 + 0.01; -- Maiden of Valor, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 878.8772 WHERE `entry` = 117269 AND `HealthModifier` BETWEEN 545.886475 - 0.01 AND 545.886475 + 0.01; -- Kil'jaeden, 10
UPDATE `creature_template` SET `HealthModifier` = 2434.49 WHERE `entry` = 1517269 AND `HealthModifier` BETWEEN 1512.10559 - 0.01 AND 1512.10559 + 0.01; -- Kil'jaeden, 25
UPDATE `creature_template` SET `HealthModifier` = 1098.5965 WHERE `entry` = 1617269 AND `HealthModifier` BETWEEN 682.358093 - 0.01 AND 682.358093 + 0.01; -- Kil'jaeden, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3043.1125 WHERE `entry` = 1717269 AND `HealthModifier` BETWEEN 1890.13196 - 0.01 AND 1890.13196 + 0.01; -- Kil'jaeden, 25 heroic

-- Antorus
UPDATE `creature_template` SET `HealthModifier` = 620.5277 WHERE `entry` = 122450 AND `HealthModifier` BETWEEN 539.589294 - 0.01 AND 539.589294 + 0.01; -- Garothi Worldbreaker, 10
UPDATE `creature_template` SET `HealthModifier` = 1718.8617 WHERE `entry` = 1522450 AND `HealthModifier` BETWEEN 1494.66235 - 0.01 AND 1494.66235 + 0.01; -- Garothi Worldbreaker, 25
UPDATE `creature_template` SET `HealthModifier` = 775.6596 WHERE `entry` = 1622450 AND `HealthModifier` BETWEEN 674.486572 - 0.01 AND 674.486572 + 0.01; -- Garothi Worldbreaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2148.5772 WHERE `entry` = 1722450 AND `HealthModifier` BETWEEN 1868.328 - 0.01 AND 1868.328 + 0.01; -- Garothi Worldbreaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 972.6996 WHERE `entry` = 122477 AND `HealthModifier` BETWEEN 575.56189 - 0.01 AND 575.56189 + 0.01; -- F'harg, 10
UPDATE `creature_template` SET `HealthModifier` = 2694.378 WHERE `entry` = 1522477 AND `HealthModifier` BETWEEN 1594.30652 - 0.01 AND 1594.30652 + 0.01; -- F'harg, 25
UPDATE `creature_template` SET `HealthModifier` = 1215.8745 WHERE `entry` = 1622477 AND `HealthModifier` BETWEEN 719.452393 - 0.01 AND 719.452393 + 0.01; -- F'harg, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3367.9724 WHERE `entry` = 1722477 AND `HealthModifier` BETWEEN 1992.88306 - 0.01 AND 1992.88306 + 0.01; -- F'harg, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 972.6996 WHERE `entry` = 122135 AND `HealthModifier` BETWEEN 575.56189 - 0.01 AND 575.56189 + 0.01; -- Shatug, 10
UPDATE `creature_template` SET `HealthModifier` = 2694.378 WHERE `entry` = 1522135 AND `HealthModifier` BETWEEN 1594.30652 - 0.01 AND 1594.30652 + 0.01; -- Shatug, 25
UPDATE `creature_template` SET `HealthModifier` = 1215.8745 WHERE `entry` = 1622135 AND `HealthModifier` BETWEEN 719.452393 - 0.01 AND 719.452393 + 0.01; -- Shatug, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3367.9724 WHERE `entry` = 1722135 AND `HealthModifier` BETWEEN 1992.88306 - 0.01 AND 1992.88306 + 0.01; -- Shatug, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 755.425 WHERE `entry` = 122104 AND `HealthModifier` BETWEEN 539.589294 - 0.01 AND 539.589294 + 0.01; -- Portal Keeper Hasabel, 10
UPDATE `creature_template` SET `HealthModifier` = 2092.5273 WHERE `entry` = 1522104 AND `HealthModifier` BETWEEN 1494.66235 - 0.01 AND 1494.66235 + 0.01; -- Portal Keeper Hasabel, 25
UPDATE `creature_template` SET `HealthModifier` = 944.2812 WHERE `entry` = 1622104 AND `HealthModifier` BETWEEN 674.486572 - 0.01 AND 674.486572 + 0.01; -- Portal Keeper Hasabel, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2615.6592 WHERE `entry` = 1722104 AND `HealthModifier` BETWEEN 1868.328 - 0.01 AND 1868.328 + 0.01; -- Portal Keeper Hasabel, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 658.2989 WHERE `entry` = 124158 AND `HealthModifier` BETWEEN 539.589294 - 0.01 AND 539.589294 + 0.01; -- Imonar the Soulhunter, 10
UPDATE `creature_template` SET `HealthModifier` = 1823.4881 WHERE `entry` = 1524158 AND `HealthModifier` BETWEEN 1494.66235 - 0.01 AND 1494.66235 + 0.01; -- Imonar the Soulhunter, 25
UPDATE `creature_template` SET `HealthModifier` = 822.8736 WHERE `entry` = 1624158 AND `HealthModifier` BETWEEN 674.486572 - 0.01 AND 674.486572 + 0.01; -- Imonar the Soulhunter, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2279.3602 WHERE `entry` = 1724158 AND `HealthModifier` BETWEEN 1868.328 - 0.01 AND 1868.328 + 0.01; -- Imonar the Soulhunter, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 955.0731 WHERE `entry` = 122578 AND `HealthModifier` BETWEEN 539.589294 - 0.01 AND 539.589294 + 0.01; -- Kin'garoth, 10
UPDATE `creature_template` SET `HealthModifier` = 2645.5524 WHERE `entry` = 1522578 AND `HealthModifier` BETWEEN 1494.66235 - 0.01 AND 1494.66235 + 0.01; -- Kin'garoth, 25
UPDATE `creature_template` SET `HealthModifier` = 1193.8412 WHERE `entry` = 1622578 AND `HealthModifier` BETWEEN 674.486572 - 0.01 AND 674.486572 + 0.01; -- Kin'garoth, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3306.9406 WHERE `entry` = 1722578 AND `HealthModifier` BETWEEN 1868.328 - 0.01 AND 1868.328 + 0.01; -- Kin'garoth, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1559.5931 WHERE `entry` = 122366 AND `HealthModifier` BETWEEN 521.603027 - 0.01 AND 521.603027 + 0.01; -- Varimathras, 10
UPDATE `creature_template` SET `HealthModifier` = 4320.0726 WHERE `entry` = 1522366 AND `HealthModifier` BETWEEN 1444.84033 - 0.01 AND 1444.84033 + 0.01; -- Varimathras, 25
UPDATE `creature_template` SET `HealthModifier` = 1949.4911 WHERE `entry` = 1622366 AND `HealthModifier` BETWEEN 652.003723 - 0.01 AND 652.003723 + 0.01; -- Varimathras, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 5400.0907 WHERE `entry` = 1722366 AND `HealthModifier` BETWEEN 1806.05042 - 0.01 AND 1806.05042 + 0.01; -- Varimathras, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1038.7094 WHERE `entry` = 122467 AND `HealthModifier` BETWEEN 593.548218 - 0.01 AND 593.548218 + 0.01; -- Asara, Mother of Night, 10
UPDATE `creature_template` SET `HealthModifier` = 2877.2249 WHERE `entry` = 1522467 AND `HealthModifier` BETWEEN 1644.12854 - 0.01 AND 1644.12854 + 0.01; -- Asara, Mother of Night, 25
UPDATE `creature_template` SET `HealthModifier` = 1298.3866 WHERE `entry` = 1622467 AND `HealthModifier` BETWEEN 741.935181 - 0.01 AND 741.935181 + 0.01; -- Asara, Mother of Night, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3596.5311 WHERE `entry` = 1722467 AND `HealthModifier` BETWEEN 2055.16064 - 0.01 AND 2055.16064 + 0.01; -- Asara, Mother of Night, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1038.7094 WHERE `entry` = 122468 AND `HealthModifier` BETWEEN 593.548218 - 0.01 AND 593.548218 + 0.01; -- Noura, Mother of Flames, 10
UPDATE `creature_template` SET `HealthModifier` = 2877.2249 WHERE `entry` = 1522468 AND `HealthModifier` BETWEEN 1644.12854 - 0.01 AND 1644.12854 + 0.01; -- Noura, Mother of Flames, 25
UPDATE `creature_template` SET `HealthModifier` = 1298.3866 WHERE `entry` = 1622468 AND `HealthModifier` BETWEEN 741.935181 - 0.01 AND 741.935181 + 0.01; -- Noura, Mother of Flames, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3596.5311 WHERE `entry` = 1722468 AND `HealthModifier` BETWEEN 2055.16064 - 0.01 AND 2055.16064 + 0.01; -- Noura, Mother of Flames, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 1038.7094 WHERE `entry` = 122469 AND `HealthModifier` BETWEEN 593.548218 - 0.01 AND 593.548218 + 0.01; -- Diima, Mother of Gloom, 10
UPDATE `creature_template` SET `HealthModifier` = 2877.2249 WHERE `entry` = 1522469 AND `HealthModifier` BETWEEN 1644.12854 - 0.01 AND 1644.12854 + 0.01; -- Diima, Mother of Gloom, 25
UPDATE `creature_template` SET `HealthModifier` = 1298.3866 WHERE `entry` = 1622469 AND `HealthModifier` BETWEEN 741.935181 - 0.01 AND 741.935181 + 0.01; -- Diima, Mother of Gloom, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3596.5311 WHERE `entry` = 1722469 AND `HealthModifier` BETWEEN 2055.16064 - 0.01 AND 2055.16064 + 0.01; -- Diima, Mother of Gloom, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 925.9353 WHERE `entry` = 121975 AND `HealthModifier` BETWEEN 647.507202 - 0.01 AND 647.507202 + 0.01; -- Aggramar, 10
UPDATE `creature_template` SET `HealthModifier` = 2564.8406 WHERE `entry` = 1521975 AND `HealthModifier` BETWEEN 1793.59485 - 0.01 AND 1793.59485 + 0.01; -- Aggramar, 25
UPDATE `creature_template` SET `HealthModifier` = 1157.4191 WHERE `entry` = 1621975 AND `HealthModifier` BETWEEN 809.383972 - 0.01 AND 809.383972 + 0.01; -- Aggramar, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3206.0509 WHERE `entry` = 1721975 AND `HealthModifier` BETWEEN 2241.99365 - 0.01 AND 2241.99365 + 0.01; -- Aggramar, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 807.2255 WHERE `entry` = 124828 AND `HealthModifier` BETWEEN 611.534485 - 0.01 AND 611.534485 + 0.01; -- Argus the Unmaker, 10
UPDATE `creature_template` SET `HealthModifier` = 2236.0147 WHERE `entry` = 1524828 AND `HealthModifier` BETWEEN 1693.95056 - 0.01 AND 1693.95056 + 0.01; -- Argus the Unmaker, 25
UPDATE `creature_template` SET `HealthModifier` = 1009.0319 WHERE `entry` = 1624828 AND `HealthModifier` BETWEEN 764.418091 - 0.01 AND 764.418091 + 0.01; -- Argus the Unmaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2795.0185 WHERE `entry` = 1724828 AND `HealthModifier` BETWEEN 2117.43823 - 0.01 AND 2117.43823 + 0.01; -- Argus the Unmaker, 25 heroic

-- Throne of the Four Winds
UPDATE `creature_template` SET `HealthModifier` = 45.7392 WHERE `entry` = 45870 AND `HealthModifier` BETWEEN 19.3810349 - 0.01 AND 19.3810349 + 0.01; -- Anshal, 10
UPDATE `creature_template` SET `HealthModifier` = 155.5134 WHERE `entry` = 50103 AND `HealthModifier` BETWEEN 65.8955154 - 0.01 AND 65.8955154 + 0.01; -- Anshal, 25
UPDATE `creature_template` SET `HealthModifier` = 73.1828 WHERE `entry` = 50113 AND `HealthModifier` BETWEEN 31.009655 - 0.01 AND 31.009655 + 0.01; -- Anshal, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 248.8215 WHERE `entry` = 50123 AND `HealthModifier` BETWEEN 105.432823 - 0.01 AND 105.432823 + 0.01; -- Anshal, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 77.7567 WHERE `entry` = 45871 AND `HealthModifier` BETWEEN 32.9477577 - 0.01 AND 32.9477577 + 0.01; -- Nezir, 10
UPDATE `creature_template` SET `HealthModifier` = 274.4354 WHERE `entry` = 50098 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Nezir, 25
UPDATE `creature_template` SET `HealthModifier` = 123.496 WHERE `entry` = 50108 AND `HealthModifier` BETWEEN 52.3287926 - 0.01 AND 52.3287926 + 0.01; -- Nezir, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 439.0967 WHERE `entry` = 50118 AND `HealthModifier` BETWEEN 186.057922 - 0.01 AND 186.057922 + 0.01; -- Nezir, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 45.7392 WHERE `entry` = 45872 AND `HealthModifier` BETWEEN 19.3810349 - 0.01 AND 19.3810349 + 0.01; -- Rohash, 10
UPDATE `creature_template` SET `HealthModifier` = 155.5134 WHERE `entry` = 50095 AND `HealthModifier` BETWEEN 65.8955154 - 0.01 AND 65.8955154 + 0.01; -- Rohash, 25
UPDATE `creature_template` SET `HealthModifier` = 73.1828 WHERE `entry` = 50105 AND `HealthModifier` BETWEEN 31.009655 - 0.01 AND 31.009655 + 0.01; -- Rohash, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 248.8215 WHERE `entry` = 50115 AND `HealthModifier` BETWEEN 105.432823 - 0.01 AND 105.432823 + 0.01; -- Rohash, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 355.9908 WHERE `entry` = 46753 AND `HealthModifier` BETWEEN 108.533791 - 0.01 AND 108.533791 + 0.01; -- Al'Akir, 10
UPDATE `creature_template` SET `HealthModifier` = 1245.9679 WHERE `entry` = 50203 AND `HealthModifier` BETWEEN 379.868256 - 0.01 AND 379.868256 + 0.01; -- Al'Akir, 25
UPDATE `creature_template` SET `HealthModifier` = 711.9817 WHERE `entry` = 50217 AND `HealthModifier` BETWEEN 217.067581 - 0.01 AND 217.067581 + 0.01; -- Al'Akir, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2491.9358 WHERE `entry` = 50231 AND `HealthModifier` BETWEEN 759.736511 - 0.01 AND 759.736511 + 0.01; -- Al'Akir, 25 heroic

-- Bastion of Twilight
UPDATE `creature_template` SET `HealthModifier` = 187.2983 WHERE `entry` = 44600 AND `HealthModifier` BETWEEN 117.061447 - 0.01 AND 117.061447 + 0.01; -- Halfus Wyrmbreaker, 10
UPDATE `creature_template` SET `HealthModifier` = 669.8085 WHERE `entry` = 46209 AND `HealthModifier` BETWEEN 418.630341 - 0.01 AND 418.630341 + 0.01; -- Halfus Wyrmbreaker, 25
UPDATE `creature_template` SET `HealthModifier` = 372.1158 WHERE `entry` = 46210 AND `HealthModifier` BETWEEN 232.572403 - 0.01 AND 232.572403 + 0.01; -- Halfus Wyrmbreaker, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1333.4151 WHERE `entry` = 46211 AND `HealthModifier` BETWEEN 833.38446 - 0.01 AND 833.38446 + 0.01; -- Halfus Wyrmbreaker, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 339.5557 WHERE `entry` = 45992 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Valiona, 10
UPDATE `creature_template` SET `HealthModifier` = 1032.2494 WHERE `entry` = 49897 AND `HealthModifier` BETWEEN 353.510071 - 0.01 AND 353.510071 + 0.01; -- Valiona, 25
UPDATE `creature_template` SET `HealthModifier` = 633.8373 WHERE `entry` = 49898 AND `HealthModifier` BETWEEN 217.067581 - 0.01 AND 217.067581 + 0.01; -- Valiona, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2173.1565 WHERE `entry` = 49899 AND `HealthModifier` BETWEEN 744.231689 - 0.01 AND 744.231689 + 0.01; -- Valiona, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 339.5557 WHERE `entry` = 45993 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Theralion, 10
UPDATE `creature_template` SET `HealthModifier` = 1032.2494 WHERE `entry` = 49903 AND `HealthModifier` BETWEEN 353.510071 - 0.01 AND 353.510071 + 0.01; -- Theralion, 25
UPDATE `creature_template` SET `HealthModifier` = 633.8373 WHERE `entry` = 49904 AND `HealthModifier` BETWEEN 217.067581 - 0.01 AND 217.067581 + 0.01; -- Theralion, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 2173.1565 WHERE `entry` = 49905 AND `HealthModifier` BETWEEN 744.231689 - 0.01 AND 744.231689 + 0.01; -- Theralion, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 63.2597 WHERE `entry` = 43686 AND `HealthModifier` BETWEEN 31.009655 - 0.01 AND 31.009655 + 0.01; -- Ignacious, 10
UPDATE `creature_template` SET `HealthModifier` = 201.6403 WHERE `entry` = 49615 AND `HealthModifier` BETWEEN 98.8432693 - 0.01 AND 98.8432693 + 0.01; -- Ignacious, 25
UPDATE `creature_template` SET `HealthModifier` = 118.2166 WHERE `entry` = 49616 AND `HealthModifier` BETWEEN 57.9492912 - 0.01 AND 57.9492912 + 0.01; -- Ignacious, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 349.5098 WHERE `entry` = 49617 AND `HealthModifier` BETWEEN 171.328339 - 0.01 AND 171.328339 + 0.01; -- Ignacious, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 63.2597 WHERE `entry` = 43687 AND `HealthModifier` BETWEEN 31.009655 - 0.01 AND 31.009655 + 0.01; -- Feludius, 10
UPDATE `creature_template` SET `HealthModifier` = 201.6403 WHERE `entry` = 49612 AND `HealthModifier` BETWEEN 98.8432693 - 0.01 AND 98.8432693 + 0.01; -- Feludius, 25
UPDATE `creature_template` SET `HealthModifier` = 118.2166 WHERE `entry` = 49613 AND `HealthModifier` BETWEEN 57.9492912 - 0.01 AND 57.9492912 + 0.01; -- Feludius, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 349.5098 WHERE `entry` = 49614 AND `HealthModifier` BETWEEN 171.328339 - 0.01 AND 171.328339 + 0.01; -- Feludius, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 43.491 WHERE `entry` = 43688 AND `HealthModifier` BETWEEN 21.3191376 - 0.01 AND 21.3191376 + 0.01; -- Arion, 10
UPDATE `creature_template` SET `HealthModifier` = 134.4269 WHERE `entry` = 49606 AND `HealthModifier` BETWEEN 65.8955154 - 0.01 AND 65.8955154 + 0.01; -- Arion, 25
UPDATE `creature_template` SET `HealthModifier` = 77.0977 WHERE `entry` = 49607 AND `HealthModifier` BETWEEN 37.7930145 - 0.01 AND 37.7930145 + 0.01; -- Arion, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 226.1534 WHERE `entry` = 49608 AND `HealthModifier` BETWEEN 110.859512 - 0.01 AND 110.859512 + 0.01; -- Arion, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 43.491 WHERE `entry` = 43689 AND `HealthModifier` BETWEEN 21.3191376 - 0.01 AND 21.3191376 + 0.01; -- Terrastra, 10
UPDATE `creature_template` SET `HealthModifier` = 134.4269 WHERE `entry` = 49609 AND `HealthModifier` BETWEEN 65.8955154 - 0.01 AND 65.8955154 + 0.01; -- Terrastra, 25
UPDATE `creature_template` SET `HealthModifier` = 77.0977 WHERE `entry` = 49610 AND `HealthModifier` BETWEEN 37.7930145 - 0.01 AND 37.7930145 + 0.01; -- Terrastra, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 226.1534 WHERE `entry` = 49611 AND `HealthModifier` BETWEEN 110.859512 - 0.01 AND 110.859512 + 0.01; -- Terrastra, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 213.5015 WHERE `entry` = 43735 AND `HealthModifier` BETWEEN 104.657585 - 0.01 AND 104.657585 + 0.01; -- Elementium Monstrosity, 10
UPDATE `creature_template` SET `HealthModifier` = 672.1342 WHERE `entry` = 49619 AND `HealthModifier` BETWEEN 329.47757 - 0.01 AND 329.47757 + 0.01; -- Elementium Monstrosity, 25
UPDATE `creature_template` SET `HealthModifier` = 390.6286 WHERE `entry` = 49620 AND `HealthModifier` BETWEEN 191.484619 - 0.01 AND 191.484619 + 0.01; -- Elementium Monstrosity, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1151.3265 WHERE `entry` = 49621 AND `HealthModifier` BETWEEN 564.375732 - 0.01 AND 564.375732 + 0.01; -- Elementium Monstrosity, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 305.9723 WHERE `entry` = 43324 AND `HealthModifier` BETWEEN 120.937653 - 0.01 AND 120.937653 + 0.01; -- Cho'gall, 10
UPDATE `creature_template` SET `HealthModifier` = 925.7622 WHERE `entry` = 50131 AND `HealthModifier` BETWEEN 365.91391 - 0.01 AND 365.91391 + 0.01; -- Cho'gall, 25
UPDATE `creature_template` SET `HealthModifier` = 608.0218 WHERE `entry` = 50132 AND `HealthModifier` BETWEEN 240.324814 - 0.01 AND 240.324814 + 0.01; -- Cho'gall, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1880.9449 WHERE `entry` = 50133 AND `HealthModifier` BETWEEN 743.456482 - 0.01 AND 743.456482 + 0.01; -- Cho'gall, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 426.3827 WHERE `entry` = 45213 AND `HealthModifier` BETWEEN 193.810333 - 0.01 AND 193.810333 + 0.01; -- Sinestra, 10
UPDATE `creature_template` SET `HealthModifier` = 1279.1483 WHERE `entry` = 49744 AND `HealthModifier` BETWEEN 581.43103 - 0.01 AND 581.43103 + 0.01; -- Sinestra, 25

-- Blackwing Descent
UPDATE `creature_template` SET `HealthModifier` = 238.2473 WHERE `entry` = 41570 AND `HealthModifier` BETWEEN 120.937698 - 0.01 AND 120.937698 + 0.01; -- Magmaw, 10
UPDATE `creature_template` SET `HealthModifier` = 720.8504 WHERE `entry` = 51101 AND `HealthModifier` BETWEEN 365.91391 - 0.01 AND 365.91391 + 0.01; -- Magmaw, 25
UPDATE `creature_template` SET `HealthModifier` = 348.8641 WHERE `entry` = 51102 AND `HealthModifier` BETWEEN 177.088394 - 0.01 AND 177.088394 + 0.01; -- Magmaw, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1066.9885 WHERE `entry` = 51103 AND `HealthModifier` BETWEEN 541.61853 - 0.01 AND 541.61853 + 0.01; -- Magmaw, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 238.2473 WHERE `entry` = 42347 AND `HealthModifier` BETWEEN 120.937698 - 0.01 AND 120.937698 + 0.01; -- Exposed Head of Magmaw, 10
UPDATE `creature_template` SET `HealthModifier` = 720.8504 WHERE `entry` = 51248 AND `HealthModifier` BETWEEN 365.91391 - 0.01 AND 365.91391 + 0.01; -- Exposed Head of Magmaw, 25
UPDATE `creature_template` SET `HealthModifier` = 348.8641 WHERE `entry` = 51249 AND `HealthModifier` BETWEEN 177.088394 - 0.01 AND 177.088394 + 0.01; -- Exposed Head of Magmaw, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1066.9885 WHERE `entry` = 51250 AND `HealthModifier` BETWEEN 541.61853 - 0.01 AND 541.61853 + 0.01; -- Exposed Head of Magmaw, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 238.2473 WHERE `entry` = 48270 AND `HealthModifier` BETWEEN 120.937698 - 0.01 AND 120.937698 + 0.01; -- Exposed Head of Magmaw, 10
UPDATE `creature_template` SET `HealthModifier` = 720.8504 WHERE `entry` = 51251 AND `HealthModifier` BETWEEN 365.91391 - 0.01 AND 365.91391 + 0.01; -- Exposed Head of Magmaw, 25
UPDATE `creature_template` SET `HealthModifier` = 348.8641 WHERE `entry` = 51252 AND `HealthModifier` BETWEEN 177.088394 - 0.01 AND 177.088394 + 0.01; -- Exposed Head of Magmaw, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1066.9885 WHERE `entry` = 51253 AND `HealthModifier` BETWEEN 541.61853 - 0.01 AND 541.61853 + 0.01; -- Exposed Head of Magmaw, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755 WHERE `entry` = 42166 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Arcanotron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.4055 WHERE `entry` = 49056 AND `HealthModifier` BETWEEN 358.161499 - 0.01 AND 358.161499 + 0.01; -- Arcanotron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.5272 WHERE `entry` = 49057 AND `HealthModifier` BETWEEN 167.452103 - 0.01 AND 167.452103 + 0.01; -- Arcanotron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.4898 WHERE `entry` = 49058 AND `HealthModifier` BETWEEN 512.822205 - 0.01 AND 512.822205 + 0.01; -- Arcanotron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755 WHERE `entry` = 42179 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Electron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.4055 WHERE `entry` = 49047 AND `HealthModifier` BETWEEN 358.161499 - 0.01 AND 358.161499 + 0.01; -- Electron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.5272 WHERE `entry` = 49048 AND `HealthModifier` BETWEEN 167.452103 - 0.01 AND 167.452103 + 0.01; -- Electron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.4898 WHERE `entry` = 49049 AND `HealthModifier` BETWEEN 512.822205 - 0.01 AND 512.822205 + 0.01; -- Electron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755 WHERE `entry` = 42178 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Magmatron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.4055 WHERE `entry` = 49053 AND `HealthModifier` BETWEEN 358.161499 - 0.01 AND 358.161499 + 0.01; -- Magmatron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.5272 WHERE `entry` = 49054 AND `HealthModifier` BETWEEN 167.452103 - 0.01 AND 167.452103 + 0.01; -- Magmatron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.4898 WHERE `entry` = 49055 AND `HealthModifier` BETWEEN 512.822205 - 0.01 AND 512.822205 + 0.01; -- Magmatron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 176.755 WHERE `entry` = 42180 AND `HealthModifier` BETWEEN 116.286201 - 0.01 AND 116.286201 + 0.01; -- Toxitron, 10
UPDATE `creature_template` SET `HealthModifier` = 544.4055 WHERE `entry` = 49050 AND `HealthModifier` BETWEEN 358.161499 - 0.01 AND 358.161499 + 0.01; -- Toxitron, 25
UPDATE `creature_template` SET `HealthModifier` = 254.5272 WHERE `entry` = 49051 AND `HealthModifier` BETWEEN 167.452103 - 0.01 AND 167.452103 + 0.01; -- Toxitron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 779.4898 WHERE `entry` = 49052 AND `HealthModifier` BETWEEN 512.822205 - 0.01 AND 512.822205 + 0.01; -- Toxitron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 309.3602 WHERE `entry` = 41378 AND `HealthModifier` BETWEEN 89.1528015 - 0.01 AND 89.1528015 + 0.01; -- Maloriak, 10
UPDATE `creature_template` SET `HealthModifier` = 1076.0348 WHERE `entry` = 49974 AND `HealthModifier` BETWEEN 310.096497 - 0.01 AND 310.096497 + 0.01; -- Maloriak, 25
UPDATE `creature_template` SET `HealthModifier` = 542.3218 WHERE `entry` = 49980 AND `HealthModifier` BETWEEN 156.288696 - 0.01 AND 156.288696 + 0.01; -- Maloriak, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1898.1258 WHERE `entry` = 49986 AND `HealthModifier` BETWEEN 547.010315 - 0.01 AND 547.010315 + 0.01; -- Maloriak, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 348.7966 WHERE `entry` = 41442 AND `HealthModifier` BETWEEN 117.8367 - 0.01 AND 117.8367 + 0.01; -- Atramedes, 10
UPDATE `creature_template` SET `HealthModifier` = 1046.3899 WHERE `entry` = 49583 AND `HealthModifier` BETWEEN 353.510101 - 0.01 AND 353.510101 + 0.01; -- Atramedes, 25
UPDATE `creature_template` SET `HealthModifier` = 470.8753 WHERE `entry` = 49584 AND `HealthModifier` BETWEEN 159.079498 - 0.01 AND 159.079498 + 0.01; -- Atramedes, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1412.6262 WHERE `entry` = 49585 AND `HealthModifier` BETWEEN 477.238586 - 0.01 AND 477.238586 + 0.01; -- Atramedes, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 326.0239 WHERE `entry` = 43296 AND `HealthModifier` BETWEEN 93.4166031 - 0.01 AND 93.4166031 + 0.01; -- Chimaeron, 10
UPDATE `creature_template` SET `HealthModifier` = 1141.7601 WHERE `entry` = 47774 AND `HealthModifier` BETWEEN 327.151886 - 0.01 AND 327.151886 + 0.01; -- Chimaeron, 25
UPDATE `creature_template` SET `HealthModifier` = 570.8799 WHERE `entry` = 47775 AND `HealthModifier` BETWEEN 163.575897 - 0.01 AND 163.575897 + 0.01; -- Chimaeron, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 1996.7271 WHERE `entry` = 47776 AND `HealthModifier` BETWEEN 572.128113 - 0.01 AND 572.128113 + 0.01; -- Chimaeron, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 410.878 WHERE `entry` = 41376 AND `HealthModifier` BETWEEN 102.719498 - 0.01 AND 102.719498 + 0.01; -- Nefarian, 10
UPDATE `creature_template` SET `HealthModifier` = 1438.848 WHERE `entry` = 51104 AND `HealthModifier` BETWEEN 359.712006 - 0.01 AND 359.712006 + 0.01; -- Nefarian, 25
UPDATE `creature_template` SET `HealthModifier` = 927.1888 WHERE `entry` = 51105 AND `HealthModifier` BETWEEN 231.797195 - 0.01 AND 231.797195 + 0.01; -- Nefarian, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 3237.408 WHERE `entry` = 51106 AND `HealthModifier` BETWEEN 809.35199 - 0.01 AND 809.35199 + 0.01; -- Nefarian, 25 heroic
UPDATE `creature_template` SET `HealthModifier` = 100.7812 WHERE `entry` = 41270 AND `HealthModifier` BETWEEN 25.1952991 - 0.01 AND 25.1952991 + 0.01; -- Onyxia, 10
UPDATE `creature_template` SET `HealthModifier` = 356.6112 WHERE `entry` = 51116 AND `HealthModifier` BETWEEN 89.1528015 - 0.01 AND 89.1528015 + 0.01; -- Onyxia, 25
UPDATE `creature_template` SET `HealthModifier` = 178.3056 WHERE `entry` = 51117 AND `HealthModifier` BETWEEN 44.5764008 - 0.01 AND 44.5764008 + 0.01; -- Onyxia, 10 heroic
UPDATE `creature_template` SET `HealthModifier` = 627.9456 WHERE `entry` = 51118 AND `HealthModifier` BETWEEN 156.986404 - 0.01 AND 156.986404 + 0.01; -- Onyxia, 25 heroic

-- Props that only stand or lie there: no fighting along
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI' WHERE `entry` = 112307 AND `AIName` = '' AND `ScriptName` = ''; -- Cosmetic Nightmare Tentacle, Emerald Nightmare
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI' WHERE `entry` = 117783 AND `AIName` = '' AND `ScriptName` = ''; -- Gripping Tentacle, Trial of Valor
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI' WHERE `entry` = 117784 AND `AIName` = '' AND `ScriptName` = ''; -- Gripping Tentacle, Trial of Valor
UPDATE `creature_template` SET `AIName` = 'NullCreatureAI' WHERE `entry` = 121024 AND `AIName` = '' AND `ScriptName` = ''; -- Felguard Invader (lies dead), Tomb of Sargeras
