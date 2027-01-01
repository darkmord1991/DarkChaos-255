-- Takes back 17_balance.sql
-- For the database acore_world. Can be run again. Takes effect at the next restart.

DELETE FROM `creature_template` WHERE `entry` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
DELETE FROM `creature_template_addon` WHERE `entry` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (7748654, 7748818, 7748652, 7748676, 7748677, 7748509, 7748337, 7748682, 7748661, 7748745, 7748748, 7748754, 7748595, 7748680, 7748669, 7748666, 7748597, 7748350, 7748693, 7748695, 7748702, 7748744, 7748750, 7748751, 7748753, 7748653, 7748746, 7748610, 7748784, 7748801, 7748785, 7748667, 7748822, 7748828, 7748611, 7748348, 7748845);
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39381 AND `difficulty_entry_2` = 7748654;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39392 AND `difficulty_entry_2` = 7748818;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39405 AND `difficulty_entry_2` = 7748652;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39414 AND `difficulty_entry_2` = 7748676;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39415 AND `difficulty_entry_2` = 7748677;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39450 AND `difficulty_entry_2` = 7748509;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39625 AND `difficulty_entry_2` = 7748337;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39626 AND `difficulty_entry_2` = 7748682;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39854 AND `difficulty_entry_2` = 7748661;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39855 AND `difficulty_entry_2` = 7748745;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39870 AND `difficulty_entry_2` = 7748748;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39873 AND `difficulty_entry_2` = 7748754;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39890 AND `difficulty_entry_2` = 7748595;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39909 AND `difficulty_entry_2` = 7748680;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39954 AND `difficulty_entry_2` = 7748669;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39956 AND `difficulty_entry_2` = 7748666;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39962 AND `difficulty_entry_2` = 7748597;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 39984 AND `difficulty_entry_2` = 7748350;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40166 AND `difficulty_entry_2` = 7748693;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40167 AND `difficulty_entry_2` = 7748695;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40177 AND `difficulty_entry_2` = 7748702;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40268 AND `difficulty_entry_2` = 7748744;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40270 AND `difficulty_entry_2` = 7748750;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40272 AND `difficulty_entry_2` = 7748751;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40273 AND `difficulty_entry_2` = 7748753;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40290 AND `difficulty_entry_2` = 7748653;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40291 AND `difficulty_entry_2` = 7748746;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40306 AND `difficulty_entry_2` = 7748610;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40319 AND `difficulty_entry_2` = 7748784;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40320 AND `difficulty_entry_2` = 7748801;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40357 AND `difficulty_entry_2` = 7748785;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40448 AND `difficulty_entry_2` = 7748667;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40484 AND `difficulty_entry_2` = 7748822;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 40600 AND `difficulty_entry_2` = 7748828;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 41073 AND `difficulty_entry_2` = 7748611;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 45467 AND `difficulty_entry_2` = 7748348;
UPDATE `creature_template` SET `difficulty_entry_2` = 0 WHERE `entry` = 48844 AND `difficulty_entry_2` = 7748845;

-- 2. Melee
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39381 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Crimsonborne Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48654 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Crimsonborne Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39392 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Faceless Corruptor, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48818 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Faceless Corruptor, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 39405 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Crimsonborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48652 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Crimsonborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39414 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Ascended Windwalker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48676 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Ascended Windwalker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33551502 WHERE `entry` = 39415 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Ascended Flameseeker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 48677 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Ascended Flameseeker, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.280276716 WHERE `entry` = 39450 AND `DamageModifier` BETWEEN 1 - 0.005 AND 1 + 0.005; -- Trogg Dweller, normal
UPDATE `creature_template` SET `DamageModifier` = 0.338208973 WHERE `entry` = 48509 AND `DamageModifier` BETWEEN 1.2 - 0.005 AND 1.2 + 0.005; -- Trogg Dweller, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00267243 WHERE `entry` = 39625 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- General Umbriss, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 48337 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- General Umbriss, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39626 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Crimsonborne Warlord, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48682 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Crimsonborne Warlord, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39854 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Azureborne Guardian, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48661 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Azureborne Guardian, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 39855 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Azureborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48745 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Azureborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 39870 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Firecatcher, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48748 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Firecatcher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39873 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Wyrmcaller, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48754 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Twilight Wyrmcaller, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 39890 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Earthshaper, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48595 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Earthshaper, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39909 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Azureborne Warlord, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48680 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Azureborne Warlord, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 39954 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Shadow Weaver, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48669 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Shadow Weaver, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 39956 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Enforcer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48666 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Enforcer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 39962 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Stormbreaker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48597 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Stormbreaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.280276716 WHERE `entry` = 39984 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Malignant Trogg, normal
UPDATE `creature_template` SET `DamageModifier` = 0.338208973 WHERE `entry` = 48350 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Malignant Trogg, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 40166 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Enslaved Gronn Brute, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48693 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Enslaved Gronn Brute, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 40167 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Beguiler, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48695 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Twilight Beguiler, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00267243 WHERE `entry` = 40177 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Forgemaster Throngus, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 48702 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Forgemaster Throngus, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33551502 WHERE `entry` = 40268 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight War-Mage, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 48744 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight War-Mage, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 40270 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Thundercaller, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48750 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Thundercaller, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 40272 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Ascended Rockbreaker, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48751 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Ascended Rockbreaker, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33551502 WHERE `entry` = 40273 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Ascended Waterlasher, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60968518 WHERE `entry` = 48753 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Ascended Waterlasher, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 40290 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Crimsonborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48653 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Crimsonborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.33000159 WHERE `entry` = 40291 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Azureborne Seer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.60108376 WHERE `entry` = 48746 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Azureborne Seer, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 40306 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Armsmaster, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48610 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Armsmaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.96024513 WHERE `entry` = 40319 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Drahga Shadowburner, normal
UPDATE `creature_template` SET `DamageModifier` = 2.36251831 WHERE `entry` = 48784 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- Drahga Shadowburner, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00267243 WHERE `entry` = 40320 AND `DamageModifier` BETWEEN 5 - 0.005 AND 5 + 0.005; -- Valiona, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 48801 AND `DamageModifier` BETWEEN 6 - 0.005 AND 6 + 0.005; -- Valiona, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.280276716 WHERE `entry` = 40357 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Invoked Flaming Spirit, normal
UPDATE `creature_template` SET `DamageModifier` = 0.338208973 WHERE `entry` = 48785 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Invoked Flaming Spirit, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 40448 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Enforcer, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48667 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Enforcer, heroic
UPDATE `creature_template` SET `DamageModifier` = 2.00267243 WHERE `entry` = 40484 AND `DamageModifier` BETWEEN 6.5 - 0.005 AND 6.5 + 0.005; -- Erudax, normal
UPDATE `creature_template` SET `DamageModifier` = 2.41444969 WHERE `entry` = 48822 AND `DamageModifier` BETWEEN 8 - 0.005 AND 8 + 0.005; -- Erudax, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.280276716 WHERE `entry` = 40600 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Faceless Corruptor, normal
UPDATE `creature_template` SET `DamageModifier` = 0.338208973 WHERE `entry` = 48828 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Faceless Corruptor, heroic
UPDATE `creature_template` SET `DamageModifier` = 1.36434209 WHERE `entry` = 41073 AND `DamageModifier` BETWEEN 4 - 0.005 AND 4 + 0.005; -- Twilight Armsmaster, normal
UPDATE `creature_template` SET `DamageModifier` = 1.64498079 WHERE `entry` = 48611 AND `DamageModifier` BETWEEN 4.5 - 0.005 AND 4.5 + 0.005; -- Twilight Armsmaster, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.280276716 WHERE `entry` = 45467 AND `DamageModifier` BETWEEN 1.5 - 0.005 AND 1.5 + 0.005; -- Trogg Dweller, normal
UPDATE `creature_template` SET `DamageModifier` = 0.338208973 WHERE `entry` = 48348 AND `DamageModifier` BETWEEN 1.8 - 0.005 AND 1.8 + 0.005; -- Trogg Dweller, heroic
UPDATE `creature_template` SET `DamageModifier` = 0.280276716 WHERE `entry` = 48844 AND `DamageModifier` BETWEEN 2.5 - 0.005 AND 2.5 + 0.005; -- Faceless Corruptor, normal
UPDATE `creature_template` SET `DamageModifier` = 0.338208973 WHERE `entry` = 48845 AND `DamageModifier` BETWEEN 2.8 - 0.005 AND 2.8 + 0.005; -- Faceless Corruptor, heroic

-- 3. Health of the bosses
UPDATE `creature_template` SET `HealthModifier` = 17.2749996 WHERE `entry` = 39625 AND `HealthModifier` BETWEEN 30 - 0.005 AND 30 + 0.005; -- General Umbriss, normal
UPDATE `creature_template` SET `HealthModifier` = 18.95681 WHERE `entry` = 48337 AND `HealthModifier` BETWEEN 42 - 0.005 AND 42 + 0.005; -- General Umbriss, heroic
UPDATE `creature_template` SET `HealthModifier` = 17.2378998 WHERE `entry` = 40177 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Forgemaster Throngus, normal
UPDATE `creature_template` SET `HealthModifier` = 22.7481728 WHERE `entry` = 48702 AND `HealthModifier` BETWEEN 45 - 0.005 AND 45 + 0.005; -- Forgemaster Throngus, heroic
UPDATE `creature_template` SET `HealthModifier` = 17.2565002 WHERE `entry` = 40484 AND `HealthModifier` BETWEEN 32 - 0.005 AND 32 + 0.005; -- Erudax, normal
UPDATE `creature_template` SET `HealthModifier` = 28.435215 WHERE `entry` = 48822 AND `HealthModifier` BETWEEN 44 - 0.005 AND 44 + 0.005; -- Erudax, heroic
