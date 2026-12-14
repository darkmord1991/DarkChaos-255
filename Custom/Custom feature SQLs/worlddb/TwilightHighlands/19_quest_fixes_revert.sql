-- DarkChaos: Twilight Highlands - revert of 19_quest_fixes.sql (the values before Highlands quest fix 19, read from
-- acore_world on 2026-12-12). Needs a worldserver restart, like the fixes.

UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11691 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11704 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11707 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11758 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 11758 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12059 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12067 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12083 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12090 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12133 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12247 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12451 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12455 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12455 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12455 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12456 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12456 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12456 AND `OptionID` = 2;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12457 AND `OptionID` = 0;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12457 AND `OptionID` = 1;
UPDATE `gossip_menu_option` SET `OptionType` = 0, `OptionNpcFlag` = 0 WHERE `MenuID` = 12457 AND `OptionID` = 2;

UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 46141;
UPDATE `creature_template` SET `flags_extra` = 128 WHERE `entry` = 49628;
UPDATE `creature_template` SET `unit_flags` = 832 WHERE `entry` = 46624;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 46732;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 46320;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 48194;
UPDATE `creature_template` SET `KillCredit1` = 0 WHERE `entry` = 52038;
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 45616;
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 45618;
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 45642;
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 45648;
UPDATE `creature_template` SET `KillCredit2` = 0 WHERE `entry` = 45649;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 48281;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 45901;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 46677;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 47838;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 47839;
UPDATE `creature_template` SET `flags_extra` = 0, `AIName` = '' WHERE `entry` = 47840;
UPDATE `creature_template` SET `faction` = 2202, `flags_extra` = 0, `AIName` = '' WHERE `entry` = 49180;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 45167;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 45332;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 45904;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46076;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46117;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46243;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46323;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46456;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46671;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 46819;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 47539;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 47566;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 47855;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 47874;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 47876;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 47902;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 48010;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 48366;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49144;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49380;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49381;
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 49548;

DELETE FROM `creature` WHERE `guid` = 8850001 AND `id` = 48051;
DELETE FROM `creature` WHERE `guid` = 8850002 AND `id` = 48281;
DELETE FROM `creature` WHERE `guid` = 8850003 AND `id` = 45901;
DELETE FROM `creature` WHERE `guid` = 8850004 AND `id` = 46677;
DELETE FROM `creature` WHERE `guid` = 8850005 AND `id` = 47838;
DELETE FROM `creature` WHERE `guid` = 8850006 AND `id` = 47839;
DELETE FROM `creature` WHERE `guid` = 8850007 AND `id` = 47840;
DELETE FROM `creature` WHERE `guid` = 8850008 AND `id` = 49180;
DELETE FROM `creature_loot_template` WHERE `Entry` = 45616 AND `Item` = 61317;
DELETE FROM `creature_loot_template` WHERE `Entry` = 45618 AND `Item` = 61317;
DELETE FROM `creature_loot_template` WHERE `Entry` = 45642 AND `Item` = 61317;
DELETE FROM `creature_loot_template` WHERE `Entry` = 45648 AND `Item` = 61317;
DELETE FROM `creature_loot_template` WHERE `Entry` = 45649 AND `Item` = 61317;

UPDATE `gameobject_template` SET
    `type` = 22,
    `Data0` = 86761,
    `Data1` = 0,
    `Data2` = 0,
    `Data3` = 0,
    `Data5` = 10736
WHERE `entry` = 206195;
UPDATE `gameobject_template_addon` SET `flags` = 0 WHERE `entry` = 206195;
DELETE FROM `gameobject_loot_template` WHERE `Entry` = 206195 AND `Item` = 62330;

UPDATE `quest_template` SET `Flags` = 327808 WHERE `ID` = 27494;
UPDATE `quest_template` SET `Flags` = 327808 WHERE `ID` = 27495;
UPDATE `quest_template` SET `Flags` = 327808 WHERE `ID` = 27502;
UPDATE `quest_template` SET `Flags` = 327808 WHERE `ID` = 27503;
UPDATE `quest_template` SET `Flags` = 65672 WHERE `ID` = 28041;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Escort the Horde Negotiator to the main hall in Dragonmaw Port to meet with ',
        'Warchief Mor''ghor of the Dragonmaw. Speak with Ornak on the coast if you lose ',
        'your Negotiator.')
WHERE `ID` = 26549;
UPDATE `quest_template` SET `LogDescription` = 'Mount a gryphon to join the attack on Iso''rath.' WHERE `ID` = 27376;
UPDATE `quest_template` SET
    `LogDescription` = 'Defend yourself and Earthcaller Yevaa from Iso''rath''s bodily defenses.'
WHERE `ID` = 27377;
UPDATE `quest_template` SET `LogDescription` = 'Defeat Deathwing, the Aspect of Death.' WHERE `ID` = 27378;
UPDATE `quest_template` SET `LogDescription` = 'Destroy the Brain of Iso''rath.' WHERE `ID` = 27380;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Speak with a Siege Tank Commander standing on top of a crippled Highbank Siege ',
        'Tank. Defend the tank while engineers make repairs. ')
WHERE `ID` = 27468;
UPDATE `quest_template` SET
    `LogDescription` = 'Speak with the SI:7 Squad Commander and then escort the SI:7 squad.'
WHERE `ID` = 27502;
UPDATE `quest_template` SET
    `LogDescription` = 'Speak with the Kor''kron Squad Commander and then escort the Kor''kron squad.'
WHERE `ID` = 27503;
UPDATE `quest_template` SET
    `LogDescription` = 'Plant Ruby Seeds at the corpses of 6 dragonkin within the Vermillion Redoubt.'
WHERE `ID` = 27506;
UPDATE `quest_template` SET `LogDescription` = 'Recover 6 Vermillion Eggs.' WHERE `ID` = 27508;
UPDATE `quest_template` SET
    `LogDescription` = 'Find the source of the Twilight''s Hammer in the Vermillion Redoubt and destroy it.'
WHERE `ID` = 27509;
UPDATE `quest_template` SET
    `LogDescription` = 'Speak with Thordun Hammerblow and fly together back to Highbank.'
WHERE `ID` = 27516;
UPDATE `quest_template` SET
    `LogDescription` = 'Speak to Flynn Dunwald and aid the Dunwald brothers in killing Darunga.'
WHERE `ID` = 27651;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Elementium Axe to break the chains enslaving Lirastrasza.'
WHERE `ID` = 27700;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Elementium Axe to break the chains enslaving Lirastrasza.'
WHERE `ID` = 27701;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Water of Life to extract information from the Corpse of Forgemaster Finlay.'
WHERE `ID` = 27719;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Water of Life to extract information from the Corpse of Forgemaster Finlay.'
WHERE `ID` = 27798;
UPDATE `quest_template` SET
    `LogDescription` = 'Ride the mine cart with Initiate Goldmine to the end of the line.'
WHERE `ID` = 27720;
UPDATE `quest_template` SET
    `LogDescription` = 'Ride the mine cart with Initiate Goldmine to the end of the line.'
WHERE `ID` = 28885;
UPDATE `quest_template` SET
    `LogDescription` = 'Destroy the Twilight Rune of Earth, Rune of Water, Rune of Air, and Rune of Fire.'
WHERE `ID` = 27744;
UPDATE `quest_template` SET
    `LogDescription` = 'Obtain the Fire Portal Controller and use it at the Fire Portal.'
WHERE `ID` = 27745;
UPDATE `quest_template` SET `LogDescription` = 'Survive and then slay Skullcrusher the Mountain.' WHERE `ID` = 27787;
UPDATE `quest_template` SET `LogDescription` = 'Survive and then slay Skullcrusher the Mountain.' WHERE `ID` = 27788;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Barbed Fleshhook to dismount and kill 4 Thundermar Gryphon Riders.'
WHERE `ID` = 27929;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Barbed Fleshhook to dismount and kill 4 Thundermar Gryphon Riders.'
WHERE `ID` = 28874;
UPDATE `quest_template` SET `LogDescription` = 'Peer into the Eye of Twilight for Garona.' WHERE `ID` = 27955;
UPDATE `quest_template` SET
    `LogDescription` = 'Peer into the Eye of Twilight for Low Shaman Blundy.'
WHERE `ID` = 28244;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Lead the Gob Squad to the closed Dragonmaw Gate.$B$BIf you lose the Gob Squad, ',
        'return to Warlord Krogg for reassignment.')
WHERE `ID` = 28092;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Lead squad from Highbank to the closed Dragonmaw Gate.$B$BIf you lose your ',
        'squad, return to Master Mathias Shaw for reassignment.')
WHERE `ID` = 28108;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Bring the Gob Squad past the northern Dragonmaw Gate to the entrance of Grim ',
        'Batol.$B$BIf you are separated from the Gob Squad, return to Warlord Krogg in ',
        'Wyrms'' Bend to be reassigned.')
WHERE `ID` = 28093;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Bring your squad past the northern Dragonmaw Gate to the entrance of Grim ',
        'Batol.$B$BIf you are separated from your squad, return to Master Mathias Shaw in ',
        'Wyrms'' Bend to be reassigned.')
WHERE `ID` = 28109;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Talk to Uchek in The Gullet. From the spirit realm, use your Light of Souls to ',
        'keep yourself safe while you visit the three shrines inside the cave.')
WHERE `ID` = 28170;
UPDATE `quest_template` SET `LogDescription` = 'Join the assault on the black dragonflight.' WHERE `ID` = 28171;
UPDATE `quest_template` SET
    `LogDescription` = 'Slay 8 Obsidian Pyrewings after using the Wyrmhunter Hooks to reach them.'
WHERE `ID` = 28173;
UPDATE `quest_template` SET
    `LogDescription` = 'Use Alexstrasza''s Tear within the hollow beneath the Obsidian Tree.'
WHERE `ID` = 28175;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Use the Mother''s Flame on Obsidian Eggs to release whelps. Follow those ',
        'hatchlings to the lair of their mother.')
WHERE `ID` = 28176;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Shoulder-Mounted Drake-Dropper to slay 8 Dragonmaw Black Drakes.'
WHERE `ID` = 28280;
UPDATE `quest_template` SET `LogDescription` = 'Use the Blast Tape to seal 10 Faulty Valves.' WHERE `ID` = 28584;
UPDATE `quest_template` SET
    `LogDescription` = 'Use the Pool Ponies to rescue 10 Krazzworks Laborers that have fallen into the water.'
WHERE `ID` = 28586;
UPDATE `quest_template` SET `LogDescription` = 'Slay 15 Wildhammer Stormtalons.' WHERE `ID` = 28589;
UPDATE `quest_template` SET `LogDescription` = 'Collect 10 bags full of Cannon Powder.' WHERE `ID` = 28597;
UPDATE `quest_template` SET
    `LogDescription` = CONCAT('Wait for Fargo Flintlocke to get you onto the zeppelin and then set his ',
        'explosives in its lower chamber.')
WHERE `ID` = 28598;

DELETE FROM `creature_questender` WHERE `quest` = 27502 AND `id` IN (45669, 45796);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(45669, 27502);
DELETE FROM `creature_questender` WHERE `quest` = 27503 AND `id` IN (45665, 45675);
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(45665, 27503);

UPDATE `smart_scripts` SET `action_param1` = 0 WHERE `entryorguid` = 4318700 AND `source_type` = 9 AND `id` = 2;
UPDATE `smart_scripts` SET `action_param1` = 0 WHERE `entryorguid` = 4318800 AND `source_type` = 9 AND `id` = 2;
UPDATE `smart_scripts` SET
    `action_param1` = 730,
    `target_x` = 852.109,
    `target_y` = 1038.97,
    `target_z` = -5.4004,
    `target_o` = 0.0
WHERE `entryorguid` = 47991 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `action_param1` = 0 WHERE `entryorguid` = 48051 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `target_type` = 0 WHERE `entryorguid` = 48731 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `target_type` = 0 WHERE `entryorguid` = 48732 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `target_type` = 0 WHERE `entryorguid` = 48733 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `target_type` = 0 WHERE `entryorguid` = 48734 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `event_param1` = 45947 WHERE `entryorguid` = 45947 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET
    `event_param1` = 46813,
    `event_flags` = 1,
    `link` = 0
WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` = 0;
UPDATE `smart_scripts` SET `target_type` = 7 WHERE `entryorguid` = 47391 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 43190 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45332 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45332 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45332 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48281 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45526 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45526 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45904 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45904 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46076 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46076 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46076 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46076 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46117 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46117 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46117 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46117 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46243 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46243 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46243 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46243 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` = 4;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` = 5;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46813 AND `source_type` = 0 AND `id` = 6;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48366 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48366 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48366 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48366 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45167 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49381 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49380 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49144 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49143 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49143 AND `source_type` = 0 AND `id` = 3;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49180 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49180 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46456 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46819 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46671 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46677 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46677 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47539 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47566 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47902 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47876 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47855 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47874 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47838 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47839 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47840 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49451 AND `source_type` = 0 AND `id` = 2;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49548 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 49680 AND `source_type` = 0 AND `id` = 1;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 46323 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48010 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 45901 AND `source_type` = 0 AND `id` = 0;

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11707 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11758 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 11758 AND `SourceEntry` = 1;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12059 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12067 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12083 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12090 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12133 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12247 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 12451 AND `SourceEntry` = 0;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 43190;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 45332;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 48281;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 45526;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 4 AND `SourceEntry` = 45526;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 45167;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49381;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49380;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49144;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 49143;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49180;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 49180;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46456;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46819;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46671;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46677;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47539;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47566;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47902;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47876;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47855;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47874;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47838;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47839;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 47840;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 3 AND `SourceEntry` = 49451;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 49548;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 2 AND `SourceEntry` = 49680;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 46323;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 48010;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 1 AND `SourceEntry` = 45901;
