-- DarkChaos: map 750, zone 4930. The six Spitelash clones of the old Azshara naga were stamped level 90,
-- while everything around them is 83-86 (Bilgewater Soldier 83-85, High Priestess Silthera 85,
-- Lord Kassarus 86) and the quests on them start at 78. Bots fighting them died in 18-21% of fights
-- (Myrmidon, Battlemaster) against 1-3% for the zone's 81-85 mobs. Level 84-86 fits the zone and
-- lowers health by about 23% and melee and level-scaled spell damage by about 21%.
-- These templates are spawned only on map 750; the original Azshara entries are not touched.
UPDATE `creature_template` SET `minlevel` = 84, `maxlevel` = 86
WHERE `entry` IN (3606190, 3606193, 3606195, 3606196, 3607885, 3607886);
