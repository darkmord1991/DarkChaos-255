-- DarkChaos: Loch Modan / Badlands / Searing Gorge / Burning Steppes (map 753) fix 19 - the quest item spells
-- (2026-12-18).
-- The Cata 4.3.4 quest-item spells of these zones were not in our Spell.dbc, so the items were inert and the
-- importer left out the SmartAI rows that react to them. The spells are now in Spell.dbc (client patch-4, server
-- data/dbc, Custom/CSV DBC/Spell.csv; Spell.dbc 0cc6028b). This file adds what makes the quests work:
--   * SmartAI rows the importer dropped (gen_sgbs_import.py emits them now that the spells exist; copied unchanged
--     except the Mosshide Representative's pheromone event: NOT_REPEATABLE in the source, here repeatable with a
--     20 s cooldown so more than one player per server start can finish Axis of Awful);
--   * spell target conditions from Neltharion and cata_world, plus hand-made ones (living fire elementals for the
--     Furnace Flask, Giant Ember Worg corpses for the Worgsaw, Fields of Honor minions for the Cudgel);
--   * corpse despawn after the Worgsaw, and the Blackrock Sergeant kill credit for Abuse of Power (in Cata the
--     cudgel turned the sergeant hostile; here killing him is enough).
-- Quests: Axis of Awful 26868, It's Goat Time, Baby 27776, Heat That Just Don't Quit 27981, From Whence He Came
-- 28062, The Kodocaller's Horn 28252/28435, I Am the Law and I Am the Lash 28278/28439, Abuse of Power
-- 28279/28440, A Heap of Delicious Worg 28313/28445, Dark Ministry 27979 (reagents only, nothing here).
-- Re-run this file after any re-run of 02_templates.sql or 08_smartai.sql (they reset AIName, KillCredit2 and the
-- SmartAI of the same entries). Revert: 19_quest_item_spells.revert.sql. Restart the worldserver after applying.

-- AIName for the entries that get their first SmartAI rows here
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (48085, 48111);
-- Abuse of Power: Blackrock Sergeant kills count as Sergeant Cudgel Credit (KillCredit1 is already 4307025)
UPDATE `creature_template` SET `KillCredit2` = 48210 WHERE `entry` = 48201 AND `KillCredit2` = 0;

-- SmartAI: Mosshide Representative (Potent Murloc Pheromone 82799 -> ping the Axis of Awful event controller)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 44262 AND `source_type` = 0 AND `id` = 0;
-- SmartAI: Archduke Calcinder (Consecrated Tripetricine 88547 below 20% health -> credit and die)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 47462 AND `source_type` = 0 AND `id` IN (4, 5);
-- SmartAI: Quartermaster Kaoshin removes the Blackrock Disguise when The Kodocaller's Horn is turned in
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48085 AND `source_type` = 0 AND `id` = 0;
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4808500 AND `source_type` = 9 AND `id` = 0;
-- SmartAI: Blackrock War Kodo answers the Horn of the Callers 89477
DELETE FROM `smart_scripts` WHERE `entryorguid` = 48111 AND `source_type` = 0 AND `id` IN (0, 1);
-- SmartAI: Giant Ember Worg corpses despawn once sawn (Worgsaw 89776 gives 3-5 cutlets per corpse)
DELETE FROM `smart_scripts` WHERE `entryorguid` = 4309697 AND `source_type` = 0 AND `id` = 1;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(44262,0,0,0,8,0,100,0,82799,0,20000,20000,0,0,45,1,1,0,0,0,0,19,74999,30,0,0,0,0,0,0,'ping controller'),
(47462,0,4,5,8,0,100,1,88547,0,0,0,0,0,33,47462,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'Get Credit'),
(47462,0,5,0,61,0,100,0,0,0,0,0,0,0,37,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Disapear'),
(48085,0,0,0,20,0,100,0,28252,0,0,0,0,0,80,4808500,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'on quest complete do action'),
(4808500,9,0,0,0,0,100,0,0,0,0,0,0,0,28,89261,0,0,0,0,0,7,0,0,0,0,0,0,0,0,'remove aura'),
(48111,0,0,0,23,0,100,1,89477,1,1,1,0,0,33,48112,0,0,0,0,0,18,20,0,0,0,0,0,0,0,'On has aura - give questcredit'),
(48111,0,1,0,23,0,100,1,89477,1,1,1,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'On has aura - force despawn'),
(4309697,0,1,0,8,0,100,0,89776,0,0,0,0,0,41,1000,0,0,0,0,0,1,0,0,0,0,0,0,0,0,'Giant Ember Worg - On Spellhit Worgsaw - Despawn corpse');

-- Condition on Calcinder's credit event: below 20% health (SourceGroup = event id + 1)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceGroup` = 5 AND `SourceEntry` = 47462 AND `SourceId` = 0;
-- Spell implicit targets (13): pheromone -> Mosshide Representative; tripetricine -> Calcinder below 20% (the cast
-- fails before the item is used up otherwise); horn -> the war kodos around the caster
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (82799, 88547, 89477);
-- Spell caster / explicit target (17)
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` IN (82799, 86425, 88418, 89562, 89776);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(22,5,47462,0,0,38,1,20,2,0,0,0,0,'','Archduke Calcinder - credit only below 20% health'),
(13,1,82799,0,0,31,0,3,44262,0,0,0,0,'','Potent Murloc Pheromone - target Mosshide Representative'),
(13,1,88547,0,0,31,0,3,47462,0,0,0,0,'','Consecrated Tripetricine - target Archduke Calcinder'),
(13,1,88547,0,0,38,0,20,2,0,0,0,0,'','Consecrated Tripetricine - Calcinder below 20% health'),
(13,1,89477,0,0,31,0,3,48111,0,0,0,0,'','Horn of the Callers - target Blackrock War Kodo'),
(17,0,82799,0,0,1,0,82788,0,0,0,0,0,'','Potent Murloc Pheromone - caster wears the Clever Plant Disguise'),
(17,0,82799,0,0,29,0,44262,14,0,0,0,0,'','Potent Murloc Pheromone - near the Mosshide Representative'),
(17,0,82799,0,0,29,0,44263,14,0,0,0,0,'','Potent Murloc Pheromone - near a Bluegill Representative'),
(17,0,82799,0,0,29,0,44264,14,0,0,0,0,'','Potent Murloc Pheromone - near the Tunnel Rat Lackey'),
(17,0,82799,0,0,9,0,26868,0,0,0,0,0,'','Potent Murloc Pheromone - Axis of Awful taken'),
(17,0,86425,0,0,31,1,3,46393,0,0,0,0,'','Billy Goat Blast - only on Billy Goats'),
(17,0,88418,0,1,31,1,3,4305850,0,0,0,0,'','Fill Furnace Flask - Blazing Elemental'),
(17,0,88418,0,1,36,1,0,0,0,0,0,0,'','Fill Furnace Flask - Blazing Elemental alive'),
(17,0,88418,0,2,31,1,3,4305852,0,0,0,0,'','Fill Furnace Flask - Inferno Elemental'),
(17,0,88418,0,2,36,1,0,0,0,0,0,0,'','Fill Furnace Flask - Inferno Elemental alive'),
(17,0,88418,0,3,31,1,3,4305855,0,0,0,0,'','Fill Furnace Flask - Magma Elemental'),
(17,0,88418,0,3,36,1,0,0,0,0,0,0,'','Fill Furnace Flask - Magma Elemental alive'),
(17,0,88418,0,4,31,1,3,47463,0,0,0,0,'','Fill Furnace Flask - Searing Flamewraith'),
(17,0,88418,0,4,36,1,0,0,0,0,0,0,'','Fill Furnace Flask - Searing Flamewraith alive'),
(17,0,89562,0,1,31,1,3,4307025,0,0,0,0,'','Blackrock Cudgel - Blackrock Soldier'),
(17,0,89562,0,1,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Blackrock Soldier alive'),
(17,0,89562,0,1,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Blackrock Soldier not disciplined in the last 30 s'),
(17,0,89562,0,2,31,1,3,4307026,0,0,0,0,'','Blackrock Cudgel - Blackrock Sorcerer'),
(17,0,89562,0,2,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Blackrock Sorcerer alive'),
(17,0,89562,0,2,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Blackrock Sorcerer not disciplined in the last 30 s'),
(17,0,89562,0,3,31,1,3,4307027,0,0,0,0,'','Blackrock Cudgel - Blackrock Slayer'),
(17,0,89562,0,3,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Blackrock Slayer alive'),
(17,0,89562,0,3,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Blackrock Slayer not disciplined in the last 30 s'),
(17,0,89562,0,4,31,1,3,4307028,0,0,0,0,'','Blackrock Cudgel - Blackrock Warlock'),
(17,0,89562,0,4,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Blackrock Warlock alive'),
(17,0,89562,0,4,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Blackrock Warlock not disciplined in the last 30 s'),
(17,0,89562,0,5,31,1,3,48201,0,0,0,0,'','Blackrock Cudgel - Blackrock Sergeant'),
(17,0,89562,0,5,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Blackrock Sergeant alive'),
(17,0,89562,0,5,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Blackrock Sergeant not disciplined in the last 30 s'),
(17,0,89562,0,6,31,1,3,48118,0,0,0,0,'','Blackrock Cudgel - Smolderthorn Shaman'),
(17,0,89562,0,6,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Smolderthorn Shaman alive'),
(17,0,89562,0,6,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Smolderthorn Shaman not disciplined in the last 30 s'),
(17,0,89562,0,7,31,1,3,48119,0,0,0,0,'','Blackrock Cudgel - Smolderthorn Assassin'),
(17,0,89562,0,7,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Smolderthorn Assassin alive'),
(17,0,89562,0,7,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Smolderthorn Assassin not disciplined in the last 30 s'),
(17,0,89562,0,8,31,1,3,48120,0,0,0,0,'','Blackrock Cudgel - Firegut Reaver'),
(17,0,89562,0,8,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Firegut Reaver alive'),
(17,0,89562,0,8,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Firegut Reaver not disciplined in the last 30 s'),
(17,0,89562,0,9,31,1,3,48121,0,0,0,0,'','Blackrock Cudgel - Firegut Flamespeaker'),
(17,0,89562,0,9,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Firegut Flamespeaker alive'),
(17,0,89562,0,9,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Firegut Flamespeaker not disciplined in the last 30 s'),
(17,0,89562,0,10,31,1,3,48153,0,0,0,0,'','Blackrock Cudgel - Goblin Flamethrower'),
(17,0,89562,0,10,36,1,0,0,0,0,0,0,'','Blackrock Cudgel - Goblin Flamethrower alive'),
(17,0,89562,0,10,1,1,89568,1,0,1,0,0,'','Blackrock Cudgel - Goblin Flamethrower not disciplined in the last 30 s'),
(17,0,89776,0,0,31,1,3,4309697,0,0,0,0,'','Worgsaw - Giant Ember Worg'),
(17,0,89776,0,0,36,1,0,0,0,1,0,0,'','Worgsaw - Giant Ember Worg must be dead');
