-- Takes back 10_balance
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7749085, 7749066, 7749087, 7749067, 7749086, 7749080, 7749084, 7749092, 7749064, 7749082, 7749072, 7749103, 7749102, 7749078, 7749074, 7749077, 7749090, 7749091, 7749093, 7749104, 7749068, 7749107, 7749073, 7749061);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39616 AND `difficulty_entry_2` = 7749085;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39960 AND `difficulty_entry_2` = 7749066;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40577 AND `difficulty_entry_2` = 7749087;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40579 AND `difficulty_entry_2` = 7749067;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40584 AND `difficulty_entry_2` = 7749086;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40586 AND `difficulty_entry_2` = 7749080;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40633 AND `difficulty_entry_2` = 7749084;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40634 AND `difficulty_entry_2` = 7749092;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40765 AND `difficulty_entry_2` = 7749064;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40788 AND `difficulty_entry_2` = 7749082;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40825 AND `difficulty_entry_2` = 7749072;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40923 AND `difficulty_entry_2` = 7749103;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40925 AND `difficulty_entry_2` = 7749102;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40935 AND `difficulty_entry_2` = 7749078;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40936 AND `difficulty_entry_2` = 7749074;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40943 AND `difficulty_entry_2` = 7749077;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41096 AND `difficulty_entry_2` = 7749090;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41139 AND `difficulty_entry_2` = 7749091;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44404 AND `difficulty_entry_2` = 7749093;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44648 AND `difficulty_entry_2` = 7749104;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44658 AND `difficulty_entry_2` = 7749068;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44715 AND `difficulty_entry_2` = 7749107;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44752 AND `difficulty_entry_2` = 7749073;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 44841 AND `difficulty_entry_2` = 7749061;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 39616 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Naz'jar Invader, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49085 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Naz'jar Invader, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.3 WHERE `entry` = 39960 AND `DamageModifier` BETWEEN 0.8 - 0.005 AND 0.8 + 0.005; -- Deep Murloc Drudge, normal
UPDATE `creature_template` SET `DamageModifier` = 0.36 WHERE `entry` = 49066 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Deep Murloc Drudge, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 40577 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Naz'jar Sentinel, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49087 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Naz'jar Sentinel, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.3 WHERE `entry` = 40579 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Deep Murloc Hunter, normal
UPDATE `creature_template` SET `DamageModifier` = 0.36 WHERE `entry` = 49067 AND `DamageModifier` BETWEEN 1.2 - 0.005 AND 1.2 + 0.005; -- Deep Murloc Hunter, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 40584 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Naz'jar Invader, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49086 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Naz'jar Invader, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 40586 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Lady Naz'jar, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41 WHERE `entry` = 49080 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Lady Naz'jar, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 40633 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Naz'jar Honor Guard, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49084 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Naz'jar Honor Guard, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 40634 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Naz'jar Tempest Witch, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49092 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Naz'jar Tempest Witch, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 40765 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Commander Ulthok, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41 WHERE `entry` = 49064 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Commander Ulthok, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 40788 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Mindbender Ghur'sha, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41 WHERE `entry` = 49082 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Mindbender Ghur'sha, heroic
UPDATE `creature_template` SET `DamageModifier` = 2 WHERE `entry` = 40825 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Erunak Stonespeaker, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41 WHERE `entry` = 49072 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- Erunak Stonespeaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.3 WHERE `entry` = 40923 AND `DamageModifier` BETWEEN 0.8 - 0.005 AND 0.8 + 0.005; -- Unstable Corruption, normal
UPDATE `creature_template` SET `DamageModifier` = 0.36 WHERE `entry` = 49103 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Unstable Corruption, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 40925 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Tainted Sentry, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49102 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Tainted Sentry, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.75 WHERE `entry` = 40935 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Gilgoblin Hunter, normal
UPDATE `creature_template` SET `DamageModifier` = 0.9 WHERE `entry` = 49078 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Gilgoblin Hunter, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 40936 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Faceless Watcher, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49074 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Faceless Watcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.75 WHERE `entry` = 40943 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Gilgoblin Aquamage, normal
UPDATE `creature_template` SET `DamageModifier` = 0.9 WHERE `entry` = 49077 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Gilgoblin Aquamage, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 41096 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Naz'jar Spiritmender, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49090 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Naz'jar Spiritmender, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 41139 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Naz'jar Spiritmender, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49091 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Naz'jar Spiritmender, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 44404 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Naz'jar Tempest Witch, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49093 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Naz'jar Tempest Witch, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 44648 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Unyielding Behemoth, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49104 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Unyielding Behemoth, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.3 WHERE `entry` = 44658 AND `DamageModifier` BETWEEN 0.8 - 0.005 AND 0.8 + 0.005; -- Deep Murloc Invader, normal
UPDATE `creature_template` SET `DamageModifier` = 0.36 WHERE `entry` = 49068 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Deep Murloc Invader, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 44715 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Vicious Mindlasher, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49107 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Vicious Mindlasher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 44752 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Faceless Sapper, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49073 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Faceless Sapper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36 WHERE `entry` = 44841 AND `DamageModifier` BETWEEN 3.5 - 0.005 AND 3.5 + 0.005; -- Blight Beast, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64 WHERE `entry` = 49061 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Blight Beast, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 52 WHERE `entry` = 49080 AND `HealthModifier` BETWEEN 45 - 0.005 AND 45 + 0.005; -- Lady Naz'jar, heroic
